import hashlib
import importlib.util
import os
import subprocess
import tempfile
from types import SimpleNamespace
import unittest
from pathlib import Path
from unittest import mock

from PIL import Image

MODULE = Path(__file__).parents[1] / "verify_artwork_benchmark_assets.py"
SPEC = importlib.util.spec_from_file_location("verify_artwork_benchmark_assets", MODULE)
VERIFIER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(VERIFIER)


class ArtworkBenchmarkAssetTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name) / "assets"
        self.root.mkdir()
        self.image_path = self.root / "photos" / "player.png"
        self.image_path.parent.mkdir()
        Image.new("RGB", (19, 13), (20, 40, 60)).save(self.image_path, format="PNG")
        self.image_bytes = self.image_path.read_bytes()
        self.digest = hashlib.sha256(self.image_bytes).hexdigest()

    def sample(self, **overrides):
        result = {
            "candidateId": "candidate-001",
            "queryId": "query-001",
            "sourceImagePath": "photos/player.png",
            "sourceImageSha256": self.digest,
            "sourcePageUrl": "https://example.org/photo",
            "sourceLicense": "Review required; source label only",
            "subjectMatch": True,
            "momentMatch": True,
            "rankerHardReject": False,
            "rankerScore": 0.8,
            "rankerRank": 1,
            "independentReviewerCount": 2,
            "reviewerIds": ["reviewer-a", "reviewer-b"],
            "adjudicatorId": "adjudicator-c",
            "reviews": [
                {"reviewerId": "reviewer-a", "subjectMatch": True, "momentMatch": True,
                 "maskEdgeDefectSeverity": "not_applicable", "reviewSeconds": 10.0},
                {"reviewerId": "reviewer-b", "subjectMatch": True, "momentMatch": True,
                 "maskEdgeDefectSeverity": "not_applicable", "reviewSeconds": 12.0},
            ],
            "adjudication": {
                "adjudicatorId": "adjudicator-c", "subjectMatch": True,
                "momentMatch": True, "maskEdgeDefectSeverity": "not_applicable",
                "rationale": "Independent reviewers agree on the subject and match moment."
            },
            "adjudicated": True,
            "reviewSeconds": 11.0,
            "compositionMode": "contextual_group",
            "maskEdgeDefectSeverity": "not_applicable",
        }
        result.update(overrides)
        return result

    def dataset(self, samples=None):
        return {
            "schemaVersion": 1,
            "datasetId": "pilot",
            "annotationPolicyVersion": "1.0.0",
            "samples": [self.sample()] if samples is None else samples,
        }

    def test_verifies_hash_and_fully_decodes_image(self):
        result = VERIFIER.verify_sample_asset(self.root, self.sample())
        self.assertEqual(result["sourceImageSha256"], self.digest)
        self.assertEqual(result["format"], "PNG")
        self.assertEqual((result["width"], result["height"]), (19, 13))
        self.assertEqual(result["byteCount"], len(self.image_bytes))

    def test_rejects_hash_mismatch(self):
        with self.assertRaisesRegex(ValueError, "SHA-256 mismatch"):
            VERIFIER.verify_sample_asset(self.root, self.sample(sourceImageSha256="0" * 64))

    def test_rejects_missing_asset(self):
        with self.assertRaisesRegex(ValueError, "does not exist"):
            VERIFIER.verify_sample_asset(self.root, self.sample(sourceImagePath="missing.png"))

    def test_rejects_parent_traversal_and_absolute_paths(self):
        for path in ("../outside.png", "/tmp/outside.png"):
            with self.subTest(path=path), self.assertRaisesRegex(ValueError, "must not be absolute"):
                VERIFIER.verify_sample_asset(self.root, self.sample(sourceImagePath=path))

    def test_rejects_single_backslash_path_separator(self):
        with self.assertRaisesRegex(ValueError, "portable POSIX separators"):
            VERIFIER.verify_sample_asset(
                self.root, self.sample(sourceImagePath="folder\\player.png")
            )

    def test_rejects_noncanonical_posix_path_components(self):
        for path in ("photos//player.png", "photos/./player.png",
                     "./photos/player.png", "photos/player.png/"):
            with self.subTest(path=path), self.assertRaisesRegex(
                ValueError, "canonical POSIX path components"
            ):
                VERIFIER.verify_sample_asset(
                    self.root, self.sample(sourceImagePath=path)
                )

    def test_rejects_windows_junction_metadata_in_fallback_path(self):
        class JunctionPath:
            def is_junction(self):
                return True

        metadata = SimpleNamespace(st_mode=0)
        self.assertTrue(VERIFIER._is_reparse_point(JunctionPath(), metadata))

        metadata = SimpleNamespace(st_mode=0, st_file_attributes=0x400)
        with mock.patch.object(
            VERIFIER.stat, "FILE_ATTRIBUTE_REPARSE_POINT", 0x400, create=True
        ):
            self.assertTrue(VERIFIER._is_reparse_point(Path("junction"), metadata))

    def test_fallback_path_rejects_junction_components(self):
        if os.name == "nt":
            self.skipTest("Windows uses native handle-relative traversal")
        linked = self.root / "linked"
        linked.mkdir()
        (linked / "player.png").write_bytes(self.image_bytes)

        with mock.patch.object(VERIFIER, "DESCRIPTOR_RELATIVE_OPEN", False), \
             mock.patch.object(
                 Path, "is_junction",
                 new=lambda path: path.name == "linked",
                 create=True,
             ):
            with self.assertRaisesRegex(ValueError, "symbolic links or junctions"):
                VERIFIER.verify_sample_asset(
                    self.root, self.sample(sourceImagePath="linked/player.png")
                )

    def test_rejects_real_windows_junction_component(self):
        if os.name != "nt":
            self.skipTest("real junction integration requires Windows")
        if not hasattr(Path, "is_junction"):
            self.skipTest("Path.is_junction requires Python 3.12+")

        target = self.root / "real-target"
        target.mkdir()
        (target / "player.png").write_bytes(self.image_bytes)
        junction = self.root / "linked-junction"
        completed = subprocess.run(
            ["cmd.exe", "/c", "mklink", "/J", str(junction), str(target)],
            check=False,
            capture_output=True,
            text=True,
        )
        if completed.returncode != 0:
            self.fail(
                "could not create a real Windows junction for the security test: "
                f"{completed.stdout} {completed.stderr}"
            )
        self.assertTrue(junction.is_junction())

        # Exercise the native Windows handle-relative traversal path.
        with mock.patch.object(VERIFIER, "DESCRIPTOR_RELATIVE_OPEN", False):
            with self.assertRaisesRegex(ValueError, "symbolic links or junctions"):
                VERIFIER.verify_sample_asset(
                    self.root, self.sample(sourceImagePath="linked-junction/player.png")
                )

    def test_windows_parent_swap_cannot_redirect_handle_relative_open(self):
        if os.name != "nt":
            self.skipTest("native Windows handle-relative traversal requires Windows")
        if not hasattr(Path, "is_junction"):
            self.skipTest("Path.is_junction requires Python 3.12+")

        original_directory = self.root / "photos"
        moved_directory = self.root / "photos-original"
        attacker_directory = self.root / "attacker"
        attacker_directory.mkdir()
        Image.new("RGB", (19, 13), (200, 10, 10)).save(
            attacker_directory / "player.png", format="PNG"
        )

        real_open_component = VERIFIER._windows_open_relative_component
        swapped = False

        def swap_after_open(parent_handle, name, directory):
            nonlocal swapped
            handle = real_open_component(parent_handle, name, directory)
            if name == "photos" and directory and not swapped:
                original_directory.rename(moved_directory)
                completed = subprocess.run(
                    ["cmd.exe", "/c", "mklink", "/J",
                     str(original_directory), str(attacker_directory)],
                    check=False, capture_output=True, text=True,
                )
                if completed.returncode != 0:
                    raise AssertionError(
                        "could not install replacement junction during race test: "
                        f"{completed.stdout} {completed.stderr}"
                    )
                swapped = True
            return handle

        with mock.patch.object(
            VERIFIER, "_windows_open_relative_component",
            side_effect=swap_after_open,
        ):
            result = VERIFIER.verify_sample_asset(self.root, self.sample())

        self.assertTrue(swapped)
        self.assertEqual(
            result["sourceImageSha256"], self.digest,
            "the opened directory handle must not be redirected by a path replacement",
        )

    def test_rejects_symlink_in_any_path_component(self):
        target = self.root / "real"
        target.mkdir()
        (target / "player.png").write_bytes(self.image_bytes)
        link = self.root / "linked"
        try:
            link.symlink_to(target, target_is_directory=True)
        except (OSError, NotImplementedError):
            self.skipTest("symlinks are not available on this platform")
        with self.assertRaisesRegex(ValueError, "symbolic links"):
            VERIFIER.verify_sample_asset(
                self.root, self.sample(sourceImagePath="linked/player.png")
            )

    def test_parent_directory_swap_cannot_redirect_opened_asset(self):
        if not VERIFIER.DESCRIPTOR_RELATIVE_OPEN:
            self.skipTest("descriptor-relative no-follow opens are unavailable")

        original_directory = self.root / "photos"
        moved_directory = self.root / "photos-original"
        attacker_directory = self.root / "attacker"
        attacker_directory.mkdir()
        Image.new("RGB", (19, 13), (200, 10, 10)).save(
            attacker_directory / "player.png", format="PNG"
        )
        real_open = os.open
        swapped = False

        def swap_after_directory_open(path, flags, *args, **kwargs):
            nonlocal swapped
            descriptor = real_open(path, flags, *args, **kwargs)
            if path == "photos" and kwargs.get("dir_fd") is not None and not swapped:
                original_directory.rename(moved_directory)
                original_directory.symlink_to(
                    attacker_directory, target_is_directory=True
                )
                swapped = True
            return descriptor

        with mock.patch.object(
            VERIFIER.os, "open", side_effect=swap_after_directory_open
        ):
            result = VERIFIER.verify_sample_asset(self.root, self.sample())

        self.assertTrue(swapped)
        self.assertEqual(result["sourceImageSha256"], self.digest)
        self.assertEqual(result["byteCount"], len(self.image_bytes))

    def test_rejects_corrupt_image_even_when_hash_matches(self):
        corrupt = self.root / "corrupt.png"
        corrupt.write_bytes(b"not an image")
        sample = self.sample(
            sourceImagePath="corrupt.png",
            sourceImageSha256=hashlib.sha256(corrupt.read_bytes()).hexdigest(),
        )
        with self.assertRaisesRegex(ValueError, "cannot be fully decoded"):
            VERIFIER.verify_sample_asset(self.root, sample)

    def test_rejects_pillow_decompression_bomb_warning_and_error(self):
        # Use Pillow's own configured safety threshold; no project-specific
        # image-dimension limit is invented by the benchmark verifier.
        # 150 triggers the warning path; 100 triggers Pillow's hard error path.
        for threshold in (150, 100):
            with self.subTest(max_image_pixels=threshold):
                with mock.patch.object(Image, "MAX_IMAGE_PIXELS", threshold):
                    with self.assertRaisesRegex(
                        ValueError, "cannot be fully decoded safely"
                    ):
                        VERIFIER.verify_sample_asset(self.root, self.sample())

    def test_rejects_unsupported_image_format(self):
        gif = self.root / "animated.gif"
        Image.new("RGB", (2, 2)).save(gif, format="GIF")
        sample = self.sample(
            sourceImagePath="animated.gif",
            sourceImageSha256=hashlib.sha256(gif.read_bytes()).hexdigest(),
        )
        with self.assertRaisesRegex(ValueError, "unsupported source image format"):
            VERIFIER.verify_sample_asset(self.root, sample)

    def test_dataset_report_fails_closed_if_any_asset_is_invalid(self):
        data = self.dataset([
            self.sample(),
            self.sample(candidateId="bad", queryId="query-002", rankerRank=1,
                        sourceImagePath="absent.png"),
        ])
        with self.assertRaisesRegex(ValueError, "asset verification failed"):
            VERIFIER.verify_dataset_assets(data, self.root)

    def test_dataset_report_counts_verified_assets(self):
        report = VERIFIER.verify_dataset_assets(self.dataset(), self.root)
        self.assertEqual(report["verifiedAssetCount"], 1)
        self.assertEqual(report["totalBytes"], len(self.image_bytes))
        self.assertIn("not human adjudication", report["limitations"][2])

    def test_dataset_asset_gate_requires_complete_adjudicated_review_metadata(self):
        data = self.dataset()
        data["samples"][0]["adjudicated"] = False
        with self.assertRaisesRegex(ValueError, "metadata/review validation failed"):
            VERIFIER.verify_dataset_assets(data, self.root)

    def test_dataset_asset_gate_rejects_reviewer_register_mismatch(self):
        data = self.dataset()
        data["samples"][0]["reviewerIds"] = ["reviewer-a", "reviewer-c"]
        with self.assertRaisesRegex(ValueError, "reviewerIds must match"):
            VERIFIER.verify_dataset_assets(data, self.root)

    def test_rejects_non_object_sample_without_attribute_error(self):
        with self.assertRaisesRegex(ValueError, "sample must be an object"):
            VERIFIER.verify_sample_asset(self.root, ["not", "a", "sample"])

    def test_rejects_noncanonical_sha256_values(self):
        invalid_hashes = ["A" * 64, "g" * 64, "0" * 63, True]
        for value in invalid_hashes:
            with self.subTest(value=repr(value)):
                with self.assertRaisesRegex(ValueError, "64 lowercase hexadecimal"):
                    VERIFIER.verify_sample_asset(
                        self.root, self.sample(sourceImageSha256=value)
                    )


if __name__ == "__main__":
    unittest.main()
