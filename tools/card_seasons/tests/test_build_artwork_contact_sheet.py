import importlib.util,json
from pathlib import Path
from PIL import Image
MODULE=Path(__file__).resolve().parents[1]/"build_artwork_contact_sheet.py"
spec=importlib.util.spec_from_file_location("contact",MODULE); mod=importlib.util.module_from_spec(spec); spec.loader.exec_module(mod)
def test_contact_sheet_candidate_never_approves(tmp_path):
 root=tmp_path/"assets"; folder=root/"inbox"/"messi"/"candidate"; folder.mkdir(parents=True)
 Image.new("RGB",(640,480),"white").save(folder/"original.jpg")
 data={"assetId":"messi-001","file":{"path":"inbox/messi/candidate/original.jpg"},"source":{"sourceUrl":"https://example.org/photo","sourceLabel":"test"},"discovery":{"candidateScore":0.7}}
 (folder/"metadata.json").write_text(json.dumps(data))
 result=mod.build_contact_sheet(root,root/"review"/"sheet.jpg")
 assert result["candidateCount"]==1 and result["autoApproved"]==0 and result["reviewRequired"]
 assert (root/"review"/"sheet.json").is_file()
