from __future__ import annotations

import hashlib
import json
import tempfile
import unittest
from dataclasses import replace
from pathlib import Path
from unittest.mock import patch

from tools.ufdis.models import SnapshotDescriptor
from tools.ufdis.snapshot_mapping import (
    ClaimFieldMapping,
    DuplicateSourceRecordError,
    SnapshotIntegrityError,
    SnapshotParseError,
    SnapshotParserConfig,
    parse_snapshot,
)


class SnapshotMappingTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.config = SnapshotParserConfig(
            parser_id="synthetic-json-parser",
            parser_version="1.0.0",
            adapter_id="synthetic.adapter",
            adapter_version="1.0.0",
            retrieved_at="2026-12-25T00:00:00Z",
            records_path="records",
            source_record_id_path="id",
            display_name_path="name",
            locator_path="locator",
            entity_type="player",
            claims=(
                ClaimFieldMapping("squad_list_membership", "member", {"seasonRef": "season:2026-27"}),
                ClaimFieldMapping("squad_list_membership", "member_again", {"seasonRef": "season:2026-27"}),
            ),
            provider_namespace="synthetic-provider",
        )

    def _snapshot(self, payload):
        content = json.dumps(payload, sort_keys=True, separators=(",", ":")).encode()
        digest = hashlib.sha256(content).hexdigest()
        path = self.root / digest
        path.write_bytes(content)
        descriptor = SnapshotDescriptor(
            snapshot_id=f"sha256:{digest}",
            source_id="SRC-SYNTHETIC-001",
            run_id="RUN-SYNTHETIC-001",
            content_sha256=digest,
            byte_length=len(content),
            content_type="application/json",
            locator="synthetic://snapshot/1",
            storage_path=str(path),
        )
        return descriptor, content

    def _record(self, **overrides):
        row = {
            "id": "provider-player-001",
            "name": "Synthetic Player",
            "locator": "records[0]",
            "member": True,
            "member_again": True,
        }
        row.update(overrides)
        return row

    def test_valid_snapshot_maps_schema_valid_candidate_and_claims(self):
        descriptor, raw = self._snapshot({"records": [self._record()]})
        result = parse_snapshot(descriptor, self.config)
        self.assertEqual(len(result["entityCandidates"]), 1)
        self.assertEqual(len(result["claims"]), 2)
        self.assertEqual(result["snapshot"]["snapshotId"], descriptor.snapshot_id)
        self.assertEqual(result["claims"][0]["evidence"][0]["contentHash"], descriptor.content_sha256)
        self.assertFalse(result["summary"]["canonicalizationPerformed"])
        self.assertNotIn("canonicalEntityId", result["entityCandidates"][0])
        self.assertEqual(Path(descriptor.storage_path).read_bytes(), raw)

    def test_missing_required_source_field_fails_closed(self):
        descriptor, _ = self._snapshot({"records": [self._record(name="")]})
        with self.assertRaisesRegex(SnapshotParseError, "display_name"):
            parse_snapshot(descriptor, self.config)

    def test_conflicting_duplicate_source_record_fails_closed(self):
        descriptor, _ = self._snapshot({"records": [
            self._record(), self._record(name="Different Display Name")
        ]})
        with self.assertRaises(DuplicateSourceRecordError):
            parse_snapshot(descriptor, self.config)

    def test_conflicting_claim_values_are_preserved_and_flagged(self):
        descriptor, _ = self._snapshot({"records": [
            self._record(member=True, member_again=False)
        ]})
        result = parse_snapshot(descriptor, self.config)
        self.assertEqual([claim["status"] for claim in result["claims"]], ["conflict", "conflict"])
        self.assertEqual(
            [claim["evidence"][0]["evidenceRole"] for claim in result["claims"]],
            ["contradiction", "contradiction"],
        )

    def test_invalid_content_hash_is_rejected_before_parsing(self):
        descriptor, _ = self._snapshot({"records": [self._record()]})
        corrupted = replace(descriptor, content_sha256="0" * 64)
        with self.assertRaises(SnapshotIntegrityError):
            parse_snapshot(corrupted, self.config)

    def test_missing_source_locator_fails_closed(self):
        descriptor, _ = self._snapshot({"records": [self._record(locator="")]})
        with self.assertRaisesRegex(SnapshotParseError, "source_locator"):
            parse_snapshot(descriptor, self.config)

    def test_parser_crash_can_retry_against_same_immutable_snapshot(self):
        descriptor, raw = self._snapshot({"records": [self._record()]})
        from tools.ufdis import snapshot_mapping
        original = snapshot_mapping._path_value
        calls = {"count": 0}

        def crash_once(value, path):
            calls["count"] += 1
            if calls["count"] == 1:
                raise RuntimeError("injected_parser_crash")
            return original(value, path)

        with patch("tools.ufdis.snapshot_mapping._path_value", side_effect=crash_once):
            with self.assertRaisesRegex(RuntimeError, "injected_parser_crash"):
                parse_snapshot(descriptor, self.config)
        retried = parse_snapshot(descriptor, self.config)
        self.assertEqual(len(retried["entityCandidates"]), 1)
        self.assertEqual(Path(descriptor.storage_path).read_bytes(), raw)

    def test_reprocessing_same_snapshot_and_parser_is_idempotent(self):
        descriptor, _ = self._snapshot({"records": [
            self._record(), self._record()
        ]})
        first = parse_snapshot(descriptor, self.config)
        second = parse_snapshot(descriptor, self.config)
        self.assertEqual(first, second)
        self.assertEqual(first["summary"]["inputRecordCount"], 2)
        self.assertEqual(first["summary"]["uniqueSourceRecordCount"], 1)
        self.assertEqual(first["summary"]["entityCandidateCount"], 1)


if __name__ == "__main__":
    unittest.main()
