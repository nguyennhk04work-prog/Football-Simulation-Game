#!/usr/bin/env python3
"""Verify local source-photo bytes referenced by an adjudicated benchmark.

This complements the metadata/review evaluator. It verifies that each sample
points to a real, decodable image inside an explicit asset root and that the
bytes match sourceImageSha256. It does not verify identity, rights or approval.
"""
from __future__ import annotations

import argparse
import errno
import hashlib
import json
import os
import re
import stat
import warnings
from pathlib import Path, PurePosixPath
from typing import Any

from PIL import Image, UnidentifiedImageError

from evaluate_artwork_benchmark import validate_dataset

ALLOWED_FORMATS = {"JPEG", "PNG", "WEBP"}
DESCRIPTOR_RELATIVE_OPEN = (
    os.open in os.supports_dir_fd
    and hasattr(os, "O_NOFOLLOW")
    and hasattr(os, "O_DIRECTORY")
)


def _is_reparse_point(path: Path, metadata: os.stat_result) -> bool:
    """Reject symlinks and Windows junction/reparse-point path components."""
    if stat.S_ISLNK(metadata.st_mode):
        return True
    reparse_flag = getattr(stat, "FILE_ATTRIBUTE_REPARSE_POINT", 0)
    if reparse_flag and getattr(metadata, "st_file_attributes", 0) & reparse_flag:
        return True
    # pathlib exposes this on supported Python versions on Windows. Keep the
    # metadata check above as the primary test so lstat results are sufficient.
    is_junction = getattr(path, "is_junction", None)
    return bool(is_junction is not None and is_junction())


def _windows_open_relative_component(parent_handle, name: str, directory: bool):
    """Open one child relative to an already-open Windows directory handle.

    NtCreateFile's RootDirectory anchors resolution to the parent handle. The
    OPEN_REPARSE_POINT option makes the returned handle refer to a reparse
    point itself so it can be rejected before any child is traversed.
    """
    import ctypes
    from ctypes import wintypes

    class UnicodeString(ctypes.Structure):
        _fields_ = [
            ("Length", wintypes.USHORT),
            ("MaximumLength", wintypes.USHORT),
            ("Buffer", wintypes.LPWSTR),
        ]

    class ObjectAttributes(ctypes.Structure):
        _fields_ = [
            ("Length", wintypes.ULONG),
            ("RootDirectory", wintypes.HANDLE),
            ("ObjectName", ctypes.POINTER(UnicodeString)),
            ("Attributes", wintypes.ULONG),
            ("SecurityDescriptor", wintypes.LPVOID),
            ("SecurityQualityOfService", wintypes.LPVOID),
        ]

    class IoStatusBlock(ctypes.Structure):
        _fields_ = [
            ("Status", wintypes.LONG),
            ("Information", ctypes.c_size_t),
        ]

    class FileAttributeTagInfo(ctypes.Structure):
        _fields_ = [
            ("FileAttributes", wintypes.DWORD),
            ("ReparseTag", wintypes.DWORD),
        ]

    kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
    ntdll = ctypes.WinDLL("ntdll")
    get_info = kernel32.GetFileInformationByHandleEx
    get_info.argtypes = [
        wintypes.HANDLE, ctypes.c_int, wintypes.LPVOID, wintypes.DWORD
    ]
    get_info.restype = wintypes.BOOL

    component_buffer = ctypes.create_unicode_buffer(name)
    component = UnicodeString(
        len(name.encode("utf-16-le")),
        len(name.encode("utf-16-le")),
        ctypes.cast(component_buffer, wintypes.LPWSTR),
    )
    attributes = ObjectAttributes(
        ctypes.sizeof(ObjectAttributes),
        parent_handle,
        ctypes.pointer(component),
        0x40,  # OBJ_CASE_INSENSITIVE
        None,
        None,
    )
    io_status = IoStatusBlock()
    child_handle = wintypes.HANDLE()
    desired_access = 0x00000001 | 0x00000080 | 0x00100000
    create_options = 0x00000001 | 0x00200000 | 0x00000020
    if not directory:
        desired_access = 0x80000000 | 0x00000080 | 0x00100000
        create_options = 0x00000040 | 0x00200000 | 0x00000020

    nt_create_file = ntdll.NtCreateFile
    nt_create_file.argtypes = [
        ctypes.POINTER(wintypes.HANDLE), wintypes.ULONG,
        ctypes.POINTER(ObjectAttributes), ctypes.POINTER(IoStatusBlock),
        ctypes.c_void_p, wintypes.ULONG, wintypes.ULONG, wintypes.ULONG,
        wintypes.ULONG, ctypes.c_void_p, wintypes.ULONG,
    ]
    nt_create_file.restype = wintypes.LONG
    status = nt_create_file(
        ctypes.byref(child_handle),
        desired_access,
        ctypes.byref(attributes),
        ctypes.byref(io_status),
        None,
        0,
        0x00000001 | 0x00000002 | 0x00000004,  # share read/write/delete
        1,  # FILE_OPEN
        create_options,
        None,
        0,
    )
    if status < 0:
        to_dos_error = ntdll.RtlNtStatusToDosError
        to_dos_error.argtypes = [wintypes.ULONG]
        to_dos_error.restype = wintypes.ULONG
        error_code = int(to_dos_error(status))
        raise OSError(error_code, ctypes.FormatError(error_code), name)

    info = FileAttributeTagInfo()
    if not get_info(child_handle, 9, ctypes.byref(info), ctypes.sizeof(info)):
        error_code = ctypes.get_last_error()
        kernel32.CloseHandle(child_handle)
        raise OSError(error_code, ctypes.FormatError(error_code), name)

    is_reparse = bool(info.FileAttributes & 0x00000400)
    is_directory = bool(info.FileAttributes & 0x00000010)
    if is_reparse or is_directory != directory:
        kernel32.CloseHandle(child_handle)
        if is_reparse:
            raise ValueError(
                "sourceImagePath must not traverse symbolic links or junctions"
            )
        raise ValueError(
            "sourceImagePath contains a non-directory component"
            if directory else "source image must be a regular file"
        )
    return child_handle


