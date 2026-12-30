#!/usr/bin/env python3
"""Structural QA for the editable annual Season Card silhouette comparison SVG."""
from __future__ import annotations
import argparse
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

SVG_NS = "{http://www.w3.org/2000/svg}"
OUTER_FILL = "#17191c"

def validate(path: Path) -> list[str]:
    try:
        root = ET.parse(path).getroot()
    except (OSError, ET.ParseError) as exc:
        return [f"Invalid SVG/XML: {exc}"]
    errors = []
    if root.tag != SVG_NS + "svg":
        errors.append("Root element must be an SVG document.")
    paths = root.findall(".//" + SVG_NS + "path")
    silhouettes = [node for node in paths if node.attrib.get("fill", "").lower() == OUTER_FILL]
    if len(silhouettes) != 18:
        errors.append(f"Expected 18 dark outer-contour paths (9 families × 2 years); found {len(silhouettes)}.")
    contours = [node.attrib.get("d", "").strip() for node in silhouettes]
    if any(not d for d in contours):
        errors.append("Every outer-contour path must have non-empty path geometry.")
    if len(set(contours)) != len(contours):
        errors.append("Every annual outer contour must have distinct path geometry.")

    groups = [node for node in root.findall(".//" + SVG_NS + "g")
              if "data-family" in node.attrib]
    if len(groups) != 18:
        errors.append(f"Expected 18 family/edition groups; found {len(groups)}.")
    by_family = {}
    for group in groups:
        family = group.attrib.get("data-family", "")
        edition = group.attrib.get("data-edition", "")
        by_family.setdefault(family, {})[edition] = group
        outer = [node for node in group.findall(SVG_NS + "path")
                 if node.attrib.get("fill", "").lower() == OUTER_FILL]
        motifs = [node for node in group.findall(SVG_NS + "path")
                  if "family-motif" in node.attrib.get("class", "").split()]
        if len(outer) != 1:
            errors.append(f"{family}/{edition}: expected exactly one outer contour.")
        if len(motifs) < 2:
            errors.append(f"{family}/{edition}: expected at least two family-specific motif paths.")
    if len(by_family) != 9:
        errors.append(f"Expected nine distinct family motif systems; found {len(by_family)}.")
    for family, editions in by_family.items():
        if set(editions) != {"ss2627", "ss2728"}:
            errors.append(f"{family}: must contain both SS 26/27 and SS 27/28 editions.")
            continue
        def motif_signature(group):
            return tuple(node.attrib.get("d", "") for node in group.findall(SVG_NS + "path")
                         if "family-motif" in node.attrib.get("class", "").split())
        if motif_signature(editions["ss2627"]) == motif_signature(editions["ss2728"]):
            errors.append(f"{family}: annual motif geometry must differ between editions.")
    labels = [node.text or "" for node in root.findall(".//" + SVG_NS + "text")]
    for family in ("SEASON CORE","TOTS / PERFORMANCE","POTM","CONTINENTAL CUP",
                   "HERITAGE / ICON","EVENT / SPECIAL","NATIONAL TEAM",
                   "MANAGER SEASON","MANAGER EVENT"):
        if not any(family in label.upper() for label in labels):
            errors.append(f"Missing family label: {family}")
    return errors

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("svg", type=Path, nargs="?",
        default=Path(__file__).with_name("annual_silhouette_comparison_ss2627_ss2728.svg"))
    args = parser.parse_args()
    errors = validate(args.svg)
    if errors:
        print("\n".join(errors), file=sys.stderr)
        return 1
    print("Annual Season Card SVG structural QA: PASS (18 distinct contours, nine paired family-specific motif systems)")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
