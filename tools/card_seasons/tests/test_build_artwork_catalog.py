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
    def write_asset(self, root, asset_id, subject_id, status="candidate", variant="variant-a", file_exists=True):
        folder = root / "inbox" / asset_id
        folder.mkdir(parents=True)
        if file_exists:
            (folder / "master.jpg").write_bytes(b"image")
        metadata = {"assetId": asset_id, "revision": 1, "assetKind": "player_photo",
                    "subject": {"subjectType": "player", "subjectId": subject_id,
                                "seasonProfileId": "profile-a", "cardVariantId": variant},
                    "status": status, "file": {"path": (folder / "master.jpg").relative_to(root).as_posix()},
                    "presentation": {"renditions": ["thumbnail"]}}
        (folder / "metadata.json").write_text(json.dumps(metadata))

    def test_catalog_indexes_subject_and_variant(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-a", "player-1")
            catalog = CATALOG.build_catalog(root)
            self.assertEqual(catalog["assetCount"], 1)
            self.assertEqual(CATALOG.search_catalog(catalog, subject_id="player-1")[0]["cardVariantId"], "variant-a")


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

    def test_catalog_keeps_legacy_metadata_filename_support(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self.write_asset(root, "asset-legacy", "player-3")
            catalog = CATALOG.build_catalog(root)
            self.assertEqual(catalog["assetCount"], 1)
            self.assertEqual(catalog["assets"][0]["assetId"], "asset-legacy")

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


if __name__ == "__main__":
    unittest.main()
