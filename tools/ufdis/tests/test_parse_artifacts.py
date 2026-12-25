from __future__ import annotations

import hashlib
import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from tools.ufdis.models import SnapshotDescriptor
from tools.ufdis.parse_artifacts import (
    ParseArtifactIntegrityError,
    SQLiteParseArtifactStore,
)
from tools.ufdis.snapshot_mapping import (
    ClaimFieldMapping,
    SnapshotParserConfig,
    parse_snapshot,
)
from tools.ufdis.sqlite_store import SQLiteDatabase


class DurableParseArtifactTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        root = Path(self.temp.name)
        self.database = SQLiteDatabase(root / "ufdis.sqlite3")
        self.store = SQLiteParseArtifactStore(self.database, root / "parse-artifacts")
        self.raw_root = root / "raw"
        self.raw_root.mkdir()
        raw = json.dumps({"records": [{
            "id": "provider-1", "name": "Synthetic Player",
            "locator": "records[0]", "member": True,
        }]}, sort_keys=True, separators=(",", ":")).encode()
        digest = hashlib.sha256(raw).hexdigest()
        path = self.raw_root / digest
        path.write_bytes(raw)
        self.descriptor = SnapshotDescriptor(
            snapshot_id=f"sha256:{digest}", source_id="SRC-SYNTHETIC",
            run_id="RUN-SYNTHETIC", content_sha256=digest,
            byte_length=len(raw), content_type="application/json",
            locator="synthetic://source/record", storage_path=str(path),
        )
        self.config = SnapshotParserConfig(
            parser_id="synthetic-json", parser_version="1.0.0",
            adapter_id="synthetic.adapter", adapter_version="1.0.0",
            retrieved_at="2026-12-25T00:00:00Z",
            records_path="records", source_record_id_path="id",
            display_name_path="name", locator_path="locator",
            entity_type="player",
            claims=(ClaimFieldMapping(
                "squad_list_membership", "member",
                {"seasonRef": "season:2026-27"}),),
        )
        self.config_identity = {
            "recordsPath": "records",
            "sourceRecordIdPath": "id",
            "displayNamePath": "name",
            "locatorPath": "locator",
            "claimMappingVersion": "1",
        }
        self.payload = parse_snapshot(self.descriptor, self.config)

    def _publish(self):
        return self.store.publish(
            snapshot_id=self.descriptor.snapshot_id,
            parser_id=self.config.parser_id,
            parser_version=self.config.parser_version,
            config=self.config_identity,
            payload=self.payload,
        )

    def test_publication_is_idempotent_and_enqueues_candidate_and_claim(self):
        first = self._publish()
        second = self._publish()
        self.assertEqual(first["state"], "published")
        self.assertFalse(first["idempotent"])
        self.assertTrue(second["idempotent"])
        self.assertEqual(first["artifactId"], second["artifactId"])
        queue = self.store.list_review_queue()
        self.assertEqual({row["item_type"] for row in queue},
                         {"entity_candidate", "claim"})
        self.assertEqual(len(queue), 2)
        self.assertTrue(all(row["initial_state"] == "pending_review" for row in queue))

    def test_crash_after_file_publication_recovers_and_enqueues_once(self):
        original = self.store._enqueue_in_transaction
        calls = {"count": 0}

        def crash_once(db, artifact_id, payload, now):
            calls["count"] += 1
            if calls["count"] == 1:
                raise RuntimeError("injected_crash_before_db_finalize")
            return original(db, artifact_id, payload, now)

        with patch.object(self.store, "_enqueue_in_transaction", side_effect=crash_once):
            with self.assertRaisesRegex(RuntimeError, "injected_crash"):
                self._publish()
        rows = self.store.list_review_queue()
        self.assertEqual(rows, [])
        recovered = self.store.recover()
        self.assertEqual(recovered["recovered"], 1)
        self.assertEqual(len(self.store.list_review_queue()), 2)
        self.assertEqual(self.store.recover()["recovered"], 0)
        self.assertEqual(len(self.store.list_review_queue()), 2)

    def test_missing_file_intent_becomes_retry_required_and_can_retry(self):
        with patch.object(self.store, "_publish_bytes",
                          side_effect=OSError("injected_before_file_publication")):
            with self.assertRaisesRegex(OSError, "injected_before_file"):
                self._publish()
        result = self.store.recover()
        self.assertEqual(result["retry_required"], 1)
        self.assertEqual(self._publish()["state"], "published")

    def test_corrupt_published_file_is_detected(self):
        result = self._publish()
        row = self.store.get_artifact(result["artifactId"])
        Path(row["storage_path"]).write_bytes(b"tampered")
        with self.assertRaises(ParseArtifactIntegrityError):
            self._publish()

    def test_review_event_is_append_only_and_never_approves(self):
        self._publish()
        item = self.store.list_review_queue()[0]
        event_id = self.store.record_review_event(
            item["queue_item_id"], "human-reviewer-1",
            "needs_more_evidence", "Synthetic fixture requires source corroboration.")
        events = self.store.list_review_events(item["queue_item_id"])
        self.assertEqual(events[0]["event_id"], event_id)
        self.assertEqual(events[0]["disposition"], "needs_more_evidence")
        self.assertNotIn("approved", events[0]["disposition"])
        with self.assertRaises(ValueError):
            self.store.record_review_event(
                item["queue_item_id"], "human-reviewer-1", "approved", "Not permitted here.")

    def test_invalid_review_item_cannot_be_created_from_wrong_snapshot(self):
        payload = dict(self.payload)
        payload["snapshot"] = dict(payload["snapshot"], snapshotId="sha256:" + "0" * 64)
        with self.assertRaisesRegex(RuntimeError, "snapshot_binding_mismatch"):
            self.store.publish(
                snapshot_id=self.descriptor.snapshot_id,
                parser_id=self.config.parser_id,
                parser_version=self.config.parser_version,
                config=self.config_identity,
                payload=payload,
            )


if __name__ == "__main__":
    unittest.main()
