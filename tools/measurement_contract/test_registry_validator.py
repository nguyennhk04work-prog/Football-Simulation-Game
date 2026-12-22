import csv
import tempfile
import unittest
from pathlib import Path

from registry_validator import validate_registry

FIELDS = [
    "attribute_id", "group_id", "group_name", "name_vi",
    "contract_status", "data_shape", "unit_code",
    "runtime_binding", "ovr_policy",
]


def make_rows(count=88):
    return [{
        "attribute_id": f"ATTR_TEST_{i:02d}",
        "group_id": "ATTR_TEST",
        "group_name": "Test",
        "name_vi": f"Thuộc tính {i}",
        "contract_status": "PENDING_DECOMPOSITION",
        "data_shape": "TBD",
        "unit_code": "TBD",
        "runtime_binding": "NOT_AUTHORIZED",
        "ovr_policy": "EXCLUDED_BY_DEFAULT",
    } for i in range(count)]


def write_csv(rows, fields=FIELDS):
    handle = tempfile.NamedTemporaryFile("w", encoding="utf-8", newline="", delete=False)
    with handle:
        writer = csv.DictWriter(handle, fieldnames=fields, extrasaction="ignore")
        writer.writeheader()
        writer.writerows(rows)
    return Path(handle.name)


class RegistryValidatorTests(unittest.TestCase):
    def test_accepts_88_well_formed_staging_rows(self):
        path = write_csv(make_rows())
        try:
            self.assertEqual(validate_registry(path), [])
        finally:
            path.unlink()

    def test_rejects_wrong_row_count(self):
        path = write_csv(make_rows(87))
        try:
            self.assertTrue(any(error.startswith("ROW_COUNT:") for error in validate_registry(path)))
        finally:
            path.unlink()

    def test_rejects_duplicate_ids(self):
        rows = make_rows()
        rows[1]["attribute_id"] = rows[0]["attribute_id"]
        path = write_csv(rows)
        try:
            self.assertTrue(any(error.startswith("DUPLICATE_ATTRIBUTE_ID:") for error in validate_registry(path)))
        finally:
            path.unlink()

    def test_rejects_runtime_or_ovr_unlock(self):
        rows = make_rows()
        rows[0]["runtime_binding"] = "AUTHORIZED"
        rows[1]["ovr_policy"] = "INCLUDED"
        path = write_csv(rows)
        try:
            errors = validate_registry(path)
            self.assertTrue(any("runtime_binding" in error for error in errors))
            self.assertTrue(any("ovr_policy" in error for error in errors))
        finally:
            path.unlink()

    def test_rejects_missing_columns(self):
        path = write_csv(make_rows(), fields=["attribute_id"])
        try:
            self.assertTrue(any(error.startswith("MISSING_COLUMNS:") for error in validate_registry(path)))
        finally:
            path.unlink()


if __name__ == "__main__":
    unittest.main()
