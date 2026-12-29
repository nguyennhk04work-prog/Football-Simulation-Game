import importlib.util
import json
import tempfile
import unittest
from pathlib import Path

MODULE = Path(__file__).parents[1] / "build_artwork_source_register.py"
SPEC = importlib.util.spec_from_file_location("source_register", MODULE)
REGISTER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(REGISTER)


class SourceRegisterTests(unittest.TestCase):
    def test_register_preserves_source_and_pscis_mapping(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            folder = root / "inbox" / "candidate"
            folder.mkdir(parents=True)
            (folder / "metadata.json").write_text(json.dumps({
                "assetId": "asset-1", "status": "candidate",
                "subject": {"subjectType": "player", "subjectId": "player-1",
                            "seasonProfileId": "profile-1", "cardVariantId": "variant-1"},
                "source": {"sourceUrl": "https://commons.wikimedia.org/wiki/File:X",
                           "sourceLabel": "wikimedia_commons", "photographer": "Photographer"},
                "discovery": {"provider": "wikimedia_commons", "title": "Match photo",
                              "licenseLabel": "CC BY-SA"},
                "file": {"path": "inbox/candidate/original.jpg",
                         "checksumSha256": "a" * 64}
            }))
            report = REGISTER.build_source_register(root)
            item = report["assets"][0]
            self.assertEqual(item["subjectId"], "player-1")
            self.assertEqual(item["seasonProfileId"], "profile-1")
            self.assertEqual(item["cardVariantId"], "variant-1")
            self.assertEqual(item["sourceProvider"], "wikimedia_commons")
            self.assertTrue(item["sourceRecordComplete"])
            self.assertTrue(item["humanReviewRequired"])
            self.assertFalse(item["approvalGranted"])

    def test_missing_source_is_warning_not_approval_gate(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            folder = root / "candidate"
            folder.mkdir()
            (folder / "metadata.json").write_text(json.dumps({
                "assetId": "asset-2", "status": "candidate",
                "subject": {"subjectType": "player", "subjectId": "player-2"}
            }))
            report = REGISTER.build_source_register(root)
            self.assertEqual(report["incompleteSourceRecordCount"], 1)
            self.assertEqual(report["errorCount"], 0)
            self.assertFalse(report["assets"][0]["approvalGranted"])

    def test_invalid_json_is_reported(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "metadata.json").write_text("{broken")
            report = REGISTER.build_source_register(root)
            self.assertEqual(report["errorCount"], 1)


if __name__ == "__main__":
    unittest.main()