def _open_windows_relative_file(root: Path, parts, relative_name: str):
    """Open a file by walking native Windows handles, never re-resolving paths."""
    import ctypes
    import msvcrt
    from ctypes import wintypes

    kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
    kernel32.CreateFileW.argtypes = [
        wintypes.LPCWSTR, wintypes.DWORD, wintypes.DWORD,
        wintypes.LPVOID, wintypes.DWORD, wintypes.DWORD, wintypes.HANDLE
    ]
    kernel32.CreateFileW.restype = wintypes.HANDLE
    kernel32.CloseHandle.argtypes = [wintypes.HANDLE]
    kernel32.CloseHandle.restype = wintypes.BOOL

    root_handle = kernel32.CreateFileW(
        str(root),
        0x00000001 | 0x00000080 | 0x00100000,
        0x00000001 | 0x00000002 | 0x00000004,
        None,
        3,  # OPEN_EXISTING
        0x02000000 | 0x00200000,  # BACKUP_SEMANTICS | OPEN_REPARSE_POINT
        None,
    )
    invalid_handle = ctypes.c_void_p(-1).value
    if root_handle == invalid_handle:
        error_code = ctypes.get_last_error()
        raise OSError(error_code, ctypes.FormatError(error_code), str(root))

    handles = [root_handle]
    try:
        for component in parts[:-1]:
            child = _windows_open_relative_component(handles[-1], component, True)
            handles.append(child)

        file_handle = _windows_open_relative_component(handles[-1], parts[-1], False)
        try:
            descriptor = msvcrt.open_osfhandle(
                int(file_handle.value), os.O_RDONLY | getattr(os, "O_BINARY", 0)
            )
        except Exception:
            kernel32.CloseHandle(file_handle)
            raise
        file_handle = None  # ownership transferred to the CRT descriptor
        return os.fdopen(descriptor, "rb")
    except OSError as exc:
        if isinstance(exc, FileNotFoundError):
            raise ValueError(f"source image does not exist: {relative_name}") from exc
        raise ValueError(
            f"cannot safely open source image {relative_name}: {exc}"
        ) from exc
    finally:
        for handle in reversed(handles):
            kernel32.CloseHandle(handle)


