import json
import unittest
from pathlib import Path

from validate_season_edition_register import validate_register, expected_applicability

REGISTER = Path(__file__).with_name("season_edition_register_ss06_ss26.json")


class SeasonEditionRegisterTests(unittest.TestCase):
    def setUp(self):
        self.data = json.loads(REGISTER.read_text(encoding="utf-8"))

    def test_real_register_has_all_21_contiguous_seasons_and_18_families(self):
        self.assertEqual(validate_register(self.data), [])
        self.assertEqual(self.data["seasons"][0]["displayCode"], "SS06")
        self.assertEqual(self.data["seasons"][-1]["displayCode"], "SS26")
        optional = {item["familyCode"] for item in self.data["optionalSeasonLinkFamilies"]}
        self.assertIn("MGR_EVT", optional)
        all_codes = (
            [x["familyCode"] for x in self.data["familyScope"]] +
            [x["familyCode"] for x in self.data["optionalSeasonLinkFamilies"]] +
            [x["familyCode"] for x in self.data["tournamentEditionFamilies"]] +
            [x["familyCode"] for x in self.data["historicalPeriodFamilies"]]
        )
        self.assertEqual(len(all_codes), 18)
        self.assertEqual(len(set(all_codes)), 18)

    def test_each_season_has_eight_explicit_family_applicability_slots(self):
        matrix = self.data["seasonFamilyApplicability"]
        self.assertEqual(len(matrix), 21)
        for row in matrix:
            self.assertEqual(len(row["familySlots"]), 8)
            self.assertTrue(all(slot["realWorldIssuanceStatus"] == "NOT_VERIFIED"
                                for slot in row["familySlots"]))

    def test_uecl_is_not_backfilled_before_ss21(self):
        for row in self.data["seasonFamilyApplicability"]:
            slot = next(x for x in row["familySlots"] if x["familyCode"] == "CARD_UECL")
            sequence = int(row["displayCode"][2:])
            expected = ("NOT_APPLICABLE_COMPETITION_NOT_EXISTED" if sequence < 21
                        else "CATALOGUE_SLOT_REQUIRES_SOURCE_EVIDENCE")
            self.assertEqual(slot["catalogueApplicability"], expected)

    def test_uel_predecessor_keeps_uefa_cup_historical_identity(self):
        for row in self.data["seasonFamilyApplicability"]:
            slot = next(x for x in row["familySlots"] if x["familyCode"] == "CARD_UEL")
            sequence = int(row["displayCode"][2:])
            expected = ("PREDECESSOR_UEFA_CUP_REQUIRES_HISTORICAL_ALIAS" if sequence < 9
                        else "CATALOGUE_SLOT_REQUIRES_SOURCE_EVIDENCE")
            self.assertEqual(slot["catalogueApplicability"], expected)

    def test_rejects_missing_middle_season(self):
        self.data["seasons"].pop(10)
        self.assertTrue(any("exactly 21" in e or "contiguous" in e
                            for e in validate_register(self.data)))

    def test_rejects_false_uecl_backfill_in_scope(self):
        for family in self.data["familyScope"]:
            if family["familyCode"] == "CARD_UECL":
                family["editionRange"] = "SS06–SS26"
        self.assertTrue(any("UECL" in e for e in validate_register(self.data)))

    def test_rejects_false_uecl_backfill_in_matrix(self):
        row = self.data["seasonFamilyApplicability"][0]
        slot = next(x for x in row["familySlots"] if x["familyCode"] == "CARD_UECL")
        slot["catalogueApplicability"] = "CATALOGUE_SLOT_REQUIRES_SOURCE_EVIDENCE"
        self.assertTrue(any("UECL" in e for e in validate_register(self.data)))

    def test_rejects_unverified_boundary_as_fact(self):
        self.data["seasons"][0]["seasonBoundaryStatus"] = "VERIFIED"
        self.assertTrue(any("boundaries" in e for e in validate_register(self.data)))

    def test_rejects_duplicate_or_missing_family_code(self):
        self.data["optionalSeasonLinkFamilies"].append(
            {"familyCode": "CARD_TOTY", "reason": "duplicate"}
        )
        self.assertTrue(any("unique" in e for e in validate_register(self.data)))

    def test_expected_applicability_is_stable(self):
        self.assertEqual(expected_applicability(6, "CARD_UECL"),
                         "NOT_APPLICABLE_COMPETITION_NOT_EXISTED")
        self.assertEqual(expected_applicability(9, "CARD_UEL"),
                         "CATALOGUE_SLOT_REQUIRES_SOURCE_EVIDENCE")


if __name__ == "__main__":
    unittest.main()
