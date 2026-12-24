import importlib.util
import tempfile
import time
import unittest
from pathlib import Path

MODULE = Path(__file__).parents[1] / "artwork_pipeline_registry.py"
SPEC = importlib.util.spec_from_file_location("artwork_pipeline_registry", MODULE)
REGISTRY = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(REGISTRY)


class ArtworkPipelineRegistryTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.db = Path(self.temp.name) / "registry.sqlite3"
        REGISTRY.initialize(self.db)

    def tearDown(self):
        self.temp.cleanup()

    def asset(self):
        REGISTRY.register_asset(self.db, "player-messi-event-1", "a" * 64,
                                {"player": "Lionel Messi", "review_status": "candidate"})

    def test_asset_registration_is_idempotent_and_checksum_unique(self):
        self.asset()
        self.asset()
        self.assertEqual(REGISTRY.summary(self.db)["asset_count"], 1)
        with self.assertRaisesRegex(ValueError, "another asset_id"):
            REGISTRY.register_asset(self.db, "different-asset", "a" * 64, {})

    def test_same_asset_id_cannot_change_source_binary(self):
        self.asset()
        with self.assertRaisesRegex(ValueError, "different source checksum"):
            REGISTRY.register_asset(self.db, "player-messi-event-1", "b" * 64, {})

    def test_enqueue_is_idempotent_and_claim_is_exclusive(self):
        self.asset()
        first = REGISTRY.enqueue_job(self.db, "player-messi-event-1", "quality",
                                     "source-sha+processor-v1")
        second = REGISTRY.enqueue_job(self.db, "player-messi-event-1", "quality",
                                      "source-sha+processor-v1")
        self.assertEqual(first, second)
        now = time.time() + 1
        job = REGISTRY.claim_job(self.db, "worker-a", now=now)
        self.assertEqual(job["job_id"], first)
        self.assertIsNone(REGISTRY.claim_job(self.db, "worker-b", now=now))
        self.assertEqual(REGISTRY.finish_job(self.db, first, "worker-a", "completed",
                                             output={"quality": "diagnostics-only"}, now=now + 1),
                         "completed")
        self.assertIsNone(REGISTRY.claim_job(self.db, "worker-b", now=now + 2))

    def test_expired_lease_is_recovered_and_retried(self):
        self.asset()
        job_id = REGISTRY.enqueue_job(self.db, "player-messi-event-1", "render", "template-v1")
        now = time.time() + 1
        claimed = REGISTRY.claim_job(self.db, "worker-a", lease_seconds=5, now=now)
        self.assertEqual(claimed["job_id"], job_id)
        self.assertEqual(REGISTRY.recover_expired_leases(self.db, now=now + 6), 1)
        reclaimed = REGISTRY.claim_job(self.db, "worker-b", now=now + 6)
        self.assertEqual(reclaimed["job_id"], job_id)
        self.assertEqual(reclaimed["attempts"], 2)

    def test_worker_can_renew_only_its_unexpired_lease(self):
        self.asset()
        job_id = REGISTRY.enqueue_job(self.db, "player-messi-event-1", "render", "template-v1")
        now = time.time() + 1
        REGISTRY.claim_job(self.db, "worker-a", lease_seconds=5, now=now)
        renewed_until = REGISTRY.renew_lease(self.db, job_id, "worker-a",
                                             lease_seconds=60, now=now + 2)
        self.assertEqual(renewed_until, now + 62)
        with self.assertRaisesRegex(RuntimeError, "unowned"):
            REGISTRY.renew_lease(self.db, job_id, "worker-b", now=now + 3)

    def test_retry_backoff_and_attempt_limit(self):
        self.asset()
        job_id = REGISTRY.enqueue_job(self.db, "player-messi-event-1", "ingest", "url-v1",
                                      max_attempts=2)
        now = time.time() + 1
        REGISTRY.claim_job(self.db, "worker-a", now=now)
        self.assertEqual(REGISTRY.finish_job(self.db, job_id, "worker-a", "retry",
                                             error="temporary", retry_delay=20, now=now + 1), "retry")
        self.assertIsNone(REGISTRY.claim_job(self.db, "worker-b", now=now + 10))
        REGISTRY.claim_job(self.db, "worker-b", now=now + 22)
        self.assertEqual(REGISTRY.finish_job(self.db, job_id, "worker-b", "retry",
                                             error="still unavailable", now=now + 23), "failed")
        self.assertEqual(REGISTRY.summary(self.db)["jobs_by_status"]["failed"], 1)

    def test_only_lease_owner_can_finish_job(self):
        self.asset()
        job_id = REGISTRY.enqueue_job(self.db, "player-messi-event-1", "render", "v1")
        now = time.time() + 1
        REGISTRY.claim_job(self.db, "worker-a", now=now)
        with self.assertRaisesRegex(RuntimeError, "not owned"):
            REGISTRY.finish_job(self.db, job_id, "worker-b", "completed", now=now + 1)

    def test_production_stage_is_blocked_until_audited_approval(self):
        self.asset()
        with self.assertRaisesRegex(PermissionError, "audited approved_for_prototype"):
            REGISTRY.enqueue_job(self.db, "player-messi-event-1",
                                 "rendition_generation", "rendition-v1")
        checklist = {key: True for key in (
            "player_identity", "club_or_national_team", "match_or_event",
            "exact_moment", "doc095_visual_quality", "source_integrity",
        )}
        decision = REGISTRY.submit_review(
            self.db, "player-messi-event-1", "reviewer-01",
            "2026-12-24T10:00:00+07:00",
            {"player": "official club match report", "photo": "source URL and checksum"},
            checklist, "approved", "All required evidence and DOC-095 checks passed.",
            "DOC-095-v1")
        self.assertEqual(decision["review_status"], "approved_for_prototype")
        job_id = REGISTRY.enqueue_job(self.db, "player-messi-event-1",
                                      "rendition_generation", "rendition-v1")
        self.assertTrue(job_id)
        history = REGISTRY.review_history(self.db, "player-messi-event-1")
        self.assertEqual(len(history), 1)
        self.assertEqual(history[0]["reviewer"], "reviewer-01")
        self.assertEqual(history[0]["policy_version"], "DOC-095-v1")

    def test_approval_rejects_incomplete_checklist_and_keeps_candidate_locked(self):
        self.asset()
        checklist = {key: True for key in (
            "player_identity", "club_or_national_team", "match_or_event",
            "exact_moment", "doc095_visual_quality", "source_integrity",
        )}
        checklist["exact_moment"] = False
        with self.assertRaisesRegex(ValueError, "every identity, event"):
            REGISTRY.submit_review(
                self.db, "player-messi-event-1", "reviewer-01",
                "2026-12-24T10:00:00+07:00", {"evidence": "ref"},
                checklist, "approved", "Moment is not verified.", "DOC-095-v1")
        with self.assertRaises(PermissionError):
            REGISTRY.enqueue_job(self.db, "player-messi-event-1",
                                 "production_card_render", "render-v1")
    def test_worker_claim_rechecks_gate_after_review_status_changes(self):
        self.asset()
        checklist = {key: True for key in (
            "player_identity", "club_or_national_team", "match_or_event",
            "exact_moment", "doc095_visual_quality", "source_integrity",
        )}
        REGISTRY.submit_review(
            self.db, "player-messi-event-1", "reviewer-01",
            "2026-12-24T10:00:00+07:00", {"evidence": "verified source"},
            checklist, "approved", "Approved after evidence review.", "DOC-095-v1")
        REGISTRY.enqueue_job(self.db, "player-messi-event-1",
                             "production_card_render", "render-v1")
        REGISTRY.submit_review(
            self.db, "player-messi-event-1", "reviewer-02",
            "2026-12-24T11:00:00+07:00", {"evidence": "new contrary evidence"},
            checklist, "needs_changes", "Reopened for further review.", "DOC-095-v1")
        self.assertIsNone(REGISTRY.claim_job(self.db, "render-worker"))
    def test_review_gate_is_not_automatically_promoted(self):
        self.asset()
        with REGISTRY.connect(self.db) as db:
            row = db.execute("SELECT review_status FROM assets WHERE asset_id=?",
                             ("player-messi-event-1",)).fetchone()
        self.assertEqual(row["review_status"], "candidate")


if __name__ == "__main__":
    unittest.main()
