# DOC-111 — Real-Photo Artwork Discovery Benchmark

- Version: 0.2.0
- Status: IMPLEMENTED CANDIDATE — evaluator and fixture tests added; real-photo dataset and human review pending.
- Depends on: DOC-095, DOC-101, DOC-103, DOC-110.

## Purpose

Provide a reproducible way to measure artwork candidate triage and human review on a real, human-adjudicated photo sample. This closes a measurement gap; it does not automate identity verification or artwork approval.

## Dataset contract

Each sample records:
- stable candidate ID and query ID, source page URL, source-license label and SHA-256 of the source image;
- at least two individual `reviews[]` records, each with a distinct pseudonymous reviewer ID, independent subject/moment labels, mask-edge label and review duration;
- a `reviewerIds` register matching those records, a matching `independentReviewerCount`, and a separate `adjudicatorId` not present in the reviewer list;
- a final `adjudication` record whose labels must match the evaluated sample. If reviewers disagree, the adjudicator must provide a rationale of at least 20 characters;
- the ranker's hard-reject decision, score and rank within its query;
- review time in seconds;
- composition mode and mask-edge defect severity (for isolated cutouts only).

The evaluator rejects missing source provenance, duplicate candidate IDs, duplicate ranks within a query, malformed hashes, non-adjudicated samples, duplicate reviewer identities, reviewer-register mismatches, an adjudicator who is also one of the reviewers, mismatched reviewer counts, fewer than two individual review records, review-duration aggregates that do not match the individual records, adjudication labels that do not match the final labels, missing disagreement rationale, invalid rank/score/time, and inconsistent mask-edge labels. Reviewer IDs should be pseudonymous study identifiers, not names, email addresses or other personal data.

## Reported metrics

- Hard-reject false-reject count/rate among fully relevant samples.
- Count/rate of candidates left triage-eligible despite a subject or moment mismatch. This is not an approval false-positive; all candidates still require human review.
- Macro Recall@K over queries containing at least one fully relevant candidate.
- Mean Reciprocal Rank aggregated per query; queries without any relevant candidate contribute zero.
- Mean human review time.
- Isolated-cutout mask-edge defect count/rate and major-defect count.

Metrics return null where a denominator is zero. The evaluator never converts missing data to zero.

## Acceptance and limitations

- The dataset must contain real photographs and source records. Synthetic fixtures are permitted only for unit-testing evaluator behavior, never as benchmark evidence.
- At least two independent human reviews and adjudication are required per sample.
- Identity, moment, source rights and visual suitability remain human decisions.
- Results apply only to the dataset and annotation policy version reported. They do not establish production quality or legal permission.
- No production threshold is defined by this tool. Thresholds require review of a sufficiently representative sample and error costs.

## Usage

```bash
python tools/card_seasons/evaluate_artwork_benchmark.py path/to/adjudicated_dataset.json --top-k 5 --output benchmark-report.json
python -m unittest discover -s tools/card_seasons/tests -p "test_evaluate_artwork_benchmark.py" -v
```
