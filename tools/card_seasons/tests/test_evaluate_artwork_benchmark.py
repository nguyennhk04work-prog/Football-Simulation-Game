import unittest

from evaluate_artwork_benchmark import evaluate_dataset, validate_dataset


def sample(candidate_id, rank, subject=True, moment=True, rejected=False,
           mode="contextual_group", edge="not_applicable", seconds=12.0,
           query_id="query-1"):
    return {
        "candidateId": candidate_id,
        "queryId": query_id,
        "sourceImageSha256": "a" * 64,
        "sourcePageUrl": "https://example.org/photo",
        "sourceLicense": "CC BY 4.0",
        "subjectMatch": subject,
        "momentMatch": moment,
        "rankerHardReject": rejected,
        "rankerScore": 0.7,
        "rankerRank": rank,
        "independentReviewerCount": 2,
        "reviewerIds": ["reviewer-a", "reviewer-b"],
        "adjudicatorId": "adjudicator-c",
        "reviews": [
            {"reviewerId": "reviewer-a", "subjectMatch": subject, "momentMatch": moment,
             "maskEdgeDefectSeverity": edge, "reviewSeconds": seconds},
            {"reviewerId": "reviewer-b", "subjectMatch": subject, "momentMatch": moment,
             "maskEdgeDefectSeverity": edge, "reviewSeconds": seconds},
        ],
        "adjudication": {
            "adjudicatorId": "adjudicator-c", "subjectMatch": subject,
            "momentMatch": moment, "maskEdgeDefectSeverity": edge,
            "rationale": "Independent reviews agree on subject, moment and visual edge quality."
        },
        "adjudicated": True,
        "reviewSeconds": seconds,
        "compositionMode": mode,
        "maskEdgeDefectSeverity": edge,
    }


def dataset(samples):
    return {
        "schemaVersion": 1,
        "datasetId": "real-photo-pilot-v1",
        "annotationPolicyVersion": "1.0.0",
        "samples": samples,
    }


