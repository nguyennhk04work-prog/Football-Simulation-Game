import csv
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from validate_player_identity_crosswalk import validate

FIELDS = [
    "league_code", "league_name", "season_label", "club_source_display_name",
    "pl_source_player_display_name", "source_record_id", "pl_player_id_candidate",
    "pl_player_profile_url", "arsenal_squad_page_url", "shirt_number_candidate",
    "identity_match_status", "canonical_player_id", "canonical_club_id", "review_note",
]


class PlayerIdentityCrosswalkTests(unittest.TestCase):
    def write(self, root, rows):
        path = root / "crosswalk.csv"
        with path.open("w", newline="", encoding="utf-8") as stream:
            writer = csv.DictWriter(stream, fieldnames=FIELDS)
            writer.writeheader()
            writer.writerows(rows)
        return path

    def valid_row(self):
        return {
            "league_code": "PL", "league_name": "Premier League",
            "season_label": "2026/27", "club_source_display_name": "Arsenal",
            "pl_source_player_display_name": "Saka, Bukayo*",
            "source_record_id": "SRC-PL-SQUAD-LISTS-202627",
            "pl_player_id_candidate": "12345",
            "pl_player_profile_url": "https://www.premierleague.com/players/12345/bukayo-saka/overview",
            "arsenal_squad_page_url": "https://www.premierleague.com/clubs/3/arsenal/squad",
            "shirt_number_candidate": "7",
            "identity_match_status": "PROVIDER_ID_CANDIDATE_NOT_CANONICAL",
            "canonical_player_id": "", "canonical_club_id": "",
            "review_note": "Independent club-publisher corroboration pending",
        }

    def test_accepts_candidate_without_canonicalizing_identity(self):
        with tempfile.TemporaryDirectory() as tmp:
            self.assertEqual(validate(self.write(Path(tmp), [self.valid_row()])), [])

    def test_rejects_canonical_id_assignment(self):
        with tempfile.TemporaryDirectory() as tmp:
            row = self.valid_row()
            row["canonical_player_id"] = "player_001"
            self.assertTrue(any("canonical IDs must remain blank" in e for e in validate(self.write(Path(tmp), [row]))))

    def test_rejects_profile_url_with_mismatched_provider_id(self):
        with tempfile.TemporaryDirectory() as tmp:
            row = self.valid_row()
            row["pl_player_profile_url"] = "https://www.premierleague.com/players/99999/player/overview"
            self.assertTrue(any("does not contain the candidate provider ID" in e for e in validate(self.write(Path(tmp), [row]))))

    def test_rejects_duplicate_provider_id(self):
        with tempfile.TemporaryDirectory() as tmp:
            first = self.valid_row()
            second = self.valid_row()
            second["pl_source_player_display_name"] = "Different display name"
            self.assertTrue(any("duplicate Premier League provider ID" in e for e in validate(self.write(Path(tmp), [first, second]))))

    def test_rejects_non_official_profile_host(self):
        with tempfile.TemporaryDirectory() as tmp:
            row = self.valid_row()
            row["pl_player_profile_url"] = "https://example.org/players/12345/profile"
            self.assertTrue(any("official Premier League HTTPS host" in e for e in validate(self.write(Path(tmp), [row]))))

    def test_rejects_rows_outside_current_club_scope(self):
        with tempfile.TemporaryDirectory() as tmp:
            row = self.valid_row()
            row["club_source_display_name"] = "Chelsea"
            self.assertTrue(any("Arsenal only" in e for e in validate(self.write(Path(tmp), [row]))))


if __name__ == "__main__":
    unittest.main()
