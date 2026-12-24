import hashlib
import importlib.util
import json
import sys
import tempfile
import unittest
from pathlib import Path
from PIL import Image

TOOL_DIR = Path(__file__).parents[1]
sys.path.insert(0, str(TOOL_DIR))
REGISTRY_SPEC = importlib.util.spec_from_file_location(
    "artwork_pipeline_registry", TOOL_DIR / "artwork_pipeline_registry.py")
REGISTRY = importlib.util.module_from_spec(REGISTRY_SPEC)
REGISTRY_SPEC.loader.exec_module(REGISTRY)
WORKER_SPEC = importlib.util.spec_from_file_location(
    "run_artwork_registry_worker", TOOL_DIR / "run_artwork_registry_worker.py")
WORKER = importlib.util.module_from_spec(WORKER_SPEC)
WORKER_SPEC.loader.exec_module(WORKER)


class ArtworkRegistryWorkerTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name) / "assets"
        self.root.mkdir()
        self.db = Path(self.temp.name) / "registry.sqlite3"
        REGISTRY.initialize(self.db)

    def tearDown(self):
        self.temp.cleanup()

    def register_image(self):
        image_path = self.root / "player.png"
        Image.new("RGB", (64, 96), (40, 80, 120)).save(image_path)
        digest = hashlib.sha256(image_path.read_bytes()).hexdigest()
        metadata = {
            "assetId": "player-photo-1", "status": "candidate",
            "file": {"path": "player.png", "checksumSha256": digest,
                     "width": 64, "height": 96}
        }
        REGISTRY.register_asset(self.db, "player-photo-1", digest, metadata)
        return image_path, digest

    def test_technical_intake_validates_real_binary_and_completes(self):
        self.register_image()
        job_id = REGISTRY.enqueue_job(self.db, "player-photo-1",
                                      "candidate_intake_validation", "intake-v1")
        result = WORKER.process_one(self.db, self.root, "worker-1")
        self.assertEqual(result["job_id"], job_id)
        self.assertEqual(result["status"], "completed")
        with REGISTRY.connect(self.db) as db:
            row = db.execute("SELECT status,output_json FROM jobs WHERE job_id=?",
                             (job_id,)).fetchone()
        self.assertEqual(row["status"], "completed")
        self.assertFalse(json.loads(row["output_json"])["approvalGranted"])

    def test_tampered_binary_is_rejected(self):
        image_path, _ = self.register_image()
        job_id = REGISTRY.enqueue_job(self.db, "player-photo-1",
                                      "candidate_intake_validation", "intake-v1")
        image_path.write_bytes(b"tampered")
        result = WORKER.process_one(self.db, self.root, "worker-1")
        self.assertEqual(result["status"], "rejected")
        with REGISTRY.connect(self.db) as db:
            row = db.execute("SELECT status FROM jobs WHERE job_id=?", (job_id,)).fetchone()
        self.assertEqual(row["status"], "rejected")

    def test_quality_diagnostics_runs_without_approving_asset(self):
        self.register_image()
        job_id = REGISTRY.enqueue_job(self.db, "player-photo-1",
                                      "quality_diagnostics", "quality-v1")
        result = WORKER.process_one(self.db, self.root, "worker-1")
        self.assertEqual(result["job_id"], job_id)
        self.assertEqual(result["status"], "completed")
        with REGISTRY.connect(self.db) as db:
            row = db.execute("SELECT status,output_json FROM jobs WHERE job_id=?",
                             (job_id,)).fetchone()
        output = json.loads(row["output_json"])
        self.assertEqual(row["status"], "completed")
        self.assertTrue(output["reviewRequired"])
        self.assertFalse(output["identityVerified"])
        self.assertFalse(output["momentVerified"])
        self.assertFalse(output["approvalGranted"])
        self.assertEqual(output["dimensions"], {"width": 64, "height": 96})

    def test_identity_event_stage_is_routed_to_manual_review(self):
        self.register_image()
        job_id = REGISTRY.enqueue_job(self.db, "player-photo-1",
                                      "identity_event_manual_review", "review-v1")
        result = WORKER.process_one(self.db, self.root, "worker-1")
        self.assertEqual(result["status"], "manual_review")
        with REGISTRY.connect(self.db) as db:
            row = db.execute("SELECT status,output_json FROM jobs WHERE job_id=?",
                             (job_id,)).fetchone()
        self.assertEqual(row["status"], "manual_review")
        self.assertTrue(json.loads(row["output_json"])["reviewRequired"])
        self.assertFalse(json.loads(row["output_json"])["approvalGranted"])


if __name__ == "__main__":
    unittest.main()
