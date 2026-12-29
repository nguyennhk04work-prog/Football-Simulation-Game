import importlib.util
import json
import tempfile
import unittest
from pathlib import Path
from PIL import Image
from jsonschema import Draft202012Validator, FormatChecker

MODULE=Path(__file__).parents[1]/"write_artwork_sidecar.py"
SPEC=importlib.util.spec_from_file_location("write_artwork_sidecar",MODULE)
TOOL=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(TOOL)

class SidecarTests(unittest.TestCase):
    def test_generates_candidate_metadata_without_approval(self):
        with tempfile.TemporaryDirectory() as td:
            root=Path(td);Image.new("RGBA",(32,48),(10,20,30,255)).save(root/"player.png")
            import sys
            from unittest.mock import patch
            args=["tool","--asset-root",str(root),"--image","player.png","--asset-id","player-season-a",
                  "--subject-type","player","--subject-id","player-001","--mode","isolated_cutout"]
            with patch.object(sys,"argv",args): self.assertEqual(TOOL.main(),0)
            data=json.loads((root/"player.png.metadata.json").read_text())
            self.assertEqual(data["status"],"candidate")
            self.assertFalse(data["validation"]["visualQaPassed"])
            self.assertEqual(data["composition"]["mode"],"isolated_cutout")
            self.assertEqual(data["file"]["width"],32)


    def test_sidecar_conforms_to_project_json_schema_for_both_modes(self):
        schema_path=Path(__file__).parents[3]/"schemas/card_seasons/artwork_asset.schema.json"
        schema=json.loads(schema_path.read_text(encoding="utf-8"))
        validator=Draft202012Validator(schema,format_checker=FormatChecker())
        for mode in ("isolated_cutout","contextual_group"):
            with self.subTest(mode=mode), tempfile.TemporaryDirectory() as td:
                root=Path(td);Image.new("RGBA",(48,72),(20,30,40,255)).save(root/"asset.png")
                import sys
                from unittest.mock import patch
                args=["tool","--asset-root",str(root),"--image","asset.png","--asset-id","asset-"+mode,
                      "--subject-type","player","--subject-id","player-001","--mode",mode]
                with patch.object(sys,"argv",args): self.assertEqual(TOOL.main(),0)
                metadata=json.loads((root/"asset.png.metadata.json").read_text(encoding="utf-8"))
                errors=list(validator.iter_errors(metadata))
                self.assertEqual(errors,[])
                self.assertEqual(metadata["status"],"candidate")
                self.assertFalse(metadata["validation"]["visualQaPassed"])


    def test_preserves_optional_season_and_variant_mapping_and_revision(self):
        with tempfile.TemporaryDirectory() as td:
            root=Path(td);Image.new("RGB",(32,48),(10,20,30)).save(root/"player.png")
            import sys
            from unittest.mock import patch
            args=["tool","--asset-root",str(root),"--image","player.png","--asset-id","player-season-a",
                  "--revision","3","--season-profile-id","profile-2026","--card-variant-id","variant-2026",
                  "--subject-type","player","--subject-id","player-001"]
            with patch.object(sys,"argv",args): self.assertEqual(TOOL.main(),0)
            data=json.loads((root/"player.png.metadata.json").read_text())
            self.assertEqual(data["revision"],3)
            self.assertEqual(data["subject"]["seasonProfileId"],"profile-2026")
            self.assertEqual(data["subject"]["cardVariantId"],"variant-2026")

    def test_refuses_to_overwrite_existing_sidecar(self):
        with tempfile.TemporaryDirectory() as td:
            root=Path(td);Image.new("RGB",(32,48),(10,20,30)).save(root/"player.png")
            sidecar=root/"player.png.metadata.json";sidecar.write_text('{"preserve":"me"}')
            import sys
            from unittest.mock import patch
            args=["tool","--asset-root",str(root),"--image","player.png","--asset-id","player-season-a",
                  "--subject-type","player","--subject-id","player-001"]
            with patch.object(sys,"argv",args):
                with self.assertRaises(SystemExit): TOOL.main()
            self.assertEqual(json.loads(sidecar.read_text()),{"preserve":"me"})

    def test_rejects_non_positive_revision(self):
        with tempfile.TemporaryDirectory() as td:
            root=Path(td);Image.new("RGB",(32,48),(10,20,30)).save(root/"player.png")
            import sys
            from unittest.mock import patch
            args=["tool","--asset-root",str(root),"--image","player.png","--asset-id","player-season-a",
                  "--revision","0","--subject-type","player","--subject-id","player-001"]
            with patch.object(sys,"argv",args):
                with self.assertRaises(SystemExit): TOOL.main()

    def test_metadata_output_equal_to_source_is_rejected_without_modifying_image(self):
        with tempfile.TemporaryDirectory() as td:
            root=Path(td)
            image_path=root/"player.png"
            Image.new("RGB",(12,16),(10,20,30)).save(image_path)
            original=image_path.read_bytes()
            import sys
            from unittest.mock import patch
            args=["tool","--asset-root",str(root),"--image","player.png","--asset-id","player-season-a",
                  "--subject-type","player","--subject-id","player-001","--output","player.png"]
            with patch.object(sys,"argv",args):
                with self.assertRaises(SystemExit): TOOL.main()
            self.assertEqual(image_path.read_bytes(),original)

    def test_checksum_matches_decoded_snapshot_if_source_changes_during_decode(self):
        import hashlib
        import sys
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as td:
            root=Path(td)
            image_path=root/"player.png"
            Image.new("RGB",(32,48),(10,20,30)).save(image_path)
            original_bytes=image_path.read_bytes()
            original_checksum=hashlib.sha256(original_bytes).hexdigest()
            real_open=Image.open
            changed={"done":False}
            def open_then_mutate(file,*args,**kwargs):
                result=real_open(file,*args,**kwargs)
                if not changed["done"]:
                    changed["done"]=True
                    Image.new("RGB",(64,96),(200,30,40)).save(image_path)
                return result
            args=["tool","--asset-root",str(root),"--image","player.png","--asset-id","player-season-snapshot",
                  "--subject-type","player","--subject-id","player-001"]
            with patch.object(TOOL.Image,"open",side_effect=open_then_mutate):
                with patch.object(sys,"argv",args):
                    self.assertEqual(TOOL.main(),0)
            metadata=json.loads((root/"player.png.metadata.json").read_text())
            self.assertEqual((metadata["file"]["width"],metadata["file"]["height"]),(32,48))
            self.assertEqual(metadata["file"]["checksumSha256"],original_checksum)
            self.assertNotEqual(hashlib.sha256(image_path.read_bytes()).hexdigest(),original_checksum)

    def test_rejects_path_escape(self):
        with tempfile.TemporaryDirectory() as td:
            root=Path(td);outside=root.parent/"outside.png";Image.new("RGB",(2,2)).save(outside)
            import sys
            from unittest.mock import patch
            args=["tool","--asset-root",str(root),"--image",str(outside),"--asset-id","x",
                  "--subject-type","player","--subject-id","p"]
            with patch.object(sys,"argv",args):
                with self.assertRaises(SystemExit): TOOL.main()
            outside.unlink(missing_ok=True)

if __name__=="__main__": unittest.main()
