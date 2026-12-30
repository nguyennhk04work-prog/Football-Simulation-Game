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
    print("Annual Season Card SVG structural QA: PASS (18 distinct editable outer contours)")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
