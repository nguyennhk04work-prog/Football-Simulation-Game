import unittest

from tools.card_seasons.adapt_pscis_candidates import CandidateExportError, build_candidates


def fixture():
    return {
        "schemaVersion": "1.0.0",
        "players": [{
            "playerId": "player:001", "displayName": "Example Player",
            "identityStatus": "verified", "identityEvidence": ["https://source.test/player"]
        }],
        "seasonProfiles": [{
            "seasonProfileId": "profile:001", "playerId": "player:001",
            "seasonLabel": "2007-08", "profileStatus": "verified",
            "seasonEvidence": ["https://source.test/season"]
        }],
        "cardVariants": [{
            "cardVariantId": "variant:001", "seasonProfileId": "profile:001",
            "variantLabel": "SS08", "variantStatus": "verified",
            "variantEvidence": ["https://source.test/variant"],
            "artworkMomentBrief": "A documented match moment",
            "momentEvidence": ["https://source.test/moment"]
        }]
    }


class PscisCandidateAdapterTests(unittest.TestCase):
    def test_preserves_ids_and_separates_evidence(self):
        result = build_candidates(fixture())
        self.assertEqual(result["candidateCount"], 1)
        candidate = result["candidates"][0]
        self.assertEqual(candidate["subjectId"], "player:001")
        self.assertEqual(candidate["seasonProfileId"], "profile:001")
        self.assertEqual(candidate["cardVariantId"], "variant:001")
        self.assertEqual(candidate["identityEvidence"], ["https://source.test/player"])
        self.assertEqual(candidate["momentEvidence"], ["https://source.test/moment"])
        self.assertIsNone(candidate["canonicalSeasonId"])
        self.assertEqual(candidate["pr65Status"], "not_created")

    def test_rejects_duplicate_player_ids(self):
        data = fixture()
        data["players"].append(dict(data["players"][0]))
        with self.assertRaisesRegex(CandidateExportError, "duplicate playerId"):
            build_candidates(data)

    def test_rejects_missing_player_crosswalk(self):
        data = fixture()
        data["seasonProfiles"][0]["playerId"] = "unknown"
        with self.assertRaisesRegex(CandidateExportError, "unknown playerId"):
            build_candidates(data)

    def test_rejects_unknown_profile_reference(self):
        data = fixture()
        data["cardVariants"][0]["seasonProfileId"] = "unknown"
        with self.assertRaisesRegex(CandidateExportError, "unknown seasonProfileId"):
            build_candidates(data)

    def test_rejects_unverified_player(self):
        data = fixture()
        data["players"][0]["identityStatus"] = "pending"
        with self.assertRaisesRegex(CandidateExportError, "not verified"):
            build_candidates(data)

    def test_rejects_non_https_evidence(self):
        data = fixture()
        data["cardVariants"][0]["momentEvidence"] = ["http://source.test/moment"]
        with self.assertRaisesRegex(CandidateExportError, "non-HTTPS"):
            build_candidates(data)

    def test_rejects_missing_exact_moment(self):
        data = fixture()
        data["cardVariants"][0]["artworkMomentBrief"] = " "
        with self.assertRaisesRegex(CandidateExportError, "artworkMomentBrief"):
            build_candidates(data)

    def test_rejects_duplicate_variant_ids(self):
        data = fixture()
        data["cardVariants"].append(dict(data["cardVariants"][0]))
        with self.assertRaisesRegex(CandidateExportError, "duplicate cardVariantId"):
            build_candidates(data)


if __name__ == "__main__":
    unittest.main()