def _open_regular_file(root: Path, relative_name: str):
    if not isinstance(relative_name, str) or not relative_name.strip():
        raise ValueError("sourceImagePath must be a non-empty relative POSIX path")
    if "\\" in relative_name:
        raise ValueError("sourceImagePath must use portable POSIX separators")
    relative = PurePosixPath(relative_name)
    if relative.is_absolute() or ".." in relative.parts:
        raise ValueError("sourceImagePath must not be absolute or traverse parent directories")
    raw_parts = relative_name.split("/")
    if any(part in {"", "."} for part in raw_parts):
        raise ValueError("sourceImagePath must use canonical POSIX path components")
    if not relative.parts:
        raise ValueError("sourceImagePath must identify a file")

    # On platforms with dir_fd + O_NOFOLLOW + O_DIRECTORY, walk from an
    # already-open root descriptor. This prevents a parent directory being
    # swapped for a symlink between path validation and the final open.
    if DESCRIPTOR_RELATIVE_OPEN:
        directory_flags = os.O_RDONLY | os.O_DIRECTORY | os.O_NOFOLLOW
        root_descriptor = os.open(root, os.O_RDONLY | os.O_DIRECTORY)
        current_descriptor = root_descriptor
        try:
            for part in relative.parts[:-1]:
                next_descriptor = os.open(
                    part, directory_flags, dir_fd=current_descriptor
                )
                if current_descriptor != root_descriptor:
                    os.close(current_descriptor)
                current_descriptor = next_descriptor

            file_flags = (
                os.O_RDONLY
                | os.O_NOFOLLOW
                | getattr(os, "O_NONBLOCK", 0)
                | getattr(os, "O_BINARY", 0)
            )
            descriptor = os.open(
                relative.parts[-1], file_flags, dir_fd=current_descriptor
            )
            try:
                opened = os.fstat(descriptor)
                if not stat.S_ISREG(opened.st_mode):
                    raise ValueError(
                        f"source image must be a regular file: {relative_name}"
                    )
                stream = os.fdopen(descriptor, "rb")
            except Exception:
                try:
                    os.close(descriptor)
                except OSError:
                    pass
                raise
            return stream
        except OSError as exc:
            if isinstance(exc, FileNotFoundError):
                raise ValueError(
                    f"source image does not exist: {relative_name}"
                ) from exc
            if isinstance(exc, NotADirectoryError) or exc.errno == errno.ELOOP:
                raise ValueError(
                    "sourceImagePath must not traverse symbolic links or "
                    f"non-directory components: {relative_name}"
                ) from exc
            raise ValueError(
                f"cannot safely open source image {relative_name}: {exc}"
            ) from exc
        finally:
            if current_descriptor != root_descriptor:
                os.close(current_descriptor)
            os.close(root_descriptor)

    if os.name == "nt":
        return _open_windows_relative_file(root, relative.parts, relative_name)

    # Best-effort fallback for platforms without descriptor-relative opens.
    # O_NOFOLLOW still protects the final component where the platform offers it.
    current = root
    for part in relative.parts:
        current = current / part
        try:
            metadata = current.lstat()
        except FileNotFoundError as exc:
            raise ValueError(f"source image does not exist: {relative_name}") from exc
        if _is_reparse_point(current, metadata):
            raise ValueError(
                "sourceImagePath must not traverse symbolic links or junctions: "
                f"{relative_name}"
            )
    if not stat.S_ISREG(metadata.st_mode):
        raise ValueError(f"source image must be a regular file: {relative_name}")

    flags = (
        os.O_RDONLY
        | getattr(os, "O_BINARY", 0)
        | getattr(os, "O_NOFOLLOW", 0)
        | getattr(os, "O_NONBLOCK", 0)
    )
    try:
        descriptor = os.open(current, flags)
    except OSError as exc:
        if isinstance(exc, FileNotFoundError):
            raise ValueError(f"source image does not exist: {relative_name}") from exc
        raise ValueError(
            f"cannot safely open source image {relative_name}: {exc}"
        ) from exc
    try:
        opened = os.fstat(descriptor)
        if not stat.S_ISREG(opened.st_mode):
            raise ValueError(f"source image must be a regular file: {relative_name}")
        stream = os.fdopen(descriptor, "rb")
    except Exception:
        try:
            os.close(descriptor)
        except OSError:
            pass
        raise
    return stream

