import importlib.util
import unittest
from pathlib import Path

MODULE=Path(__file__).resolve().parents[1]/"rank_artwork_candidates.py"
spec=importlib.util.spec_from_file_location("ranking",MODULE)
module=importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)

class CandidateRankingTests(unittest.TestCase):
    def test_query_variants_include_action_full_body_and_context(self):
        queries=module.build_query_variants("Lionel Messi","2015 Champions League final","Barcelona")
        self.assertEqual(len(queries),4)
        self.assertTrue(any("full body" in q for q in queries))
        self.assertTrue(any("team moment" in q for q in queries))
    def test_portrait_hard_rejected_and_action_scores_better(self):
        portrait={"title":"Lionel Messi portrait headshot","width":800,"height":1200}
        action={"title":"Lionel Messi 2015 Champions League final match action full body celebration","description":"stadium lights","width":2400,"height":1600}
        a=module.rank_candidate(portrait,"Lionel Messi","2015 Champions League final")
        b=module.rank_candidate(action,"Lionel Messi","2015 Champions League final")
        self.assertTrue(a["hardReject"])
        self.assertGreater(b["score"],a["score"])
        self.assertTrue(b["reviewRequired"])
        self.assertFalse(b["identityVerified"])
    def test_low_resolution_hard_rejected(self):
        result=module.rank_candidate({"title":"football","width":100,"height":100},"Player","Final")
        self.assertTrue(result["hardReject"])
        self.assertIn("below_minimum_dimensions",result["hardRejectReasons"])
    def test_team_context_is_allowed_but_requires_review(self):
        result=module.rank_candidate({"title":"MSN Barcelona team moment","width":1600,"height":900},"Neymar","Barcelona MSN iconic moment")
        self.assertFalse(result["hardReject"])
        self.assertTrue(result["reviewRequired"])

if __name__=="__main__": unittest.main()
