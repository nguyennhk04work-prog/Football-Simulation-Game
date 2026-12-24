import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from validate_season_identity_bundle import validate_bundle

class SeasonIdentityBundleTests(unittest.TestCase):
    def write_bundle(self, root, *, parent_player="player1", parent_season="s1", comp_season="s1", evidence_ref="e1"):
        payloads = {
            "player_season_profiles.json": [
                {"profileId":"p1","playerId":"player1","seasonId":"s1","scope":"season","purpose":{"strengths":[{"evidenceRefs":["e1"]}],"limitations":[]},"dnaMappings":[]},
                {"profileId":"p2","playerId":parent_player,"seasonId":parent_season,"scope":"competition","competitionSeasonId":"cs1","parentSeasonProfileId":"p1","purpose":{"strengths":[],"limitations":[]},"dnaMappings":[{"evidenceRefs":[evidence_ref]}]}
            ],
            "competition_seasons.json": [{"competitionSeasonId":"cs1","seasonId":comp_season}],
            "evidence_records.json": [{"evidenceId":"e1"}],
            "manager_season_profiles.json": [],
            "manager_tenures.json": []
        }
        for name, value in payloads.items():
            (root / name).write_text(json.dumps(value), encoding="utf-8")

    def test_valid_player_parent_and_evidence_links(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_bundle(root)
            self.assertEqual(validate_bundle(root), [])

    def test_rejects_parent_from_different_player(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_bundle(root, parent_player="another-player")
            self.assertTrue(any("different player" in error for error in validate_bundle(root)))

    def test_rejects_parent_from_different_season(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_bundle(root, parent_season="another-season")
            self.assertTrue(any("different season" in error for error in validate_bundle(root)))

    def test_rejects_competition_season_from_different_season(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_bundle(root, comp_season="another-season")
            self.assertTrue(any("competition season belongs" in error for error in validate_bundle(root)))

    def test_rejects_dangling_evidence_reference(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_bundle(root, evidence_ref="missing-evidence")
            self.assertTrue(any("unresolved evidence" in error for error in validate_bundle(root)))

    def test_requires_all_bundle_files(self):
        with tempfile.TemporaryDirectory() as tmp:
            errors = validate_bundle(Path(tmp))
            self.assertEqual(len(errors), 5)
            self.assertTrue(all("required bundle file is missing" in error for error in errors))

if __name__ == "__main__":
    unittest.main()
