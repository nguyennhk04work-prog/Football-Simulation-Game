import base64
import hashlib
import tempfile
import unittest
from pathlib import Path

from build_render_evidence_matrix import build, validate


class RenderEvidenceMatrixTests(unittest.TestCase):
    def test_full_family_edition_size_matrix_is_unreviewed(self):
        data = build()
        self.assertEqual(validate(data), [])
        self.assertEqual(len(data["families"]), 18)
        self.assertTrue(
            all(
                item["status"] == "NOT_REVIEWED"
                for row in data["families"]
                for item in row["evidence"]
            )
        )

    def test_reviewed_requires_artifact_hash_and_disposition(self):
        data = build()
        item = data["families"][0]["evidence"][0]
        item["status"] = "REVIEWED"
        self.assertTrue(
            any("SHA-256" in error for error in validate(data))
        )
        self.assertTrue(
            any("evidence path is required" in error for error in validate(data))
        )
        self.assertTrue(
            any("reviewer disposition is required" in error for error in validate(data))
        )

    def test_reviewed_raster_must_exist_and_match_hash(self):
        data = build()
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            raster = root / "render.png"
            raster.write_bytes(base64.b64decode("iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAQAAAC1HAwCAAAAC0lEQVR42mP8/x8AAwMCAO+a6ioAAAAASUVORK5CYII="))
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": "render.png",
                "sha256": hashlib.sha256(raster.read_bytes()).hexdigest(),
                "reviewer_disposition": "PASS_SMALL_SIZE_LEGIBILITY",
            })
            self.assertEqual(validate(data, root), [])

            item["sha256"] = "0" * 64
            self.assertTrue(
                any("does not match manifest" in error for error in validate(data, root))
            )

    def test_reviewed_rejects_non_png_content_even_with_matching_hash(self):
        data = build()
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            raster = root / "fake.png"
            raster.write_bytes(b"this is not a PNG")
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": "fake.png",
                "sha256": hashlib.sha256(raster.read_bytes()).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            errors = validate(data, root)
        self.assertTrue(any("valid PNG signature and IHDR header" in error for error in errors))

    def test_reviewed_rejects_zero_dimension_png_header(self):
        data = build()
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            raster = root / "zero.png"
            png = bytearray(base64.b64decode(
                "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAQAAAC1HAwCAAAAC0lEQVR42mP8/x8AAwMCAO+a6ioAAAAASUVORK5CYII="
            ))
            png[16:20] = bytes(4)
            raster.write_bytes(png)
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": "zero.png",
                "sha256": hashlib.sha256(raster.read_bytes()).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            errors = validate(data, root)
        self.assertTrue(any("width and height must be positive" in error for error in errors))

    def test_rejects_path_traversal_and_missing_render(self):
        data = build()
        item = data["families"][0]["evidence"][0]
        item.update({
            "status": "REVIEWED",
            "render_path": "../outside.png",
            "sha256": "a" * 64,
            "reviewer_disposition": "PASS",
        })
        with tempfile.TemporaryDirectory() as temporary:
            errors = validate(data, Path(temporary))
        self.assertTrue(any("escapes evidence root" in error for error in errors))

        item["render_path"] = "missing.png"
        with tempfile.TemporaryDirectory() as temporary:
            errors = validate(data, Path(temporary))
        self.assertTrue(any("does not exist" in error for error in errors))

    def test_rejected_evidence_also_requires_artifact_and_disposition(self):
        data = build()
        data["families"][0]["evidence"][0]["status"] = "REJECTED"
        self.assertTrue(
            any("evidence path is required" in error for error in validate(data))
        )

    def test_rejects_missing_or_duplicate_size(self):
        data = build()
        data["families"][0]["evidence"].pop()
        self.assertTrue(any("incomplete or duplicate size set" in error for error in validate(data)))

        data = build()
        data["families"][0]["evidence"][-1]["size"] = "portrait"
        self.assertTrue(any("incomplete or duplicate size set" in error for error in validate(data)))


if __name__ == "__main__":
    unittest.main()
