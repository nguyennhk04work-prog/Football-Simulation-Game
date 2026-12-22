import csv
import tempfile
import unittest
from pathlib import Path

from registry_validator import (
    validate_brief_coverage, validate_overlap_review, validate_registry,
)

REGISTRY_FIELDS = [
    "attribute_id", "group_id", "group_name", "name_vi",
    "contract_status", "data_shape", "unit_code", "runtime_binding", "ovr_policy",
]
BRIEF_FIELDS = [
    "attribute_id", "candidate_brief_document", "brief_coverage_status",
    "component_decomposition_status", "measure_id", "empirical_validation_status",
    "runtime_binding", "ovr_policy",
]
OVERLAP_FIELDS = [
    "cluster_id", "cluster_name", "attribute_ids", "overlap_risk",
    "candidate_boundary", "review_status", "disposition", "empirical_status",
]


def write_csv(rows, fields):
    handle = tempfile.NamedTemporaryFile("w", encoding="utf-8", newline="", delete=False)
    with handle:
        writer = csv.DictWriter(handle, fieldnames=fields, extrasaction="ignore")
        writer.writeheader()
        writer.writerows(rows)
    return Path(handle.name)


def make_registry_rows(count=88):
    return [{
        "attribute_id": f"ATTR_TEST_{i:02d}", "group_id": "ATTR_TEST",
        "group_name": "Test", "name_vi": f"Thuộc tính {i}",
        "contract_status": "PENDING_DECOMPOSITION", "data_shape": "TBD",
        "unit_code": "TBD", "runtime_binding": "NOT_AUTHORIZED",
        "ovr_policy": "EXCLUDED_BY_DEFAULT",
    } for i in range(count)]


def make_brief_rows(count=88):
    return [{
        "attribute_id": f"ATTR_TEST_{i:02d}", "candidate_brief_document": "DOC-020",
        "brief_coverage_status": "DRAFTED_NOT_APPROVED",
        "component_decomposition_status": "PENDING_DOMAIN_REVIEW",
        "measure_id": "NOT_CREATED", "empirical_validation_status": "NOT_VALIDATED",
        "runtime_binding": "NOT_AUTHORIZED", "ovr_policy": "EXCLUDED_BY_DEFAULT",
    } for i in range(count)]


def make_overlap_rows(count=14):
    return [{
        "cluster_id": f"OVL-{i:03d}", "cluster_name": f"Cluster {i}",
        "attribute_ids": "ATTR_TEST_00;ATTR_TEST_01", "overlap_risk": "HIGH",
        "candidate_boundary": "Candidate boundary", "review_status": "PENDING_DOMAIN_REVIEW",
        "disposition": "NOT_DECIDED", "empirical_status": "NOT_TESTED",
    } for i in range(1, count + 1)]


