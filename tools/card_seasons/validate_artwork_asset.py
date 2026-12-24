#!/usr/bin/env python3
"""Semantic and decoded-image validator for Card Seasons artwork metadata."""
import argparse
import hashlib
import json
import re
import sys
from pathlib import Path

from PIL import Image, UnidentifiedImageError

ALLOWED_KINDS = {"player_photo", "manager_photo", "generic_artwork"}
ALLOWED_STATUS = {"draft", "candidate", "reviewed", "approved_for_prototype", "imported", "unavailable", "rejected"}
FORMATS = {".png": "png", ".jpg": "jpg", ".jpeg": "jpeg", ".webp": "webp", ".tif": "tif", ".tiff": "tiff"}
PIL_FORMATS = {"PNG": "png", "JPEG": "jpeg", "WEBP": "webp", "TIFF": "tiff"}


def inspect_image(path):
    """Decode the complete image and return facts from the binary, not metadata claims."""
    with Image.open(path) as image:
        detected_format = PIL_FORMATS.get(image.format)
        width, height = image.size
        mode = image.mode
        has_alpha = "A" in image.getbands() or "transparency" in image.info
        has_icc_profile = bool(image.info.get("icc_profile"))
        image.verify()
    # verify() checks structure but invalidates the decoder; reopen and force full pixel decode.
    with Image.open(path) as image:
        image.load()
    return {
        "format": detected_format,
        "width": width,
        "height": height,
        "mode": mode,
        "hasAlpha": has_alpha,
        "hasIccProfile": has_icc_profile,
    }


def validate(data, root):
    errors, warnings = [], []
    def need(cond, message):
        if not cond: errors.append(message)
    need(isinstance(data, dict), "metadata root must be an object")
    if not isinstance(data, dict): return errors, warnings
    for key in ("schemaVersion", "assetId", "revision", "assetKind", "subject", "file", "composition", "validation", "status"):
        need(key in data, f"missing required field: {key}")
    need(data.get("schemaVersion") == "1.0.0", "schemaVersion must be 1.0.0")
    aid = data.get("assetId")
    need(isinstance(aid, str) and re.fullmatch(r"[a-z0-9][a-z0-9._-]*", aid or "") is not None, "assetId must be a stable lowercase identifier")
    need(type(data.get("revision")) is int and data.get("revision", 0) >= 1, "revision must be an integer >= 1")
    need(data.get("assetKind") in ALLOWED_KINDS, "unsupported assetKind")
    subject = data.get("subject") if isinstance(data.get("subject"), dict) else {}
    kind = data.get("assetKind")
    expected = "player" if kind == "player_photo" else "manager" if kind == "manager_photo" else "generic"
    need(subject.get("subjectType") == expected, "assetKind and subject.subjectType are incompatible")
    need(isinstance(subject.get("subjectId"), str) and bool(subject.get("subjectId")), "subject.subjectId is required")

    file_data = data.get("file") if isinstance(data.get("file"), dict) else {}
    rel = file_data.get("path")
    need(isinstance(rel, str) and bool(rel), "file.path is required")
    path = (root / rel).resolve() if isinstance(rel, str) else None
    need(path is not None and path.is_relative_to(root.resolve()), "file.path must stay inside asset root")
    if path and path.is_file():
        suffix_format = FORMATS.get(path.suffix.lower())
        need(suffix_format is not None, "unsupported file extension")
        need(file_data.get("format") == suffix_format, "file.format does not match extension")
        need(path.stat().st_size > 0, "asset file is empty")
        try:
            facts = inspect_image(path)
            need(facts["format"] is not None, "image decoder returned an unsupported format")
            need(facts["format"] == suffix_format, "binary image format does not match file extension")
            need(file_data.get("width") == facts["width"] and file_data.get("height") == facts["height"],
                 "declared dimensions do not match decoded image")
            if facts["hasAlpha"]:
                warnings.append(f"image contains transparency (mode={facts['mode']})")
            if not facts["hasIccProfile"]:
                warnings.append("embedded ICC color profile absent; colorSpace is metadata-only")
        except (OSError, ValueError, UnidentifiedImageError, Image.DecompressionBombError) as exc:
            errors.append(f"image cannot be fully decoded or is unsafe: {exc}")
        actual = hashlib.sha256(path.read_bytes()).hexdigest()
        if file_data.get("checksumSha256"):
            need(file_data["checksumSha256"].lower() == actual, "checksumSha256 does not match file")
        else:
            warnings.append("checksumSha256 absent; calculated checksum: " + actual)
    else:
        need(False, f"asset file not found: {rel}")

    comp = data.get("composition") if isinstance(data.get("composition"), dict) else {}
    composition_mode = comp.get("mode", "isolated_cutout")
    need(composition_mode in {"isolated_cutout", "contextual_group"},
         "composition.mode must be isolated_cutout or contextual_group")
    fp = comp.get("focalPoint") if isinstance(comp.get("focalPoint"), dict) else {}
    rect = comp.get("cropRect") if isinstance(comp.get("cropRect"), dict) else {}
    for axis in ("x", "y"):
        need(isinstance(fp.get(axis), (int, float)) and 0 <= fp[axis] <= 1, f"focalPoint.{axis} must be in [0,1]")
        need(isinstance(rect.get(axis), (int, float)) and 0 <= rect[axis] <= 1, f"cropRect.{axis} must be in [0,1]")
    for axis in ("width", "height"):
        need(isinstance(rect.get(axis), (int, float)) and 0 < rect[axis] <= 1, f"cropRect.{axis} must be in (0,1]")
    if all(isinstance(rect.get(k), (int, float)) for k in ("x", "y", "width", "height")):
        need(rect["x"] + rect["width"] <= 1 and rect["y"] + rect["height"] <= 1, "cropRect exceeds image bounds")
    need(data.get("status") in ALLOWED_STATUS, "unsupported status")
    val = data.get("validation") if isinstance(data.get("validation"), dict) else {}
    if data.get("status") in {"approved_for_prototype", "imported"}:
        for field in ("sourceIdentityReviewed", "momentReviewed", "doc095Reviewed", "visualQaPassed"):
            need(val.get(field) is True, f"{data['status']} requires validation.{field}=true")
        if composition_mode == "contextual_group":
            for field in ("primarySubjectDominant", "supportingPeopleRelevant"):
                need(val.get(field) is True,
                     f"{data['status']} contextual_group requires validation.{field}=true")
    src = data.get("source")
    if not isinstance(src, dict) or not any(src.get(k) for k in ("sourceUrl", "sourceLabel")):
        warnings.append("source reference absent; allowed for personal prototype, add if known")
    return errors, warnings


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("metadata", type=Path)
    parser.add_argument("--asset-root", type=Path, default=Path("."))
    args = parser.parse_args()
    try:
        data = json.loads(args.metadata.read_text(encoding="utf-8"))
    except Exception as exc:
        print(f"ERROR: cannot parse metadata: {exc}", file=sys.stderr)
        return 2
    errors, warnings = validate(data, args.asset_root)
    for item in warnings: print("WARNING:", item)
    for item in errors: print("ERROR:", item, file=sys.stderr)
    print(f"Artwork validation: {len(errors)} error(s), {len(warnings)} warning(s)")
    return 1 if errors else 0


if __name__ == "__main__":
    raise SystemExit(main())
