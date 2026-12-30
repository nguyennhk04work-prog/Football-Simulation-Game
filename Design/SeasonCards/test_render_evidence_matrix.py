import unittest
from build_render_evidence_matrix import build,validate
class RenderEvidenceMatrixTests(unittest.TestCase):
 def test_full_family_edition_size_matrix_is_unreviewed(self):
  d=build();self.assertEqual(validate(d),[]);self.assertEqual(len(d["families"]),18)
  self.assertTrue(all(x["status"]=="NOT_REVIEWED" for r in d["families"] for x in r["evidence"]))
 def test_reviewed_requires_artifact_hash_and_disposition(self):
  d=build();d["families"][0]["evidence"][0]["status"]="REVIEWED"
  self.assertTrue(any("missing render/hash/disposition" in e for e in validate(d)))
 def test_rejects_missing_size(self):
  d=build();d["families"][0]["evidence"].pop()
  self.assertTrue(any("incomplete size set" in e for e in validate(d)))
if __name__=="__main__":unittest.main()