class RegistryValidatorTests(unittest.TestCase):
    def test_accepts_88_registry_rows(self):
        path = write_csv(make_registry_rows(), REGISTRY_FIELDS)
        try:
            self.assertEqual(validate_registry(path), [])
        finally:
            path.unlink()

    def test_rejects_wrong_registry_row_count(self):
        path = write_csv(make_registry_rows(87), REGISTRY_FIELDS)
        try:
            self.assertTrue(any(x.startswith("ROW_COUNT:") for x in validate_registry(path)))
        finally:
            path.unlink()

    def test_rejects_duplicate_registry_ids(self):
        rows = make_registry_rows()
        rows[1]["attribute_id"] = rows[0]["attribute_id"]
        path = write_csv(rows, REGISTRY_FIELDS)
        try:
            self.assertTrue(any(x.startswith("DUPLICATE_ATTRIBUTE_ID:") for x in validate_registry(path)))
        finally:
            path.unlink()

    def test_rejects_registry_runtime_or_ovr_unlock(self):
        rows = make_registry_rows()
        rows[0]["runtime_binding"] = "AUTHORIZED"
        rows[1]["ovr_policy"] = "INCLUDED"
        path = write_csv(rows, REGISTRY_FIELDS)
        try:
            errors = validate_registry(path)
            self.assertTrue(any("runtime_binding" in x for x in errors))
            self.assertTrue(any("ovr_policy" in x for x in errors))
        finally:
            path.unlink()

    def test_rejects_registry_missing_columns(self):
        path = write_csv(make_registry_rows(), ["attribute_id"])
        try:
            self.assertTrue(any(x.startswith("MISSING_COLUMNS:") for x in validate_registry(path)))
        finally:
            path.unlink()

    def test_accepts_88_brief_coverage_rows(self):
        path = write_csv(make_brief_rows(), BRIEF_FIELDS)
        try:
            self.assertEqual(validate_brief_coverage(path), [])
        finally:
            path.unlink()

    def test_rejects_wrong_brief_coverage_count(self):
        path = write_csv(make_brief_rows(87), BRIEF_FIELDS)
        try:
            self.assertTrue(any(x.startswith("BRIEF_ROW_COUNT:") for x in validate_brief_coverage(path)))
        finally:
            path.unlink()

    def test_rejects_duplicate_brief_ids(self):
        rows = make_brief_rows()
        rows[1]["attribute_id"] = rows[0]["attribute_id"]
        path = write_csv(rows, BRIEF_FIELDS)
        try:
            self.assertTrue(any(x.startswith("BRIEF_DUPLICATE_ATTRIBUTE_ID:") for x in validate_brief_coverage(path)))
        finally:
            path.unlink()

    def test_rejects_brief_unlock_or_false_validation(self):
        rows = make_brief_rows()
        rows[0]["runtime_binding"] = "AUTHORIZED"
        rows[1]["empirical_validation_status"] = "VALIDATED"
        path = write_csv(rows, BRIEF_FIELDS)
        try:
            errors = validate_brief_coverage(path)
            self.assertTrue(any("runtime_binding" in x for x in errors))
            self.assertTrue(any("empirical_validation_status" in x for x in errors))
        finally:
            path.unlink()

    def test_rejects_brief_missing_columns(self):
        path = write_csv(make_brief_rows(), ["attribute_id"])
        try:
            self.assertTrue(any(x.startswith("BRIEF_MISSING_COLUMNS:") for x in validate_brief_coverage(path)))
        finally:
            path.unlink()

    def test_accepts_14_overlap_clusters_with_known_ids(self):
        registry = write_csv(make_registry_rows(), REGISTRY_FIELDS)
        overlap = write_csv(make_overlap_rows(), OVERLAP_FIELDS)
        try:
            self.assertEqual(validate_overlap_review(overlap, registry), [])
        finally:
            registry.unlink()
            overlap.unlink()

    def test_rejects_wrong_overlap_cluster_count(self):
        registry = write_csv(make_registry_rows(), REGISTRY_FIELDS)
        overlap = write_csv(make_overlap_rows(13), OVERLAP_FIELDS)
        try:
            self.assertTrue(any(x.startswith("OVERLAP_ROW_COUNT:") for x in validate_overlap_review(overlap, registry)))
        finally:
            registry.unlink()
            overlap.unlink()

    def test_rejects_unknown_attribute_reference(self):
        registry = write_csv(make_registry_rows(), REGISTRY_FIELDS)
        rows = make_overlap_rows()
        rows[0]["attribute_ids"] = "ATTR_UNKNOWN;ATTR_TEST_01"
        overlap = write_csv(rows, OVERLAP_FIELDS)
        try:
            self.assertTrue(any(x.startswith("OVERLAP_UNKNOWN_ATTRIBUTE:") for x in validate_overlap_review(overlap, registry)))
        finally:
            registry.unlink()
            overlap.unlink()

    def test_rejects_overlap_disposition_or_validation_unlock(self):
        registry = write_csv(make_registry_rows(), REGISTRY_FIELDS)
        rows = make_overlap_rows()
        rows[0]["disposition"] = "MERGE"
        rows[1]["empirical_status"] = "TESTED"
        overlap = write_csv(rows, OVERLAP_FIELDS)
        try:
            errors = validate_overlap_review(overlap, registry)
            self.assertTrue(any("disposition" in x for x in errors))
            self.assertTrue(any("empirical_status" in x for x in errors))
        finally:
            registry.unlink()
            overlap.unlink()

    def test_rejects_overlap_duplicate_attribute_reference(self):
        registry = write_csv(make_registry_rows(), REGISTRY_FIELDS)
        rows = make_overlap_rows()
        rows[0]["attribute_ids"] = "ATTR_TEST_00;ATTR_TEST_00"
        overlap = write_csv(rows, OVERLAP_FIELDS)
        try:
            self.assertTrue(any(x.startswith("OVERLAP_DUPLICATE_ATTRIBUTE_REFERENCE:") for x in validate_overlap_review(overlap, registry)))
        finally:
            registry.unlink()
            overlap.unlink()


if __name__ == "__main__":
    unittest.main()
