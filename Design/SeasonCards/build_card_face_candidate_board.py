"""Build an editable 18-edition Season Card face candidate board.

The board reuses approved non-rectangular silhouette geometry but adds only
neutral portrait/data placeholders. It is a layout study, not player artwork,
a canonical card, or visually accepted production output.
"""
from __future__ import annotations

import argparse
import copy
import re
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

SVG_NS = "http://www.w3.org/2000/svg"
NS = f"{{{SVG_NS}}}"
OUTER_FILL = "#17191c"
MOTIF_CLASS = "family-motif"
FAMILIES = {
    "season-core", "tots-performance", "potm", "continental-cup",
    "heritage-icon", "event-special", "national-team",
    "manager-season", "manager-event",
}
EDITIONS = {"ss2627", "ss2728"}
SOURCE = Path(__file__).with_name("annual_silhouette_comparison_ss2627_ss2728.svg")


def _group_offset(transform: str) -> tuple[float, float]:
    match = re.fullmatch(
        r"translate\(\s*([-+0-9.eE]+)[ ,]+([-+0-9.eE]+)\s*\)",
        transform.strip(),
    )
    if not match:
        raise ValueError(f"unsupported source group transform: {transform!r}")
    return float(match.group(1)), float(match.group(2))


def build_board(source_path: Path = SOURCE) -> ET.Element:
    source = ET.parse(source_path).getroot()
    groups = [
        node for node in source.findall(".//" + NS + "g")
        if "data-family" in node.attrib
    ]
    if len(groups) != 18:
        raise ValueError(f"expected 18 source silhouette groups, found {len(groups)}")

    ET.register_namespace("", SVG_NS)
    root = ET.Element(
        NS + "svg",
        {
            "width": "1080",
            "height": "1680",
            "viewBox": "0 0 1080 1680",
            "role": "img",
        },
    )
    ET.SubElement(root, NS + "title").text = (
        "Pitch's Legends Season Card face layout candidates — SS 26/27 and SS 27/28"
    )
    ET.SubElement(root, NS + "desc").text = (
        "Eighteen non-rectangular card-face candidates. Neutral portrait and data "
        "placeholders are used; no player identity or rating is asserted."
    )

    seen: set[tuple[str, str]] = set()
    for index, source_group in enumerate(groups):
        family = source_group.attrib.get("data-family", "")
        edition = source_group.attrib.get("data-edition", "")
        key = (family, edition)
        if family not in FAMILIES or edition not in EDITIONS or key in seen:
            raise ValueError(f"invalid or duplicate source family edition: {key}")
        seen.add(key)

        offset_x, offset_y = _group_offset(source_group.attrib.get("transform", ""))
        row, column = divmod(index, 3)
        cell_x, cell_y = column * 360, row * 280
        card_group = ET.SubElement(
            root,
            NS + "g",
            {
                "data-card-candidate": "true",
                "data-family": family,
                "data-edition": edition,
                "data-review-state": "NOT_REVIEWED",
                "transform": f"translate({cell_x + 96:.1f} {cell_y + 48:.1f}) scale(1.35)",
            },
        )

        # The silhouette is the card's outer contour. No rectangular frame is added.
        source_paths = source_group.findall(NS + "path")
        outer = [
            node for node in source_paths
            if node.attrib.get("fill", "").lower() == OUTER_FILL
        ]
        motifs = [
            node for node in source_paths
            if MOTIF_CLASS in node.attrib.get("class", "").split()
        ]
        if len(outer) != 1 or len(motifs) < 2:
            raise ValueError(f"{key}: source silhouette/motif contract failed")

        outer_path = ET.SubElement(
            card_group,
            NS + "path",
            {
                "class": "card-outer-contour",
                "d": outer[0].attrib["d"],
                "fill": OUTER_FILL,
                "stroke": "#d8c9a2",
                "stroke-width": "2.2",
                "stroke-linejoin": "round",
            },
        )
        outer_path.set("data-non-rectangular", "true")

        for motif in motifs:
            ET.SubElement(
                card_group,
                NS + "path",
                {
                    "class": MOTIF_CLASS,
                    "d": motif.attrib["d"],
                    "fill": "none",
                    "stroke": "#d9d3c5",
                    "stroke-opacity": ".72",
                    "stroke-width": "1.35",
                    "stroke-linecap": "round",
                    "stroke-linejoin": "round",
                },
            )

        # Identity-neutral bust placeholder; actual portrait must come from
        # the reviewed artwork pipeline and is deliberately not fabricated here.
        ET.SubElement(
            card_group, NS + "circle",
            {"class": "portrait-placeholder-head", "cx": "60", "cy": "58",
             "r": "12", "fill": "#d9d3c5"},
        )
        ET.SubElement(
            card_group, NS + "path",
            {"class": "portrait-placeholder-bust",
             "d": "M34 104 C36 82 46 73 60 73 C74 73 84 82 86 104 Z",
             "fill": "#d9d3c5"},
        )

        label = family.replace("-", " ").upper()
        ET.SubElement(
            card_group, NS + "text",
            {"class": "edition-label", "x": "60", "y": "18",
             "text-anchor": "middle", "font-family": "Arial,sans-serif",
             "font-size": "6.5", "font-weight": "700", "fill": "#f2ecdf"},
        ).text = edition.upper()
        ET.SubElement(
            card_group, NS + "text",
            {"class": "family-label", "x": "60", "y": "116",
             "text-anchor": "middle", "font-family": "Arial,sans-serif",
             "font-size": "6.1", "font-weight": "700", "fill": "#f2ecdf"},
        ).text = label
        ET.SubElement(
            card_group, NS + "text",
            {"class": "player-name-placeholder", "x": "60", "y": "125",
             "text-anchor": "middle", "font-family": "Arial,sans-serif",
             "font-size": "6", "fill": "#f2ecdf"},
        ).text = "PLAYER NAME"
        ET.SubElement(
            card_group, NS + "text",
            {"class": "rating-placeholder", "x": "60", "y": "134",
             "text-anchor": "middle", "font-family": "Arial,sans-serif",
             "font-size": "5.5", "fill": "#d9d3c5"},
        ).text = "OVR --  |  PAC --  SHO --  PAS --"

        # Keep source board coordinates in the source lineage for auditability.
        card_group.set("data-source-offset", f"{offset_x:g},{offset_y:g}")

    if seen != {(family, edition) for family in FAMILIES for edition in EDITIONS}:
        raise ValueError("source family/edition coverage is incomplete")
    return root


