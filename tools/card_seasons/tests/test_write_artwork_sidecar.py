import importlib.util
import json
import tempfile
import unittest
from pathlib import Path
from PIL import Image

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
