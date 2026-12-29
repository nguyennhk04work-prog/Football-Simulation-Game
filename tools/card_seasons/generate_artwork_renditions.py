#!/usr/bin/env python3
"""Generate deterministic, non-destructive Card Seasons artwork renditions."""
import argparse
import hashlib
import io
import json
import math
import shutil
import tempfile
from pathlib import Path

from PIL import Image, ImageOps, UnidentifiedImageError

PRESETS = {
    "thumbnail": (320, 480),
    "card": (900, 1350),
    "hero": (1600, 2400),
}


def normalized_crop(metadata):
    composition = metadata.get("composition", {})
    if not isinstance(composition, dict):
        raise ValueError("composition must be an object")
    rect = composition.get("cropRect", {"x": 0, "y": 0, "width": 1, "height": 1})
    focal = composition.get("focalPoint", {"x": 0.5, "y": 0.5})
    if not isinstance(rect, dict):
        raise ValueError("cropRect must be an object")
    if not isinstance(focal, dict):
        raise ValueError("focalPoint must be an object")
    values = [rect.get(k) for k in ("x", "y", "width", "height")]
    if any(type(v) not in (int, float) or not math.isfinite(v) for v in values):
        raise ValueError("cropRect must contain finite numeric x, y, width and height")
    x, y, width, height = values
    if x < 0 or y < 0 or width <= 0 or height <= 0 or x + width > 1 or y + height > 1:
        raise ValueError("cropRect must be a positive normalized rectangle inside the image")
    fx, fy = focal.get("x", 0.5), focal.get("y", 0.5)
    if type(fx) not in (int, float) or type(fy) not in (int, float) or not math.isfinite(fx) or not math.isfinite(fy):
        raise ValueError("focalPoint must contain finite numeric x and y")
    if not (0 <= fx <= 1 and 0 <= fy <= 1):
        raise ValueError("focalPoint must be normalized to [0, 1]")
    return (x, y, width, height), (fx, fy)


def crop_to_aspect(image, rect, focal, target_aspect):
    x, y, width, height = rect
    left, top = round(x * image.width), round(y * image.height)
    right, bottom = round((x + width) * image.width), round((y + height) * image.height)
    base = image.crop((left, top, right, bottom))
    fx, fy = focal
    # Translate the source-normalized focal point into the selected crop rectangle.
    local_fx = min(1.0, max(0.0, (fx - x) / width))
    local_fy = min(1.0, max(0.0, (fy - y) / height))
    current_aspect = base.width / base.height
    if current_aspect > target_aspect:
        crop_width = max(1, round(base.height * target_aspect))
        center_x = local_fx * base.width
        crop_left = min(max(0, round(center_x - crop_width / 2)), base.width - crop_width)
        base = base.crop((crop_left, 0, crop_left + crop_width, base.height))
    else:
        crop_height = max(1, round(base.width / target_aspect))
        center_y = local_fy * base.height
        crop_top = min(max(0, round(center_y - crop_height / 2)), base.height - crop_height)
        base = base.crop((0, crop_top, base.width, crop_top + crop_height))
    return base


