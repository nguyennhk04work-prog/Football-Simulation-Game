from __future__ import annotations

import hashlib
import json
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.parse_artifacts import SQLiteParseArtifactStore
from tools.ufdis.snapshot_catalog import SQLiteSnapshotDescriptorCatalog
from tools.ufdis.snapshot_mapping import ClaimFieldMapping, SnapshotParserConfig
from tools.ufdis.snapshot_processing import SnapshotProcessingRunner, SourceParserBinding
from tools.ufdis.snapshot_store import ImmutableSnapshotStore
from tools.ufdis.sqlite_store import SQLiteDatabase


class SnapshotDescriptorCatalogTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.catalog_path = self.root / "catalog.sqlite3"
        self.catalog = SQLiteSnapshotDescriptorCatalog(self.catalog_path)
        self.store = ImmutableSnapshotStore(
            self.root / "raw", descriptor_catalog=self.catalog)
        self.raw = json.dumps({"records": [{
            "id": "provider-1", "name": "Synthetic Player",
            "locator": "records[0]", "member": True,
        }]}, sort_keys=True, separators=(",", ":")).encode()
        self.descriptor = self.store.put(
            source_id="SRC-CATALOG",
            run_id="RUN-CATALOG",
            content=self.raw,
            content_type="application/json",
            locator="synthetic://source/record",
        )

    def test_descriptor_survives_catalog_reopen_and_can_be_replayed(self):
        reopened = SQLiteSnapshotDescriptorCatalog(self.catalog_path)
        descriptor = reopened.get(
            snapshot_id=self.descriptor.snapshot_id,
            run_id="RUN-CATALOG",
            source_id="SRC-CATALOG",
        )
        self.assertEqual(descriptor, self.descriptor)

        database = SQLiteDatabase(self.root / "parse.sqlite3")
        artifacts = SQLiteParseArtifactStore(database, self.root / "parse")
        config = SnapshotParserConfig(
            parser_id="catalog-parser", parser_version="1.0.0",
            adapter_id="catalog.adapter", adapter_version="1.0.0",
            retrieved_at="2026-12-25T00:00:00Z",
            records_path="records", source_record_id_path="id",
            display_name_path="name", locator_path="locator",
            entity_type="player",
            claims=(ClaimFieldMapping(
                "squad_list_membership", "member",
                {"seasonRef": "season:2026-27"}),),
        )
        runner = SnapshotProcessingRunner(
            artifacts,
            {"SRC-CATALOG": SourceParserBinding("SRC-CATALOG", config)},
            snapshot_catalog=reopened,
        )
        results = runner.process_persisted_run(run_id="RUN-CATALOG")
        self.assertEqual(len(results), 1)
        self.assertEqual(results[0]["state"], "published")
        replay = runner.process_persisted_run(run_id="RUN-CATALOG")
        self.assertTrue(replay[0]["idempotent"])
        self.assertEqual(len(artifacts.list_review_queue()), 2)

    def test_register_is_idempotent_for_same_descriptor(self):
        self.catalog.register(self.descriptor)
        rows = self.catalog.list_for_run("RUN-CATALOG")
        self.assertEqual(rows, [self.descriptor])

    def test_same_identity_with_different_metadata_fails_closed(self):
        from dataclasses import replace
        conflicting = replace(self.descriptor, locator="synthetic://different")
        with self.assertRaisesRegex(ValueError, "identity_conflict"):
            self.catalog.register(conflicting)

    def test_missing_catalog_descriptor_is_not_reconstructed_from_hash_alone(self):
        self.assertIsNone(self.catalog.get(
            snapshot_id="sha256:" + "0" * 64,
            run_id="RUN-CATALOG",
            source_id="SRC-CATALOG",
        ))


if __name__ == "__main__":
    unittest.main()
