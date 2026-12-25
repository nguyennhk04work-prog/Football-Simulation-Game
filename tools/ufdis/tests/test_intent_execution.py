from __future__ import annotations

import unittest

from tools.ufdis.adapter import RegistryGuardedAdapter
from tools.ufdis.intent_execution import bind_intent_to_adapter


class FakeAdapter:
    adapter_id = "pl-squad"
    adapter_version = "1.0.0"
    source_id = "SRC-PL-SQUAD"
    publisher_id = "premier-league"


class IntentExecutionTests(unittest.TestCase):
    def setUp(self):
        self.adapter = RegistryGuardedAdapter(FakeAdapter(), registry=object())

    def _intent(self):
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

    def test_matching_intent_binds_to_guarded_runtime_adapter_and_run(self):
        request = bind_intent_to_adapter(
            self._intent(), run_id="RUN-001", adapter=self.adapter)
        self.assertEqual(request.run_id, "RUN-001")
        self.assertEqual(request.source_id, self.adapter.source_id)
        self.assertEqual(request.publisher_id, self.adapter.publisher_id)

    def test_raw_adapter_cannot_bypass_registry_guard(self):
        with self.assertRaisesRegex(PermissionError, "registry_guarded_adapter_required"):
            bind_intent_to_adapter(
                self._intent(), run_id="RUN-001", adapter=FakeAdapter())

    def test_missing_adapter_binding_fails_closed(self):
        intent = self._intent()
        del intent["adapterBinding"]
        with self.assertRaisesRegex(ValueError, "adapter_binding_missing"):
            bind_intent_to_adapter(intent, run_id="RUN-001", adapter=self.adapter)

    def test_wrong_adapter_id_fails_closed(self):
        intent = self._intent()
        intent["adapterBinding"]["adapterId"] = "other-adapter"
        with self.assertRaisesRegex(ValueError, "adapter_id_mismatch"):
            bind_intent_to_adapter(intent, run_id="RUN-001", adapter=self.adapter)

    def test_wrong_adapter_version_fails_closed(self):
        intent = self._intent()
        intent["adapterBinding"]["adapterVersion"] = "2.0.0"
        with self.assertRaisesRegex(ValueError, "adapter_version_mismatch"):
            bind_intent_to_adapter(intent, run_id="RUN-001", adapter=self.adapter)

    def test_wrong_source_or_publisher_fails_closed(self):
        intent = self._intent()
        intent["request"]["sourceId"] = "SRC-OTHER"
        with self.assertRaisesRegex(ValueError, "source_binding_mismatch"):
            bind_intent_to_adapter(intent, run_id="RUN-001", adapter=self.adapter)

        intent = self._intent()
        intent["request"]["publisherId"] = "other-publisher"
        with self.assertRaisesRegex(ValueError, "publisher_binding_mismatch"):
            bind_intent_to_adapter(intent, run_id="RUN-001", adapter=self.adapter)


if __name__ == "__main__":
    unittest.main()
