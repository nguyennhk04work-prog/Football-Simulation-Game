import importlib.util
import tempfile
import unittest
from pathlib import Path

MODULE = Path(__file__).parents[1] / "discover_artwork.py"
SPEC = importlib.util.spec_from_file_location("artwork_discovery", MODULE)
DISCOVERY = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(DISCOVERY)


class ArtworkDiscoveryTests(unittest.TestCase):
    def test_query_contains_subject_moment_and_season(self):
        query = DISCOVERY.build_query("Lionel Messi", "2011 Champions League final", "LEG")
        self.assertIn("Lionel Messi", query)
        self.assertIn("2011 Champions League final", query)
        self.assertIn("LEG", query)

    def test_candidate_score_prefers_subject_and_moment_match(self):
        good = {"title": "Lionel Messi Barcelona 2011 Champions League final", "description": "",
                "width": 1800, "height": 1200}
        weak = {"title": "Football match", "description": "", "width": 400, "height": 300}
        self.assertGreater(DISCOVERY.candidate_score(good, "Lionel Messi", "2011 Champions League final"),
                           DISCOVERY.candidate_score(weak, "Lionel Messi", "2011 Champions League final"))

    def test_discovery_deduplicates_and_stages_as_candidate(self):
        with tempfile.TemporaryDirectory() as tmp:
            def fake_commons(query, limit):
                return [
                    {"provider": "wikimedia_commons", "title": "Lionel Messi 2011", "pageUrl": "https://commons.wikimedia.org/wiki/File:X",
                     "imageUrl": "https://upload.wikimedia.org/x.jpg", "width": 640, "height": 480,
                     "photographer": None, "license": "CC", "description": "Barcelona"},
                    {"provider": "wikimedia_commons", "title": "Duplicate", "pageUrl": "https://commons.wikimedia.org/wiki/File:Y",
                     "imageUrl": "https://upload.wikimedia.org/x.jpg", "width": 640, "height": 480,
                     "photographer": None, "license": "CC", "description": ""},
                ]
            def fake_openverse(query, limit): return []
            def fake_download(url, path):
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(b"fake-image")
                return {"format": "jpeg", "extension": ".jpg", "width": 640, "height": 480,
                        "sha256": "a" * 64, "bytes": 10}
            original = DISCOVERY.download_image
            DISCOVERY.download_image = fake_download
            try:
                report = DISCOVERY.discover("Lionel Messi", "player-messi", "2011", "LEG",
                                            Path(tmp), providers=("commons",),
                                            commons_fn=fake_commons, openverse_fn=fake_openverse)
            finally:
                DISCOVERY.download_image = original
            self.assertEqual(report["found"], 1)
            self.assertEqual(report["staged"][0]["provider"], "wikimedia_commons")
            import json
            metadata = json.loads(Path(report["staged"][0]["metadata"]).read_text())
            self.assertEqual(metadata["status"], "candidate")
            self.assertFalse(metadata["validation"]["sourceIdentityReviewed"])
            self.assertFalse(metadata["validation"]["momentReviewed"])
            schema_path = Path(__file__).parents[3] / "schemas" / "card_seasons" / "artwork_asset.schema.json"
            schema_module = Path(__file__).parents[1] / "validate_artwork_schema.py"
            import importlib.util
            spec = importlib.util.spec_from_file_location("schema_check", schema_module)
            schema_check = importlib.util.module_from_spec(spec)
            spec.loader.exec_module(schema_check)
            self.assertEqual(schema_check.validate_schema(schema_path, Path(report["staged"][0]["metadata"])), [])

    def test_download_refuses_existing_destination_without_overwriting(self):
        class Response:
            headers = {"Content-Type": "image/jpeg"}
            def __enter__(self): return self
            def __exit__(self, *args): return False
            def geturl(self): return "https://upload.wikimedia.org/image.jpg"
            def read(self, size): return b"replacement-bytes"
        with tempfile.TemporaryDirectory() as tmp:
            destination = Path(tmp) / "original.jpg"
            destination.write_bytes(b"human-or-prior-run-bytes")
            with self.assertRaises(FileExistsError):
                DISCOVERY.download_image(
                    "https://upload.wikimedia.org/image.jpg", destination,
                    opener=lambda request, timeout: Response()
                )
            self.assertEqual(destination.read_bytes(), b"human-or-prior-run-bytes")

    def test_exclusive_json_writer_preserves_existing_sidecar(self):
        import json
        with tempfile.TemporaryDirectory() as tmp:
            destination = Path(tmp) / "metadata.json"
            original = b'{"status":"human-reviewed"}'
            destination.write_bytes(original)
            with self.assertRaises(FileExistsError):
                DISCOVERY.write_json_exclusive(destination, {"status": "candidate"})
            self.assertEqual(destination.read_bytes(), original)
            self.assertEqual(list(Path(tmp).glob(".metadata.json.*.tmp")), [])

    def test_candidate_collision_does_not_delete_other_runs_image_or_metadata(self):
        import json
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as tmp:
            def fake_commons(query, limit):
                return [{
                    "provider": "wikimedia_commons", "title": "Lionel Messi 2011",
                    "pageUrl": "https://commons.wikimedia.org/wiki/File:X",
                    "imageUrl": "https://upload.wikimedia.org/collision.jpg",
                    "width": 640, "height": 480, "photographer": None,
                    "license": "CC", "description": "Barcelona"
                }]
            def fake_download(url, path):
                path.parent.mkdir(parents=True, exist_ok=True)
                with path.open("xb") as stream:
                    stream.write(b"this-run-image")
                return {"format": "jpeg", "extension": ".jpg", "width": 640, "height": 480,
                        "sha256": "a" * 64, "bytes": 14}
            def collide(path, payload):
                path.write_bytes(b'{"status":"concurrent-human-review"}')
                raise FileExistsError("concurrent sidecar publication")
            with patch.object(DISCOVERY, "download_image", side_effect=fake_download), \
                 patch.object(DISCOVERY, "write_json_exclusive", side_effect=collide):
                report = DISCOVERY.discover(
                    "Lionel Messi", "player-messi", "2011", "LEG", Path(tmp),
                    providers=("commons",), commons_fn=fake_commons,
                    openverse_fn=lambda q, n: []
                )
            candidate_dir = Path(tmp) / "inbox" / "player-messi"
            metadata_files = list(candidate_dir.glob("*/metadata.json"))
            image_files = list(candidate_dir.glob("*/original.jpg"))
            self.assertEqual(len(metadata_files), 1)
            self.assertEqual(metadata_files[0].read_bytes(), b'{"status":"concurrent-human-review"}')
            self.assertEqual(image_files, [])
            self.assertEqual(len(report["downloadErrors"]), 1)

    def test_non_https_download_url_rejected(self):
        with self.assertRaises(ValueError):
            DISCOVERY.download_image("http://example.com/a.jpg", Path("unused.jpg"))

    def test_untrusted_host_is_rejected_before_network_request(self):
        with self.assertRaisesRegex(ValueError, "not allowlisted"):
            DISCOVERY.download_image("https://example.com/image.jpg", Path("unused.jpg"))

    def test_slug_is_stable_and_safe(self):
        self.assertEqual(DISCOVERY.slug("../Lionel Messi"), "lionel-messi")

    def test_rerun_preserves_existing_reviewed_candidate(self):
        import json
        with tempfile.TemporaryDirectory() as tmp:
            def fake_commons(query, limit):
                return [{
                    "provider": "wikimedia_commons",
                    "title": "Lionel Messi 2011",
                    "pageUrl": "https://commons.wikimedia.org/wiki/File:X",
                    "imageUrl": "https://upload.wikimedia.org/review-preservation.jpg",
                    "width": 640, "height": 480, "photographer": None,
                    "license": "CC", "description": "Barcelona"
                }]
            def fake_download(url, path):
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(b"fake-image")
                return {"format": "jpeg", "extension": ".jpg", "width": 640, "height": 480,
                        "sha256": "a" * 64, "bytes": 10}
            original = DISCOVERY.download_image
            DISCOVERY.download_image = fake_download
            try:
                first = DISCOVERY.discover("Lionel Messi", "player-messi", "2011", "LEG",
                                           Path(tmp), providers=("commons",),
                                           commons_fn=fake_commons, openverse_fn=lambda q, n: [])
                metadata_path = Path(first["staged"][0]["metadata"])
                image_path = Path(first["staged"][0]["path"])
                metadata = json.loads(metadata_path.read_text())
                metadata["status"] = "reviewed"
                metadata["validation"]["sourceIdentityReviewed"] = True
                metadata["validation"]["reviewNotes"] = "Human review record"
                metadata_path.write_text(json.dumps(metadata))
                image_before = (Path(tmp) / image_path).read_bytes()

                second = DISCOVERY.discover("Lionel Messi", "player-messi", "2011", "LEG",
                                            Path(tmp), providers=("commons",),
                                            commons_fn=fake_commons, openverse_fn=lambda q, n: [])
            finally:
                DISCOVERY.download_image = original

            preserved = json.loads(metadata_path.read_text())
            self.assertEqual(second["staged"], [])
            self.assertEqual(len(second["skippedExisting"]), 1)
            self.assertEqual(preserved["status"], "reviewed")
            self.assertTrue(preserved["validation"]["sourceIdentityReviewed"])
            self.assertEqual(preserved["validation"]["reviewNotes"], "Human review record")
            self.assertEqual((Path(tmp) / image_path).read_bytes(), image_before)

    def test_each_discovery_run_keeps_a_separate_report(self):
        with tempfile.TemporaryDirectory() as tmp:
            def fake_commons(query, limit):
                return []
            first = DISCOVERY.discover("Lionel Messi", "player-messi", "2011", "LEG",
                                       Path(tmp), providers=("commons",),
                                       commons_fn=fake_commons, openverse_fn=lambda q, n: [])
            second = DISCOVERY.discover("Lionel Messi", "player-messi", "2011", "LEG",
                                        Path(tmp), providers=("commons",),
                                        commons_fn=fake_commons, openverse_fn=lambda q, n: [])
            first_path = Path(first["reportPath"])
            second_path = Path(second["reportPath"])
            self.assertTrue(first_path.is_file())
            self.assertTrue(second_path.is_file())
            self.assertNotEqual(first_path, second_path)
            self.assertEqual(len(list((Path(tmp) / "inbox" / "player-messi" / "reports").glob("discovery_report_*.json"))), 2)


    def test_discovery_stages_semantically_matching_moment_before_higher_resolution_wrong_moment(self):
        import json
        with tempfile.TemporaryDirectory() as tmp:
            def fake_commons(query, limit):
                return [
                    {"provider": "wikimedia_commons", "title": "Lionel Messi 2010 World Cup final full body celebration",
                     "pageUrl": "https://commons.wikimedia.org/wiki/File:WrongMoment",
                     "imageUrl": "https://upload.wikimedia.org/wrong-moment.jpg",
                     "width": 6000, "height": 4000, "photographer": None,
                     "license": "CC", "description": "stadium lights"},
                    {"provider": "wikimedia_commons", "title": "Lionel Messi 2015 Champions League final match action",
                     "pageUrl": "https://commons.wikimedia.org/wiki/File:CorrectMoment",
                     "imageUrl": "https://upload.wikimedia.org/correct-moment.jpg",
                     "width": 1600, "height": 1000, "photographer": None,
                     "license": "CC", "description": "match action"},
                ]
            def fake_download(url, path):
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(b"fixture-image")
                return {"format": "jpeg", "extension": ".jpg", "width": 1600, "height": 1000,
                        "sha256": "b" * 64, "bytes": 13}
            original = DISCOVERY.download_image
            DISCOVERY.download_image = fake_download
            try:
                report = DISCOVERY.discover(
                    "Lionel Messi", "player-messi", "2015 Champions League final", "LEG",
                    Path(tmp), limit=1, providers=("commons",),
                    commons_fn=fake_commons, openverse_fn=lambda q, n: []
                )
            finally:
                DISCOVERY.download_image = original
            self.assertEqual(len(report["staged"]), 1)
            metadata = json.loads(Path(report["staged"][0]["metadata"]).read_text())
            self.assertIn("2015 Champions League final", metadata["discovery"]["title"])

if __name__ == "__main__":
    unittest.main()
