import unittest
from facial_loop_topology_candidate import build_candidate,validate
class FacialLoopCandidateTests(unittest.TestCase):
 def test_candidate_is_deterministic_and_held(self):
  a,b=build_candidate(),build_candidate();self.assertEqual(a,b);self.assertEqual(a["disposition"],"HOLD_FOR_EVIDENCE");self.assertEqual(validate(a),[])
 def test_eye_and_mouth_patches_are_quad_dominant(self):
  d=build_candidate()
  for patch in d["regions"].values():
   self.assertTrue(patch["quads"]);self.assertTrue(all(len(face)==4 for face in patch["quads"]))
 def test_rejects_missing_region(self):
  d=build_candidate();del d["regions"]["left_eye"]
  self.assertTrue(any("coverage incomplete" in e or "required eye" in e for e in validate(d)))
if __name__=="__main__":unittest.main()
