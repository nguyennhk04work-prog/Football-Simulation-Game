import copy
import unittest
from validate_match_benchmark_report import validate
def report():
 run={"compiler":"clang","runner":"ubuntu","allocations_per_call":0,"bytes_per_call":0,"median_ns_per_step":100,"p95_ns_per_step":120,"steps_per_second":10000,"checksum":"abc","workload_parameters":{"actors":22,"dt":1/60}}
 return {"schema_version":1,"workload_id":"mixed_22_actor","commit_sha":"abc123","workflow_id":"42","entity_count":22,"fixed_dt_seconds":1/60,"runs":{"baseline":copy.deepcopy(run),"candidate":copy.deepcopy(run)}}
class BenchmarkEvidenceTests(unittest.TestCase):
 def test_valid_paired_report(self):self.assertEqual(validate(report()),[])
 def test_rejects_checksum_mismatch(self):
  d=report();d["runs"]["candidate"]["checksum"]="different"
  self.assertTrue(any("checksum mismatch" in e for e in validate(d)))
 def test_rejects_changed_workload_parameters(self):
  d=report();d["runs"]["candidate"]["workload_parameters"]["actors"]=11
  self.assertTrue(any("parameters differ" in e for e in validate(d)))
 def test_rejects_nonfinite_metrics(self):
  d=report();d["runs"]["baseline"]["p95_ns_per_step"]=float("nan")
  self.assertTrue(any("p95_ns_per_step" in e for e in validate(d)))
if __name__=="__main__":unittest.main()
