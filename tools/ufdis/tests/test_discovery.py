"""Tests for provider-neutral source discovery and candidate intake."""
from __future__ import annotations

import tempfile
import unittest
from pathlib import Path

from tools.ufdis.discovery import (
    DiscoveryQueryPlanner, DiscoveryScope, SearchHit, SourceCandidateIntake,
    evaluate_candidate, normalize_candidate_url,
)


class DiscoveryPlannerTests(unittest.TestCase):
    def test_planner_is_deterministic_and_covers_scope_dimensions(self):
        scope = DiscoveryScope(countries=("ENG",), competitions=("Premier League",),
            seasons=("SS26", "SS25"), entity_types=("player",),
            claim_types=("squad_list_membership",))
        planner = DiscoveryQueryPlanner()
        first = planner.plan(scope)
        second = planner.plan(scope)
        self.assertEqual(first, second)
        self.assertEqual(len(first), 2)
        self.assertTrue(all("Premier League" in item.text for item in first))
        self.assertEqual({item.season for item in first}, {"SS26", "SS25"})

    def test_query_limit_prevents_accidental_cartesian_explosion(self):
        planner = DiscoveryQueryPlanner(max_queries=1)
        with self.assertRaisesRegex(ValueError, "discovery_query_limit_exceeded"):
            planner.plan(DiscoveryScope(countries=("ENG", "ESP"), entity_types=("player",)))

    def test_url_normalization_and_unsafe_scheme_rejection(self):
        self.assertEqual(normalize_candidate_url(
            "https://EXAMPLE.com/path?utm_source=x&season=2026#section"),
            "https://example.com/path?season=2026")
        with self.assertRaisesRegex(ValueError, "candidate_url_must_be_https"):
            normalize_candidate_url("http://example.com")
        with self.assertRaisesRegex(ValueError, "candidate_url_must_not_contain_credentials"):
            normalize_candidate_url("https://user:pass@example.com")


class CandidateIntakeTests(unittest.IsolatedAsyncioTestCase):
    async def test_candidate_and_observation_are_deduplicated_separately(self):
        with tempfile.TemporaryDirectory() as directory:
            intake = SourceCandidateIntake(str(Path(directory) / "discovery.sqlite3"))
            query = DiscoveryQueryPlanner().plan(DiscoveryScope(
                countries=("ENG",), competitions=("Premier League",),
                seasons=("SS26",), entity_types=("player",),
                claim_types=("squad_list_membership",)))[0]
            hit = SearchHit("Official squad page", "https://example.com/squad?utm_source=search",
                            "Synthetic snippet", "Example Publisher")
            first = await intake.ingest("test.search", query, [hit])
            second = await intake.ingest("test.search", query, [hit])
            self.assertEqual(first, second)
            candidate = await intake.get_candidate(first[0])
            self.assertEqual(candidate["status"], "discovered")
            self.assertEqual(len(candidate["observations"]), 1)
            self.assertFalse(candidate["evaluation"]["collectionApproved"])

    async def test_same_url_from_two_providers_keeps_both_observations(self):
        with tempfile.TemporaryDirectory() as directory:
            intake = SourceCandidateIntake(str(Path(directory) / "discovery.sqlite3"))
            query = DiscoveryQueryPlanner().plan(DiscoveryScope())[0]
            hit = SearchHit("League data", "https://league.example/data")
            one = await intake.ingest("provider.one", query, [hit])
            two = await intake.ingest("provider.two", query, [hit])
            self.assertEqual(one[0], two[0])
            candidate = await intake.get_candidate(one[0])
            self.assertEqual(len(candidate["observations"]), 2)

    def test_evaluation_never_assigns_authority_or_approval(self):
        result = evaluate_candidate("https://league.example/squad", "Squad", "League")
        self.assertEqual(result["authorityClass"], "unknown")
        self.assertEqual(result["supportedClaimTypes"], [])
        self.assertFalse(result["collectionApproved"])


if __name__ == "__main__":
    unittest.main()
