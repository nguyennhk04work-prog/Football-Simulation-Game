import importlib.util
import json
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from PIL import Image

MODULE=Path(__file__).resolve().parents[1]/"build_artwork_contact_sheet.py"
spec=importlib.util.spec_from_file_location("contact",MODULE)
mod=importlib.util.module_from_spec(spec)
spec.loader.exec_module(mod)

class ContactSheetTests(unittest.TestCase):
    def test_contact_sheet_candidate_never_approves(self):
        with TemporaryDirectory() as temp:
            root=Path(temp)/"assets"
            folder=root/"inbox"/"messi"/"candidate"
            folder.mkdir(parents=True)
            Image.new("RGB",(640,480),"white").save(folder/"original.jpg")
            data={"assetId":"messi-001","file":{"path":"inbox/messi/candidate/original.jpg"},
                  "source":{"sourceUrl":"https://example.org/photo","sourceLabel":"test"},
                  "discovery":{"candidateScore":0.7}}
            (folder/"metadata.json").write_text(json.dumps(data),encoding="utf-8")
            result=mod.build_contact_sheet(root,root/"review"/"sheet.jpg")
            self.assertEqual(result["candidateCount"],1)
            self.assertEqual(result["autoApproved"],0)
            self.assertTrue(result["reviewRequired"])
            self.assertTrue((root/"review"/"sheet.json").is_file())
            self.assertTrue((root/"review"/"sheet.jpg").is_file())

if __name__=="__main__": unittest.main()
