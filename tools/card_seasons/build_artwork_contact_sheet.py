#!/usr/bin/env python3
"""Build a human-review contact sheet from artwork inbox metadata; never approves assets."""
import argparse,json
from pathlib import Path
from PIL import Image,ImageDraw,ImageOps
def build_contact_sheet(asset_root,output,columns=4,thumb_width=320):
 root=Path(asset_root).resolve(); records=[]
 for meta_path in sorted((root/"inbox").rglob("metadata.json")):
  try:
   data=json.loads(meta_path.read_text(encoding="utf-8")); image_path=(root/data["file"]["path"]).resolve(); image_path.relative_to(root)
   if image_path.is_file(): records.append((data,image_path,meta_path))
  except (OSError,ValueError,KeyError,json.JSONDecodeError): continue
 cell_h=int(thumb_width*0.82)+92; rows=max(1,(len(records)+columns-1)//columns)
 sheet=Image.new("RGB",(columns*thumb_width,rows*cell_h),"#101827"); draw=ImageDraw.Draw(sheet)
 for i,(data,path,meta_path) in enumerate(records):
  x,y=(i%columns)*thumb_width,(i//columns)*cell_h
  try:
   with Image.open(path) as source: image=ImageOps.contain(source.convert("RGB"),(thumb_width-16,int(thumb_width*0.82)-12))
   sheet.paste(image,(x+(thumb_width-image.width)//2,y+6))
  except OSError: draw.text((x+10,y+10),"IMAGE DECODE ERROR",fill="#ff7777")
  score=data.get("discovery",{}).get("candidateScore","n/a")
  draw.text((x+8,y+int(thumb_width*0.82)),f'{data.get("assetId","unknown")} | score={score}'[:46],fill="white")
  draw.text((x+8,y+int(thumb_width*0.82)+22),str(data.get("source",{}).get("sourceLabel",""))[:44],fill="#a9c4e8")
  draw.text((x+8,y+int(thumb_width*0.82)+44),"CANDIDATE — HUMAN REVIEW REQUIRED",fill="#ffcc77")
 output=Path(output); output.parent.mkdir(parents=True,exist_ok=True); sheet.save(output,quality=90)
 manifest={"candidateCount":len(records),"contactSheet":str(output),"reviewRequired":True,"autoApproved":0,
 "items":[{"assetId":d.get("assetId"),"metadata":str(m.relative_to(root)),"image":str(p.relative_to(root)),"sourceUrl":d.get("source",{}).get("sourceUrl"),"candidateScore":d.get("discovery",{}).get("candidateScore")} for d,p,m in records]}
 output.with_suffix(".json").write_text(json.dumps(manifest,indent=2,ensure_ascii=False)+"\n",encoding="utf-8")
 return manifest
def main():
 parser=argparse.ArgumentParser(description=__doc__); parser.add_argument("--asset-root",type=Path,default=Path("artwork_assets")); parser.add_argument("--output",type=Path,default=Path("artwork_assets/review/contact-sheet.jpg")); parser.add_argument("--columns",type=int,default=4)
 args=parser.parse_args()
 if not 1<=args.columns<=8: parser.error("--columns must be 1..8")
 print(json.dumps(build_contact_sheet(args.asset_root,args.output,args.columns),indent=2,ensure_ascii=False))
if __name__=="__main__": main()
