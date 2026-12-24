import importlib.util
from pathlib import Path
MODULE=Path(__file__).resolve().parents[1]/"rank_artwork_candidates.py"
spec=importlib.util.spec_from_file_location("ranking",MODULE); module=importlib.util.module_from_spec(spec); spec.loader.exec_module(module)
def test_query_variants_include_action_full_body_and_context():
 q=module.build_query_variants("Lionel Messi","2015 Champions League final","Barcelona")
 assert len(q)==4 and any("full body" in x for x in q) and any("team moment" in x for x in q)
def test_portrait_hard_rejected_and_action_scores_better():
 p={"title":"Lionel Messi portrait headshot","width":800,"height":1200}
 a={"title":"Lionel Messi 2015 Champions League final match action full body celebration","description":"stadium lights","width":2400,"height":1600}
 x=module.rank_candidate(p,"Lionel Messi","2015 Champions League final"); y=module.rank_candidate(a,"Lionel Messi","2015 Champions League final")
 assert x["hardReject"] and y["score"]>x["score"] and y["reviewRequired"] and not y["identityVerified"]
def test_low_resolution_hard_rejected():
 x=module.rank_candidate({"title":"football","width":100,"height":100},"Player","Final")
 assert x["hardReject"] and "below_minimum_dimensions" in x["hardRejectReasons"]
def test_team_context_is_allowed_but_requires_review():
 x=module.rank_candidate({"title":"MSN Barcelona team moment","width":1600,"height":900},"Neymar","Barcelona MSN iconic moment")
 assert not x["hardReject"] and x["reviewRequired"]
