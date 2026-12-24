import csv
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from validate_personnel_candidate_intake import validate_manager_rows, validate_player_rows

MANAGER_FIELDS=["league_code","league_name","season_label","club_source_display_name","manager_source_display_name","source_record_id","source_url","source_locator","source_published_date","tenure_start_candidate","tenure_end_candidate","tenure_note","record_status","canonical_manager_id","canonical_club_id","review_note"]
PLAYER_FIELDS=["league_code","league_name","season_label","club_source_display_name","player_source_display_name","source_record_id","source_url","source_locator","source_published_date","source_retrieved_at","source_snapshot_as_of","source_record_kind","squad_category","eligibility_basis","registration_start_candidate","registration_end_candidate","registration_status","record_status","canonical_player_id","canonical_club_id","review_note"]

class PersonnelCandidateIntakeTests(unittest.TestCase):
    def write(self, root, fields, row, name):
        path=root/name
        with path.open("w",newline="",encoding="utf-8") as stream:
            writer=csv.writer(stream); writer.writerow(fields); writer.writerow(row)
        return path

    def test_accepts_manager_without_invented_exact_start_date(self):
        with tempfile.TemporaryDirectory() as tmp:
            row=["PL","Premier League","2026/27","Arsenal","Mikel Arteta","SRC-PL","https://example.org","Official article, paragraph 1","2026-08-05","","","Appointed December 2019; exact day not supplied","SOURCE_CANDIDATE_AS_OF_SOURCE_DATE","","","Review pending"]
            self.assertEqual(validate_manager_rows(self.write(Path(tmp),MANAGER_FIELDS,row,"m.csv")),[])

    def test_rejects_manager_canonical_id(self):
        with tempfile.TemporaryDirectory() as tmp:
            row=["PL","Premier League","2026/27","Arsenal","Mikel Arteta","SRC-PL","https://example.org","Official article","2026-08-05","","","Date unresolved","SOURCE_CANDIDATE_AS_OF_SOURCE_DATE","manager_1","","Review"]
            self.assertTrue(any("canonical IDs must remain blank" in e for e in validate_manager_rows(self.write(Path(tmp),MANAGER_FIELDS,row,"m.csv"))))

    def test_rejects_duplicate_manager_candidate(self):
        with tempfile.TemporaryDirectory() as tmp:
            path=self.write(Path(tmp),MANAGER_FIELDS,["PL","Premier League","2026/27","Arsenal","Mikel Arteta","SRC-PL","https://example.org","Official article","2026-08-05","","","Date unresolved","SOURCE_CANDIDATE_AS_OF_SOURCE_DATE","","","Review"],"m.csv")
            with path.open("a",newline="",encoding="utf-8") as stream: csv.writer(stream).writerow(["PL","Premier League","2026/27","Arsenal","Mikel Arteta","SRC-PL","https://example.org","Official article","2026-08-05","","","Date unresolved","SOURCE_CANDIDATE_AS_OF_SOURCE_DATE","","","Review"])
            self.assertTrue(any("duplicate club/manager" in e for e in validate_manager_rows(path)))

    def test_rejects_player_without_source_locator(self):
        with tempfile.TemporaryDirectory() as tmp:
            row=["PL","Premier League","2026/27","Arsenal","Bukayo Saka","SRC-PL-SQUAD","https://example.org","","2026-09-03","2026-12-24T10:00:00Z","","league_squad_list","first_team","official_squad_list","","","Squad-listed","SOURCE_CANDIDATE_NOT_CANONICAL","","","Review"]
            self.assertTrue(any("source_locator is required" in e for e in validate_player_rows(self.write(Path(tmp),PLAYER_FIELDS,row,"p.csv"))))

    def test_rejects_player_canonical_id(self):
        with tempfile.TemporaryDirectory() as tmp:
            row=["PL","Premier League","2026/27","Arsenal","Bukayo Saka","SRC-PL-SQUAD","https://example.org","Squad list line 1","2026-09-03","2026-12-24T10:00:00Z","","league_squad_list","first_team","official_squad_list","","","Squad-listed","SOURCE_CANDIDATE_NOT_CANONICAL","player_1","","Review"]
            self.assertTrue(any("canonical IDs must remain blank" in e for e in validate_player_rows(self.write(Path(tmp),PLAYER_FIELDS,row,"p.csv"))))

if __name__=="__main__":
    unittest.main()
