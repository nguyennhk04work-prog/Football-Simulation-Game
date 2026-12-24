import json
import unittest
from pathlib import Path
from jsonschema import Draft202012Validator, FormatChecker

ROOT = Path(__file__).resolve().parents[3]
SCHEMA_DIR = ROOT / "schemas" / "card_seasons"
FIXTURE_DIR = ROOT / "tests" / "fixtures" / "card_seasons"

class SeasonIdentitySchemaTests(unittest.TestCase):
    def test_all_schemas_are_valid_draft_2020_12(self):
        schemas = list(SCHEMA_DIR.glob("*.schema.json"))
        self.assertGreaterEqual(len(schemas), 4)
        for path in schemas:
            with self.subTest(schema=path.name):
                Draft202012Validator.check_schema(json.loads(path.read_text(encoding="utf-8")))

    def test_player_season_fixture_is_valid(self):
        fixture = json.loads((FIXTURE_DIR / "player_season_profile.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        schema = json.loads((SCHEMA_DIR / "player_season_profile.schema.json").read_text(encoding="utf-8"))
        Draft202012Validator(schema, format_checker=FormatChecker()).validate(fixture)

    def test_competition_profile_requires_parent_and_competition_season(self):
        fixture = json.loads((FIXTURE_DIR / "player_season_profile.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        fixture["scope"] = "competition"
        schema = json.loads((SCHEMA_DIR / "player_season_profile.schema.json").read_text(encoding="utf-8"))
        errors = list(Draft202012Validator(schema).iter_errors(fixture))
        self.assertTrue(errors)

    def test_sparse_competition_profile_is_valid(self):
        fixture = json.loads((FIXTURE_DIR / "player_season_profile.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        fixture.pop("identity")
        fixture.pop("purpose")
        fixture.pop("dnaMappings")
        fixture["scope"] = "competition"
        fixture["competitionSeasonId"] = "competition-season-x"
        fixture["parentSeasonProfileId"] = "parent-season-profile"
        fixture["overrides"] = {"dnaMappings": []}
        schema = json.loads((SCHEMA_DIR / "player_season_profile.schema.json").read_text(encoding="utf-8"))
        Draft202012Validator(schema, format_checker=FormatChecker()).validate(fixture)

    def test_empty_competition_override_is_rejected(self):
        fixture = json.loads((FIXTURE_DIR / "player_season_profile.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        fixture["scope"] = "competition"
        fixture["competitionSeasonId"] = "competition-season-x"
        fixture["parentSeasonProfileId"] = "parent-season-profile"
        fixture["overrides"] = {}
        schema = json.loads((SCHEMA_DIR / "player_season_profile.schema.json").read_text(encoding="utf-8"))
        self.assertTrue(list(Draft202012Validator(schema).iter_errors(fixture)))

    def test_manager_profile_fixture_is_valid(self):
        fixture = json.loads((FIXTURE_DIR / "manager_season_profile.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        schema = json.loads((SCHEMA_DIR / "manager_season_profile.schema.json").read_text(encoding="utf-8"))
        Draft202012Validator(schema, format_checker=FormatChecker()).validate(fixture)

    def test_manager_season_scope_rejects_competition_season_id(self):
        fixture = json.loads((FIXTURE_DIR / "manager_season_profile.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        fixture["competitionSeasonId"] = "competition-season-x"
        schema = json.loads((SCHEMA_DIR / "manager_season_profile.schema.json").read_text(encoding="utf-8"))
        self.assertTrue(list(Draft202012Validator(schema).iter_errors(fixture)))

    def test_evidence_record_fixture_is_valid(self):
        fixture = json.loads((FIXTURE_DIR / "evidence_record.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        schema = json.loads((SCHEMA_DIR / "evidence_record.schema.json").read_text(encoding="utf-8"))
        Draft202012Validator(schema, format_checker=FormatChecker()).validate(fixture)

    def test_card_family_fixture_is_valid(self):
        fixture = json.loads((FIXTURE_DIR / "card_family.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        schema = json.loads((SCHEMA_DIR / "card_family.schema.json").read_text(encoding="utf-8"))
        Draft202012Validator(schema, format_checker=FormatChecker()).validate(fixture)

    def test_card_family_release_requires_explicit_owner_approval(self):
        fixture = json.loads((FIXTURE_DIR / "card_family.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        fixture["registryStatus"] = "approved_for_release"
        schema = json.loads((SCHEMA_DIR / "card_family.schema.json").read_text(encoding="utf-8"))
        self.assertTrue(list(Draft202012Validator(schema).iter_errors(fixture)))

    def test_competition_profile_rejects_duplicated_full_profile_fields(self):
        fixture = json.loads((FIXTURE_DIR / "player_season_profile.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        fixture["scope"] = "competition"
        fixture["competitionSeasonId"] = "competition-season-x"
        fixture["parentSeasonProfileId"] = "parent-season-profile"
        fixture["overrides"] = {}
        schema = json.loads((SCHEMA_DIR / "player_season_profile.schema.json").read_text(encoding="utf-8"))
        self.assertTrue(list(Draft202012Validator(schema).iter_errors(fixture)))

    def test_season_profile_rejects_competition_parent_fields(self):
        fixture = json.loads((FIXTURE_DIR / "player_season_profile.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        fixture["competitionSeasonId"] = "competition-season-x"
        schema = json.loads((SCHEMA_DIR / "player_season_profile.schema.json").read_text(encoding="utf-8"))
        self.assertTrue(list(Draft202012Validator(schema).iter_errors(fixture)))

    def test_dna_taxonomy_rejects_unapproved_group(self):
        fixture = json.loads((FIXTURE_DIR / "player_season_profile.example.json").read_text(encoding="utf-8"))
        fixture.pop("$schemaFile")
        fixture["dnaMappings"][0]["groupKey"] = "personality"
        schema = json.loads((SCHEMA_DIR / "player_season_profile.schema.json").read_text(encoding="utf-8"))
        self.assertTrue(list(Draft202012Validator(schema).iter_errors(fixture)))

if __name__ == "__main__":
    unittest.main()
