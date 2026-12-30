"""Build a four-scale visual review board from the 18 held Season Card candidates.

The output is a vector scale-preview artifact, not raster evidence or visual
acceptance. Every family-edition-size slot remains NOT_REVIEWED.
"""
from __future__ import annotations

import argparse
import copy
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

from build_card_face_candidate_board import (
    NS, SVG_NS, build_board, validate_board,
)

SIZES = (
    ("portrait", 1.00),
    ("collection_tile", 0.78),
    ("small_thumbnail", 0.50),
    ("monochrome_silhouette", 0.50),
)
COLUMNS = 4
CELL_WIDTH = 250
CELL_HEIGHT = 236
ROWS = 18


def _candidate_groups(root: ET.Element) -> list[ET.Element]:
    return [
        node for node in root.findall(".//" + NS + "g")
        if node.attrib.get("data-card-candidate") == "true"
    ]


def build_review_board(source_board: ET.Element | None = None) -> ET.Element:
    source = source_board if source_board is not None else build_board()
    errors = validate_board(source)
    if errors:
        raise ValueError("source candidate board invalid: " + "; ".join(errors))
    candidates = _candidate_groups(source)
    if len(candidates) != ROWS:
        raise ValueError(f"expected {ROWS} source cards, found {len(candidates)}")

    ET.register_namespace("", SVG_NS)
    root = ET.Element(NS + "svg", {
        "width": str(COLUMNS * CELL_WIDTH),
        "height": str(ROWS * CELL_HEIGHT),
        "viewBox": f"0 0 {COLUMNS * CELL_WIDTH} {ROWS * CELL_HEIGHT}",
        "role": "img",
        "data-board-type": "four-size-vector-scale-preview",
        "data-review-state": "NOT_REVIEWED",
    })
    ET.SubElement(root, NS + "title").text = (
        "Pitch's Legends — 18 Season Card candidates at four visual scales"
    )
    ET.SubElement(root, NS + "desc").text = (
        "Seventy-two vector preview slots. Monochrome cells show only the outer "
        "silhouette. All slots remain NOT_REVIEWED; this is not raster evidence "
        "or final artwork acceptance."
    )

    for row, card in enumerate(candidates):
        family = card.attrib["data-family"]
        edition = card.attrib["data-edition"]
        for column, (size_name, scale) in enumerate(SIZES):
            x = column * CELL_WIDTH
            y = row * CELL_HEIGHT
            cell = ET.SubElement(root, NS + "g", {
                "data-preview-slot": "true",
                "data-family": family,
                "data-edition": edition,
                "data-preview-size": size_name,
                "data-review-state": "NOT_REVIEWED",
                "data-scale": f"{scale:.2f}",
            })
            ET.SubElement(cell, NS + "text", {
                "x": str(x + 8), "y": str(y + 17),
                "font-family": "Arial,sans-serif", "font-size": "10",
                "font-weight": "700", "fill": "#333333",
            }).text = f"{family.upper()} / {edition.upper()}"
            ET.SubElement(cell, NS + "text", {
                "x": str(x + 8), "y": str(y + 31),
                "font-family": "Arial,sans-serif", "font-size": "9",
                "fill": "#555555",
            }).text = size_name.replace("_", " ").upper()

            wrapper = ET.SubElement(cell, NS + "g", {
                "transform": f"translate({x + 44} {y + 38}) scale({scale:.2f})",
            })
            clone = copy.deepcopy(card)
            clone.attrib["transform"] = "scale(1.35)"
            clone.attrib["data-review-state"] = "NOT_REVIEWED"

            if size_name == "monochrome_silhouette":
                for child in list(clone):
                    if child.tag == NS + "path" and child.attrib.get("class") == "card-outer-contour":
                        child.attrib["fill"] = "#f5f5f5"
                        child.attrib["stroke"] = "#111111"
                        child.attrib["stroke-width"] = "1.5"
                    else:
                        clone.remove(child)
                clone.attrib["data-render-mode"] = "outer-silhouette-only"
            else:
                clone.attrib["data-render-mode"] = "full-face-layout-preview"
            wrapper.append(clone)

    errors = validate_review_board(root)
    if errors:
        raise ValueError("four-size review board invalid: " + "; ".join(errors))
    return root


def validate_review_board(root: ET.Element) -> list[str]:
    errors: list[str] = []
    if root.tag != NS + "svg":
        return ["root must be SVG"]
    slots = [
        node for node in root.findall(".//" + NS + "g")
        if node.attrib.get("data-preview-slot") == "true"
    ]
    expected = {
        (family, edition, size)
        for family in {
            "season-core", "tots-performance", "potm", "continental-cup",
            "heritage-icon", "event-special", "national-team",
            "manager-season", "manager-event",
        }
        for edition in {"ss2627", "ss2728"}
        for size, _ in SIZES
    }
    seen: set[tuple[str, str, str]] = set()
    for slot in slots:
        key = (
            slot.attrib.get("data-family", ""),
            slot.attrib.get("data-edition", ""),
            slot.attrib.get("data-preview-size", ""),
        )
        if key in seen:
            errors.append(f"duplicate preview slot {key}")
        seen.add(key)
        if slot.attrib.get("data-review-state") != "NOT_REVIEWED":
            errors.append(f"{key}: preview must remain NOT_REVIEWED")
        wrappers = slot.findall(NS + "g")
        if len(wrappers) != 1 or len(wrappers[0].findall(NS + "g")) != 1:
            errors.append(f"{key}: one transformed card preview is required")
            continue
        card = wrappers[0].find(NS + "g")
        if key[2] == "monochrome_silhouette":
            paths = card.findall(NS + "path")
            if len(paths) != 1 or paths[0].attrib.get("class") != "card-outer-contour":
                errors.append(f"{key}: monochrome preview must contain only outer contour")
            if card.findall(NS + "text") or card.findall(NS + "circle"):
                errors.append(f"{key}: monochrome preview contains identity decoration")
        else:
            if not card.findall(".//" + NS + "path"):
                errors.append(f"{key}: face layout paths are missing")
    if len(slots) != 72:
        errors.append(f"expected 72 preview slots, found {len(slots)}")
    if seen != expected:
        errors.append("four-size family-edition coverage is incomplete")
    if root.attrib.get("data-review-state") != "NOT_REVIEWED":
        errors.append("board must remain NOT_REVIEWED")
    if root.findall(".//" + NS + "rect"):
        errors.append("preview board must not add rectangular card frames")
    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    try:
        root = build_review_board()
    except (OSError, ET.ParseError, ValueError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1
    args.output.parent.mkdir(parents=True, exist_ok=True)
    ET.ElementTree(root).write(args.output, encoding="utf-8", xml_declaration=True)
    print("Season Card four-size visual preview: PASS (72 slots; all NOT_REVIEWED)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
