import json
import tempfile
import unittest
from pathlib import Path

from paired_trace_matrix import compare_trace_directories


def trace(mode, intent="SUPPORT", seed=7):
    return {
        "scenario_id": "pressure_release",
        "seed": seed,
        "mode": mode,
        "difficulty_level": 4,
        "actor_inputs": [{"actor_id": 1, "beliefs": [{"entity_id": 2, "confidence": 0.8}]}],
        "ai_teammates_active": True,
        "events": [{"frame_index": 3, "actor_id": 1, "intent": intent}],
    }


class PairedTraceMatrixTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        root = Path(self.temp.name)
        self.first = root / "first"
        self.second = root / "second"
        self.first.mkdir()
        self.second.mkdir()

    def tearDown(self):
        self.temp.cleanup()

    def write_pair(self, name, left, right):
        (self.first / name).write_text(json.dumps(left), encoding="utf-8")
        (self.second / name).write_text(json.dumps(right), encoding="utf-8")

    def test_aggregates_identical_and_divergent_pairs_deterministically(self):
        self.write_pair("seed-7.json", trace("autonomous_ai_vs_ai"),
                        trace("human_controlled_actor"))
        self.write_pair("seed-8.json", trace("autonomous_ai_vs_ai", seed=8),
                        trace("human_controlled_actor", intent="COVER", seed=8))
        report = compare_trace_directories(self.first, self.second)
        self.assertEqual(report["pair_count"], 2)
        self.assertEqual(report["identical_pair_count"], 1)
        self.assertEqual(report["divergent_pair_count"], 1)
        self.assertEqual(report["first_divergence_frame_counts"], {"3": 1})
        self.assertEqual(report["differing_field_counts"], {"intent": 1})
        self.assertTrue(report["diagnostic_only"])
        self.assertEqual([p["file"] for p in report["pairs"]],
                         ["seed-7.json", "seed-8.json"])

    def test_rejects_unmatched_trace_files(self):
        self.write_pair("seed-7.json", trace("autonomous_ai_vs_ai"),
                        trace("human_controlled_actor"))
        (self.first / "seed-8.json").write_text("{}", encoding="utf-8")
        with self.assertRaisesRegex(ValueError, "pairing mismatch"):
            compare_trace_directories(self.first, self.second)

    def test_rejects_mismatched_scenario_inputs(self):
        left = trace("autonomous_ai_vs_ai")
        right = trace("human_controlled_actor")
        right["seed"] = 99
        self.write_pair("seed-7.json", left, right)
        with self.assertRaisesRegex(ValueError, "paired runs differ in seed"):
            compare_trace_directories(self.first, self.second)

    def test_rejects_invalid_trace_and_empty_directory(self):
        with self.assertRaisesRegex(ValueError, "at least one"):
            compare_trace_directories(self.first, self.second)
        self.write_pair("seed-7.json", trace("autonomous_ai_vs_ai"),
                        trace("human_controlled_actor"))
        (self.second / "seed-7.json").write_text("[]", encoding="utf-8")
        with self.assertRaisesRegex(ValueError, "root must be an object"):
            compare_trace_directories(self.first, self.second)


if __name__ == "__main__":
    unittest.main()