class ArtworkBenchmarkTests(unittest.TestCase):
    def test_reports_rank_recall_false_reject_and_review_quality(self):
        data = dataset([
            sample("relevant-top", 1),
            sample("relevant-rejected", 8, rejected=True),
            sample("wrong-moment", 2, moment=False),
            sample("cutout-defect", 3, subject=False, mode="isolated_cutout",
                   edge="major", seconds=30),
        ])
        report = evaluate_dataset(data, top_k=3)
        self.assertEqual(report["sampleCount"], 4)
        self.assertEqual(report["fullyRelevantCount"], 2)
        self.assertEqual(report["rankerTriage"]["hardRejectFalseRejectCount"], 1)
        self.assertEqual(report["rankerTriage"]["hardRejectFalseRejectRate"], 0.5)
        self.assertEqual(report["rankerTriage"]["eligibleWrongSubjectOrMomentCount"], 2)
        self.assertEqual(report["ranking"]["macroRecallAtK"], 0.5)
        self.assertEqual(report["ranking"]["meanReciprocalRank"], 1.0)
        self.assertEqual(report["humanReview"]["maskEdgeDefectCount"], 1)
        self.assertEqual(report["humanReview"]["majorMaskEdgeDefectCount"], 1)
        self.assertIn("not approved", report["rankerTriage"]["interpretation"])

    def test_mrr_is_aggregated_per_query_and_empty_queries_contribute_zero(self):
        data = dataset([
            sample("q1-wrong", 1, subject=False, query_id="q1"),
            sample("q1-relevant", 2, query_id="q1"),
            sample("q2-wrong", 1, moment=False, query_id="q2"),
        ])
        report = evaluate_dataset(data, top_k=1)
        self.assertEqual(report["queryCount"], 2)
        self.assertEqual(report["ranking"]["queriesWithRelevantCandidates"], 1)
        self.assertEqual(report["ranking"]["queriesWithoutRelevantCandidates"], 1)
        self.assertEqual(report["ranking"]["macroRecallAtK"], 0.0)
        self.assertEqual(report["ranking"]["meanReciprocalRank"], 0.25)

    def test_rejects_duplicate_rank_within_query(self):
        data = dataset([sample("a", 1), sample("b", 1)])
        self.assertTrue(any("rankerRank is duplicated" in e for e in validate_dataset(data)))

    def test_requires_two_independent_reviewers_and_adjudication(self):
        row = sample("one-reviewer", 1)
        row["independentReviewerCount"] = 1
        row["adjudicated"] = False
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("independentReviewerCount" in e for e in errors))
        self.assertTrue(any("adjudicated must be true" in e for e in errors))

    def test_rejects_duplicate_candidate_ids_and_bad_hash(self):
        first = sample("duplicate", 1)
        second = sample("duplicate", 2)
        second["sourceImageSha256"] = "not-a-hash"
        errors = validate_dataset(dataset([first, second]))
        self.assertTrue(any("duplicated" in e for e in errors))
        self.assertTrue(any("sourceImageSha256" in e for e in errors))

    def test_requires_mask_edge_label_for_cutout_only(self):
        row = sample("cutout", 1, mode="isolated_cutout", edge="not_applicable")
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("required for isolated_cutout" in e for e in errors))

    def test_rejects_mask_edge_label_for_contextual_group(self):
        row = sample("group", 1, edge="minor")
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("must be not_applicable" in e for e in errors))

    def test_no_relevant_samples_yields_null_recall_not_division_error(self):
        report = evaluate_dataset(dataset([sample("wrong", 1, subject=False)]))
        self.assertIsNone(report["ranking"]["macroRecallAtK"])
        self.assertIsNone(report["rankerTriage"]["hardRejectFalseRejectRate"])

    def test_malformed_mode_and_severity_types_fail_closed(self):
        row = sample("malformed", 1)
        row["compositionMode"] = []
        row["maskEdgeDefectSeverity"] = {}
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("compositionMode" in e for e in errors))
        self.assertTrue(any("maskEdgeDefectSeverity" in e for e in errors))

    def test_source_page_requires_https(self):
        row = sample("insecure-source", 1)
        row["sourcePageUrl"] = "http://example.org/photo"
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("sourcePageUrl must be an HTTPS URL" in e for e in errors))


    def test_requires_distinct_pseudonymous_reviewer_ids_and_independent_adjudicator(self):
        row = sample("reviewer-provenance", 1)
        row["reviewerIds"] = ["reviewer-a", "reviewer-a"]
        row["adjudicatorId"] = "reviewer-a"
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("reviewerIds must be unique" in e for e in errors))
        self.assertTrue(any("adjudicatorId must be independent" in e for e in errors))

    def test_reviewer_count_must_match_reviewer_id_list(self):
        row = sample("reviewer-count", 1)
        row["independentReviewerCount"] = 3
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("must equal len(reviewerIds)" in e for e in errors))

    def test_reviewer_ids_must_be_non_empty_strings(self):
        row = sample("reviewer-invalid", 1)
        row["reviewerIds"] = ["reviewer-a", {"id": "reviewer-b"}]
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("reviewerIds must be an array" in e for e in errors))

    def test_rejects_missing_adjudicator_identity(self):
        row = sample("missing-adjudicator", 1)
        row["adjudicatorId"] = ""
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("adjudicatorId must be a non-empty" in e for e in errors))


    def test_reviewer_records_must_match_reviewer_identity_register(self):
        row = sample("review-list-mismatch", 1)
        row["reviews"][1]["reviewerId"] = "reviewer-c"
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("reviewerIds must match" in e for e in errors))

    def test_reviewer_seconds_must_match_reported_mean(self):
        row = sample("review-time-mismatch", 1)
        row["reviews"][1]["reviewSeconds"] = 30
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("must equal the mean" in e for e in errors))

    def test_adjudication_must_match_final_labels_and_have_rationale(self):
        row = sample("adjudication-mismatch", 1)
        row["adjudication"]["momentMatch"] = False
        row["adjudication"]["rationale"] = ""
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("adjudication.momentMatch must match" in e for e in errors))
        self.assertTrue(any("rationale must be a non-empty" in e for e in errors))

    def test_disagreement_requires_explanatory_adjudication_rationale(self):
        row = sample("disagreement", 1)
        row["reviews"][1]["momentMatch"] = False
        row["adjudication"]["rationale"] = "Agreed."
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("explain reviewer disagreement" in e for e in errors))

    def test_adjudication_rationale_documents_disagreement(self):
        row = sample("resolved-disagreement", 1)
        row["reviews"][1]["momentMatch"] = False
        row["adjudication"]["rationale"] = (
            "Reviewer B interpreted the sequence as a different match phase; "
            "source caption and image context support the final moment label."
        )
        self.assertEqual(validate_dataset(dataset([row])), [])

    def test_review_records_require_boolean_labels_and_valid_edge_severity(self):
        row = sample("bad-review-record", 1)
        row["reviews"][0]["subjectMatch"] = "yes"
        row["reviews"][0]["maskEdgeDefectSeverity"] = "unknown"
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("reviews[0].subjectMatch must be boolean" in e for e in errors))
        self.assertTrue(any("reviews[0].maskEdgeDefectSeverity is invalid" in e for e in errors))


    def test_empty_reviews_fail_validation_without_crashing(self):
        row = sample("empty-reviews", 1)
        row["reviews"] = []
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("reviews must contain at least two" in e for e in errors))

    def test_non_object_review_records_fail_validation_without_crashing(self):
        row = sample("non-object-review", 1)
        row["reviews"] = [None, None]
        errors = validate_dataset(dataset([row]))
        self.assertTrue(any("reviews[0] must be an object" in e for e in errors))

    def test_invalid_top_k_rejected(self):
        with self.assertRaisesRegex(ValueError, "top_k"):
            evaluate_dataset(dataset([sample("ok", 1)]), top_k=0)


if __name__ == "__main__":
    unittest.main()
