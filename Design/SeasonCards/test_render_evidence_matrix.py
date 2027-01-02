import hashlib
import io
import json
import os
import random
import tempfile
import struct
import sys
import zlib
import unittest
from contextlib import redirect_stdout
from unittest.mock import patch
from pathlib import Path

from build_render_evidence_matrix import build, main, validate, _iter_png_idat_ranges, _open_evidence_raster


def png_chunk(kind: bytes, payload: bytes) -> bytes:
    return (
        struct.pack(">I", len(payload))
        + kind
        + payload
        + struct.pack(">I", zlib.crc32(kind + payload) & 0xFFFFFFFF)
    )


def make_png(width: int = 1, height: int = 1, pixel: int = 0) -> bytes:
    header = struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)
    rgba = bytes((pixel & 0xFF, (pixel >> 8) & 0xFF, (pixel * 3) & 0xFF, 255))
    pixels = b"".join(b"\x00" + rgba * width for _ in range(height))
    return (
        b"\x89PNG\r\n\x1a\n"
        + png_chunk(b"IHDR", header)
        + png_chunk(b"IDAT", zlib.compress(pixels))
        + png_chunk(b"IEND", b"")
    )


class RenderEvidenceMatrixTests(unittest.TestCase):
    def test_mmap_validator_streams_large_compressed_image_across_idat_chunks(self):
        data = build()
        width = 256
        height = 256
        pixels = random.Random(7).randbytes(width * height * 4)
        scanlines = b"".join(
            b"\x00" + pixels[row * width * 4:(row + 1) * width * 4]
            for row in range(height)
        )
        compressed = zlib.compress(scanlines, level=1)
        self.assertGreater(len(compressed), 64 * 1024)
        header = struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)
        idat_chunks = b"".join(
            png_chunk(b"IDAT", compressed[offset:offset + 32 * 1024])
            for offset in range(0, len(compressed), 32 * 1024)
        )
        png = (
            b"\x89PNG\r\n\x1a\n"
            + png_chunk(b"IHDR", header)
            + idat_chunks
            + png_chunk(b"IEND", b"")
        )
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            raster = root / "multi-idat-large.png"
            raster.write_bytes(png)
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": raster.name,
                "sha256": hashlib.sha256(png).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            self.assertEqual(validate(data, root), [])


    def test_many_small_idat_chunks_stream_without_retained_range_list(self):
        data = build()
        width = 2048
        scanlines = b"\x00" + random.Random(19).randbytes(width * 4)
        compressed = zlib.compress(scanlines, level=1)
        self.assertGreater(len(compressed), 4096)
        header = struct.pack(">IIBBBBB", width, 1, 8, 6, 0, 0, 0)
        idat_chunks = b"".join(
            png_chunk(b"IDAT", bytes((value,))) for value in compressed
        )
        png = (
            b"\x89PNG\r\n\x1a\n"
            + png_chunk(b"IHDR", header)
            + idat_chunks
            + png_chunk(b"IEND", b"")
        )
        self.assertEqual(
            sum(1 for _ in _iter_png_idat_ranges(png)), len(compressed)
        )
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            raster = root / "many-small-idat.png"
            raster.write_bytes(png)
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": raster.name,
                "sha256": hashlib.sha256(png).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            self.assertEqual(validate(data, root), [])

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

    def test_rejects_boolean_schema_version(self):
        data = build()
        data["schema_version"] = True
        self.assertTrue(any(
            "unsupported schema version" in error for error in validate(data)
        ))

    def test_rejects_malformed_json_shapes_without_raising(self):
        self.assertEqual(validate([]), ["manifest root must be an object"])

        data = build()
        data["families"][0]["evidence"][0]["status"] = ["REVIEWED"]
        self.assertTrue(any("invalid status" in error for error in validate(data)))

        data = build()
        data["families"][0]["family"] = ["SEASON_CORE"]
        self.assertTrue(any("family and edition must be strings" in error
                            for error in validate(data)))

        data = build()
        data["families"][0]["evidence"][0]["size"] = ["portrait"]
        self.assertTrue(any("incomplete or duplicate size set" in error
                            for error in validate(data)))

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
            raster.write_bytes(make_png())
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
        self.assertTrue(any("invalid PNG signature" in error for error in errors))

    def test_reviewed_rejects_zero_dimension_png_header(self):
        data = build()
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            raster = root / "zero.png"
            raster.write_bytes(make_png(width=0, height=1))
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": "zero.png",
                "sha256": hashlib.sha256(raster.read_bytes()).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            errors = validate(data, root)
        self.assertTrue(any("width and height must be positive" in error for error in errors))


    def test_reviewed_rejects_png_chunk_crc_corruption(self):
        data = build()
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            png = bytearray(make_png())
            png[29] ^= 0x01
            raster = root / "corrupt.png"
            raster.write_bytes(png)
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": "corrupt.png",
                "sha256": hashlib.sha256(raster.read_bytes()).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            errors = validate(data, root)
        self.assertTrue(any("chunk CRC mismatch" in error for error in errors))

    def test_reviewed_rejects_truncated_png_chunk(self):
        data = build()
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            raster = root / "truncated.png"
            raster.write_bytes(make_png()[:-7])
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": "truncated.png",
                "sha256": hashlib.sha256(raster.read_bytes()).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            errors = validate(data, root)
        self.assertTrue(any("truncated PNG chunk" in error for error in errors))

    def test_interlaced_png_scanlines_validate_adam7_filter_and_size(self):
        data = build()
        header = struct.pack(">IIBBBBB", 1, 1, 8, 6, 0, 0, 1)
        pixel = bytes((10, 20, 30, 255))
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            invalid_filter = root / "invalid-filter.png"
            invalid_filter.write_bytes(
                b"\x89PNG\r\n\x1a\n"
                + png_chunk(b"IHDR", header)
                + png_chunk(b"IDAT", zlib.compress(b"\x05" + pixel))
                + png_chunk(b"IEND", b"")
            )
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": invalid_filter.name,
                "sha256": hashlib.sha256(invalid_filter.read_bytes()).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            errors = validate(data, root)
            self.assertTrue(any("filter method is invalid" in error for error in errors))

            truncated = root / "truncated-pass.png"
            truncated.write_bytes(
                b"\x89PNG\r\n\x1a\n"
                + png_chunk(b"IHDR", header)
                + png_chunk(b"IDAT", zlib.compress(b"\x00"))
                + png_chunk(b"IEND", b"")
            )
            item["render_path"] = truncated.name
            item["sha256"] = hashlib.sha256(truncated.read_bytes()).hexdigest()
            errors = validate(data, root)
            self.assertTrue(any("scanline size does not match" in error for error in errors))

    def test_rejects_png_chunk_with_reserved_bit_set(self):
        data = build()
        header = struct.pack(">IIBBBBB", 1, 1, 8, 6, 0, 0, 0)
        pixels = b"\x00" + bytes((10, 20, 30, 255))
        png = (
            b"\x89PNG\r\n\x1a\n"
            + png_chunk(b"IHDR", header)
            + png_chunk(b"texT", b"reserved-bit-invalid")
            + png_chunk(b"IDAT", zlib.compress(pixels))
            + png_chunk(b"IEND", b"")
        )
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            raster = root / "reserved-bit.png"
            raster.write_bytes(png)
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": raster.name,
                "sha256": hashlib.sha256(png).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            errors = validate(data, root)
        self.assertTrue(any("reserved bit must be zero" in error for error in errors))

    def test_rejects_trailing_bytes_after_png_idat_zlib_stream(self):
        data = build()
        header = struct.pack(">IIBBBBB", 1, 1, 8, 6, 0, 0, 0)
        pixels = b"\x00" + bytes((10, 20, 30, 255))
        png = (
            b"\x89PNG\r\n\x1a\n"
            + png_chunk(b"IHDR", header)
            + png_chunk(b"IDAT", zlib.compress(pixels) + b"trailing")
            + png_chunk(b"IEND", b"")
        )
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            raster = root / "trailing.png"
            raster.write_bytes(png)
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": raster.name,
                "sha256": hashlib.sha256(png).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            errors = validate(data, root)
        self.assertTrue(any("trailing or incomplete compressed data" in error
                            for error in errors))

    def test_indexed_png_palette_cannot_exceed_bit_depth_capacity(self):
        data = build()
        header = struct.pack(">IIBBBBB", 1, 1, 1, 3, 0, 0, 0)
        palette = bytes((255, 0, 0, 0, 255, 0, 0, 0, 255))
        png = (
            b"\x89PNG\r\n\x1a\n"
            + png_chunk(b"IHDR", header)
            + png_chunk(b"PLTE", palette)
            + png_chunk(b"IDAT", zlib.compress(b"\x00\x00"))
            + png_chunk(b"IEND", b"")
        )
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            raster = root / "palette-overflow.png"
            raster.write_bytes(png)
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": raster.name,
                "sha256": hashlib.sha256(png).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            errors = validate(data, root)
        self.assertTrue(any("palette has more entries than bit depth permits" in error
                            for error in errors))

    def test_png_decompression_uses_bounded_output_chunks(self):
        data = build()
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            header = struct.pack(">IIBBBBB", 1, 1, 8, 6, 0, 0, 0)
            oversized_scanlines = zlib.compress(b"\x00" + (b"\x00" * (8 * 1024 * 1024)))
            raster = root / "oversized-scanlines.png"
            raster.write_bytes(
                b"\x89PNG\r\n\x1a\n"
                + png_chunk(b"IHDR", header)
                + png_chunk(b"IDAT", oversized_scanlines)
                + png_chunk(b"IEND", b"")
            )
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": raster.name,
                "sha256": hashlib.sha256(raster.read_bytes()).hexdigest(),
                "reviewer_disposition": "PASS",
            })

            real_factory = zlib.decompressobj
            requested_limits = []

            class TrackingDecompressor:
                def __init__(self):
                    self.inner = real_factory()

                def decompress(self, payload, max_length=0):
                    requested_limits.append(max_length)
                    return self.inner.decompress(payload, max_length)

                def flush(self):
                    return self.inner.flush()

                def __getattr__(self, name):
                    return getattr(self.inner, name)

            with patch(
                "build_render_evidence_matrix.zlib.decompressobj",
                side_effect=TrackingDecompressor,
            ):
                errors = validate(data, root)

        self.assertTrue(any(
            "scanline size or filter method is invalid" in error for error in errors
        ))
        self.assertTrue(requested_limits)
        self.assertTrue(all(0 < limit <= 64 * 1024 for limit in requested_limits))

    def test_mmap_value_error_is_reported_as_unreadable_evidence(self):
        data = build()
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            raster = root / "render.png"
            raster.write_bytes(make_png())
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": raster.name,
                "sha256": hashlib.sha256(raster.read_bytes()).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            with patch(
                "build_render_evidence_matrix.mmap.mmap",
                side_effect=ValueError("cannot mmap an empty or concurrently truncated file"),
            ):
                errors = validate(data, root)

        self.assertTrue(any(
            "referenced raster evidence cannot be read" in error for error in errors
        ))

    def test_reviewed_rejects_invalid_compressed_image_stream(self):
        data = build()
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            header = struct.pack(">IIBBBBB", 1, 1, 8, 6, 0, 0, 0)
            raster = root / "bad-stream.png"
            raster.write_bytes(
                b"\x89PNG\r\n\x1a\n"
                + png_chunk(b"IHDR", header)
                + png_chunk(b"IDAT", b"not-zlib")
                + png_chunk(b"IEND", b"")
            )
            item = data["families"][0]["evidence"][0]
            item.update({
                "status": "REVIEWED",
                "render_path": "bad-stream.png",
                "sha256": hashlib.sha256(raster.read_bytes()).hexdigest(),
                "reviewer_disposition": "PASS",
            })
            errors = validate(data, root)
        self.assertTrue(any("not valid zlib-compressed data" in error for error in errors))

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


    def test_cli_complete_gate_reads_existing_review_matrix_without_overwriting(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            data = build()
            index = 0
            for row in data["families"]:
                for item in row["evidence"]:
                    raster = root / f"render-{index}.png"
                    raster.write_bytes(make_png(pixel=index))
                    item.update({
                        "status": "REVIEWED",
                        "render_path": raster.name,
                        "sha256": hashlib.sha256(raster.read_bytes()).hexdigest(),
                        "reviewer_disposition": "PASS",
                    })
                    index += 1
            self.assertEqual(index, 72)
            manifest = root / "matrix.json"
            manifest.write_text(json.dumps(data), encoding="utf-8")

            output = io.StringIO()
            with patch("sys.argv", ["build_render_evidence_matrix.py",
                                    str(manifest), "--require-complete"]), redirect_stdout(output):
                main()

            self.assertIn("complete evidence gate passed", output.getvalue())
            persisted = json.loads(manifest.read_text(encoding="utf-8"))
            self.assertTrue(all(
                item["status"] == "REVIEWED"
                for row in persisted["families"]
                for item in row["evidence"]
            ))

    def test_complete_gate_rejects_unreviewed_matrix(self):
        errors = validate(build(), require_complete=True)
        self.assertTrue(any("requires 72 reviewed/rejected slots, got 0" in error
                            for error in errors))

    def test_complete_gate_handles_unhashable_malformed_status(self):
        data = build()
        data["families"][0]["evidence"][0]["status"] = ["REVIEWED"]
        errors = validate(data, require_complete=True)
        self.assertTrue(any("invalid status" in error for error in errors))
        self.assertTrue(any("complete render evidence is required" in error
                            for error in errors))

    def test_complete_gate_rejects_reused_render_artifacts(self):
        data = build()
        for row in data["families"]:
            for item in row["evidence"]:
                item.update({
                    "status": "REVIEWED",
                    "render_path": "same.png",
                    "sha256": "a" * 64,
                    "reviewer_disposition": "PASS",
                })
        errors = validate(data, require_complete=True)
        self.assertTrue(any("render path is reused" in error for error in errors))
        self.assertTrue(any("raster digest is reused" in error for error in errors))


    @unittest.skipUnless(os.name == "posix" and hasattr(os, "O_NOFOLLOW"),
                         "descriptor-relative no-follow opens require POSIX")
    def test_evidence_open_rejects_symlinked_parent_component(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            outside = root / "outside"
            outside.mkdir()
            (outside / "player.png").write_bytes(make_png())
            (root / "linked").symlink_to(outside, target_is_directory=True)
            with self.assertRaises(OSError):
                with _open_evidence_raster(root, "linked/player.png"):
                    self.fail("symlinked evidence path must not be opened")

    @unittest.skipUnless(os.name == "posix" and hasattr(os, "O_NOFOLLOW"),
                         "descriptor-relative no-follow opens require POSIX")
    def test_parent_replacement_after_open_cannot_redirect_evidence_file(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            photos = root / "photos"
            photos.mkdir()
            original = make_png(pixel=11)
            (photos / "player.png").write_bytes(original)
            attacker = root / "attacker"
            attacker.mkdir()
            (attacker / "player.png").write_bytes(make_png(pixel=99))

            real_open = os.open
            swapped = False

            def replace_parent_after_handle_open(path, flags, mode=0o777, *, dir_fd=None):
                nonlocal swapped
                descriptor = real_open(path, flags, mode, dir_fd=dir_fd)
                if path == "photos" and dir_fd is not None and not swapped:
                    photos.rename(root / "photos-original")
                    photos.symlink_to(attacker, target_is_directory=True)
                    swapped = True
                return descriptor

            with patch("build_render_evidence_matrix.os.open",
                       side_effect=replace_parent_after_handle_open) as patched_open:
                # Keep the mocked function advertised as dir_fd-capable so the
                # test exercises the native descriptor-relative branch.
                with patch("build_render_evidence_matrix.os.supports_dir_fd",
                           set(os.supports_dir_fd) | {patched_open}):
                    with _open_evidence_raster(root, "photos/player.png") as stream:
                        observed = stream.read()

            self.assertTrue(swapped)
            self.assertEqual(observed, original,
                             "the opened parent directory handle must anchor final file lookup")


if __name__ == "__main__":
    unittest.main()
