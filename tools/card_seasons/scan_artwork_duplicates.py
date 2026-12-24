#!/usr/bin/env python3
"""Find exact and visually similar duplicates using SHA-256 and a BK-tree dHash index."""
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


class BKTree:
    """Metric index for Hamming-distance candidate retrieval.

    A query visits only branches whose edge distance can intersect the requested
    radius. As with all metric trees, pathological distributions can degrade to
    linear scans; this avoids the unconditional all-pairs comparison.
    """

    def __init__(self):
        self.root = None

    def add(self, value, payload):
        if self.root is None:
            self.root = [value, [payload], {}]
            return
        node = self.root
        while True:
            distance = hamming_distance(value, node[0])
            if distance == 0:
                node[1].append(payload)
                return
            child = node[2].get(distance)
            if child is None:
                node[2][distance] = [value, [payload], {}]
                return
            node = child

    def search(self, value, radius):
        if self.root is None:
            return []
        matches = []
        pending = [self.root]
        while pending:
            node = pending.pop()
            distance = hamming_distance(value, node[0])
            if distance <= radius:
                matches.extend((distance, payload) for payload in node[1])
            lower, upper = distance - radius, distance + radius
            pending.extend(child for edge, child in node[2].items() if lower <= edge <= upper)
        return matches


def scan(root, threshold=6):
    root = root.resolve()
    files = sorted(p for p in root.rglob("*") if p.is_file() and p.suffix.lower() in SUPPORTED)
    exact_groups = defaultdict(list)
    hashes = {}
    digests = {}
    errors = []
    for path in files:
        rel = path.relative_to(root).as_posix()
        try:
            digest = sha256_file(path)
            exact_groups[digest].append(rel)
            digests[rel] = digest
            hashes[rel] = difference_hash(path)
        except (OSError, ValueError, UnidentifiedImageError) as exc:
            errors.append({"path": rel, "error": str(exc)})

    exact = [sorted(paths) for paths in exact_groups.values() if len(paths) > 1]

    # Index unique dHash values; each image queries only prior indexed candidates.
    # Exact byte copies are excluded from perceptual output by their SHA-256.
    index = BKTree()
    perceptual = []
    names = sorted(hashes)
    for name in names:
        value = hashes[name]
        for distance, prior_name in index.search(value, threshold):
            if digests[name] != digests[prior_name]:
                perceptual.append({
                    "left": prior_name,
                    "right": name,
                    "distance": distance,
                })
        index.add(value, name)

    return {
        "root": str(root),
        "scanned": len(files),
        "decoded": len(hashes),
        "exactDuplicates": exact,
        "perceptualCandidates": perceptual,
        "errors": errors,
        "perceptualThreshold": threshold,
        "perceptualIndex": "bk_tree_hamming_dhash",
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
