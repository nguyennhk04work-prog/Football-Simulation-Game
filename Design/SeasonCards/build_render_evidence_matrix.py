"""Build a strict review manifest for the 18-family annual card artwork matrix.

The tool records required evidence slots; it never marks images reviewed or
approves a family. Attach actual renders and reviewer dispositions separately.
"""
from __future__ import annotations
import argparse,json
from pathlib import Path
FAMILIES=("SEASON_CORE","TOTS_PERFORMANCE","POTM","CONTINENTAL_CUP","HERITAGE_ICON","EVENT_SPECIAL","NATIONAL_TEAM","MANAGER_SEASON","MANAGER_EVENT")
EDITIONS=("SS2627","SS2728")
SIZES=("portrait","collection_tile","small_thumbnail","monochrome_silhouette")
def build():
 return {"schema_version":1,"catalogue_scope":{"first_season":"SS06","last_season":"SS26","season_slots":21},
  "families":[{"family":family,"edition":edition,"evidence":[{"size":size,"status":"NOT_REVIEWED","render_path":None,"sha256":None,"reviewer_disposition":None} for size in SIZES]} for family in FAMILIES for edition in EDITIONS]}
def validate(data):
 errors=[]
 rows=data.get("families",[])
 if len(rows)!=18:errors.append(f"expected 18 family-edition rows, got {len(rows)}")
 seen=set()
 for row in rows:
  key=(row.get("family"),row.get("edition"))
  if key in seen:errors.append(f"duplicate family edition {key}")
  seen.add(key)
  evidence=row.get("evidence",[])
  if {x.get("size") for x in evidence}!=set(SIZES):errors.append(f"{key}: incomplete size set")
  for item in evidence:
   if item.get("status")=="REVIEWED" and (not item.get("render_path") or not item.get("sha256") or not item.get("reviewer_disposition")):
    errors.append(f"{key}/{item.get('size')}: reviewed evidence missing render/hash/disposition")
   if item.get("status") not in {"NOT_REVIEWED","REVIEWED","REJECTED","HOLD_FOR_EVIDENCE"}:errors.append(f"{key}: invalid status")
 if len(seen)!=18:errors.append("family/edition coverage incomplete")
 if seen!={(f,e) for f in FAMILIES for e in EDITIONS}:errors.append("expected all nine families in both editions")
 return errors
def main():
 p=argparse.ArgumentParser();p.add_argument("output",type=Path);a=p.parse_args()
 d=build();errors=validate(d)
 if errors:raise SystemExit("\n".join(errors))
 a.output.write_text(json.dumps(d,indent=2)+"\n",encoding="utf-8")
 print("Season Card review matrix generated: 18 family-editions × 4 evidence sizes; all NOT_REVIEWED")
if __name__=="__main__":main()
