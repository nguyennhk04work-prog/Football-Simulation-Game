"""Schema tests proving candidate/approval boundaries."""
from __future__ import annotations

import unittest

from tools.ufdis.validate_schemas import fixtures, load_schema, validate_instance


class UfdIsSchemaTests(unittest.TestCase):
    def test_all_synthetic_fixtures_validate(self):
        for filename, fixture in fixtures().items():
            with self.subTest(schema=filename):
                self.assertEqual(validate_instance(load_schema(filename), fixture), [])

    def test_approved_source_requires_approved_access_review(self):
        fixture = fixtures()["source_manifest.schema.json"]
        fixture["accessPolicy"]["termsReviewed"] = False
        self.assertNotEqual(validate_instance(load_schema("source_manifest.schema.json"), fixture), [])

    def test_approved_claim_requires_supported_verification_decision(self):
        fixture = fixtures()["claim_evidence.schema.json"]
        fixture["status"] = "approved"
        fixture["verification"] = {
            "outcome": "insufficient", "decidedAt": "2026-01-01T00:00:00Z",
            "decisionReference": "review:synthetic"
        }
        self.assertNotEqual(validate_instance(load_schema("claim_evidence.schema.json"), fixture), [])

    def test_candidate_cannot_carry_canonical_entity_id(self):
        fixture = fixtures()["entity_candidate.schema.json"]
        fixture["canonicalEntityId"] = "CANONICAL-MUST-NOT-EXIST"
        self.assertNotEqual(validate_instance(load_schema("entity_candidate.schema.json"), fixture), [])

    def test_approved_crosswalk_requires_canonical_entity_id(self):
        fixture = fixtures()["entity_candidate.schema.json"]
        fixture["status"] = "approved_crosswalk"
        self.assertNotEqual(validate_instance(load_schema("entity_candidate.schema.json"), fixture), [])


if __name__ == "__main__":
    unittest.main()
