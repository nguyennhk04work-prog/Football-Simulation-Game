import importlib.util
import json
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

MODULE = Path(__file__).resolve().parents[1] / "run_artwork_pipeline.py"
SPEC = importlib.util.spec_from_file_location("pipeline", MODULE)
PIPE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(PIPE)

class PipelineTests(unittest.TestCase):
    def test_validate_targets_rejects_duplicate_identity(self):
        targets = [
            {"subjectName":"Player A","subjectId":"p1","moment":"Final"},
            {"subjectName":"Player A","subjectId":"p1","moment":"League"}
        ]
        with self.assertRaisesRegex(ValueError, "duplicate target"):
            PIPE.validate_targets(targets)

    def test_validate_targets_rejects_invalid_subject_type(self):
        with self.assertRaisesRegex(ValueError, "subjectType"):
            PIPE.validate_targets([{"subjectName":"X","subjectId":"x","moment":"Y","subjectType":"club"}])

    def test_pipeline_preserves_mapping_and_never_approves(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            staged_dir = root/"inbox"/"player-a"/"candidate"
            staged_dir.mkdir(parents=True)
            metadata_path = staged_dir/"metadata.json"
            metadata_path.write_text(json.dumps({
                "assetId":"p1-001","assetKind":"player_photo",
                "subject":{"subjectType":"player","subjectId":"p1","seasonProfileId":None,"cardVariantId":None},
                "status":"candidate"
            }), encoding="utf-8")
            def fake_discover(name, sid, moment, season, asset_root, limit, providers, profile, variant):
                return {"found":1,"hardRejected":0,"staged":[{"assetId":"p1-001","metadata":str(metadata_path)}],
                        "providerErrors":[],"downloadErrors":[]}
            def fake_contact(root, output):
                output.parent.mkdir(parents=True,exist_ok=True)
                output.write_text("mock")
                return {"candidateCount":1,"image":str(output),"autoApproved":0}
            def fake_catalog(root):
                return {"assetCount":1,"errorCount":0,"assets":[]}
            report=PIPE.run_pipeline(
                [{"subjectName":"Player A","subjectId":"player-a","moment":"Final",
                  "subjectType":"manager","seasonProfileId":"msp-1","cardVariantId":"cv-1"}],
                root,providers=("commons",),discover_fn=fake_discover,
                contact_sheet_fn=fake_contact,catalog_fn=fake_catalog
            )
            metadata=json.loads(metadata_path.read_text(encoding="utf-8"))
            self.assertEqual(metadata["assetKind"],"manager_photo")
            self.assertEqual(metadata["subject"]["subjectType"],"manager")
            self.assertEqual(metadata["subject"]["seasonProfileId"],"msp-1")
            self.assertEqual(metadata["subject"]["cardVariantId"],"cv-1")
            self.assertFalse(report["approvalGranted"])
            self.assertFalse(report["finalArtworkProduced"])
            self.assertTrue(report["humanReviewRequired"])
            self.assertTrue((root/"pipeline_report.json").is_file())

    def test_pipeline_rejects_metadata_path_escape(self):
        with TemporaryDirectory() as temp:
            root=Path(temp)
            def fake_discover(*args,**kwargs):
                return {"staged":[{"metadata":str(root.parent/"outside.json")}],"found":1}
            with self.assertRaisesRegex(ValueError,"escapes"):
                PIPE.run_pipeline([{"subjectName":"A","subjectId":"a","moment":"B"}],root,
                                  providers=("commons",),discover_fn=fake_discover,
                                  contact_sheet_fn=lambda *a:{},catalog_fn=lambda *a:{"assetCount":0,"errorCount":0})
if __name__ == "__main__":
    unittest.main()
