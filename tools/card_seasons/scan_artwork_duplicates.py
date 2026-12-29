#!/usr/bin/env python3
"""Find exact and visually similar duplicates in a Card Seasons artwork directory."""
import argparse
import hashlib
import json
import sys
from collections import defaultdict
from pathlib import Path

from PIL import Image, UnidentifiedImageError

SUPPORTED = {".png", ".jpg", ".jpeg", ".webp", ".tif", ".tiff"}


def sha256_file(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def difference_hash(path, hash_size=8):
    """Return a compact dHash integer; it compares adjacent grayscale pixels."""
    with Image.open(path) as image:
        image = image.convert("L").resize((hash_size + 1, hash_size), Image.Resampling.LANCZOS)
        pixels = list(image.getdata())
    bits = 0
    for y in range(hash_size):
        row = y * (hash_size + 1)
        for x in range(hash_size):
            bits = (bits << 1) | int(pixels[row + x] > pixels[row + x + 1])
    return bits


def hamming_distance(left, right):
    return (left ^ right).bit_count()


def scan(root, threshold=6):
    root = Path(root).resolve()
    files = sorted(p for p in root.rglob("*") if p.is_file() and p.suffix.lower() in SUPPORTED)
    exact_groups = defaultdict(list)
    hashes = {}
    exact_digests = {}
    errors = []
    for path in files:
        rel = path.relative_to(root).as_posix()
        try:
            resolved = path.resolve()
            if resolved != root and root not in resolved.parents:
                raise ValueError("image path resolves outside artwork root")
            digest = sha256_file(resolved)
            exact_groups[digest].append(rel)
            exact_digests[rel] = digest
            hashes[rel] = difference_hash(resolved)
        except (OSError, ValueError, UnidentifiedImageError) as exc:
            errors.append({"path": rel, "error": str(exc)})

    exact = [sorted(paths) for paths in exact_groups.values() if len(paths) > 1]
    perceptual = []
    names = sorted(hashes)
    for i, left in enumerate(names):
        for right in names[i + 1:]:
            # Exact copies are reported in the exact list, not repeated here.
            if exact_digests[left] == exact_digests[right]:
                continue
            distance = hamming_distance(hashes[left], hashes[right])
            if distance <= threshold:
                perceptual.append({"left": left, "right": right, "distance": distance})
    return {
        "root": str(root),
        "scanned": len(files),
        "decoded": len(hashes),
        "exactDuplicates": exact,
        "perceptualCandidates": perceptual,
        "errors": errors,
        "perceptualThreshold": threshold,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("asset_root", type=Path)
    parser.add_argument("--threshold", type=int, default=6, help="dHash Hamming distance threshold (default: 6)")
    parser.add_argument("--fail-on-exact", action="store_true")
    parser.add_argument("--fail-on-perceptual", action="store_true")
    args = parser.parse_args()
    if not 0 <= args.threshold <= 64:
        parser.error("--threshold must be between 0 and 64")
    if not args.asset_root.is_dir():
        print("ERROR: asset root must be an existing directory", file=sys.stderr)
        return 2
    report = scan(args.asset_root, args.threshold)
    print(json.dumps(report, indent=2, ensure_ascii=False))
    if report["errors"]:
        return 2
    if args.fail_on_exact and report["exactDuplicates"]:
        return 1
    if args.fail_on_perceptual and report["perceptualCandidates"]:
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