def sha256_file(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def generate(metadata_path, asset_root, output_root=None, presets=None, quality=92):
    if type(quality) is not int or not 70 <= quality <= 100:
        raise ValueError("quality must be an integer between 70 and 100")
    metadata_path = Path(metadata_path)
    asset_root = Path(asset_root).resolve()
    output_root = Path(output_root).resolve() if output_root else asset_root / "renditions"
    metadata = json.loads(metadata_path.read_text(encoding="utf-8"))
    asset_id = metadata.get("assetId")
    if not isinstance(asset_id, str) or not asset_id:
        raise ValueError("metadata is missing assetId")
    if asset_id in {".", ".."} or "/" in asset_id or chr(92) in asset_id:
        raise ValueError("assetId must be a single safe path component")
    revision = metadata.get("revision", 1)
    if type(revision) is not int or revision < 1:
        raise ValueError("metadata revision must be a positive integer")
    source_rel = Path(metadata["file"]["path"])
    source = (asset_root / source_rel).resolve()
    if source != asset_root and asset_root not in source.parents:
        raise ValueError("source file path escapes asset root")
    if not source.is_file():
        raise FileNotFoundError(source)
    try:
        # Decode and checksum the exact same immutable in-memory source snapshot.
        source_bytes = source.read_bytes()
        source_checksum = hashlib.sha256(source_bytes).hexdigest()
        with Image.open(io.BytesIO(source_bytes)) as opened:
            opened.load()
            master = ImageOps.exif_transpose(opened).convert("RGB")
    except (OSError, ValueError, UnidentifiedImageError) as exc:
        raise ValueError(f"master image cannot be decoded: {exc}") from exc
    rect, focal = normalized_crop(metadata)
    selected = presets or PRESETS
    if not isinstance(selected, dict) or not selected:
        raise ValueError("presets must be a non-empty mapping")
    asset_output_root = output_root / asset_id
    if asset_output_root.is_symlink():
        raise ValueError("asset rendition output directory must not be a symbolic link")
    asset_output_root.mkdir(parents=True, exist_ok=True)
    final_revision_dir = asset_output_root / f"revision-{revision}"
    if final_revision_dir.exists() or final_revision_dir.is_symlink():
        raise FileExistsError("rendition revision directory already exists; refusing to overwrite")
    destinations = []
    manifest_destination = (final_revision_dir / "rendition_manifest.json").resolve()
    for name, bounds in selected.items():
        if name not in PRESETS:
            raise ValueError(f"unsupported rendition preset: {name}")
        destination = (final_revision_dir / f"{name}.jpg").resolve()
        if output_root != destination and output_root not in destination.parents:
            raise ValueError("rendition output path escapes output root")
        if destination == source or manifest_destination == source:
            raise ValueError("rendition output must not overwrite the source image")
        if destination.exists() or manifest_destination.exists():
            raise FileExistsError("rendition output or manifest already exists; refusing to overwrite")
        if not isinstance(bounds, (tuple, list)) or len(bounds) != 2:
            raise ValueError("rendition dimensions must contain width and height")
        target_width, target_height = bounds
        if type(target_width) is not int or type(target_height) is not int or target_width <= 0 or target_height <= 0:
            raise ValueError("rendition dimensions must be positive integers")
        destinations.append((name, target_width, target_height, destination))
    staging_dir = Path(tempfile.mkdtemp(prefix=f".revision-{revision}.", dir=asset_output_root))
    try:
        outputs = []
        for name, target_width, target_height, destination in destinations:
            cropped = crop_to_aspect(master, rect, focal, target_width / target_height)
            # Never upscale beyond the available cropped source pixels.
            scale = min(1.0, target_width / cropped.width, target_height / cropped.height)
            size = (max(1, round(cropped.width * scale)), max(1, round(cropped.height * scale)))
            rendered = cropped.resize(size, Image.Resampling.LANCZOS)
            staged_file = staging_dir / destination.name
            with staged_file.open("xb") as stream:
                rendered.save(stream, format="JPEG", quality=quality, optimize=False, progressive=False, subsampling=0)
            outputs.append({
                "name": name,
                "path": destination.relative_to(output_root).as_posix(),
                "width": rendered.width,
                "height": rendered.height,
                "format": "jpg",
                "checksumSha256": sha256_file(staged_file),
            })
        manifest = {
        "assetId": asset_id,
        "revision": revision,
        "sourcePath": source.relative_to(asset_root).as_posix(),
        "sourceChecksumSha256": source_checksum,
        "sourcePreserved": True,
        "cropRect": metadata.get("composition", {}).get("cropRect"),
        "focalPoint": metadata.get("composition", {}).get("focalPoint"),
        "quality": quality,
        "renditions": outputs,
    }
        staged_manifest = staging_dir / "rendition_manifest.json"
        with staged_manifest.open("x", encoding="utf-8") as stream:
            stream.write(json.dumps(manifest, indent=2, ensure_ascii=False) + "\n")
        if final_revision_dir.exists() or final_revision_dir.is_symlink():
            raise FileExistsError("rendition revision directory appeared during generation; refusing to overwrite")
        staging_dir.rename(final_revision_dir)
        return manifest
    finally:
        if staging_dir.exists():
            shutil.rmtree(staging_dir)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--metadata", required=True, type=Path)
    parser.add_argument("--asset-root", type=Path, default=Path("artwork_assets"))
    parser.add_argument("--output-root", type=Path)
    parser.add_argument("--quality", type=int, default=92)
    args = parser.parse_args()
    if not 70 <= args.quality <= 100:
        parser.error("--quality must be between 70 and 100")
    print(json.dumps(generate(args.metadata, args.asset_root, args.output_root, quality=args.quality),
                     indent=2, ensure_ascii=False))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
