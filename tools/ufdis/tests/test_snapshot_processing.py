from __future__ import annotations

import hashlib
import json
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.models import FetchStatus, SnapshotDescriptor, TaskResult
from tools.ufdis.parse_artifacts import SQLiteParseArtifactStore
from tools.ufdis.lease_fenced_artifacts import LeaseFencedParseArtifactStore
from tools.ufdis.processing_lease import SQLiteProcessingLeaseStore
from tools.ufdis.snapshot_mapping import ClaimFieldMapping, SnapshotParserConfig
from tools.ufdis.snapshot_processing import SnapshotProcessingError, SnapshotProcessingRunner, SourceParserBinding
from tools.ufdis.sqlite_store import SQLiteDatabase


class SnapshotProcessingTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        root = Path(self.temp.name)
        self.database = SQLiteDatabase(root / "ufdis.sqlite3")
        self.artifacts = SQLiteParseArtifactStore(self.database, root / "parse")
        self.clock = [100.0]
        self.leases = SQLiteProcessingLeaseStore(self.database.path, clock=lambda: self.clock[0])
        self.fenced_artifacts = LeaseFencedParseArtifactStore(self.database, root / "parse-fenced", self.leases)
        raw = json.dumps({"records": [{"id": "provider-1", "name": "Synthetic Player",
            "locator": "records[0]", "member": True}]}, sort_keys=True, separators=(",", ":")).encode()
        digest = hashlib.sha256(raw).hexdigest()
        raw_path = root / "raw" / digest
        raw_path.parent.mkdir()
        raw_path.write_bytes(raw)
        self.snapshot = SnapshotDescriptor(snapshot_id=f"sha256:{digest}", source_id="SRC-EXPLICIT",
            run_id="RUN-ORCHESTRATOR", content_sha256=digest, byte_length=len(raw),
            content_type="application/json", locator="synthetic://source/record", storage_path=str(raw_path))
        config = SnapshotParserConfig(parser_id="explicit-json-parser", parser_version="1.0.0",
            adapter_id="explicit.adapter", adapter_version="1.0.0", retrieved_at="2026-12-25T00:00:00Z",
            records_path="records", source_record_id_path="id", display_name_path="name",
            locator_path="locator", entity_type="player", claims=(ClaimFieldMapping(
                "squad_list_membership", "member", {"seasonRef": "season:2026-27"}),))
        binding = {"SRC-EXPLICIT": SourceParserBinding("SRC-EXPLICIT", config)}
        self.runner = SnapshotProcessingRunner(self.artifacts, binding)
        self.fenced_runner = SnapshotProcessingRunner(self.fenced_artifacts, binding)

    def _task_result(self, snapshots=None):
        return TaskResult(task_id="TASK-ORCHESTRATOR", status=FetchStatus.SUCCEEDED,
            snapshots=tuple(snapshots if snapshots is not None else [self.snapshot]),
            pages_fetched=1, attempts=1, checkpoint=None)

    def test_task_result_flows_into_durable_artifact_and_review_queue(self):
        results = self.runner.process_task_result(self._task_result(), expected_run_id="RUN-ORCHESTRATOR")
        self.assertEqual(len(results), 1)
        self.assertEqual(results[0]["state"], "published")
        self.assertEqual({row["item_type"] for row in self.artifacts.list_review_queue()},
                         {"entity_candidate", "claim"})

    def test_unknown_source_parser_binding_fails_closed(self):
        runner = SnapshotProcessingRunner(self.artifacts, {"SRC-OTHER": SourceParserBinding(
            "SRC-OTHER", self.runner.parser_bindings["SRC-EXPLICIT"].parser_config)})
        with self.assertRaisesRegex(SnapshotProcessingError, "not_registered"):
            runner.process_snapshot(self.snapshot, expected_run_id="RUN-ORCHESTRATOR")

    def test_wrong_run_id_fails_before_parsing(self):
        with self.assertRaisesRegex(SnapshotProcessingError, "run_binding_mismatch"):
            self.runner.process_snapshot(self.snapshot, expected_run_id="RUN-WRONG")

    def test_reprocessing_task_result_is_idempotent(self):
        first = self.runner.process_task_result(self._task_result(), expected_run_id="RUN-ORCHESTRATOR")
        second = self.runner.process_task_result(self._task_result(), expected_run_id="RUN-ORCHESTRATOR")
        self.assertEqual(first[0]["artifactId"], second[0]["artifactId"])
        self.assertTrue(second[0]["idempotent"])
        self.assertEqual(len(self.artifacts.list_review_queue()), 2)

    def test_empty_snapshot_result_is_a_valid_noop(self):
        results = self.runner.process_task_result(self._task_result([]), expected_run_id="RUN-ORCHESTRATOR")
        self.assertEqual(results, [])
        self.assertEqual(self.artifacts.list_review_queue(), [])

    def test_lease_is_propagated_to_fenced_artifact_store(self):
        lease = self.leases._acquire("RUN-ORCHESTRATOR", "worker-a", 30)
        result = self.fenced_runner.process_task_result(
            self._task_result(), expected_run_id="RUN-ORCHESTRATOR", lease=lease)
        self.assertEqual(result[0]["state"], "published")
        self.assertEqual(len(self.fenced_artifacts.list_review_queue()), 2)

    def test_wrong_lease_run_is_rejected_before_artifact_publication(self):
        lease = self.leases._acquire("RUN-OTHER", "worker-a", 30)
        with self.assertRaisesRegex(SnapshotProcessingError, "lease_run_binding_mismatch"):
            self.fenced_runner.process_task_result(
                self._task_result(), expected_run_id="RUN-ORCHESTRATOR", lease=lease)
        self.assertEqual(self.fenced_artifacts.list_review_queue(), [])

    def test_lease_cannot_be_silently_dropped_for_unfenced_store(self):
        lease = self.leases._acquire("RUN-ORCHESTRATOR", "worker-a", 30)
        with self.assertRaisesRegex(SnapshotProcessingError, "not_lease_fenced"):
            self.runner.process_task_result(
                self._task_result(), expected_run_id="RUN-ORCHESTRATOR", lease=lease)
        self.assertEqual(self.artifacts.list_review_queue(), [])


if __name__ == "__main__":
    unittest.main()
