import unittest
from scenario_trace_runner import validate_scenario,replay_digest,validate_pair
def fixture(mode="autonomous_ai_vs_ai"):
 return {"scenario_id":"pressure_release_001","seed":7,"mode":mode,"difficulty_level":4,
 "actor_inputs":[{"actor_id":1,"beliefs":[{"entity_id":2,"confidence":0.8}]}],
 "ai_teammates_active":True,"events":[{"intent":"PRESS","target_entity_id":9,"confidence":0.7,"command_accepted":True,"command_applied":True}]}
class ScenarioRunnerTests(unittest.TestCase):
 def test_valid_trace_and_stable_digest(self):
  d=fixture();self.assertEqual(validate_scenario(d),[]);self.assertEqual(replay_digest(d),replay_digest(d))
 def test_rejects_hidden_state_leak(self):
  d=fixture();d["actor_inputs"][0]["world_truth"]={}
  self.assertTrue(any("leaks hidden state" in e for e in validate_scenario(d)))
 def test_rejects_duplicate_press_and_rejected_command_application(self):
  d=fixture();d["events"] += [{"intent":"PRESS","target_entity_id":9,"command_accepted":False,"command_applied":True}]
  errors=validate_scenario(d);self.assertTrue(any("duplicates exclusive PRESS" in e for e in errors));self.assertTrue(any("rejected command" in e for e in errors))
 def test_human_actor_ownership_and_active_teammates(self):
  d=fixture("human_controlled_actor");d["events"][0].update(actor_control="human",command_source="ai")
  self.assertTrue(any("overrides human-owned" in e for e in validate_scenario(d)))
  d["events"][0].update(actor_control="ai",command_source="ai");d["ai_teammates_active"]=False
  self.assertTrue(any("must remain active" in e for e in validate_scenario(d)))
 def test_paired_modes_share_fixture(self):
  a,b=fixture(),fixture("human_controlled_actor")
  self.assertEqual(validate_pair(a,b),[])
if __name__=="__main__":unittest.main()
