"""Build and validate the 18-family annual card artwork evidence matrix.

The manifest records required evidence slots; it never creates renders, marks
artwork reviewed automatically, or approves a family.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import mmap
import os
import re
import struct
import zlib
from pathlib import Path
from typing import Any

FAMILIES = (
    "SEASON_CORE",
    "TOTS_PERFORMANCE",
    "POTM",
    "CONTINENTAL_CUP",
    "HERITAGE_ICON",
    "EVENT_SPECIAL",
    "NATIONAL_TEAM",
    "MANAGER_SEASON",
    "MANAGER_EVENT",
)
EDITIONS = ("SS2627", "SS2728")
SIZES = ("portrait", "collection_tile", "small_thumbnail", "monochrome_silhouette")
STATUSES = {"NOT_REVIEWED", "REVIEWED", "REJECTED", "HOLD_FOR_EVIDENCE"}
SHA256_PATTERN = re.compile(r"^[0-9a-f]{64}$")
PNG_SIGNATURE = b"\x89PNG\r\n\x1a\n"
EVIDENCE_REQUIRED_STATUSES = {"REVIEWED", "REJECTED"}



def _validate_png_structure(data: bytes) -> list[str]:
    """Validate PNG chunk framing, CRCs and the compressed image stream."""
    errors: list[str] = []
    if len(data) < 8 or data[:8] != PNG_SIGNATURE:
        return ["invalid PNG signature"]

    offset = 8
    chunk_index = 0
    seen_ihdr = False
    seen_plte = False
    seen_idat = False
    idat_ended = False
    seen_iend = False
    idat_ranges: list[tuple[int, int]] = []
    width = height = bit_depth = color_type = interlace = 0

    while offset < len(data):
        if offset + 12 > len(data):
            errors.append("truncated PNG chunk header or CRC")
            break
        length = struct.unpack(">I", data[offset:offset + 4])[0]
        chunk_type = data[offset + 4:offset + 8]
        chunk_end = offset + 12 + length
        if chunk_end > len(data):
            errors.append("truncated PNG chunk payload")
            break
        payload = memoryview(data)[offset + 8:offset + 8 + length]
        stored_crc = struct.unpack(">I", data[offset + 8 + length:chunk_end])[0]
        actual_crc = zlib.crc32(chunk_type)
        actual_crc = zlib.crc32(payload, actual_crc) & 0xFFFFFFFF
        if stored_crc != actual_crc:
            errors.append(f"PNG {chunk_type.decode('ascii', errors='replace')} chunk CRC mismatch")
            break
        if any(value < 65 or value > 122 or 90 < value < 97 for value in chunk_type):
            errors.append("PNG chunk type contains invalid characters")
            break
        if 97 <= chunk_type[2] <= 122:
            errors.append("PNG chunk type reserved bit must be zero")
            break
        if chunk_index == 0 and chunk_type != b"IHDR":
            errors.append("PNG IHDR must be the first chunk")
            break
        if chunk_type == b"IHDR":
            if seen_ihdr or chunk_index != 0 or length != 13:
                errors.append("PNG must contain one 13-byte leading IHDR")
                break
            width, height, bit_depth, color_type, compression, filtering, interlace = struct.unpack(
                ">IIBBBBB", payload
            )
            if width == 0 or height == 0:
                errors.append("PNG width and height must be positive")
                break
            if width > 0x7FFFFFFF or height > 0x7FFFFFFF:
                errors.append("PNG dimensions exceed the specification limit")
                break
            valid_depths = {
                0: {1, 2, 4, 8, 16},
                2: {8, 16},
                3: {1, 2, 4, 8},
                4: {8, 16},
                6: {8, 16},
            }
            if color_type not in valid_depths or bit_depth not in valid_depths[color_type]:
                errors.append("PNG IHDR has an invalid color type or bit depth")
                break
            if compression != 0 or filtering != 0 or interlace not in (0, 1):
                errors.append("PNG IHDR uses an unsupported compression, filter or interlace method")
                break
            seen_ihdr = True
        elif not seen_ihdr:
            errors.append("PNG data appears before IHDR")
            break
        elif chunk_type == b"PLTE":
            if seen_plte or seen_idat or length == 0 or length > 768 or length % 3 != 0:
                errors.append("PNG PLTE chunk is duplicated, misplaced or malformed")
                break
            if color_type in (0, 4):
                errors.append("PNG grayscale image must not contain PLTE")
                break
            if color_type == 3 and length // 3 > (1 << bit_depth):
                errors.append("PNG indexed palette has more entries than bit depth permits")
                break
            seen_plte = True
        elif chunk_type == b"IDAT":
            if idat_ended:
                errors.append("PNG IDAT chunks must be consecutive")
                break
            if color_type == 3 and not seen_plte:
                errors.append("indexed PNG must contain PLTE before IDAT")
                break
            seen_idat = True
            idat_ranges.append((offset + 8, offset + 8 + length))
        elif chunk_type == b"IEND":
            if length != 0 or not seen_idat:
                errors.append("PNG IEND is malformed or precedes IDAT")
                break
            seen_iend = True
            offset = chunk_end
            if offset != len(data):
                errors.append("PNG contains trailing data after IEND")
            break
        else:
            if seen_idat:
                idat_ended = True
            # Unknown critical chunks (uppercase first byte) cannot be decoded safely.
            if 65 <= chunk_type[0] <= 90:
                errors.append(f"PNG contains unknown critical chunk {chunk_type.decode('ascii', errors='replace')}")
                break
        if chunk_type != b"IDAT" and seen_idat:
            idat_ended = True
        offset = chunk_end
        chunk_index += 1

    if not errors and (not seen_ihdr or not seen_idat or not seen_iend):
        errors.append("PNG is missing IHDR, IDAT or IEND")
    if errors:
        return errors

    channels = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[color_type]
    if interlace == 0:
        passes = [(width, height)]
    else:
        # Adam7 pass geometry. Empty passes contribute no scanlines.
        starts = ((0, 0), (4, 0), (0, 4), (2, 0), (0, 2), (1, 0), (0, 1))
        steps = ((8, 8), (8, 8), (4, 8), (4, 4), (2, 4), (2, 2), (1, 2))
        passes = []
        for (start_x, start_y), (step_x, step_y) in zip(starts, steps):
            pass_width = 0 if width <= start_x else (width - start_x + step_x - 1) // step_x
            pass_height = 0 if height <= start_y else (height - start_y + step_y - 1) // step_y
            if pass_width and pass_height:
                passes.append((pass_width, pass_height))

    # Calculate the exact legal output size before inflating untrusted IDAT data.
    # Stream in bounded chunks so a tiny PNG with a highly-compressible oversized
    # payload cannot force the validator to allocate the entire decompressed image.
    expected_size = 0
    filter_ranges: list[tuple[int, int, int]] = []
    for pass_width, pass_height in passes:
        row_bytes = (pass_width * channels * bit_depth + 7) // 8
        stride = row_bytes + 1
        filter_ranges.append((expected_size, stride, pass_height))
        expected_size += pass_height * stride

    filter_positions = [start for start, _, _ in filter_ranges]
    filter_strides = [stride for _, stride, _ in filter_ranges]
    filter_counts = [count for _, _, count in filter_ranges]
    total_output = 0
    decompressor = zlib.decompressobj()

    def inspect_output(chunk: bytes) -> list[str]:
        nonlocal total_output
        chunk_start = total_output
        total_output += len(chunk)
        if total_output > expected_size:
            return ["PNG IDAT decompressed data exceeds IHDR dimensions"]

        chunk_end = total_output
        for index, position in enumerate(filter_positions):
            stride = filter_strides[index]
            while filter_counts[index] > 0 and position < chunk_end:
                if position >= chunk_start and chunk[position - chunk_start] > 4:
                    return ["PNG scanline uses an invalid filter method"]
                position += stride
                filter_counts[index] -= 1
            filter_positions[index] = position
        return []

    try:
        for range_index, (range_start, range_end) in enumerate(idat_ranges):
            # Feed bounded views of the original PNG buffer directly to zlib.
            # This avoids retaining every IDAT payload and allocating a second
            # joined compressed stream alongside the source image.
            for input_start in range(range_start, range_end, 64 * 1024):
                input_end = min(input_start + 64 * 1024, range_end)
                pending = memoryview(data)[input_start:input_end]
                while pending:
                    chunk = decompressor.decompress(pending, 64 * 1024)
                    pending = decompressor.unconsumed_tail
                    errors = inspect_output(chunk)
                    if errors:
                        return errors
                    if decompressor.eof:
                        has_more_input = bool(pending) or input_end < range_end or any(
                            later_end > later_start
                            for later_start, later_end in idat_ranges[range_index + 1:]
                        )
                        if decompressor.unused_data or has_more_input:
                            return ["PNG IDAT stream has trailing or incomplete compressed data"]
                        break
                if decompressor.eof:
                    break
            if decompressor.eof:
                break
    except zlib.error:
        return ["PNG IDAT stream is not valid zlib-compressed data"]

    if not decompressor.eof or decompressor.unused_data or decompressor.unconsumed_tail:
        return ["PNG IDAT stream has trailing or incomplete compressed data"]
    if total_output == 0:
        return ["PNG IDAT stream is empty"]
    if total_output != expected_size:
        return ["PNG decompressed scanline size does not match IHDR dimensions"]
    return []

def build() -> dict[str, Any]:
    return {
        "schema_version": 1,
        "catalogue_scope": {
            "first_season": "SS06",
            "last_season": "SS26",
            "season_slots": 21,
        },
        "families": [
            {
                "family": family,
                "edition": edition,
                "evidence": [
                    {
                        "size": size,
                        "status": "NOT_REVIEWED",
                        "render_path": None,
                        "sha256": None,
                        "reviewer_disposition": None,
                    }
                    for size in SIZES
                ],
            }
            for family in FAMILIES
            for edition in EDITIONS
        ],
    }


def _validate_render_evidence(
    item: dict[str, Any],
    key: tuple[Any, Any],
    root: Path | None,
) -> list[str]:
    errors: list[str] = []
    status = item.get("status")
    if not isinstance(status, str) or status not in STATUSES:
        return [f"{key}: invalid status"]

    if status not in EVIDENCE_REQUIRED_STATUSES:
        return errors

    size = item.get("size")
    render_path = item.get("render_path")
    digest = item.get("sha256")
    disposition = item.get("reviewer_disposition")

    if not isinstance(render_path, str) or not render_path.strip():
        errors.append(f"{key}/{size}: evidence path is required")
    if not isinstance(digest, str) or not SHA256_PATTERN.fullmatch(digest):
        errors.append(f"{key}/{size}: SHA-256 must be 64 lowercase hexadecimal characters")
    if not isinstance(disposition, str) or not disposition.strip():
        errors.append(f"{key}/{size}: reviewer disposition is required")

    if root is None or not isinstance(render_path, str) or not render_path.strip():
        return errors
    if Path(render_path).is_absolute():
        errors.append(f"{key}/{size}: render path must be relative to evidence root")
        return errors

    evidence_root = root.resolve()
    candidate = (evidence_root / render_path).resolve()
    try:
        candidate.relative_to(evidence_root)
    except ValueError:
        errors.append(f"{key}/{size}: render path escapes evidence root")
        return errors

    if not candidate.is_file():
        errors.append(f"{key}/{size}: referenced raster evidence does not exist")
        return errors

    # Memory-map the raster instead of materializing the complete compressed
    # file as a Python bytes object. PNG chunk payloads and IDAT input are then
    # processed as bounded views; only decompressed output chunks are allocated.
    try:
        with candidate.open("rb") as raster_file:
            if os.fstat(raster_file.fileno()).st_size == 0:
                errors.append(f"{key}/{size}: invalid PNG signature")
                return errors
            with mmap.mmap(raster_file.fileno(), 0, access=mmap.ACCESS_READ) as raster_bytes:
                # Evidence slots are specifically PNG review renders. A file
                # extension or matching hash alone cannot pass as raster.
                for png_error in _validate_png_structure(raster_bytes):
                    errors.append(f"{key}/{size}: {png_error}")

                if isinstance(digest, str) and SHA256_PATTERN.fullmatch(digest):
                    actual = hashlib.sha256(raster_bytes).hexdigest()
                    if actual != digest:
                        errors.append(f"{key}/{size}: raster SHA-256 does not match manifest")
    except OSError:
        errors.append(f"{key}/{size}: referenced raster evidence cannot be read")
    return errors


def validate(data: Any, evidence_root: Path | None = None, require_complete: bool = False) -> list[str]:
    if not isinstance(data, dict):
        return ["manifest root must be an object"]

    errors: list[str] = []
    schema_version = data.get("schema_version")
    if (not isinstance(schema_version, int) or isinstance(schema_version, bool)
            or schema_version != 1):
        errors.append("unsupported schema version")

    rows = data.get("families", [])
    if not isinstance(rows, list):
        return errors + ["families must be a list"]
    if len(rows) != 18:
        errors.append(f"expected 18 family-edition rows, got {len(rows)}")

    seen: set[tuple[Any, Any]] = set()
    complete_render_paths: set[str] = set()
    complete_render_hashes: set[str] = set()
    complete_slot_count = 0
    for row in rows:
        if not isinstance(row, dict):
            errors.append("family-edition row must be an object")
            continue
        family = row.get("family")
        edition = row.get("edition")
        if not isinstance(family, str) or not isinstance(edition, str):
            errors.append("family and edition must be strings")
        key = (
            family if isinstance(family, str) else "<invalid-family>",
            edition if isinstance(edition, str) else "<invalid-edition>",
        )
        if key in seen:
            errors.append(f"duplicate family edition {key}")
        seen.add(key)

        evidence = row.get("evidence", [])
        if not isinstance(evidence, list):
            errors.append(f"{key}: evidence must be a list")
            continue
        sizes = [
            item.get("size") for item in evidence
            if isinstance(item, dict) and isinstance(item.get("size"), str)
        ]
        if len(sizes) != len(SIZES) or set(sizes) != set(SIZES):
            errors.append(f"{key}: incomplete or duplicate size set")

        for item in evidence:
            if not isinstance(item, dict):
                errors.append(f"{key}: evidence item must be an object")
                continue
            errors.extend(_validate_render_evidence(item, key, evidence_root))
            if require_complete:
                item_status = item.get("status")
                if (not isinstance(item_status, str)
                        or item_status not in EVIDENCE_REQUIRED_STATUSES):
                    errors.append(f"{key}/{item.get('size')}: complete render evidence is required")
                    continue
                complete_slot_count += 1
                render_path = item.get("render_path")
                digest = item.get("sha256")
                if isinstance(render_path, str) and render_path.strip():
                    normalized_path = Path(render_path).as_posix()
                    if normalized_path in complete_render_paths:
                        errors.append(f"{key}/{item.get('size')}: render path is reused by another evidence slot")
                    complete_render_paths.add(normalized_path)
                if isinstance(digest, str) and SHA256_PATTERN.fullmatch(digest):
                    if digest in complete_render_hashes:
                        errors.append(f"{key}/{item.get('size')}: raster digest is reused by another evidence slot")
                    complete_render_hashes.add(digest)

    if require_complete:
        if evidence_root is None:
            errors.append("complete render gate requires an evidence root")
        if complete_slot_count != 72:
            errors.append(f"complete render gate requires 72 reviewed/rejected slots, got {complete_slot_count}")
        if len(complete_render_paths) != 72:
            errors.append(f"complete render gate requires 72 distinct render paths, got {len(complete_render_paths)}")
        if len(complete_render_hashes) != 72:
            errors.append(f"complete render gate requires 72 distinct raster digests, got {len(complete_render_hashes)}")

    expected = {(family, edition) for family in FAMILIES for edition in EDITIONS}
    if len(seen) != 18:
        errors.append("family/edition coverage incomplete")
    if seen != expected:
        errors.append("expected all nine families in both editions")
    return errors


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("output", type=Path)
    parser.add_argument(
        "--require-complete",
        action="store_true",
        help="require all 72 distinct PNG evidence slots to be reviewed or rejected",
    )
    args = parser.parse_args()

    if args.require_complete:
        if not args.output.is_file():
            parser.error(
                "complete render gate requires an existing review matrix; "
                "generate it first, then populate the 72 evidence records"
            )
        try:
            candidate = json.loads(args.output.read_text(encoding="utf-8"))
        except (OSError, json.JSONDecodeError) as exc:
            parser.error(f"cannot read existing review matrix: {exc}")
        errors = validate(candidate, args.output.parent, require_complete=True)
        if errors:
            raise SystemExit("\n".join(errors))
        print("Season Card complete evidence gate passed: 72 distinct reviewed/rejected PNGs")
        return

    candidate = build()
    errors = validate(candidate, args.output.parent)
    if errors:
        raise SystemExit("\n".join(errors))
    args.output.write_text(
        json.dumps(candidate, indent=2) + "\n",
        encoding="utf-8",
    )
    print(
        "Season Card review matrix generated: 18 family-editions × "
        "4 evidence sizes; all NOT_REVIEWED"
    )


if __name__ == "__main__":
    main()
