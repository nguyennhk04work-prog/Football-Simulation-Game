import tempfile
import unittest
from pathlib import Path
from validate_annual_silhouette_svg import validate

ROOT = Path(__file__).resolve().parent
SVG = ROOT / "annual_silhouette_comparison_ss2627_ss2728.svg"

class AnnualSilhouetteValidationTests(unittest.TestCase):
    def test_current_board_has_18_distinct_outer_contours(self):
        self.assertEqual(validate(SVG), [])

    def test_every_family_has_distinct_annual_motifs(self):
        self.assertEqual(validate(SVG), [])
        root = __import__("xml.etree.ElementTree", fromlist=["ElementTree"]).parse(SVG).getroot()
        groups = [node for node in root.iter()
                  if node.tag.endswith("}g") and "data-family" in node.attrib]
        self.assertEqual(len(groups), 18)
        self.assertEqual(len({node.attrib["data-family"] for node in groups}), 9)

    def test_missing_outer_contour_is_rejected(self):
        source = SVG.read_text(encoding="utf-8")
        import re
        matches = list(re.finditer(r'<path\b[^>]*fill="#17191c"[^>]*/>', source))
        self.assertEqual(len(matches), 18)
        modified = source[:matches[-1].start()] + source[matches[-1].end():]
        with tempfile.TemporaryDirectory() as directory:
            candidate = Path(directory) / "incomplete.svg"
            candidate.write_text(modified, encoding="utf-8")
            errors = validate(candidate)
        self.assertTrue(any("Expected 18 dark outer-contour paths" in error for error in errors))

if __name__ == "__main__":
    unittest.main()
