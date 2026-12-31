import unittest
from scenario_trace_runner import validate_scenario, replay_digest, validate_pair


def fixture(mode="autonomous_ai_vs_ai"):
    return {
        "scenario_id": "pressure_release_001",
        "seed": 7,
        "mode": mode,
        "difficulty_level": 4,
        "actor_inputs": [{"actor_id": 1, "beliefs": [{"entity_id": 2, "confidence": 0.8}]}],
        "ai_teammates_active": True,
        "events": [
            {"intent": "PRESS", "target_entity_id": 9, "confidence": 0.7,
             "command_accepted": True, "command_applied": True}
        ],
    }


class ScenarioRunnerTests(unittest.TestCase):
    def test_valid_trace_and_stable_digest(self):
        data = fixture()
        self.assertEqual(validate_scenario(data), [])
        self.assertEqual(replay_digest(data), replay_digest(data))

    def test_rejects_hidden_state_leak(self):
        data = fixture()
        data["actor_inputs"][0]["world_truth"] = {}
        self.assertTrue(any("leaks hidden state" in error for error in validate_scenario(data)))

    def test_rejects_nested_hidden_state_leaks(self):
        data = fixture()
        data["actor_inputs"][0]["observation"] = {
            "visible_entities": [{"entity_id": 2, "confidence": 0.8}],
            "debug": {"full_match_state": {"ball": [0.0, 0.0]}},
        }
        errors = validate_scenario(data)
        self.assertTrue(any(
            "actor_inputs[0].observation.debug.full_match_state leaks hidden state" in error
            for error in errors
        ))

    def test_rejects_hidden_state_leaks_inside_nested_lists(self):
        data = fixture()
        data["actor_inputs"][0]["memory"] = [
            {"recent_observation": {"hidden_entities": [9, 10]}}
        ]
        errors = validate_scenario(data)
        self.assertTrue(any(
            "actor_inputs[0].memory[0].recent_observation.hidden_entities" in error
            for error in errors
        ))

    def test_rejects_duplicate_press_and_rejected_command_application(self):
        data = fixture()
        data["events"] += [
            {"intent": "PRESS", "target_entity_id": 9,
             "command_accepted": False, "command_applied": True}
        ]
        errors = validate_scenario(data)
        self.assertTrue(any("duplicates exclusive PRESS" in error for error in errors))
        self.assertTrue(any("rejected command" in error for error in errors))

    def test_press_assignment_is_unique_per_team_and_frame_not_for_entire_match(self):
        data = fixture()
        data["events"] = [
            {"frame_index": 1, "team_id": 0, "intent": "PRESS", "target_entity_id": 9},
            {"frame_index": 1, "team_id": 1, "intent": "PRESS", "target_entity_id": 9},
            {"frame_index": 2, "team_id": 0, "intent": "PRESS", "target_entity_id": 9},
        ]
        self.assertEqual(validate_scenario(data), [])

    def test_press_assignment_rejects_duplicate_within_same_team_and_frame(self):
        data = fixture()
        data["events"] = [
            {"frame_index": 3, "team_id": 0, "intent": "PRESS", "target_entity_id": 9},
            {"frame_index": 3, "team_id": 0, "intent": "PRESS", "target_entity_id": 9},
        ]
        self.assertTrue(any("duplicates exclusive PRESS" in error for error in validate_scenario(data)))

    def test_invalid_frame_on_press_reports_error_without_crashing(self):
        data = fixture()
        data["events"] = [
            {"frame_index": [], "team_id": 0, "intent": "PRESS", "target_entity_id": 9},
        ]
        errors = validate_scenario(data)
        self.assertTrue(any("frame_index must be a non-negative integer" in error for error in errors))

    def test_press_assignment_rejects_invalid_team_id(self):
        data = fixture()
        data["events"] = [
            {"frame_index": 3, "team_id": 2, "intent": "PRESS", "target_entity_id": 9},
        ]
        self.assertTrue(any("invalid team_id" in error for error in validate_scenario(data)))

    def test_human_actor_ownership_and_active_teammates(self):
        data = fixture("human_controlled_actor")
        data["events"][0].update(actor_control="human", command_source="ai")
        self.assertTrue(any("overrides human-owned" in error for error in validate_scenario(data)))
        data["events"][0].update(actor_control="ai", command_source="ai")
        data["ai_teammates_active"] = False
        self.assertTrue(any("must remain active" in error for error in validate_scenario(data)))

    def test_paired_modes_share_fixture(self):
        first, second = fixture(), fixture("human_controlled_actor")
        self.assertEqual(validate_pair(first, second), [])

    def test_first_divergence_reports_earliest_event_and_changed_fields(self):
        from scenario_trace_runner import first_divergence
        first, second = fixture(), fixture("human_controlled_actor")
        first["events"] = [
            {"frame_index": 2, "actor_id": 4, "intent": "SUPPORT", "score": 0.6},
            {"frame_index": 3, "actor_id": 4, "intent": "PASS"},
        ]
        second["events"] = [
            {"frame_index": 2, "actor_id": 4, "intent": "COVER", "score": 0.6},
            {"frame_index": 3, "actor_id": 4, "intent": "PASS"},
        ]
        divergence = first_divergence(first, second)
        self.assertEqual(divergence["event_index"], 0)
        self.assertEqual(divergence["frame_index_first"], 2)
        self.assertEqual(divergence["actor_id_first"], 4)
        self.assertEqual(divergence["differing_fields"], ["intent"])

    def test_first_divergence_reports_event_count_difference(self):
        from scenario_trace_runner import first_divergence
        first, second = fixture(), fixture("human_controlled_actor")
        first["events"] = [{"frame_index": 1, "intent": "SUPPORT"}]
        second["events"] = []
        divergence = first_divergence(first, second)
        self.assertEqual(divergence["event_index"], 0)
        self.assertEqual(divergence["reason"], "event_count_differs")

    def test_first_divergence_is_none_for_identical_events(self):
        from scenario_trace_runner import first_divergence
        first, second = fixture(), fixture("human_controlled_actor")
        self.assertIsNone(first_divergence(first, second))

    def test_frame_indices_must_not_regress(self):
        data = fixture()
        data["events"] = [
            {"frame_index": 4, "intent": "SUPPORT"},
            {"frame_index": 3, "intent": "COVER"},
        ]
        self.assertTrue(any("frame_index moves backwards" in error for error in validate_scenario(data)))

    def test_belief_revision_must_not_regress_per_actor_entity(self):
        data = fixture()
        data["events"] = [
            {"actor_id": 1, "entity_id": 8, "belief_revision": 5},
            {"actor_id": 1, "entity_id": 8, "belief_revision": 4},
        ]
        self.assertTrue(any("belief_revision regresses" in error for error in validate_scenario(data)))

    def test_unobserved_belief_age_cannot_decrease(self):
        data = fixture()
        data["events"] = [
            {"actor_id": 1, "entity_id": 8, "belief_age_seconds": 0.2},
            {"actor_id": 1, "entity_id": 8, "belief_age_seconds": 0.1},
        ]
        self.assertTrue(any("belief age decreases" in error for error in validate_scenario(data)))

    def test_new_observation_resets_belief_age(self):
        data = fixture()
        data["events"] = [
            {"actor_id": 1, "entity_id": 8, "belief_age_seconds": 0.8},
            {"actor_id": 1, "entity_id": 8, "belief_age_seconds": 0.0,
             "belief_observed_now": True},
            {"actor_id": 1, "entity_id": 8, "belief_age_seconds": 0.1},
        ]
        self.assertEqual(validate_scenario(data), [])

    def test_current_observation_with_nonzero_age_is_rejected(self):
        data = fixture()
        data["events"] = [
            {"actor_id": 1, "entity_id": 8, "belief_age_seconds": 0.25,
             "belief_observed_now": True}
        ]
        self.assertTrue(any("zero age" in error for error in validate_scenario(data)))

    def test_belief_metadata_requires_actor_and_entity_identity(self):
        data = fixture()
        data["events"] = [{"belief_revision": 1}]
        self.assertTrue(any("requires actor_id and entity_id" in error for error in validate_scenario(data)))


if __name__ == "__main__":
    unittest.main()
