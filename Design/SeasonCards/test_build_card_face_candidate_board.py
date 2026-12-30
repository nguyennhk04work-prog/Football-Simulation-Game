import copy
import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path

from build_card_face_candidate_board import (
    NS,
    SOURCE,
    build_board,
    validate_board,
)


class CardFaceCandidateBoardTests(unittest.TestCase):
    def test_builds_all_nine_families_in_both_editions(self):
        root = build_board(SOURCE)
        self.assertEqual(validate_board(root), [])
        cards = [
            node for node in root.findall(".//" + NS + "g")
            if node.attrib.get("data-card-candidate") == "true"
        ]
        self.assertEqual(len(cards), 18)
        self.assertEqual(
            {node.attrib["data-review-state"] for node in cards},
            {"NOT_REVIEWED"},
        )

    def test_candidate_board_has_non_rectangular_contours_and_no_frames(self):
        root = build_board(SOURCE)
        self.assertEqual(root.findall(".//" + NS + "rect"), [])
        for card in [
            node for node in root.findall(".//" + NS + "g")
            if node.attrib.get("data-card-candidate") == "true"
        ]:
            contours = [
                node for node in card.findall(NS + "path")
                if node.attrib.get("class") == "card-outer-contour"
            ]
            self.assertEqual(len(contours), 1)
            self.assertEqual(contours[0].attrib["data-non-rectangular"], "true")

    def test_candidate_board_serializes_as_valid_editable_svg(self):
        root = build_board(SOURCE)
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "candidate-board.svg"
            ET.ElementTree(root).write(path, encoding="utf-8", xml_declaration=True)
            parsed = ET.parse(path).getroot()
            self.assertEqual(validate_board(parsed), [])

    def test_rejects_duplicate_family_edition(self):
        root = build_board(SOURCE)
        first = root.findall(".//" + NS + "g")[-1]
        root.append(copy.deepcopy(first))
        self.assertTrue(any("expected 18" in error or "duplicate" in error
                            for error in validate_board(root)))

    def test_generated_candidates_never_claim_review_or_player_identity(self):
        root = build_board(SOURCE)
        for card in [
            node for node in root.findall(".//" + NS + "g")
            if node.attrib.get("data-card-candidate") == "true"
        ]:
            texts = [node.text or "" for node in card.findall(NS + "text")]
            self.assertIn("PLAYER NAME", texts)
            self.assertTrue(any("--" in text for text in texts))
            self.assertEqual(card.attrib["data-review-state"], "NOT_REVIEWED")


if __name__ == "__main__":
    unittest.main()
