#!/usr/bin/env python3
"""Deterministic artwork processing with explicit human-authored subject masks.

This tool never identifies a footballer and never synthesizes or reconstructs pixels.
An isolated cutout requires a reviewed mask supplied by an operator. Contextual-group
processing preserves the original people and context and only creates a crop.
"""
import argparse
import hashlib
import json
import os
import tempfile
from pathlib import Path
from PIL import Image


def sha256(path):
    h = hashlib.sha256()
    with Path(path).open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def inside(root, path):
    root_path = Path(root).resolve()
    candidate = Path(path)
    resolved = (root_path / candidate).resolve() if not candidate.is_absolute() else candidate.resolve()
    if not resolved.is_relative_to(root_path):
        raise ValueError("output path must stay inside asset root")
    return resolved


def ensure_new_output(source, output):
    source_path = Path(source).resolve()
    output_path = Path(output).resolve()
    if output_path == source_path:
        raise ValueError("output path must differ from source image")
    if output_path.exists():
        raise FileExistsError(f"output already exists; refusing to overwrite: {output_path}")


def save_image_exclusive(image, output, image_format):
    """Publish a complete image without replacing a concurrent or existing file."""
    output = Path(output)
    output.parent.mkdir(parents=True, exist_ok=True)
    descriptor, temporary_name = tempfile.mkstemp(
        prefix=f".{output.name}.", suffix=".tmp", dir=output.parent
    )
    temporary = Path(temporary_name)
    try:
        os.close(descriptor)
        image.save(temporary, format=image_format)
        with temporary.open("rb") as stream:
            os.fsync(stream.fileno())
        # Same-directory hard-link publication is atomic and fails if output exists.
        os.link(temporary, output)
    finally:
        temporary.unlink(missing_ok=True)


def process_contextual(source, output, crop):
    ensure_new_output(source, output)
    output_format = {".png": "PNG", ".webp": "WEBP"}.get(Path(output).suffix.lower())
    if output_format is None:
        raise ValueError("contextual output extension must be .png or .webp")
    with Image.open(source) as image:
        image.load()
        width, height = image.size
        x, y, w, h = crop
        if not (0 <= x < 1 and 0 <= y < 1 and 0 < w <= 1 and 0 < h <= 1 and x+w <= 1 and y+h <= 1):
            raise ValueError("normalized crop rectangle is out of bounds")
        box = (round(x*width), round(y*height), round((x+w)*width), round((y+h)*height))
        if box[2] <= box[0] or box[3] <= box[1]:
            raise ValueError("crop rectangle is empty")
        result = image.crop(box)
        save_image_exclusive(result, output, output_format)
        return result.size


def process_cutout(source, mask_path, output):
    if Path(output).resolve() == Path(mask_path).resolve():
        raise ValueError("output path must differ from reviewed mask")
    ensure_new_output(source, output)
    if Path(output).suffix.lower() != ".png":
        raise ValueError("isolated cutout output extension must be .png")
    with Image.open(source) as src:
        src.load()
        rgba = src.convert("RGBA")
    with Image.open(mask_path) as mask_image:
        mask_image.load()
        if mask_image.size != rgba.size:
            raise ValueError("mask dimensions must exactly match source dimensions")
        mask = mask_image.convert("L")
    # The mask is an explicit human-reviewed matte. No generative fill or inpainting.
    rgba.putalpha(mask)
    save_image_exclusive(rgba, output, "PNG")
    return rgba.size


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--asset-root", type=Path, default=Path("."))
    sub = parser.add_subparsers(dest="mode", required=True)
    group = sub.add_parser("contextual_group")
    group.add_argument("--source", type=Path, required=True)
    group.add_argument("--output", type=Path, required=True)
    group.add_argument("--crop", type=float, nargs=4, required=True, metavar=("X","Y","W","H"))
    cut = sub.add_parser("isolated_cutout")
    cut.add_argument("--source", type=Path, required=True)
    cut.add_argument("--mask", type=Path, required=True, help="human-reviewed grayscale/alpha mask")
    cut.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    try:
        source = inside(args.asset_root, args.source)
        output = inside(args.asset_root, args.output)
        if not source.is_file():
            raise ValueError("source image does not exist")
        if args.mode == "contextual_group":
            size = process_contextual(source, output, args.crop)
        else:
            mask = inside(args.asset_root, args.mask)
            if not mask.is_file():
                raise ValueError("reviewed mask does not exist")
            size = process_cutout(source, mask, output)
        print(json.dumps({
            "status": "candidate_derivative_created",
            "mode": args.mode,
            "source": str(source.relative_to(args.asset_root.resolve())),
            "output": str(output.relative_to(args.asset_root.resolve())),
            "sourceSha256": sha256(source),
            "outputSha256": sha256(output),
            "width": size[0], "height": size[1],
            "humanReviewRequired": True,
            "identityVerified": False,
            "anatomyReconstructed": False
        }, indent=2))
        return 0
    except Exception as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    raise SystemExit(main())
