import copy
import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path

from build_card_face_candidate_board import NS, build_board
from build_four_size_visual_review_board import (
    SIZES, build_review_board, validate_review_board,
)


class FourSizeVisualReviewBoardTests(unittest.TestCase):
    def test_builds_72_held_preview_slots(self):
        root = build_review_board(build_board())
        self.assertEqual(validate_review_board(root), [])
        slots = [
            node for node in root.findall(".//" + NS + "g")
            if node.attrib.get("data-preview-slot") == "true"
        ]
        self.assertEqual(len(slots), 72)
        self.assertEqual(
            {slot.attrib["data-preview-size"] for slot in slots},
            {size for size, _ in SIZES},
        )
        self.assertEqual(
            {slot.attrib["data-review-state"] for slot in slots},
            {"NOT_REVIEWED"},
        )

    def test_monochrome_slot_contains_only_outer_silhouette(self):
        root = build_review_board(build_board())
        slots = [
            node for node in root.findall(".//" + NS + "g")
            if node.attrib.get("data-preview-size") == "monochrome_silhouette"
        ]
        self.assertEqual(len(slots), 18)
        for slot in slots:
            card = slot.find(NS + "g").find(NS + "g")
            paths = card.findall(NS + "path")
            self.assertEqual(len(paths), 1)
            self.assertEqual(paths[0].attrib["class"], "card-outer-contour")
            self.assertEqual(paths[0].attrib["fill"], "#17191c")
            self.assertEqual(paths[0].attrib["stroke"], "#17191c")
            self.assertEqual(card.findall(NS + "text"), [])
            self.assertEqual(card.findall(NS + "circle"), [])

    def test_serializes_as_editable_svg(self):
        root = build_review_board(build_board())
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "four-size.svg"
            ET.ElementTree(root).write(path, encoding="utf-8", xml_declaration=True)
            parsed = ET.parse(path).getroot()
            self.assertEqual(validate_review_board(parsed), [])

    def test_rejects_review_state_promotion(self):
        root = build_review_board(build_board())
        slot = next(
            node for node in root.findall(".//" + NS + "g")
            if node.attrib.get("data-preview-slot") == "true"
        )
        slot.attrib["data-review-state"] = "REVIEWED"
        self.assertTrue(any("NOT_REVIEWED" in error for error in validate_review_board(root)))

    def test_rejects_missing_slot(self):
        root = build_review_board(build_board())
        slot = next(
            node for node in root.findall(".//" + NS + "g")
            if node.attrib.get("data-preview-slot") == "true"
        )
        root.remove(slot)
        self.assertTrue(any("72 preview slots" in error for error in validate_review_board(root)))


if __name__ == "__main__":
    unittest.main()