def validate_board(root: ET.Element) -> list[str]:
    errors: list[str] = []
    if root.tag != NS + "svg":
        return ["root must be SVG"]
    cards = [
        node for node in root.findall(".//" + NS + "g")
        if node.attrib.get("data-card-candidate") == "true"
    ]
    if len(cards) != 18:
        errors.append(f"expected 18 card candidates, found {len(cards)}")
    seen: set[tuple[str, str]] = set()
    pair_signatures: dict[str, dict[str, tuple[str, ...]]] = {}
    for card in cards:
        family = card.attrib.get("data-family", "")
        edition = card.attrib.get("data-edition", "")
        key = (family, edition)
        if family not in FAMILIES or edition not in EDITIONS or key in seen:
            errors.append(f"invalid or duplicate card candidate {key}")
        seen.add(key)
        if card.attrib.get("data-review-state") != "NOT_REVIEWED":
            errors.append(f"{key}: generated candidate must remain NOT_REVIEWED")
        outer = [
            node for node in card.findall(NS + "path")
            if node.attrib.get("class") == "card-outer-contour"
        ]
        motifs = [
            node for node in card.findall(NS + "path")
            if node.attrib.get("class") == MOTIF_CLASS
        ]
        if len(outer) != 1 or outer[0].attrib.get("data-non-rectangular") != "true":
            errors.append(f"{key}: one non-rectangular outer contour is required")
        if len(motifs) < 2:
            errors.append(f"{key}: family motifs are missing")
        if len(card.findall(NS + "circle")) != 1 or len(card.findall(NS + "path")) < 4:
            errors.append(f"{key}: portrait placeholder geometry is incomplete")
        texts = [node.text or "" for node in card.findall(NS + "text")]
        if "PLAYER NAME" not in texts or not any("--" in text for text in texts):
            errors.append(f"{key}: neutral identity/rating placeholders are required")
        signature = tuple(
            node.attrib.get("d", "")
            for node in [*outer, *motifs]
        )
        pair_signatures.setdefault(family, {})[edition] = signature

    if seen != {(family, edition) for family in FAMILIES for edition in EDITIONS}:
        errors.append("all nine families must contain both annual editions")
    for family, editions in pair_signatures.items():
        if set(editions) == EDITIONS and editions["ss2627"] == editions["ss2728"]:
            errors.append(f"{family}: annual card-face geometry must differ")
    if root.findall(".//" + NS + "rect"):
        errors.append("card board must not introduce rectangular card frames")
    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("--source", type=Path, default=SOURCE)
    args = parser.parse_args()
    try:
        root = build_board(args.source)
    except (OSError, ET.ParseError, ValueError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1
    errors = validate_board(root)
    if errors:
        print("\n".join(errors), file=sys.stderr)
        return 1
    args.output.parent.mkdir(parents=True, exist_ok=True)
    ET.ElementTree(root).write(
        args.output, encoding="utf-8", xml_declaration=True
    )
    print("Season Card face candidate board: PASS (18 editable, non-rectangular candidates; all NOT_REVIEWED)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
