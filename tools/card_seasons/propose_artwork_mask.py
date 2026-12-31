#!/usr/bin/env python3
"""Propose a local human-segmentation mask; never approves or applies it.

The image is processed locally by rembg/ONNX Runtime. The selected model is
restricted to local ONNX models; cloud backends are not accepted. Model weights
may be downloaded on first use and cached locally. Once cached, inference is offline.
"""
import argparse
import hashlib
import importlib.metadata
import io
import json
import os
import tempfile
from pathlib import Path

from PIL import Image

ALLOWED_MODELS = {"u2net_human_seg", "u2net", "u2netp", "isnet-general-use"}


def sha256(path):
    digest = hashlib.sha256()
    with Path(path).open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def validate_output_path(source, output_mask):
    """Resolve paths and reject source aliases, symlinks and pre-existing outputs."""
    source_path = Path(source).resolve(strict=True)
    output_input = Path(output_mask)
    if output_input.is_symlink():
        raise ValueError("mask output must not be a symbolic link")
    output_path = output_input.resolve()
    if output_path == source_path:
        raise ValueError("mask output must not overwrite source")
    if output_path.exists():
        raise FileExistsError(f"mask output already exists; refusing to overwrite: {output_path}")
    return source_path, output_path


def save_mask_exclusive(mask, output_mask):
    """Publish a complete PNG atomically without replacing any existing file."""
    output = Path(output_mask)
    if output.exists() or output.is_symlink():
        raise FileExistsError(f"mask output already exists; refusing to overwrite: {output}")
    output.parent.mkdir(parents=True, exist_ok=True)
    descriptor, temporary_name = tempfile.mkstemp(
        prefix=f".{output.name}.", suffix=".tmp", dir=output.parent
    )
    temporary = Path(temporary_name)
    try:
        os.close(descriptor)
        mask.save(temporary, format="PNG")
        with temporary.open("rb") as stream:
            os.fsync(stream.fileno())
        # A same-directory hard link is atomic and fails if another process
        # creates the destination after the initial existence check.
        os.link(temporary, output)
    finally:
        temporary.unlink(missing_ok=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--output-mask", type=Path, required=True)
    parser.add_argument("--model", choices=sorted(ALLOWED_MODELS), default="u2net_human_seg")
    args = parser.parse_args()

    try:
        source_path, output_path = validate_output_path(args.source, args.output_mask)
    except (OSError, ValueError) as exc:
        parser.error(str(exc))
    if not source_path.is_file():
        parser.error("source image does not exist")

    try:
        from rembg import new_session, remove
    except ImportError:
        parser.error('optional dependency missing; install with: pip install -r tools/card_seasons/requirements-artwork-ai.txt')

    try:
        source_bytes = source_path.read_bytes()
        source_checksum = hashlib.sha256(source_bytes).hexdigest()
        session = new_session(args.model)
        # only_mask requests a matte, not a finished card or synthesized image.
        mask_bytes = remove(source_bytes, session=session, only_mask=True)
        with Image.open(io.BytesIO(mask_bytes)) as mask_image:
            mask_image.load()
            mask = mask_image.convert("L")
        with Image.open(io.BytesIO(source_bytes)) as source_image:
            source_image.load()
            if mask.size != source_image.size:
                parser.error("model mask dimensions differ from source; refusing to resize silently")
        save_mask_exclusive(mask, output_path)
        try:
            rembg_version = importlib.metadata.version("rembg")
        except importlib.metadata.PackageNotFoundError:
            rembg_version = "unknown"
        print(json.dumps({
            "status": "mask_proposal_only",
            "model": args.model,
            "rembgVersion": rembg_version,
            "sourceSha256": source_checksum,
            "maskSha256": sha256(output_path),
            "source": str(source_path),
            "mask": str(output_path),
            "width": mask.width,
            "height": mask.height,
            "localInference": True,
            "imageUploaded": False,
            "identityVerified": False,
            "targetPlayerSelected": False,
            "humanReviewRequired": True,
            "mayApproveAutomatically": False
        }, indent=2))
    except Exception as exc:
        parser.error(f"local mask proposal failed: {exc}")


if __name__ == "__main__":
    main()
