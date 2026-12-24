import csv
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from validate_club_candidate_intake import validate_intake


CLUB_FIELDS = ["league_code","league_name","season_label","source_record_id","source_display_name","source_url","source_locator","record_status","canonical_club_id","review_note"]
COVERAGE_FIELDS = ["league_code","league_name","season_label","source_record_id","source_url","direct_retrieval_status","usable_club_records","notes"]


class ClubCandidateIntakeTests(unittest.TestCase):
    def write_inputs(self, root, *, canonical="", duplicate=False, declared=1, status="USABLE_OFFICIAL_CLUB_LIST"):
        clubs = [
            ["PL","Premier League","2026/27","SRC-PL","Arsenal","https://example.org/clubs","line 1","SOURCE_CANDIDATE_NOT_CANONICAL",canonical,"review pending"]
        ]
        if duplicate:
            clubs.append(clubs[0].copy())
        coverage = [
            ["PL","Premier League","2026/27","SRC-PL","https://example.org/clubs",status,str(declared),"coverage"],
            ["LALIGA","LALIGA EA SPORTS","2026/27","SRC-LA","https://example.org/la","OFFICIAL_ENDPOINT_NO_DATA","0","coverage"],
            ["BL","Bundesliga","2026/27","SRC-BL","https://example.org/bl","OFFICIAL_ENDPOINT_NO_DATA","0","coverage"],
            ["SA","Serie A Enilive","2026/27","SRC-SA","https://example.org/sa","OFFICIAL_ENDPOINT_NO_DATA","0","coverage"],
            ["L1","Ligue 1","2026/27","SRC-L1","https://example.org/l1","OFFICIAL_ENDPOINT_NO_DATA","0","coverage"],
        ]
        club_path, coverage_path = root / "clubs.csv", root / "coverage.csv"
        for path, fields, rows in ((club_path, CLUB_FIELDS, clubs), (coverage_path, COVERAGE_FIELDS, coverage)):
            with path.open("w", newline="", encoding="utf-8") as stream:
                writer = csv.writer(stream)
                writer.writerow(fields)
                writer.writerows(rows)
        return club_path, coverage_path

    def test_accepts_candidate_without_canonical_id(self):
        with tempfile.TemporaryDirectory() as tmp:
            paths = self.write_inputs(Path(tmp))
            self.assertEqual(validate_intake(*paths), [])

    def test_rejects_duplicate_source_name(self):
        with tempfile.TemporaryDirectory() as tmp:
            paths = self.write_inputs(Path(tmp), duplicate=True, declared=2)
            self.assertTrue(any("duplicate source display name" in e for e in validate_intake(*paths)))

    def test_rejects_premature_canonical_id(self):
        with tempfile.TemporaryDirectory() as tmp:
            paths = self.write_inputs(Path(tmp), canonical="club_123")
            self.assertTrue(any("canonical_club_id must remain blank" in e for e in validate_intake(*paths)))

    def test_rejects_coverage_count_mismatch(self):
        with tempfile.TemporaryDirectory() as tmp:
            paths = self.write_inputs(Path(tmp), declared=2)
            self.assertTrue(any("declared 2 club candidates" in e for e in validate_intake(*paths)))

    def test_rejects_no_data_state_with_candidates(self):
        with tempfile.TemporaryDirectory() as tmp:
            paths = self.write_inputs(Path(tmp), status="OFFICIAL_ENDPOINT_NO_DATA")
            self.assertTrue(any("no-data status conflicts" in e for e in validate_intake(*paths)))


if __name__ == "__main__":
    unittest.main()
