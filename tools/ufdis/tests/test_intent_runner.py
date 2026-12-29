from __future__ import annotations

import unittest

from tools.ufdis.adapter import RegistryGuardedAdapter
from tools.ufdis.intent_runner import execute_bound_intent


class FakeAdapter:
    adapter_id = "pl-squad"
    adapter_version = "1.0.0"
    source_id = "SRC-PL-SQUAD"
    publisher_id = "premier-league"


class FakeRunner:
    def __init__(self):
        self.adapter = None
        self.request = None

    async def run(self, adapter, request):
        self.adapter = adapter
        self.request = request
        return {"status": "captured"}


class IntentRunnerTests(unittest.IsolatedAsyncioTestCase):
    def setUp(self):
        self.adapter = RegistryGuardedAdapter(FakeAdapter(), registry=object())
        self.runner = FakeRunner()
        self.intent = {
            "schemaVersion": "1.0.0",
            "request": {
                "runId": "ASSIGN_UFDIS_RUN_ID",
                "taskId": "SEASON-ABC123",
                "sourceId": "SRC-PL-SQUAD",
                "publisherId": "premier-league",
                "scope": {"seasonLabel": "2026/27", "leagueCode": "PL"},
                "idempotencyKey": "IDEM-ABC123",
            },
            "adapterBinding": {
                "adapterId": "pl-squad",
                "adapterVersion": "1.0.0",
            },
        }

    async def test_exact_guarded_instance_is_passed_to_runner(self):
        result = await execute_bound_intent(
            self.runner, self.intent, run_id="RUN-001", adapter=self.adapter)
        self.assertEqual(result, {"status": "captured"})
        self.assertIs(self.runner.adapter, self.adapter)
        self.assertEqual(self.runner.request.run_id, "RUN-001")
        self.assertEqual(self.runner.request.source_id, self.adapter.source_id)

    async def test_raw_adapter_is_rejected_before_runner_execution(self):
        with self.assertRaisesRegex(PermissionError, "registry_guarded_adapter_required"):
            await execute_bound_intent(
                self.runner, self.intent, run_id="RUN-001", adapter=FakeAdapter())
        self.assertIsNone(self.runner.adapter)

    async def test_mismatched_binding_is_rejected_before_runner_execution(self):
        self.intent["adapterBinding"]["adapterVersion"] = "2.0.0"
        with self.assertRaisesRegex(ValueError, "adapter_version_mismatch"):
            await execute_bound_intent(
                self.runner, self.intent, run_id="RUN-001", adapter=self.adapter)
        self.assertIsNone(self.runner.adapter)


if __name__ == "__main__":
    unittest.main()
