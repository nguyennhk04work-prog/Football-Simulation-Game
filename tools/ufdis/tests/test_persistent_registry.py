"""Tests for durable persistence and source-registry governance."""
from __future__ import annotations

import tempfile
import unittest
from pathlib import Path

from tools.ufdis.source_registry import SourceRegistry
from tools.ufdis.sqlite_store import SQLiteCheckpointStore, SQLiteDatabase, SQLiteRunLedger


ROOT = Path(__file__).resolve().parents[3]
SCHEMA = ROOT / "schemas" / "ufdis" / "source_manifest.schema.json"


def manifest(source_id="SRC-TEST-001"):
    return {
        "schemaVersion": "1.0.0", "sourceId": source_id,
        "publisher": {"publisherId": "PUB-TEST", "displayName": "Synthetic Test Publisher"},
        "sourceKind": "official_api", "authorityClass": "league",
        "baseUri": "https://example.invalid/api", "supportedClaimTypes": ["squad_list_membership"],
        "accessPolicy": {"reviewStatus": "pending_review", "collectionMethod": "documented_api",
            "termsReviewed": False, "robotsReviewed": False, "rateLimitPolicy": "synthetic fixture"},
        "adapter": {"adapterId": "fixture.adapter", "version": "1.0.0", "capabilities": ["pagination"]},
        "status": "discovered"
    }


class PersistentCheckpointTests(unittest.IsolatedAsyncioTestCase):
    async def test_checkpoint_survives_store_recreation(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "ufdis.sqlite3"
            first = SQLiteCheckpointStore(SQLiteDatabase(path))
            await first.set("source:task", "cursor-42")
            second = SQLiteCheckpointStore(SQLiteDatabase(path))
            self.assertEqual(await second.get("source:task"), "cursor-42")
            await second.set("source:task", None)
            self.assertIsNone(await first.get("source:task"))


class RunLedgerTests(unittest.IsolatedAsyncioTestCase):
    async def test_run_and_attempt_history_are_durable(self):
        with tempfile.TemporaryDirectory() as directory:
            db = SQLiteDatabase(Path(directory) / "ufdis.sqlite3")
            ledger = SQLiteRunLedger(db)
            await ledger.create_run({"runId": "RUN-TEST-001", "status": "running", "schemaVersion": "1.0.0"})
            await ledger.start_task("RUN-TEST-001", "TASK-1", "SRC-1")
            await ledger.record_attempt("RUN-TEST-001", "TASK-1", 1, "retryable_failure", error_code="429")
            await ledger.record_attempt("RUN-TEST-001", "TASK-1", 2, "succeeded")
            await ledger.finish_run("RUN-TEST-001", "succeeded", manifest_updates={"snapshotCount": 2})
            reopened = SQLiteRunLedger(SQLiteDatabase(Path(directory) / "ufdis.sqlite3"))
            run = await reopened.get_run("RUN-TEST-001")
            attempts = await reopened.list_attempts("RUN-TEST-001", "TASK-1")
            self.assertEqual(run["status"], "succeeded")
            self.assertEqual(run["manifest"]["snapshotCount"], 2)
            self.assertEqual(len(attempts), 2)
            self.assertEqual(attempts[0]["error_code"], "429")


class SourceRegistryTests(unittest.IsolatedAsyncioTestCase):
    async def test_candidate_registers_and_keeps_version_history(self):
        with tempfile.TemporaryDirectory() as directory:
            registry = SourceRegistry(SQLiteDatabase(Path(directory) / "ufdis.sqlite3"), SCHEMA)
            created = await registry.register_candidate(manifest(), actor="test-reviewer")
            self.assertEqual(created["status"], "discovered")
            await registry.transition("SRC-TEST-001", "access_review", actor="test-reviewer", reason="begin access review")
            current = await registry.get("SRC-TEST-001")
            history = await registry.history("SRC-TEST-001")
            self.assertEqual(current["version"], 2)
            self.assertEqual(len(history["versions"]), 2)
            self.assertEqual(len(history["events"]), 2)

    async def test_cannot_approve_without_terms_and_robots_review(self):
        with tempfile.TemporaryDirectory() as directory:
            registry = SourceRegistry(SQLiteDatabase(Path(directory) / "ufdis.sqlite3"), SCHEMA)
            await registry.register_candidate(manifest(), actor="reviewer")
            await registry.transition("SRC-TEST-001", "access_review", actor="reviewer", reason="review started")
            with self.assertRaisesRegex(ValueError, "source_access_policy_not_fully_approved"):
                await registry.transition("SRC-TEST-001", "approved_for_collection", actor="reviewer", reason="attempt premature approval")

    async def test_approval_requires_complete_explicit_policy_review(self):
        with tempfile.TemporaryDirectory() as directory:
            registry = SourceRegistry(SQLiteDatabase(Path(directory) / "ufdis.sqlite3"), SCHEMA)
            await registry.register_candidate(manifest(), actor="reviewer")
            await registry.transition("SRC-TEST-001", "access_review", actor="reviewer", reason="review started")
            approved = await registry.transition(
                "SRC-TEST-001", "approved_for_collection", actor="reviewer", reason="policy reviewed",
                access_policy_update={"reviewStatus": "approved", "termsReviewed": True,
                    "robotsReviewed": True, "reviewedAt": "2026-12-25T00:00:00Z",
                    "reviewedBy": "reviewer", "policyReference": "https://example.invalid/policy"}
            )
            self.assertEqual(approved["status"], "approved_for_collection")
            self.assertEqual(approved["version"], 3)

    async def test_rejected_source_cannot_be_reactivated(self):
        with tempfile.TemporaryDirectory() as directory:
            registry = SourceRegistry(SQLiteDatabase(Path(directory) / "ufdis.sqlite3"), SCHEMA)
            await registry.register_candidate(manifest(), actor="reviewer")
            await registry.transition("SRC-TEST-001", "rejected", actor="reviewer", reason="policy disallows collection")
            with self.assertRaisesRegex(ValueError, "invalid_source_transition"):
                await registry.transition("SRC-TEST-001", "access_review", actor="reviewer", reason="reopen")

    async def test_duplicate_source_id_is_rejected(self):
        with tempfile.TemporaryDirectory() as directory:
            registry = SourceRegistry(SQLiteDatabase(Path(directory) / "ufdis.sqlite3"), SCHEMA)
            await registry.register_candidate(manifest(), actor="reviewer")
            with self.assertRaisesRegex(ValueError, "source_already_registered"):
                await registry.register_candidate(manifest(), actor="reviewer")


if __name__ == "__main__":
    unittest.main()
