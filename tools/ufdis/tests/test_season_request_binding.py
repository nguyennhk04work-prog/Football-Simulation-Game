from __future__ import annotations

import unittest

from tools.ufdis.models import AcquisitionRequest
from tools.ufdis.season_request_binding import acquisition_request_from_intent


class SeasonRequestBindingTests(unittest.TestCase):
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
            "governance": {"sourceApproval": "must_be_checked_by_ufdis_registry_at_runtime"},
        }

    def test_wire_envelope_binds_to_existing_dataclass_and_overrides_placeholder(self):
        result = acquisition_request_from_intent(self._intent(), run_id="RUN-2026-001")
        self.assertIsInstance(result, AcquisitionRequest)
        self.assertEqual(result.run_id, "RUN-2026-001")
        self.assertEqual(result.task_id, "SEASON-ABC123")
        self.assertEqual(result.source_id, "SRC-PL-SQUAD")
        self.assertEqual(result.publisher_id, "premier-league")
        self.assertEqual(result.scope["leagueCode"], "PL")

    def test_missing_run_id_fails_closed(self):
        with self.assertRaisesRegex(ValueError, "bound_run_id_required"):
            acquisition_request_from_intent(self._intent(), run_id=" ")

    def test_missing_wire_field_fails_closed(self):
        intent = self._intent()
        del intent["request"]["sourceId"]
        with self.assertRaisesRegex(ValueError, "missing:sourceId"):
            acquisition_request_from_intent(intent, run_id="RUN-2026-001")

    def test_adapter_binding_is_not_used_to_bypass_runtime_registry(self):
        result = acquisition_request_from_intent(self._intent(), run_id="RUN-2026-001")
        self.assertEqual(result.source_id, "SRC-PL-SQUAD")
        self.assertNotIn("adapter", result.__dict__)


if __name__ == "__main__":
    unittest.main()
