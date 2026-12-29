import hashlib
import json
import tempfile
import unittest
from pathlib import Path
from PIL import Image

from validate_player_card_batch import validate_batch


class PlayerCardBatchValidationTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name)
        self.art_dir = self.root / "artwork"
        self.art_dir.mkdir()
        self.manifest = self.root / "batch.json"
        self.entries = []
        for i in range(1, 11):
            path = self.art_dir / f"player-{i:02d}.jpg"
            Image.new("RGB", (640, 480), (i * 10, 30, 60)).save(path, format="JPEG")
            self.entries.append({
                "slot_id": f"player-{i:02d}",
                "player_id": f"player-id-{i:02d}",
                "player_name": f"Player {i}",
                "season_profile_id": f"season-profile-{i:02d}",
                "season_label": f"Season {i}",
                "season_source_url": "https://example.org/season",
                "artwork_path": str(path.relative_to(self.root)),
                "artwork_sha256": hashlib.sha256(path.read_bytes()).hexdigest(),
                "source_url": "https://example.org/photo",
                "event_label": f"Event {i}",
                "event_source_url": "https://example.org/event",
                "layout": "hero",
                "palette": "midnight_gold",
                "identity_review_status": "approved",
                "moment_review_status": "approved",
                "doc095_review_status": "approved",
            })
        self.write_manifest()

    def tearDown(self):
        self.temp.cleanup()

    def write_manifest(self):
        self.manifest.write_text(json.dumps({
            "target_player_count": 10, "entries": self.entries
        }), encoding="utf-8")

    def test_accepts_ten_distinct_approved_source_backed_entries(self):
        self.assertEqual(validate_batch(self.manifest, self.root), [])

    def test_rejects_missing_entries_instead_of_accepting_layout_placeholders(self):
        self.entries = []
        self.write_manifest()
        self.assertTrue(any("exactly 10" in e for e in validate_batch(self.manifest, self.root)))

    def test_rejects_unapproved_identity(self):
        self.entries[0]["identity_review_status"] = "pending"
        self.write_manifest()
        self.assertTrue(any("identity_review_status" in e for e in validate_batch(self.manifest, self.root)))

    def test_rejects_binary_checksum_mismatch(self):
        self.entries[0]["artwork_sha256"] = "0" * 64
        self.write_manifest()
        self.assertTrue(any("does not match" in e for e in validate_batch(self.manifest, self.root)))

    def test_rejects_duplicate_player_and_artwork(self):
        self.entries[1]["player_id"] = self.entries[0]["player_id"]
        self.entries[1]["artwork_sha256"] = self.entries[0]["artwork_sha256"]
        self.write_manifest()
        errors = validate_batch(self.manifest, self.root)
        self.assertTrue(any("repeats player_id" in e for e in errors))
        self.assertTrue(any("reuses artwork_sha256" in e for e in errors))

    def test_rejects_path_traversal(self):
        self.entries[0]["artwork_path"] = "../outside.jpg"
        self.write_manifest()
        self.assertTrue(any("escapes repository root" in e for e in validate_batch(self.manifest, self.root)))


if __name__ == "__main__":
    unittest.main()
