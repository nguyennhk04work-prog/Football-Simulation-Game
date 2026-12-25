from __future__ import annotations

import csv
import json
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.season_intake import build_acquisition_intents


MAPPING = {
    "SRC-PL-SQUAD-202627": {
        "source_id": "approved-source-pl-squad",
        "publisher_id": "premier-league",
        "adapter_id": "pl-squad-adapter",
        "adapter_version": "1.0.0",
    }
}


class SeasonIntakeTests(unittest.TestCase):
    def _csv(self, rows):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        path = Path(tmp.name) / "candidates.csv"
        fields = [
            "league_code", "season_label", "source_record_id", "source_url",
            "source_locator", "player_source_display_name",
        ]
        with path.open("w", encoding="utf-8", newline="") as handle:
            writer = csv.DictWriter(handle, fieldnames=fields)
            writer.writeheader()
            writer.writerows(rows)
        return path

    def _row(self, name, locator):
        return {
            "league_code": "PL",
            "season_label": "2026/27",
            "source_record_id": "SRC-PL-SQUAD-202627",
            "source_url": "https://www.premierleague.com/en/news/example",
            "source_locator": locator,
            "player_source_display_name": name,
        }

    def test_groups_rows_into_one_deterministic_acquisition_intent(self):
        path = self._csv([
            self._row("Player One", "page line 10"),
            self._row("Player Two", "page line 11"),
        ])
        first = build_acquisition_intents(path, MAPPING)
        second = build_acquisition_intents(path, MAPPING)
        self.assertEqual(first, second)
        self.assertEqual(first["inputRowCount"], 2)
        self.assertEqual(first["acquisitionIntentCount"], 1)
        request = first["intents"][0]["request"]
        self.assertEqual(request["sourceId"], MAPPING["SRC-PL-SQUAD-202627"]["source_id"])
        self.assertEqual(request["scope"]["candidateCount"], 2)
        self.assertEqual(request["scope"]["sourceLocators"], ["page line 10", "page line 11"])
        self.assertEqual(first["intents"][0]["governance"]["fetchPerformed"], False)

    def test_missing_source_mapping_fails_closed(self):
        path = self._csv([self._row("Player One", "line 10")])
        with self.assertRaisesRegex(ValueError, "source_mapping_missing"):
            build_acquisition_intents(path, {})

    def test_incomplete_source_mapping_fails_closed(self):
        path = self._csv([self._row("Player One", "line 10")])
        mapping = {"SRC-PL-SQUAD-202627": {"source_id": "source-only"}}
        with self.assertRaisesRegex(ValueError, "source_mapping_incomplete"):
            build_acquisition_intents(path, mapping)

    def test_non_https_url_fails_closed(self):
        row = self._row("Player One", "line 10")
        row["source_url"] = "http://example.com/source"
        path = self._csv([row])
        with self.assertRaisesRegex(ValueError, "invalid_https_source_url"):
            build_acquisition_intents(path, MAPPING)

    def test_missing_locator_fails_closed(self):
        path = self._csv([self._row("Player One", "")])
        with self.assertRaisesRegex(ValueError, "missing_source_locator"):
            build_acquisition_intents(path, MAPPING)

    def test_candidate_names_are_preserved_without_identity_resolution(self):
        path = self._csv([self._row("Surname, Given", "line 10")])
        result = build_acquisition_intents(path, MAPPING)
        scope = result["intents"][0]["request"]["scope"]
        self.assertEqual(scope["candidateLabels"], ["Surname, Given"])
        self.assertNotIn("canonicalEntityId", scope)
        self.assertFalse(result["intents"][0]["governance"]["canonicalizationPerformed"])


if __name__ == "__main__":
    unittest.main()
