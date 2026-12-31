# DOC-111 — Real-Photo Artwork Discovery Benchmark

- Version: 0.3.0
- Status: IMPLEMENTED CANDIDATE — metadata/review evaluator and local source-asset integrity verifier are implemented; real-photo dataset and human review pending.
- Depends on: DOC-095, DOC-101, DOC-103, DOC-110.

## Purpose

Provide a reproducible way to measure artwork candidate triage and human review on a real, human-adjudicated photo sample. This closes a measurement gap; it does not automate identity verification or artwork approval.

## Dataset contract

Each sample records:
- stable candidate ID and query ID, source page URL, source-license label, SHA-256 of the source image, and a relative POSIX `sourceImagePath` inside a separately managed asset bundle;
- at least two individual `reviews[]` records, each with a distinct pseudonymous reviewer ID, independent subject/moment labels, mask-edge label and review duration;
- a `reviewerIds` register matching those records, a matching `independentReviewerCount`, and a separate `adjudicatorId` not present in the reviewer list;
- a final `adjudication` record whose labels must match the evaluated sample. If reviewers disagree, the adjudicator must provide a rationale of at least 20 characters;
- the ranker's hard-reject decision, score and rank within its query;
- review time in seconds;
- composition mode and mask-edge defect severity (for isolated cutouts only).

The asset bundle is stored separately from the repository because photographs may be licensed, restricted, or contain personal data. Its directory layout must preserve the relative paths recorded in the dataset. Do not commit source photographs or reviewer identity data to Git.

The evaluator rejects missing source provenance, duplicate candidate IDs, duplicate ranks within a query, malformed hashes, non-adjudicated samples, duplicate reviewer identities, reviewer-register mismatches, an adjudicator who is also one of the reviewers, mismatched reviewer counts, fewer than two individual review records, review-duration aggregates that do not match the individual records, adjudication labels that do not match the final labels, missing disagreement rationale, invalid rank/score/time, and inconsistent mask-edge labels. Reviewer IDs should be pseudonymous study identifiers, not names, email addresses or other personal data.

The asset verifier first runs the complete benchmark metadata/reviewer/adjudication evaluator and refuses to inspect assets unless that gate passes. It then requires `sourceImagePath` to be a relative POSIX path contained by the explicit asset root. It rejects missing files, parent traversal, symbolic-link path components, non-regular files, hash mismatches, unsupported formats and images that cannot be fully decoded. Accepted static source formats are JPEG, PNG and WebP. This verifies byte integrity and decodability only; it does not authenticate provenance or rights.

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
- No production threshold is defined by these tools. Thresholds require review of a sufficiently representative sample and error costs.
- A successful asset-integrity report is not a benchmark-quality result, reviewer approval or permission to use the photograph.

## Usage

```bash
python tools/card_seasons/evaluate_artwork_benchmark.py path/to/adjudicated_dataset.json --top-k 5 --output benchmark-report.json
python tools/card_seasons/verify_artwork_benchmark_assets.py path/to/adjudicated_dataset.json --asset-root /path/to/private-photo-bundle --output asset-integrity-report.json
python -m unittest discover -s tools/card_seasons/tests -p "test_evaluate_artwork_benchmark.py" -v
python -m unittest discover -s tools/card_seasons/tests -p "test_verify_artwork_benchmark_assets.py" -v
```
