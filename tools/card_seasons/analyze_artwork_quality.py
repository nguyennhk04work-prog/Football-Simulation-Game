#!/usr/bin/env python3
"""Deterministic photographic quality diagnostics; never verifies identity or approves artwork."""
import argparse
import json
from pathlib import Path
from PIL import Image, ImageFilter, ImageOps, ImageStat, UnidentifiedImageError


def analyze_image(path, min_width=600, min_height=900):
    path = Path(path)
    try:
        with Image.open(path) as opened:
            opened.load()
            image = ImageOps.exif_transpose(opened)
            width, height = image.size
            rgba = image.convert("RGBA")
            rgb = rgba.convert("RGB")
            gray = rgb.convert("L")
            histogram = gray.histogram()
            total = max(1, width * height)
            shadows = sum(histogram[:8]) / total
            highlights = sum(histogram[248:]) / total
            brightness = ImageStat.Stat(gray).mean[0]
            contrast = ImageStat.Stat(gray).stddev[0]
            edge_strength = ImageStat.Stat(gray.filter(ImageFilter.FIND_EDGES)).mean[0]
            saturation = ImageStat.Stat(rgb.convert("HSV").getchannel("S")).mean[0]
            alpha_hist = rgba.getchannel("A").histogram()
            transparent_ratio = sum(alpha_hist[:255]) / total
            opaque_ratio = alpha_hist[255] / total
    except (OSError, ValueError, UnidentifiedImageError, Image.DecompressionBombError) as exc:
        raise ValueError(f"image cannot be decoded safely: {exc}") from exc

    warnings, observations = [], []
    if width < min_width or height < min_height:
        warnings.append("low_resolution_for_card_rendition")
    if brightness < 55:
        warnings.append("possibly_underexposed")
    elif brightness > 205:
        warnings.append("possibly_overexposed")
    if contrast < 28:
        warnings.append("low_global_contrast")
    if shadows > 0.35:
        warnings.append("large_near_black_area")
    if highlights > 0.35:
        warnings.append("large_near_white_area")
    if edge_strength < 7:
        warnings.append("low_edge_detail_or_possible_soft_focus")
    if saturation < 22:
        observations.append("low_color_saturation")
    if transparent_ratio > 0.01:
        observations.append("source_contains_transparency")
    return {
        "file": path.name,
        "dimensions": {"width": width, "height": height},
        "metrics": {
            "brightnessMean": round(brightness, 3),
            "grayscaleContrastStdDev": round(contrast, 3),
            "edgeStrengthMean": round(edge_strength, 3),
            "saturationMean": round(saturation, 3),
            "nearBlackRatio": round(shadows, 5),
            "nearWhiteRatio": round(highlights, 5),
            "transparentPixelRatio": round(transparent_ratio, 5),
            "opaquePixelRatio": round(opaque_ratio, 5)
        },
        "warnings": warnings,
        "observations": observations,
        "reviewRequired": True,
        "identityVerified": False,
        "momentVerified": False,
        "approvalGranted": False,
        "note": "Metrics are heuristic diagnostics, not subject detection, identity verification, or a quality approval."
    }


def analyze_metadata(metadata_path, asset_root, min_width=600, min_height=900):
    metadata_path = Path(metadata_path).resolve()
    root = Path(asset_root).resolve()
    if not metadata_path.is_relative_to(root):
        raise ValueError("metadata path must stay inside asset root")
    metadata = json.loads(metadata_path.read_text(encoding="utf-8"))
    source = (root / metadata["file"]["path"]).resolve()
    if not source.is_relative_to(root) or not source.is_file():
        raise ValueError("source image must exist inside asset root")
    result = analyze_image(source, min_width, min_height)
    result.update({
        "assetId": metadata.get("assetId"),
        "compositionMode": metadata.get("composition", {}).get("mode", "isolated_cutout"),
        "subjectId": metadata.get("subject", {}).get("subjectId"),
        "seasonProfileId": metadata.get("subject", {}).get("seasonProfileId"),
        "cardVariantId": metadata.get("subject", {}).get("cardVariantId")
    })
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--metadata", required=True, type=Path)
    parser.add_argument("--asset-root", type=Path, default=Path("artwork_assets"))
    parser.add_argument("--min-width", type=int, default=600)
    parser.add_argument("--min-height", type=int, default=900)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    if args.min_width < 1 or args.min_height < 1:
        parser.error("minimum dimensions must be positive")
    try:
        report = analyze_metadata(args.metadata, args.asset_root, args.min_width, args.min_height)
    except Exception as exc:
        parser.error(str(exc))
    payload = json.dumps(report, indent=2, ensure_ascii=False)
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(payload + "\n", encoding="utf-8")
    print(payload)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
