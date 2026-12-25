from __future__ import annotations

import unittest

from tools.ufdis.acquisition_to_review import execute_intent_to_review
from tools.ufdis.adapter import RegistryGuardedAdapter
from tools.ufdis.models import FetchStatus, SnapshotDescriptor, TaskResult


class FakeAdapter:
    adapter_id = "pl-squad"
    adapter_version = "1.0.0"
    source_id = "SRC-PL-SQUAD"
    publisher_id = "premier-league"


class FakeAcquisitionRunner:
    def __init__(self, result):
        self.result = result
        self.adapter = None
        self.request = None

    async def run(self, adapter, request):
        self.adapter = adapter
        self.request = request
        return self.result


class FakeProcessingRunner:
    def __init__(self):
        self.calls = []

    def process_task_result(self, result, *, expected_run_id):
        self.calls.append((result, expected_run_id))
        return [{"artifactId": "PARSE-001", "state": "published"}]


def make_intent():
    return {
        "schemaVersion": "1.0.0",
        "request": {
            "runId": "ASSIGN_UFDIS_RUN_ID",
            "taskId": "SEASON-ABC123",
            "sourceId": "SRC-PL-SQUAD",
            "publisherId": "premier-league",
            "scope": {"seasonLabel": "2026/27", "leagueCode": "PL"},
            "idempotencyKey": "IDEM-ABC123",
        },
        "adapterBinding": {"adapterId": "pl-squad", "adapterVersion": "1.0.0"},
    }


def make_result(run_id="RUN-001", snapshots=()):
    return TaskResult(
        task_id="SEASON-ABC123",
        status=FetchStatus.SUCCEEDED,
        snapshots=tuple(snapshots),
        pages_fetched=len(snapshots),
        attempts=len(snapshots),
        checkpoint=None,
    )


class AcquisitionToReviewTests(unittest.IsolatedAsyncioTestCase):
    def setUp(self):
        self.adapter = RegistryGuardedAdapter(FakeAdapter(), registry=object())
        self.snapshot = SnapshotDescriptor(
            snapshot_id="sha256:" + "a" * 64,
            source_id="SRC-PL-SQUAD",
            run_id="RUN-001",
            content_sha256="a" * 64,
            byte_length=10,
            content_type="application/json",
            locator="https://example.invalid/squad",
            storage_path="/tmp/snapshot",
        )

    async def test_acquisition_result_flows_to_review_processor(self):
        acquisition_result = make_result(snapshots=(self.snapshot,))
        acquisition = FakeAcquisitionRunner(acquisition_result)
        processing = FakeProcessingRunner()
        result = await execute_intent_to_review(
            acquisition, processing, make_intent(),
            run_id="RUN-001", adapter=self.adapter)
        self.assertIs(acquisition.adapter, self.adapter)
        self.assertEqual(acquisition.request.run_id, "RUN-001")
        self.assertEqual(processing.calls, [(acquisition_result, "RUN-001")])
        self.assertEqual(result.acquisition, acquisition_result)
        self.assertEqual(result.parse_artifacts[0]["artifactId"], "PARSE-001")

    async def test_empty_snapshot_result_does_not_create_parse_work(self):
        acquisition = FakeAcquisitionRunner(make_result())
        processing = FakeProcessingRunner()
        result = await execute_intent_to_review(
            acquisition, processing, make_intent(),
            run_id="RUN-001", adapter=self.adapter)
        self.assertEqual(result.parse_artifacts, ())
        self.assertEqual(len(processing.calls), 1)
        self.assertEqual(processing.calls[0][0].snapshots, ())

    async def test_wrong_snapshot_run_is_rejected_by_processor(self):
        acquisition = FakeAcquisitionRunner(make_result(
            snapshots=(self.snapshot,)))
        class RejectingProcessor:
            def process_task_result(self, result, *, expected_run_id):
                if any(s.run_id != expected_run_id for s in result.snapshots):
                    raise ValueError("snapshot_run_binding_mismatch")
                return []
        with self.assertRaisesRegex(ValueError, "snapshot_run_binding_mismatch"):
            await execute_intent_to_review(
                acquisition, RejectingProcessor(), make_intent(),
                run_id="RUN-OTHER", adapter=self.adapter)

    async def test_non_task_result_is_rejected(self):
        acquisition = FakeAcquisitionRunner({"status": "succeeded"})
        processing = FakeProcessingRunner()
        with self.assertRaisesRegex(TypeError, "must_return_task_result"):
            await execute_intent_to_review(
                acquisition, processing, make_intent(),
                run_id="RUN-001", adapter=self.adapter)
        self.assertEqual(processing.calls, [])


if __name__ == "__main__":
    unittest.main()
