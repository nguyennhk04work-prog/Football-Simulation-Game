import asyncio
import json
import sqlite3
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.provenance import SQLiteRunProvenance


class ProvenanceTests(unittest.TestCase):
    def test_provider_attempts_are_append_only_and_queryable(self):
        with tempfile.TemporaryDirectory() as tmp:
            store = SQLiteRunProvenance(str(Path(tmp) / "p.sqlite"))
            asyncio.run(store.record_provider_attempt(
                "run-1", "brave.search", "failed", query_id="q-1",
                error_code="HTTP_503", detail={"retryable": True}))
            asyncio.run(store.record_provider_attempt(
                "run-1", "secondary.search", "succeeded", query_id="q-1"))
            result = asyncio.run(store.get_run_provenance("run-1"))
            self.assertEqual([x["provider_id"] for x in result["providerAttempts"]],
                             ["brave.search", "secondary.search"])
            self.assertEqual(json.loads(result["providerAttempts"][0]["detail_json"]),
                             {"retryable": True})

    def test_candidate_and_snapshot_links_are_idempotent(self):
        with tempfile.TemporaryDirectory() as tmp:
            store = SQLiteRunProvenance(str(Path(tmp) / "p.sqlite"))
            asyncio.run(store.link_candidate("run-2", "SC-1"))
            asyncio.run(store.link_candidate("run-2", "SC-1"))
            asyncio.run(store.link_snapshot("run-2", "SNAP-1", "source-1"))
            asyncio.run(store.link_snapshot("run-2", "SNAP-1", "source-2"))
            result = asyncio.run(store.get_run_provenance("run-2"))
            self.assertEqual(result["candidateIds"], ["SC-1"])
            self.assertEqual(len(result["sourceSnapshots"]), 2)
            self.assertEqual({row["source_id"] for row in result["sourceSnapshots"]},
                             {"source-1", "source-2"})
            with store._connect() as db:
                with self.assertRaisesRegex(sqlite3.IntegrityError, "immutable"):
                    db.execute("DELETE FROM ufdis_run_snapshot_links WHERE run_id=?", ("run-2",))

    def test_invalid_attempt_identity_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            store = SQLiteRunProvenance(str(Path(tmp) / "p.sqlite"))
            with self.assertRaises(ValueError):
                asyncio.run(store.record_provider_attempt("", "p", "failed"))


if __name__ == "__main__":
    unittest.main()
