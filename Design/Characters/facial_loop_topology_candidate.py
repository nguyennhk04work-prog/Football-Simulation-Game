"""Deterministic quad-loop patch generator for facial topology blockout review.

Produces separate concentric quad patches around eye and mouth landmarks.
These are topology studies, NOT a connected production head mesh, rig, or
deformation-approved asset. Blender-independent for reproducible inspection.
"""
from __future__ import annotations
import json, math
from pathlib import Path

def ring_patch(cx:float,cy:float,rx:float,ry:float,levels:int=4,segments:int=24):
 if not all(math.isfinite(v) for v in (cx,cy,rx,ry)) or rx<=0 or ry<=0 or levels<2 or segments<8:
  raise ValueError("invalid loop patch parameters")
 vertices=[]
 for level in range(levels):
  scale=1.0+0.22*level
  for i in range(segments):
   angle=2*math.pi*i/segments
   vertices.append([cx+rx*scale*math.cos(angle),cy+ry*scale*math.sin(angle),0.0])
 faces=[]
 for level in range(levels-1):
  a,b=level*segments,(level+1)*segments
  for i in range(segments):
   j=(i+1)%segments
   faces.append([a+i,a+j,b+j,b+i])
 return {"vertices":vertices,"quads":faces,"segments":segments,"levels":levels}

def build_candidate():
 return {"schema_version":1,"candidate_type":"disconnected_facial_loop_topology_study",
  "disposition":"HOLD_FOR_EVIDENCE","regions":{
   "left_eye":ring_patch(-0.34,0.24,0.13,0.075),
   "right_eye":ring_patch(0.34,0.24,0.13,0.075),
   "mouth":ring_patch(0.0,-0.22,0.23,0.085,levels=5,segments=32)}}

def validate(data):
 errors=[]
 if data.get("schema_version")!=1:errors.append("unsupported schema")
 if data.get("disposition")!="HOLD_FOR_EVIDENCE":errors.append("candidate must remain held")
 for name,patch in data.get("regions",{}).items():
  v,f=patch.get("vertices",[]),patch.get("quads",[])
  if len(v)!=patch.get("segments",0)*patch.get("levels",0):errors.append(f"{name}: vertex count mismatch")
  if not f or any(len(face)!=4 or min(face)<0 or max(face)>=len(v) for face in f):errors.append(f"{name}: invalid quad topology")
  if len({tuple(sorted((face[i],face[(i+1)%4]))) for face in f for i in range(4)})==0:errors.append(f"{name}: empty edge set")
 if set(data.get("regions",{}))!={"left_eye","right_eye","mouth"}:errors.append("required eye and mouth regions missing")
 return errors

def main():
 import argparse
 p=argparse.ArgumentParser();p.add_argument("output",type=Path);a=p.parse_args()
 candidate=build_candidate();errors=validate(candidate)
 if errors:raise SystemExit("\n".join(errors))
 a.output.write_text(json.dumps(candidate,indent=2,sort_keys=True)+"\n",encoding="utf-8")
 print(f"wrote held topology study: {a.output}")
if __name__=="__main__":main()
