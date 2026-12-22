import csv
import tempfile
import unittest
from pathlib import Path

from registry_validator import validate_validator_backlog

FIELDS = [
    "attribute_id", "group_id", "group_name", "name_vi", "priority_wave",
    "pilot_validator_status", "validator_scope", "priority_reason",
    "next_action", "runtime_binding", "ovr_policy",
]
PILOTS = [
    "ATTR_TECH_01", "ATTR_PHY_01", "ATTR_MENTAL_03",
    "ATTR_GK_02", "ATTR_COND_03", "ATTR_COND_04",
]
SPECIAL = [
    "ATTR_GK_06", "ATTR_GK_07", "ATTR_BALL_05",
    "ATTR_MOVE_05", "ATTR_COND_01", "ATTR_COND_05",
]


def write_csv(rows, fields):
    handle = tempfile.NamedTemporaryFile("w", encoding="utf-8", newline="", delete=False)
    with handle:
        writer = csv.DictWriter(handle, fieldnames=fields)
        writer.writeheader()
        writer.writerows(rows)
    return Path(handle.name)


def make_rows():
    ids = PILOTS + [f"ATTR_W1_{i:02d}" for i in range(21)] + [f"ATTR_W2_{i:02d}" for i in range(55)] + SPECIAL
    rows = []
    for index, attribute_id in enumerate(ids):
        wave = "W0" if attribute_id in PILOTS else "W1" if attribute_id.startswith("ATTR_W1_") else "W2" if attribute_id.startswith("ATTR_W2_") else "W3"
        rows.append({
            "attribute_id": attribute_id, "group_id": "ATTR_TEST",
            "group_name": "Test", "name_vi": attribute_id,
            "priority_wave": wave,
            "pilot_validator_status": "PILOT_CONTRACT_EXISTS" if attribute_id in PILOTS else "NOT_COVERED",
            "validator_scope": "TEST", "priority_reason": "Test reason",
            "next_action": "Test action", "runtime_binding": "NOT_AUTHORIZED",
            "ovr_policy": "EXCLUDED_BY_DEFAULT",
        })
    return rows


def make_registry(rows):
    return write_csv([{"attribute_id": row["attribute_id"]} for row in rows], ["attribute_id"])


class ValidatorBacklogTests(unittest.TestCase):
    def test_accepts_complete_88_row_backlog(self):
        rows = make_rows()
        backlog = write_csv(rows, FIELDS)
        registry = make_registry(rows)
        try:
            self.assertEqual(validate_validator_backlog(backlog, registry), [])
        finally:
            backlog.unlink()
            registry.unlink()

    def test_rejects_missing_row(self):
        rows = make_rows()[:-1]
        backlog = write_csv(rows, FIELDS)
        registry = make_registry(make_rows())
        try:
            self.assertTrue(any(x.startswith("BACKLOG_ROW_COUNT:") for x in validate_validator_backlog(backlog, registry)))
        finally:
            backlog.unlink()
            registry.unlink()

    def test_rejects_runtime_or_ovr_unlock(self):
        rows = make_rows()
        rows[0]["runtime_binding"] = "AUTHORIZED"
        rows[1]["ovr_policy"] = "INCLUDED"
        backlog = write_csv(rows, FIELDS)
        registry = make_registry(rows)
        try:
            errors = validate_validator_backlog(backlog, registry)
            self.assertTrue(any(x.startswith("BACKLOG_RUNTIME_UNLOCK:") for x in errors))
            self.assertTrue(any(x.startswith("BACKLOG_OVR_UNLOCK:") for x in errors))
        finally:
            backlog.unlink()
            registry.unlink()

    def test_rejects_pilot_status_mismatch(self):
        rows = make_rows()
        rows[0]["pilot_validator_status"] = "NOT_COVERED"
        backlog = write_csv(rows, FIELDS)
        registry = make_registry(rows)
        try:
            self.assertTrue(any(x.startswith("BACKLOG_PILOT_STATUS_MISMATCH:") for x in validate_validator_backlog(backlog, registry)))
        finally:
            backlog.unlink()
            registry.unlink()


if __name__ == "__main__":
    unittest.main()
