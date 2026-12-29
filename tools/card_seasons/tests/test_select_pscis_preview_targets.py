import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from select_pscis_preview_targets import validate_pscis_export, select_targets


def fixture():
    players, profiles, variants = [], [], []
    for i in range(12):
        pid, sid, vid = f"p{i}", f"s{i}", f"v{i}"
        players.append({"playerId":pid,"displayName":f"Player {i}","identityStatus":"verified",
                        "identityEvidence":["https://example.org/player"]})
        profiles.append({"seasonProfileId":sid,"playerId":pid,"seasonLabel":f"Season {i}",
                         "profileStatus":"verified","seasonEvidence":["https://example.org/season"]})
        variants.append({"cardVariantId":vid,"seasonProfileId":sid,"variantLabel":f"Variant {i}",
                         "variantStatus":"verified","variantEvidence":["https://example.org/variant"],
                         "artworkMomentBrief":f"Verified match moment {i}",
                         "momentEvidence":["https://example.org/moment"]})
    return {"schemaVersion":"1.0.0","players":players,"seasonProfiles":profiles,"cardVariants":variants}


class PscisPreviewSelectorTests(unittest.TestCase):
    def test_accepts_valid_source_backed_export(self):
        self.assertEqual(validate_pscis_export(fixture()), [])

    def test_deterministic_ten_distinct_player_selection(self):
        data = fixture()
        first = select_targets(data, 10, 42)
        second = select_targets(data, 10, 42)
        self.assertEqual(first, second)
        self.assertEqual(len(first), 10)
        self.assertEqual(len({x["subjectId"] for x in first}), 10)

    def test_rejects_unverified_identity(self):
        data = fixture()
        data["players"][0]["identityStatus"] = "candidate"
        self.assertTrue(any("identityStatus" in x for x in validate_pscis_export(data)))

    def test_rejects_broken_profile_foreign_key(self):
        data = fixture()
        data["seasonProfiles"][0]["playerId"] = "missing-player"
        self.assertTrue(any("unknown playerId" in x for x in validate_pscis_export(data)))

    def test_rejects_unverified_season_and_non_https_evidence(self):
        data = fixture()
        data["seasonProfiles"][0]["profileStatus"] = "draft"
        data["seasonProfiles"][0]["seasonEvidence"] = ["http://example.org"]
        errors = validate_pscis_export(data)
        self.assertTrue(any("profileStatus" in x for x in errors))
        self.assertTrue(any("HTTPS seasonEvidence" in x for x in errors))

    def test_rejects_insufficient_distinct_players(self):
        data = fixture()
        data["players"] = data["players"][:5]
        data["seasonProfiles"] = data["seasonProfiles"][:5]
        data["cardVariants"] = data["cardVariants"][:5]
        with self.assertRaisesRegex(ValueError, "at least 10 distinct verified players"):
            select_targets(data, 10, 1)

    def test_rejects_missing_exact_moment_evidence(self):
        data = fixture()
        del data["cardVariants"][0]["momentEvidence"]
        del data["cardVariants"][0]["artworkMomentBrief"]
        errors = validate_pscis_export(data)
        self.assertTrue(any("specific artworkMomentBrief" in x for x in errors))
        self.assertTrue(any("momentEvidence" in x for x in errors))

    def test_selected_target_carries_exact_moment_evidence(self):
        selected = select_targets(fixture(), 10, 42)
        self.assertTrue(all(x["moment"].startswith("Verified match moment") for x in selected))
        self.assertTrue(all(x["momentEvidence"] == ["https://example.org/moment"] for x in selected))

    def test_rejects_duplicate_ids(self):
        data = fixture()
        data["players"][1]["playerId"] = data["players"][0]["playerId"]
        self.assertTrue(any("duplicate players ID" in x for x in validate_pscis_export(data)))


if __name__ == "__main__":
    unittest.main()
