import importlib.util
import json
import tempfile
import unittest
from pathlib import Path

MODULE = Path(__file__).parents[1] / "build_artwork_catalog.py"
SPEC = importlib.util.spec_from_file_location("art_catalog", MODULE)
CATALOG = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CATALOG)


class ArtworkCatalogTests(unittest.TestCase):
    def write_asset(self, root, asset_id, subject_id, status="candidate", variant="variant-a", file_exists=True, revision=1, folder_name=None):
        folder = root / "inbox" / (folder_name or asset_id)
        folder.mkdir(parents=True)
        if file_exists:
            (folder / "master.jpg").write_bytes(b"image")
        metadata = {"assetId": asset_id, "revision": revision, "assetKind": "player_photo",
                    "subject": {"subjectType": "player", "subjectId": subject_id,
                                "seasonProfileId": "profile-a", "cardVariantId": variant},
                    "status": status, "file": {"path": (folder / "master.jpg").relative_to(root).as_posix()},
                    "presentation": {"renditions": ["thumbnail"]}}
        (folder / "metadata.json").write_text(json.dumps(metadata))

    def test_catalog_discovers_sidecars_emitted_by_writer(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            folder = root / "inbox" / "asset-sidecar"
            folder.mkdir(parents=True)
            (folder / "player.png").write_bytes(b"image")
            metadata = {"assetId": "asset-sidecar", "revision": 1, "assetKind": "player_photo",
                        "subject": {"subjectType": "player", "subjectId": "player-2",
                                    "seasonProfileId": "profile-b", "cardVariantId": "variant-b"},
                        "status": "candidate", "file": {"path": "inbox/asset-sidecar/player.png"},
                        "presentation": {"renditions": ["thumbnail"]}}
            (folder / "player.png.metadata.json").write_text(json.dumps(metadata))
            catalog = CATALOG.build_catalog(root)
            self.assertEqual(catalog["assetCount"], 1)
            self.assertEqual(catalog["assets"][0]["assetId"], "asset-sidecar")
            self.assertEqual(catalog["assets"][0]["subjectId"], "player-2")

    def test_catalog_output_refuses_metadata_and_source_overwrite(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1")
            catalog = CATALOG.build_catalog(root)
            metadata = root / "inbox" / "asset-a" / "metadata.json"
            source = root / "inbox" / "asset-a" / "master.jpg"
            for protected in (metadata, source):
                before = protected.read_bytes()
                with self.subTest(path=protected.name):
                    with self.assertRaisesRegex(ValueError, "must not overwrite"):
                        CATALOG.write_catalog(catalog, root, protected)
                    self.assertEqual(protected.read_bytes(), before)

    def test_catalog_output_protects_malformed_unindexed_metadata(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            folder = root / "inbox" / "broken"
            folder.mkdir(parents=True)
            metadata = folder / "metadata.json"
            original = b'{"assetId":'
            metadata.write_bytes(original)
            catalog = CATALOG.build_catalog(root)
            self.assertEqual(catalog["assetCount"], 0)
            self.assertEqual(catalog["errorCount"], 1)
            with self.assertRaisesRegex(ValueError, "must not overwrite"):
                CATALOG.write_catalog(catalog, root, metadata)
            self.assertEqual(metadata.read_bytes(), original)

    def test_catalog_output_rejects_symlink_destination(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1")
            catalog = CATALOG.build_catalog(root)
            target = root / "outside.json"
            target.write_text("preserve")
            link = root / "catalog.json"
            try:
                link.symlink_to(target)
            except (OSError, NotImplementedError):
                self.skipTest("symlinks are not available on this platform")
            with self.assertRaisesRegex(ValueError, "must not be a symbolic link"):
                CATALOG.write_catalog(catalog, root, link)
            self.assertEqual(target.read_text(), "preserve")

    def test_catalog_output_atomically_replaces_existing_catalog(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1")
            catalog = CATALOG.build_catalog(root)
            output = root / "reports" / "catalog.json"
            output.parent.mkdir()
            output.write_text("old")
            CATALOG.write_catalog(catalog, root, output)
            self.assertEqual(json.loads(output.read_text())["assetCount"], 1)
            self.assertEqual(list(output.parent.glob(".catalog.json.*.tmp")), [])

    def test_catalog_indexes_subject_and_variant(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1")
            catalog = CATALOG.build_catalog(root)
            self.assertEqual(catalog["assetCount"], 1)
            self.assertEqual(CATALOG.search_catalog(catalog, subject_id="player-1")[0]["cardVariantId"], "variant-a")

    def test_resolver_never_selects_candidate(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1", status="candidate")
            result = CATALOG.resolve_artwork(CATALOG.build_catalog(root), "player-1", "profile-a", "variant-a")
            self.assertEqual(result["state"], "unavailable")
            self.assertIsNone(result["asset"])

    def test_resolver_requires_exact_mapping_and_approved_state(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1", status="approved_for_prototype")
            catalog = CATALOG.build_catalog(root)
            self.assertEqual(CATALOG.resolve_artwork(catalog, "player-1", "profile-a", "variant-a")["state"], "available")
            self.assertEqual(CATALOG.resolve_artwork(catalog, "player-2", "profile-a", "variant-a")["state"], "unavailable")

    def test_missing_file_is_not_resolved(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1", status="imported", file_exists=False)
            result = CATALOG.resolve_artwork(CATALOG.build_catalog(root), "player-1", "profile-a", "variant-a")
            self.assertEqual(result["state"], "unavailable")

    def test_catalog_indexes_multiple_revisions_and_resolver_chooses_latest(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1", status="approved_for_prototype",
                             revision=1, folder_name="asset-a-r1")
            self.write_asset(root, "asset-a", "player-1", status="approved_for_prototype",
                             revision=2, folder_name="asset-a-r2")
            catalog = CATALOG.build_catalog(root)
            self.assertEqual(catalog["assetCount"], 2)
            result = CATALOG.resolve_artwork(catalog, "player-1", "profile-a", "variant-a")
            self.assertEqual(result["state"], "available")
            self.assertEqual(result["asset"]["revision"], 2)

    def test_invalid_metadata_does_not_reserve_asset_revision_key(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1", revision=1, folder_name="a-invalid")
            invalid_path = root / "inbox" / "a-invalid" / "metadata.json"
            invalid = json.loads(invalid_path.read_text())
            invalid["subject"] = []
            invalid_path.write_text(json.dumps(invalid))
            self.write_asset(root, "asset-a", "player-1", revision=1, folder_name="z-valid")
            catalog = CATALOG.build_catalog(root)
            self.assertEqual(catalog["assetCount"], 1)
            self.assertEqual(catalog["errorCount"], 1)
            self.assertEqual(catalog["assets"][0]["metadataPath"], "inbox/z-valid/metadata.json")

    def test_catalog_rejects_duplicate_asset_revision_pair(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1", revision=1, folder_name="copy-a")
            self.write_asset(root, "asset-a", "player-1", revision=1, folder_name="copy-b")
            catalog = CATALOG.build_catalog(root)
            self.assertEqual(catalog["assetCount"], 1)
            self.assertEqual(catalog["errorCount"], 1)
            self.assertIn("duplicate assetId/revision", catalog["errors"][0]["error"])

    def test_catalog_rejects_invalid_revision(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1", revision=0)
            catalog = CATALOG.build_catalog(root)
            self.assertEqual(catalog["assetCount"], 0)
            self.assertEqual(catalog["errorCount"], 1)
            self.assertIn("revision must be a positive integer", catalog["errors"][0]["error"])


    def test_catalog_rejects_metadata_symlink_outside_asset_root(self):
        with tempfile.TemporaryDirectory() as outside_tmp, tempfile.TemporaryDirectory() as root_tmp:
            root = Path(root_tmp)
            outside = Path(outside_tmp) / "metadata.json"
            self.write_asset(Path(outside_tmp), "external-asset", "player-outside")
            outside = Path(outside_tmp) / "inbox" / "external-asset" / "metadata.json"
            link_dir = root / "inbox" / "linked"
            link_dir.mkdir(parents=True)
            try:
                (link_dir / "metadata.json").symlink_to(outside)
            except (OSError, NotImplementedError):
                self.skipTest("symlinks are not available on this platform")
            catalog = CATALOG.build_catalog(root)
            self.assertEqual(catalog["assetCount"], 0)
            self.assertEqual(catalog["errorCount"], 1)
            self.assertIn("metadata path escapes asset root", catalog["errors"][0]["error"])

    def test_catalog_rejects_non_string_status_and_subject_fields(self):
        cases = [
            ("status", ["approved_for_prototype"], "status must be a string"),
            ("subjectType", ["player"], "subject.subjectType must be a string"),
        ]
        for field, value, expected in cases:
            with self.subTest(field=field), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                self.write_asset(root, "asset-a", "player-1", status="approved_for_prototype")
                metadata_path = root / "inbox" / "asset-a" / "metadata.json"
                data = json.loads(metadata_path.read_text())
                if field == "subjectType":
                    data["subject"]["subjectType"] = value
                else:
                    data[field] = value
                metadata_path.write_text(json.dumps(data))
                catalog = CATALOG.build_catalog(root)
                self.assertEqual(catalog["assetCount"], 0)
                self.assertEqual(catalog["errorCount"], 1)
                self.assertIn(expected, catalog["errors"][0]["error"])
                result = CATALOG.resolve_artwork(catalog, "player-1", "profile-a", "variant-a")
                self.assertEqual(result["state"], "unavailable")


    def test_cli_refuses_to_overwrite_artwork_metadata(self):
        import sys
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1")
            metadata = root / "inbox" / "asset-a" / "metadata.json"
            original = metadata.read_bytes()
            args = ["build_artwork_catalog.py", "--asset-root", str(root), "--output", str(metadata)]
            with patch.object(sys, "argv", args):
                with self.assertRaisesRegex(ValueError, "must not overwrite"):
                    CATALOG.main()
            self.assertEqual(metadata.read_bytes(), original)

    def test_cli_writes_catalog_through_atomic_writer(self):
        import sys
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1")
            output = root / "reports" / "catalog.json"
            args = ["build_artwork_catalog.py", "--asset-root", str(root), "--output", str(output)]
            with patch.object(sys, "argv", args):
                self.assertEqual(CATALOG.main(), 0)
            self.assertEqual(json.loads(output.read_text())["assetCount"], 1)
            self.assertEqual(list(output.parent.glob(".catalog.json.*.tmp")), [])


if __name__ == "__main__":
    unittest.main()
