import unittest
from tools.card_seasons.triage_bulk_source_records import triage_records

def row(**overrides):
    value = {
        "source_record_id": "SRC-1", "source_url": "https://league.example/roster",
        "retrieved_at": "2026-12-25T00:00:00Z", "entity_type": "player",
        "source_display_name": "Example Player", "claim_type": "squad_list_membership",
        "claim_scope": "club-x/2026-27", "claim_value": "first_team",
        "evidence_locator": "section 2, row 1", "source_authority": "official_league"
    }
    value.update(overrides)
    return value

class BulkTriageTests(unittest.TestCase):
    def test_batch_ready_is_not_approval(self):
        item = triage_records([row()])["records"][0]
        self.assertEqual(item["triage"], "BATCH_REVIEW_READY")
        self.assertEqual(triage_records([row()])["policy"],
                         "candidate_triage_only_no_canonicalization")

    def test_missing_provenance_is_quarantined(self):
        item = triage_records([row(evidence_locator="")])["records"][0]
        self.assertEqual(item["triage"], "QUARANTINED")

    def test_non_https_source_is_quarantined(self):
        item = triage_records([row(source_url="http://league.example")])["records"][0]
        self.assertEqual(item["triage"], "QUARANTINED")

    def test_unknown_authority_is_quarantined(self):
        item = triage_records([row(source_authority="unknown")])["records"][0]
        self.assertEqual(item["triage"], "QUARANTINED")

    def test_exact_duplicate_is_linked(self):
        report = triage_records([row(), row()])
        self.assertEqual(report["records"][1]["triage"], "DUPLICATE")
        self.assertIn("duplicate_of_record_hash", report["records"][1])

    def test_conflicting_claim_values_are_flagged(self):
        report = triage_records([row(), row(source_record_id="SRC-2", claim_value="u21")])
        self.assertEqual([x["triage"] for x in report["records"]], ["CONFLICT", "CONFLICT"])

    def test_secondary_source_requires_corroboration(self):
        item = triage_records([row(source_authority="reputable_reporting")])["records"][0]
        self.assertEqual(item["triage"], "NEEDS_CORROBORATION")

    def test_different_scope_is_not_false_conflict(self):
        report = triage_records([row(), row(source_record_id="SRC-2", claim_value="u21",
                                             claim_scope="club-y/2026-27")])
        self.assertEqual([x["triage"] for x in report["records"]],
                         ["BATCH_REVIEW_READY", "BATCH_REVIEW_READY"])

    def test_output_is_deterministic(self):
        records = [row(), row(source_record_id="SRC-2", claim_value="u21")]
        self.assertEqual(triage_records(records), triage_records(records))

if __name__ == "__main__":
    unittest.main()
