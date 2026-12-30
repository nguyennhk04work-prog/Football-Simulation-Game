import json
import unittest
from pathlib import Path

from validate_season_edition_register import validate_register


REGISTER = Path(__file__).with_name("season_edition_register_ss06_ss26.json")


class SeasonEditionRegisterTests(unittest.TestCase):
    def setUp(self):
        self.data = json.loads(REGISTER.read_text(encoding="utf-8"))

    def test_real_register_has_all_21_contiguous_seasons(self):
        self.assertEqual(validate_register(self.data), [])
        self.assertEqual(self.data["seasons"][0]["displayCode"], "SS06")
        self.assertEqual(self.data["seasons"][-1]["displayCode"], "SS26")
        optional = {item["familyCode"] for item in self.data["optionalSeasonLinkFamilies"]}
        self.assertIn("MGR_EVT", optional)

    def test_rejects_missing_middle_season(self):
        self.data["seasons"].pop(10)
        self.assertTrue(any("exactly 21" in e or "contiguous" in e
                            for e in validate_register(self.data)))

    def test_rejects_false_uecl_backfill(self):
        for family in self.data["familyScope"]:
            if family["familyCode"] == "CARD_UECL":
                family["editionRange"] = "SS06–SS26"
        self.assertTrue(any("UECL" in e for e in validate_register(self.data)))

    def test_rejects_unverified_boundary_as_fact(self):
        self.data["seasons"][0]["seasonBoundaryStatus"] = "VERIFIED"
        self.assertTrue(any("boundaries" in e for e in validate_register(self.data)))


if __name__ == "__main__":
    unittest.main()
