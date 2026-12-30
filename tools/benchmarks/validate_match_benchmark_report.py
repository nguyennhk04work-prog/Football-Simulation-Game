#!/usr/bin/env python3
"""Validate paired match-like benchmark JSON evidence without inventing results."""
from __future__ import annotations
import argparse,json,math,sys
from pathlib import Path
METRICS=("allocations_per_call","bytes_per_call","median_ns_per_step","p95_ns_per_step","steps_per_second")
def validate(data):
 errors=[]
 if data.get("schema_version")!=1: errors.append("schema_version must be 1")
 if not data.get("workload_id") or not data.get("commit_sha") or not data.get("workflow_id"):
  errors.append("workload_id, commit_sha and workflow_id are required")
 if data.get("entity_count",0)<1 or data.get("fixed_dt_seconds",0)<=0: errors.append("invalid workload dimensions")
 runs=data.get("runs")
 if not isinstance(runs,dict) or not {"baseline","candidate"}<=runs.keys(): return errors+["baseline and candidate runs required"]
 for name,run in runs.items():
  if not run.get("compiler") or not run.get("runner"): errors.append(f"{name}: compiler and runner required")
  for metric in METRICS:
   value=run.get(metric)
   if not isinstance(value,(int,float)) or not math.isfinite(value) or value<0: errors.append(f"{name}: invalid {metric}")
  if not run.get("checksum"): errors.append(f"{name}: checksum required")
 if "baseline" in runs and "candidate" in runs:
  if runs["baseline"].get("checksum")!=runs["candidate"].get("checksum"):
   errors.append("paired correctness checksum mismatch")
  if runs["baseline"].get("workload_parameters")!=runs["candidate"].get("workload_parameters"):
   errors.append("paired workload parameters differ")
 return errors
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument("report",type=Path);a=p.parse_args()
 try:d=json.loads(a.report.read_text(encoding="utf-8"))
 except (OSError,json.JSONDecodeError) as e:print(e,file=sys.stderr);return 2
 errors=validate(d)
 if errors:print("\n".join(errors),file=sys.stderr);return 1
 print("paired benchmark evidence schema PASS; no performance conclusion inferred");return 0
if __name__=="__main__":raise SystemExit(main())