def verify_sample_asset(root: Path, sample: Any) -> dict[str, Any]:
    if not isinstance(sample, dict):
        raise ValueError("sample must be an object")
    candidate_id = sample.get("candidateId", "<unknown>")
    relative_name = sample.get("sourceImagePath")
    expected_hash = sample.get("sourceImageSha256")
    if not isinstance(expected_hash, str) or re.fullmatch(r"[0-9a-f]{64}", expected_hash) is None:
        raise ValueError(
            f"{candidate_id}: sourceImageSha256 must be 64 lowercase hexadecimal characters"
        )

    with _open_regular_file(root, relative_name) as stream:
        digest = hashlib.sha256()
        size = 0
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
            size += len(chunk)
        actual_hash = digest.hexdigest()
        if actual_hash != expected_hash:
            raise ValueError(
                f"{candidate_id}: source image SHA-256 mismatch "
                f"(expected {expected_hash}, got {actual_hash})"
            )
        if size == 0:
            raise ValueError(f"{candidate_id}: source image is empty")
        stream.seek(0)
        try:
            # Treat Pillow's decompression-bomb warning as a rejected asset, not
            # as a warning that can be ignored before image.load() allocates it.
            with warnings.catch_warnings():
                warnings.simplefilter("error", Image.DecompressionBombWarning)
                with Image.open(stream) as image:
                    image_format = image.format
                    if image_format not in ALLOWED_FORMATS:
                        raise ValueError(
                            f"{candidate_id}: unsupported source image format {image_format!r}; "
                            f"expected JPEG, PNG or WEBP"
                        )
                    width, height = image.size
                    if width < 1 or height < 1:
                        raise ValueError(f"{candidate_id}: source image dimensions are invalid")
                    image.load()
        except (
            Image.DecompressionBombError,
            Image.DecompressionBombWarning,
            UnidentifiedImageError,
            OSError,
            SyntaxError,
        ) as exc:
            raise ValueError(
                f"{candidate_id}: source image cannot be fully decoded safely"
            ) from exc

    return {
        "candidateId": candidate_id,
        "sourceImagePath": relative_name,
        "sourceImageSha256": actual_hash,
        "byteCount": size,
        "format": image_format,
        "width": width,
        "height": height,
    }


def verify_dataset_assets(data: Any, asset_root: Path) -> dict[str, Any]:
    dataset_errors = validate_dataset(data)
    if dataset_errors:
        raise ValueError(
            "benchmark metadata/review validation failed: " + "; ".join(dataset_errors)
        )
    root = asset_root.resolve(strict=True)
    if not root.is_dir():
        raise ValueError("asset root must be a directory")

    verified = []
    errors = []
    for index, sample in enumerate(data["samples"]):
        if not isinstance(sample, dict):
            errors.append(f"samples[{index}] must be an object")
            continue
        try:
            verified.append(verify_sample_asset(root, sample))
        except (OSError, ValueError) as exc:
            errors.append(f"samples[{index}]: {exc}")
    if errors:
        raise ValueError("asset verification failed: " + "; ".join(errors))

    formats = sorted({item["format"] for item in verified})
    return {
        "schemaVersion": 1,
        "datasetId": data.get("datasetId"),
        "verifiedAssetCount": len(verified),
        "totalBytes": sum(item["byteCount"] for item in verified),
        "formats": formats,
        "assets": verified,
        "limitations": [
            "Byte integrity and image decoding do not establish player identity or historical moment.",
            "Source URLs and license labels are provenance metadata, not proof of legal permission.",
            "Successful asset verification is not human adjudication or artwork approval.",
        ],
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dataset", type=Path)
    parser.add_argument("--asset-root", type=Path, required=True)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    try:
        data = json.loads(args.dataset.read_text(encoding="utf-8"))
        report = verify_dataset_assets(data, args.asset_root)
    except (OSError, json.JSONDecodeError, ValueError) as exc:
        parser.error(str(exc))
    rendered = json.dumps(report, indent=2, ensure_ascii=False) + "\n"
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(rendered, encoding="utf-8")
    else:
        print(rendered, end="")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
