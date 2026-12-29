from __future__ import annotations

import hashlib
import json
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.models import SnapshotDescriptor
from tools.ufdis.processing_lease import (
    ProcessingLeaseError,
    SQLiteProcessingLeaseStore,
)
from tools.ufdis.lease_fenced_artifacts import LeaseFencedParseArtifactStore
from tools.ufdis.snapshot_mapping import ClaimFieldMapping, SnapshotParserConfig, parse_snapshot
from tools.ufdis.sqlite_store import SQLiteDatabase


class LeaseFencedArtifactPublicationTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        root = Path(self.temp.name)
        self.database = SQLiteDatabase(root / "ufdis.sqlite3")
        self.clock = [100.0]
        self.leases = SQLiteProcessingLeaseStore(
            self.database.path, clock=lambda: self.clock[0])
        self.store = LeaseFencedParseArtifactStore(
            self.database, root / "parse-artifacts", self.leases)
        raw = json.dumps({"records": [{
            "id": "provider-1", "name": "Synthetic Player",
            "locator": "records[0]", "member": True,
        }]}, sort_keys=True, separators=(",", ":")).encode()
        digest = hashlib.sha256(raw).hexdigest()
        raw_path = root / "raw" / digest
        raw_path.parent.mkdir()
        raw_path.write_bytes(raw)
        self.descriptor = SnapshotDescriptor(
            snapshot_id=f"sha256:{digest}", source_id="SRC-SYNTHETIC",
            run_id="RUN-SYNTHETIC", content_sha256=digest,
            byte_length=len(raw), content_type="application/json",
            locator="synthetic://source/record", storage_path=str(raw_path))
        self.config = SnapshotParserConfig(
            parser_id="synthetic-json", parser_version="1.0.0",
            adapter_id="synthetic.adapter", adapter_version="1.0.0",
            retrieved_at="2026-12-25T00:00:00Z",
            records_path="records", source_record_id_path="id",
            display_name_path="name", locator_path="locator",
            entity_type="player",
            claims=(ClaimFieldMapping(
                "squad_list_membership", "member",
                {"seasonRef": "season:2026-27"}),))
        self.config_identity = {
            "recordsPath": "records", "sourceRecordIdPath": "id",
            "displayNamePath": "name", "locatorPath": "locator",
            "claimMappingVersion": "1"}
        self.payload = parse_snapshot(self.descriptor, self.config)

    def _publish(self, lease):
        return self.store.publish(
            snapshot_id=self.descriptor.snapshot_id,
            parser_id=self.config.parser_id,
            parser_version=self.config.parser_version,
            config=self.config_identity, payload=self.payload, lease=lease)

    def test_stale_worker_cannot_create_artifact_intent(self):
        old = self.leases._acquire("RUN-SYNTHETIC", "worker-a", 1)
        self.clock[0] = 102.0
        current = self.leases._acquire("RUN-SYNTHETIC", "worker-b", 30)
        with self.assertRaises(ProcessingLeaseError):
            self._publish(old)
        with self.database.connect() as db:
            self.assertEqual(db.execute(
                "SELECT COUNT(*) FROM ufdis_parse_artifacts").fetchone()[0], 0)
        result = self._publish(current)
        self.assertEqual(result["state"], "published")
        self.assertEqual(len(self.store.list_review_queue()), 2)

    def test_stale_worker_cannot_publish_after_file_write(self):
        old = self.leases._acquire("RUN-SYNTHETIC", "worker-a", 1)
        original = self.store._publish_bytes
        replacement = {}

        def publish_then_reclaim(content):
            value = original(content)
            self.clock[0] = 102.0
            replacement["lease"] = self.leases._acquire(
                "RUN-SYNTHETIC", "worker-b", 30)
            return value

        self.store._publish_bytes = publish_then_reclaim
        with self.assertRaises(ProcessingLeaseError):
            self._publish(old)
        with self.database.connect() as db:
            row = db.execute(
                "SELECT state FROM ufdis_parse_artifacts").fetchone()
            self.assertEqual(row["state"], "prepared")
            self.assertEqual(db.execute(
                "SELECT COUNT(*) FROM ufdis_review_queue").fetchone()[0], 0)
        self.store._publish_bytes = original
        result = self._publish(replacement["lease"])
        self.assertEqual(result["state"], "published")
        self.assertEqual(len(self.store.list_review_queue()), 2)


if __name__ == "__main__":
    unittest.main()
