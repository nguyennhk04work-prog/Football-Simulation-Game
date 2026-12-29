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
                     "width": 64, "height": 96},
            "composition": {
                "mode": "contextual_group",
                "focalPoint": {"x": 0.5, "y": 0.5},
                "cropRect": {"x": 0, "y": 0, "width": 1, "height": 1}
            }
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

    def test_approved_asset_generates_deterministic_renditions(self):
        self.register_image()
        checklist = {key: True for key in (
            "player_identity", "club_or_national_team", "match_or_event",
            "exact_moment", "doc095_visual_quality", "source_integrity",
        )}
        REGISTRY.submit_review(
            self.db, "player-photo-1", "reviewer-01",
            "2026-12-24T12:00:00+07:00", {"source": "verified test evidence"},
            checklist, "approved", "Reviewed source and visual standard.",
            "DOC-095-v1")
        with REGISTRY.connect(self.db) as db:
            queued = db.execute(
                "SELECT job_id,stage,input_fingerprint FROM jobs "
                "WHERE asset_id=? AND stage='rendition_generation'",
                ("player-photo-1",)
            ).fetchone()
        self.assertIsNotNone(queued)
        self.assertEqual(queued["stage"], "rendition_generation")
        result = WORKER.process_one(self.db, self.root, "rendition-worker")
        self.assertEqual(result["status"], "completed")
        self.assertEqual(result["renditionCount"], 3)
        manifest = self.root / "renditions" / "player-photo-1" / "rendition_manifest.json"
        self.assertTrue(manifest.is_file())
        data = json.loads(manifest.read_text(encoding="utf-8"))
        self.assertTrue(data["sourcePreserved"])
        self.assertEqual({item["name"] for item in data["renditions"]},
                         {"thumbnail", "card", "hero"})
        for item in data["renditions"]:
            self.assertTrue((self.root / "renditions" / "player-photo-1" /
                             Path(item["path"]).name).is_file())

    def test_approved_asset_runs_card_render_and_final_visual_qa_chain(self):
        self.register_image()
        with REGISTRY.connect(self.db) as db:
            row = db.execute("SELECT metadata_json FROM assets WHERE asset_id=?",
                             ("player-photo-1",)).fetchone()
        metadata = json.loads(row["metadata_json"])
        metadata["presentation"] = {
            "playerName": "Verified Test Player",
            "seriesLabel": "Verified Test Season",
            "clubLabel": "Verified Club",
            "eventLabel": "Verified Match",
            "layout": "hero",
            "palette": "midnight_gold",
        }
        digest = hashlib.sha256((self.root / "player.png").read_bytes()).hexdigest()
        REGISTRY.register_asset(self.db, "player-photo-1", digest, metadata)
        checklist = {key: True for key in (
            "player_identity", "club_or_national_team", "match_or_event",
            "exact_moment", "doc095_visual_quality", "source_integrity",
        )}
        REGISTRY.submit_review(
            self.db, "player-photo-1", "reviewer-01",
            "2026-12-24T12:00:00+07:00", {"source": "verified test evidence"},
            checklist, "approved", "Reviewed test evidence.",
            "DOC-095-v1")
        rendition_result = WORKER.process_one(self.db, self.root, "rendition-worker")
        self.assertEqual(rendition_result["status"], "completed")
        self.assertIsNotNone(rendition_result["productionCardRenderJobId"])
        render_result = WORKER.process_one(self.db, self.root, "render-worker")
        self.assertEqual(render_result["status"], "completed")
        self.assertTrue((self.root / "cards" / "player-photo-1" / "player-card.png").is_file())
        qa_result = WORKER.process_one(self.db, self.root, "qa-worker")
        self.assertEqual(qa_result["status"], "completed")
        self.assertTrue(qa_result["humanVisualReviewRequired"])
        with REGISTRY.connect(self.db) as db:
            rows = db.execute(
                "SELECT stage,status,output_json FROM jobs WHERE asset_id=? ORDER BY created_at,stage",
                ("player-photo-1",)
            ).fetchall()
        statuses = {row["stage"]: row["status"] for row in rows}
        self.assertEqual(statuses["production_card_render"], "completed")
        self.assertEqual(statuses["final_visual_qa"], "completed")
        qa_output = json.loads(next(row["output_json"] for row in rows
                                    if row["stage"] == "final_visual_qa"))
        self.assertTrue(qa_output["automatedChecksPassed"])
        self.assertTrue(qa_output["humanVisualReviewRequired"])
        self.assertFalse(qa_output["approvalGranted"])

    def test_mask_proposal_is_saved_and_routed_to_manual_review(self):
        self.register_image()
        import io
        from unittest.mock import patch
        buffer = io.BytesIO()
        Image.new("L", (64, 96), 255).save(buffer, format="PNG")
        class FakeSession:
            pass
        fake_rembg = type("FakeRembg", (), {
            "new_session": staticmethod(lambda model: FakeSession()),
            "remove": staticmethod(lambda source, session, only_mask: buffer.getvalue()),
        })
        job_id = REGISTRY.enqueue_job(
            self.db, "player-photo-1", "mask_proposal", "u2net-human-seg-v1")
        with patch.dict(sys.modules, {"rembg": fake_rembg}):
            result = WORKER.process_one(self.db, self.root, "mask-worker")
        self.assertEqual(result["job_id"], job_id)
        self.assertEqual(result["status"], "manual_review")
        proposals = list((self.root / "mask_proposals").rglob("*.png"))
        self.assertEqual(len(proposals), 1)
        with REGISTRY.connect(self.db) as db:
            row = db.execute("SELECT status,output_json FROM jobs WHERE job_id=?",
                             (job_id,)).fetchone()
        output = json.loads(row["output_json"])
        self.assertEqual(row["status"], "manual_review")
        self.assertTrue(output["humanReviewRequired"])
        self.assertFalse(output["identityVerified"])
        self.assertFalse(output["targetPlayerSelected"])
        self.assertFalse(output["approvalGranted"])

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
