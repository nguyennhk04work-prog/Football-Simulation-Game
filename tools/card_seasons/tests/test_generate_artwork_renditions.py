import hashlib
import importlib.util
import json
import tempfile
import unittest
from unittest.mock import patch
from pathlib import Path
from PIL import Image

MODULE = Path(__file__).parents[1] / "generate_artwork_renditions.py"
SPEC = importlib.util.spec_from_file_location("renditions", MODULE)
RENDITIONS = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(RENDITIONS)


class ArtworkRenditionTests(unittest.TestCase):
    def make_asset(self, root):
        source_dir = root / "master"
        source_dir.mkdir()
        source = source_dir / "source.png"
        image = Image.new("RGB", (1200, 1800), (42, 87, 129))
        image.save(source)
        metadata = {
            "assetId": "player-test-001",
            "file": {"path": "master/source.png"},
            "composition": {"cropRect": {"x": 0, "y": 0, "width": 1, "height": 1},
                            "focalPoint": {"x": 0.5, "y": 0.4}}
        }
        path = root / "metadata.json"
        path.write_text(json.dumps(metadata))
        return source, path

    def test_generates_three_renditions_and_preserves_master(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            source, metadata = self.make_asset(root)
            before = hashlib.sha256(source.read_bytes()).hexdigest()
            manifest = RENDITIONS.generate(metadata, root)
            self.assertEqual([x["name"] for x in manifest["renditions"]], ["thumbnail", "card", "hero"])
            self.assertEqual(hashlib.sha256(source.read_bytes()).hexdigest(), before)
            self.assertTrue(manifest["sourcePreserved"])
            for item in manifest["renditions"]:
                self.assertTrue((root / "renditions" / item["path"]).is_file())

    def test_manifest_checksum_matches_decoded_source_snapshot_if_master_changes_mid_run(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            source, metadata = self.make_asset(root)
            original_bytes = source.read_bytes()
            original_checksum = hashlib.sha256(original_bytes).hexdigest()
            original_crop = RENDITIONS.crop_to_aspect

            def mutate_source_after_decode(*args, **kwargs):
                result = original_crop(*args, **kwargs)
                Image.new("RGB", (1200, 1800), (200, 10, 30)).save(source)
                return result

            with patch.object(RENDITIONS, "crop_to_aspect", side_effect=mutate_source_after_decode):
                manifest = RENDITIONS.generate(metadata, root)
            self.assertEqual(manifest["sourceChecksumSha256"], original_checksum)
            self.assertNotEqual(hashlib.sha256(source.read_bytes()).hexdigest(), manifest["sourceChecksumSha256"])

    def test_output_is_deterministic_across_independent_output_roots(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, metadata = self.make_asset(root)
            first = RENDITIONS.generate(metadata, root, output_root=root / "renditions-a")
            second = RENDITIONS.generate(metadata, root, output_root=root / "renditions-b")
            hashes1 = [x["checksumSha256"] for x in first["renditions"]]
            hashes2 = [x["checksumSha256"] for x in second["renditions"]]
            self.assertEqual(hashes1, hashes2)

    def test_rejects_path_escape(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, metadata = self.make_asset(root)
            data = json.loads(metadata.read_text())
            data["file"]["path"] = "../outside.png"
            metadata.write_text(json.dumps(data))
            with self.assertRaisesRegex(ValueError, "escapes"):
                RENDITIONS.generate(metadata, root)

    def test_rejects_invalid_crop(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, metadata = self.make_asset(root)
            data = json.loads(metadata.read_text())
            data["composition"]["cropRect"]["width"] = 2
            metadata.write_text(json.dumps(data))
            with self.assertRaisesRegex(ValueError, "cropRect"):
                RENDITIONS.generate(metadata, root)

    def test_revisions_write_to_isolated_output_directories(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, metadata = self.make_asset(root)
            data = json.loads(metadata.read_text())
            data["revision"] = 1
            metadata.write_text(json.dumps(data))
            first = RENDITIONS.generate(metadata, root)
            first_paths = [root / "renditions" / item["path"] for item in first["renditions"]]
            first_hashes = [hashlib.sha256(path.read_bytes()).hexdigest() for path in first_paths]

            data["revision"] = 2
            metadata.write_text(json.dumps(data))
            second = RENDITIONS.generate(metadata, root)
            second_paths = [root / "renditions" / item["path"] for item in second["renditions"]]
            self.assertEqual(first["revision"], 1)
            self.assertEqual(second["revision"], 2)
            self.assertTrue(all("revision-1" in path.parts for path in first_paths))
            self.assertTrue(all("revision-2" in path.parts for path in second_paths))
            self.assertTrue(set(first_paths).isdisjoint(second_paths))
            self.assertEqual(first_hashes, [hashlib.sha256(path.read_bytes()).hexdigest() for path in first_paths])
            self.assertTrue((root / "renditions" / "player-test-001" / "revision-1" / "rendition_manifest.json").is_file())
            self.assertTrue((root / "renditions" / "player-test-001" / "revision-2" / "rendition_manifest.json").is_file())

    def test_failed_generation_does_not_publish_partial_revision(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, metadata = self.make_asset(root)
            original = RENDITIONS.crop_to_aspect
            calls = {"count": 0}

            def fail_after_first(*args, **kwargs):
                calls["count"] += 1
                if calls["count"] == 2:
                    raise RuntimeError("simulated rendition failure")
                return original(*args, **kwargs)

            with patch.object(RENDITIONS, "crop_to_aspect", side_effect=fail_after_first):
                with self.assertRaisesRegex(RuntimeError, "simulated rendition failure"):
                    RENDITIONS.generate(metadata, root)
            asset_output = root / "renditions" / "player-test-001"
            self.assertFalse((asset_output / "revision-1").exists())
            self.assertEqual(list(asset_output.glob(".revision-1.*.tmp")), [])

    def test_rejects_invalid_quality_at_generation_api_boundary(self):
        for quality in (69, 101, True, 92.5):
            with self.subTest(quality=quality), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                _, metadata = self.make_asset(root)
                with self.assertRaisesRegex(ValueError, "quality must be an integer between 70 and 100"):
                    RENDITIONS.generate(metadata, root, quality=quality)

    def test_rejects_invalid_revision(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, metadata = self.make_asset(root)
            data = json.loads(metadata.read_text())
            data["revision"] = True
            metadata.write_text(json.dumps(data))
            with self.assertRaisesRegex(ValueError, "revision"):
                RENDITIONS.generate(metadata, root)


    def test_rerun_refuses_to_overwrite_existing_renditions_and_manifest(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, metadata = self.make_asset(root)
            first = RENDITIONS.generate(metadata, root)
            existing = [root / "renditions" / item["path"] for item in first["renditions"]]
            manifest_path = root / "renditions" / "player-test-001" / "revision-1" / "rendition_manifest.json"
            before = [path.read_bytes() for path in existing]
            manifest_before = manifest_path.read_bytes()
            with self.assertRaisesRegex(FileExistsError, "refusing to overwrite"):
                RENDITIONS.generate(metadata, root)
            self.assertEqual([path.read_bytes() for path in existing], before)
            self.assertEqual(manifest_path.read_bytes(), manifest_before)

    def test_rejects_asset_id_path_traversal(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, metadata = self.make_asset(root)
            data = json.loads(metadata.read_text())
            data["assetId"] = "../outside"
            metadata.write_text(json.dumps(data))
            with self.assertRaisesRegex(ValueError, "safe path component"):
                RENDITIONS.generate(metadata, root)


    def test_rejects_malformed_crop_metadata_types_and_non_finite_values(self):
        cases = [
            (None, "composition must be an object"),
            ({"cropRect": []}, "cropRect must be an object"),
            ({"cropRect": {"x": float("nan"), "y": 0, "width": 1, "height": 1}},
             "cropRect must contain finite numeric"),
            ({"focalPoint": {"x": True, "y": 0.5}}, "focalPoint must contain finite numeric"),
        ]
        for composition, expected in cases:
            with self.subTest(expected=expected), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                _, metadata = self.make_asset(root)
                data = json.loads(metadata.read_text())
                data["composition"] = composition
                metadata.write_text(json.dumps(data))
                with self.assertRaisesRegex(ValueError, expected):
                    RENDITIONS.generate(metadata, root)


if __name__ == "__main__":
    unittest.main()
