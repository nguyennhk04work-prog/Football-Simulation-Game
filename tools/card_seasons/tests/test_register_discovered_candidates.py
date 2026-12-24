import hashlib
import importlib.util
import json
import sys
import tempfile
import unittest
from pathlib import Path

TOOL_DIR = Path(__file__).parents[1]
sys.path.insert(0, str(TOOL_DIR))
MODULE = TOOL_DIR / "register_discovered_candidates.py"
SPEC = importlib.util.spec_from_file_location("register_discovered_candidates", MODULE)
IMPORTER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(IMPORTER)
REGISTRY_SPEC = importlib.util.spec_from_file_location("artwork_pipeline_registry", TOOL_DIR / "artwork_pipeline_registry.py")
REGISTRY = importlib.util.module_from_spec(REGISTRY_SPEC)
REGISTRY_SPEC.loader.exec_module(REGISTRY)


class RegisterDiscoveredCandidatesTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name) / "assets"
        self.root.mkdir()
        self.db = Path(self.temp.name) / "registry.sqlite3"
        REGISTRY.initialize(self.db)

    def tearDown(self):
        self.temp.cleanup()

    def write_candidate(self, asset_id="player-01-001", content=b"real-photo-binary"):
        folder = self.root / "inbox" / asset_id
        folder.mkdir(parents=True)
        image = folder / "original.jpg"
        image.write_bytes(content)
        digest = hashlib.sha256(content).hexdigest()
        metadata = {
            "assetId": asset_id,
            "status": "candidate",
            "subject": {"subjectType": "player", "subjectId": "player-01"},
            "file": {"path": image.relative_to(self.root).as_posix(),
                     "checksumSha256": digest}
        }
        sidecar = folder / "metadata.json"
        sidecar.write_text(json.dumps(metadata), encoding="utf-8")
        report = {"results": [{"staged": [{
            "assetId": asset_id, "metadata": str(sidecar)
        }]}]}
        report_path = self.root / "batch_discovery_report.json"
        report_path.write_text(json.dumps(report), encoding="utf-8")
        return report_path

    def test_registers_verified_binary_and_enqueues_review_only(self):
        report = self.write_candidate()
        result = IMPORTER.import_discovery_report(self.db, self.root, report)
        self.assertEqual(result["registeredCandidateCount"], 1)
        self.assertFalse(result["approvalGranted"])
        self.assertEqual(REGISTRY.summary(self.db)["asset_count"], 1)
        self.assertEqual(REGISTRY.summary(self.db)["job_count"], 3)
        with REGISTRY.connect(self.db) as db:
            states = [row["stage"] for row in db.execute("SELECT stage FROM jobs ORDER BY stage")]
        self.assertEqual(states, ["candidate_intake_validation", "identity_event_manual_review", "quality_diagnostics"])

    def test_checksum_mismatch_is_not_registered(self):
        report = self.write_candidate()
        image = self.root / "inbox" / "player-01-001" / "original.jpg"
        image.write_bytes(b"tampered-binary")
        result = IMPORTER.import_discovery_report(self.db, self.root, report)
        self.assertEqual(result["registeredCandidateCount"], 0)
        self.assertIn("SHA-256", result["errors"][0]["error"])
        self.assertEqual(REGISTRY.summary(self.db)["asset_count"], 0)

    def test_path_escape_is_rejected(self):
        outside = Path(self.temp.name) / "outside.jpg"
        outside.write_bytes(b"outside")
        digest = hashlib.sha256(b"outside").hexdigest()
        folder = self.root / "inbox" / "escape"
        folder.mkdir(parents=True)
        sidecar = folder / "metadata.json"
        sidecar.write_text(json.dumps({
            "assetId": "escape", "status": "candidate",
            "file": {"path": "../outside.jpg", "checksumSha256": digest}
        }), encoding="utf-8")
        report = self.root / "report.json"
        report.write_text(json.dumps({"results": [{"staged": [{
            "assetId": "escape", "metadata": str(sidecar)
        }]}]}), encoding="utf-8")
        result = IMPORTER.import_discovery_report(self.db, self.root, report)
        self.assertEqual(result["registeredCandidateCount"], 0)
        self.assertIn("escapes asset root", result["errors"][0]["error"])

    def test_non_candidate_status_is_rejected(self):
        report = self.write_candidate()
        sidecar = self.root / "inbox" / "player-01-001" / "metadata.json"
        metadata = json.loads(sidecar.read_text())
        metadata["status"] = "approved_for_prototype"
        sidecar.write_text(json.dumps(metadata))
        result = IMPORTER.import_discovery_report(self.db, self.root, report)
        self.assertEqual(result["registeredCandidateCount"], 0)
        self.assertEqual(REGISTRY.summary(self.db)["asset_count"], 0)


if __name__ == "__main__":
    unittest.main()
