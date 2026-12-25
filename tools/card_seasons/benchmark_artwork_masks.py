#!/usr/bin/env python3
"""Evaluate proposed artwork masks against operator-approved reference mattes.

This is a measurement tool, not an approval tool. It never edits source images,
predicted masks, reference masks, or artwork metadata.
"""
import argparse
import json
from collections import defaultdict
from pathlib import Path
from PIL import Image, ImageFilter, ImageChops

def _inside(root, value):
    root = Path(root).resolve()
    path = (root / value).resolve()
    if not path.is_relative_to(root):
        raise ValueError(f"path escapes benchmark root: {value}")
    if not path.is_file():
        raise ValueError(f"file does not exist: {value}")
    return path

def _binary(path, threshold):
    with Image.open(path) as im:
        im.load()
        return im.convert("L").point(lambda v: 255 if v >= threshold else 0, mode="1").convert("L")

def _count(mask):
    return sum(1 for v in mask.getdata() if v > 0)

def _and(a, b):
    return ImageChops.logical_and(a.convert("1"), b.convert("1"))

def _boundary(mask):
    eroded = mask.filter(ImageFilter.MinFilter(3))
    return ImageChops.logical_xor(mask.convert("1"), eroded.convert("1"))

def _dilate(mask, radius):
    size = radius * 2 + 1
    return mask.filter(ImageFilter.MaxFilter(size)) if radius else mask

def _ratio(a, b):
    return a / b if b else (1.0 if a == 0 else 0.0)

def evaluate_pair(predicted_path, reference_path, threshold=128, boundary_tolerance=2):
    predicted = _binary(predicted_path, threshold)
    reference = _binary(reference_path, threshold)
    if predicted.size != reference.size:
        raise ValueError(f"mask dimensions differ: predicted={predicted.size}, reference={reference.size}")
    p, r = predicted.convert("1"), reference.convert("1")
    intersection = _count(_and(p, r))
    pc, rc = _count(p), _count(r)
    union = pc + rc - intersection
    precision = _ratio(intersection, pc)
    recall = _ratio(intersection, rc)
    iou = _ratio(intersection, union)
    f1 = _ratio(2 * precision * recall, precision + recall)
    p_edge, r_edge = _boundary(p), _boundary(r)
    p_edge_count, r_edge_count = _count(p_edge), _count(r_edge)
    p_match = _count(_and(p_edge, _dilate(r_edge, boundary_tolerance)))
    r_match = _count(_and(r_edge, _dilate(p_edge, boundary_tolerance)))
    boundary_precision = _ratio(p_match, p_edge_count)
    boundary_recall = _ratio(r_match, r_edge_count)
    boundary_f1 = _ratio(2 * boundary_precision * boundary_recall, boundary_precision + boundary_recall)
    return {
        "width": predicted.width, "height": predicted.height,
        "intersectionOverUnion": round(iou, 6),
        "pixelPrecision": round(precision, 6),
        "pixelRecall": round(recall, 6),
        "pixelF1": round(f1, 6),
        "boundaryF1": round(boundary_f1, 6),
        "predictedForegroundPixels": pc,
        "referenceForegroundPixels": rc,
        "foregroundAreaRatio": round(_ratio(pc, rc), 6),
        "boundaryTolerancePx": boundary_tolerance
    }

def _mean(rows, key):
    return round(sum(row[key] for row in rows) / len(rows), 6) if rows else None

def run_benchmark(root, manifest_path, threshold=128, boundary_tolerance=2):
    root = Path(root).resolve()
    manifest_path = _inside(root, manifest_path)
    entries = []
    for line_number, line in enumerate(manifest_path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        try:
            entry = json.loads(line)
        except json.JSONDecodeError as exc:
            raise ValueError(f"invalid JSONL at line {line_number}: {exc}") from exc
        for required in ("assetId", "predictedMask", "referenceMask", "category"):
            if not entry.get(required):
                raise ValueError(f"line {line_number}: missing {required}")
        predicted = _inside(root, entry["predictedMask"])
        reference = _inside(root, entry["referenceMask"])
        metrics = evaluate_pair(predicted, reference, threshold, boundary_tolerance)
        entries.append({"assetId": entry["assetId"], "category": entry["category"], "metrics": metrics})
    if not entries:
        raise ValueError("benchmark manifest contains no samples")
    groups = defaultdict(list)
    for item in entries:
        groups[item["category"]].append(item["metrics"])
    metric_keys = ("intersectionOverUnion", "pixelPrecision", "pixelRecall", "pixelF1", "boundaryF1", "foregroundAreaRatio")
    summary = {key: _mean([x["metrics"] for x in entries], key) for key in metric_keys}
    by_category = {category: {"sampleCount": len(rows), **{key: _mean(rows, key) for key in metric_keys}} for category, rows in sorted(groups.items())}
    return {
        "benchmarkVersion": "1.0.0",
        "sampleCount": len(entries),
        "summary": summary,
        "byCategory": by_category,
        "samples": entries,
        "approvalGranted": False,
        "identityVerified": False,
        "realPhotoQualityCertified": False,
        "humanReviewRequired": True,
        "limitations": [
            "Metrics compare masks only; they do not verify player identity, historical moment, photo authenticity, or DOC-095 compliance.",
            "Reference masks must be independently reviewed by a human and represent the intended subject/composition mode.",
            "Aggregate scores must not hide category-specific failures or visually unacceptable local defects."
        ]
    }

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--asset-root", type=Path, default=Path("artwork_assets/benchmark"))
    parser.add_argument("--manifest", type=Path, default=Path("manifest.jsonl"))
    parser.add_argument("--output", type=Path, default=Path("benchmark-report.json"))
    parser.add_argument("--threshold", type=int, default=128)
    parser.add_argument("--boundary-tolerance", type=int, default=2)
    args = parser.parse_args()
    if not 1 <= args.threshold <= 254:
        parser.error("--threshold must be between 1 and 254")
    if not 0 <= args.boundary_tolerance <= 32:
        parser.error("--boundary-tolerance must be between 0 and 32")
    try:
        report = run_benchmark(args.asset_root, args.manifest, args.threshold, args.boundary_tolerance)
        output = (args.asset_root.resolve() / args.output).resolve()
        if not output.is_relative_to(args.asset_root.resolve()):
            parser.error("output must stay inside asset root")
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
        print(json.dumps({"status": "benchmark_complete_review_required", "sampleCount": report["sampleCount"], "summary": report["summary"], "report": str(output), "approvalGranted": False}, indent=2))
    except Exception as exc:
        parser.error(str(exc))

if __name__ == "__main__":
    main()
