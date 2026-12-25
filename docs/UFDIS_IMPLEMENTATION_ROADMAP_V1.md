# UFDIS Implementation Roadmap v1

- Date: 2026-12-25
- Status: PROPOSED EXECUTION PLAN
- Architecture authority: `docs/UFDIS_ARCHITECTURE_AND_TECHNICAL_SPECIFICATION_V1.md`

## Delivery rule

Build a vertical slice that can be run and tested before adding breadth. Do not build a large crawler first. Every phase must produce observable artifacts and tests. Keep the UFDIS branch separate from PR63–PR66 until integration dependencies are reviewed.

## Phase 0 — Foundation contracts
Deliver:
- architecture and domain boundaries;
- source manifest schema;
- claim/evidence schema;
- entity candidate schema;
- adapter interface contract;
- synthetic fixtures and schema tests.
Exit: schemas are structurally valid; no field implies canonical approval by default.

## Phase 1 — Source registry
Deliver:
- publisher/source records;
- source access review and supported claim declarations;
- adapter registry and version metadata;
- source health/freshness state;
- registry validation and tests.
Exit: a source cannot enter approved collection state without access review, terms/rate limits, supported claim types and owner/reviewer provenance.

## Phase 2 — Acquisition framework
Deliver:
- adapter protocol and capability declaration;
- run/task/attempt/checkpoint models;
- bounded concurrency per publisher;
- retry classification and resumability;
- immutable snapshot interface and content hashing.
Exit: deterministic fixture adapters can run concurrently, resume after injected failure, and cannot exceed configured per-publisher limits.

## Phase 3 — Normalization and triage
Reuse DOC-127 where compatible:
- parser versioning;
- raw-to-normalized lineage;
- deterministic deduplication;
- conflict and quarantine routing;
- idempotent reruns.
Exit: same snapshot and parser version produce identical outputs; malformed provenance is quarantined.

## Phase 4 — Evidence and verification
Deliver:
- atomic claim model;
- claim-type policy registry;
- source authority and directness rules;
- conflict detection and evidence sufficiency evaluation;
- reviewer decisions and audit trail.
Exit: tests prove a squad-list record cannot satisfy legal-registration or appearance claims without suitable evidence.

## Phase 5 — Identity resolution
Deliver:
- namespaced source IDs;
- candidate matching with explainable signals;
- merge/split review workflow;
- canonical ID minting only after approval.
Exit: ambiguous same-name entities are never auto-merged; provider identifiers remain namespaced.

## Phase 6 — Historical model
Deliver:
- temporal affiliations and manager tenures;
- valid-time and recorded-time history;
- transfer/loan events;
- competition/season editions and calendar variations.
Exit: historical changes can be corrected without deleting prior assertions; unknown interval boundaries remain unknown.

## Phase 7 — Coverage and exception operations
Deliver:
- coverage denominators and unknown denominator handling;
- source health and schema drift reports;
- review queue and sampled QA;
- throughput and failure metrics.
Exit: dashboards distinguish source coverage, population coverage, claim verification and canonical approval.

## Phase 8 — PSCIS integration
Deliver:
- versioned export schema;
- explicit crosswalk and approved claim references;
- validation against PSCIS contract;
- dry-run import and reconciliation report.
Exit: export cannot change OVR, DNA, traits, gameplay, physics or card balance.

## Parallelization model

Parallelize only independent work:
- source discovery for different publishers;
- historical research for different competitions;
- adapter development against stable contract;
- schema and test development;
- claim-policy review by claim type.

Serialize shared-state mutations:
- canonical ID minting;
- entity merge/split;
- policy version activation;
- production export release.

## Initial pilot strategy

Use synthetic fixtures to prove framework behavior. Then select one permitted source adapter with clear terms and reproducible access as a technical pilot. Do not assume Arsenal or any one league is a universal parser template. The five 2026/27 leagues remain independent workstreams; a source-quality hold in one must not block others.

## Out of scope until separately approved

- scraping behind access controls or prohibited terms;
- automatic canonical approval;
- speculative historical data reconstruction;
- player ratings, OVR, DNA and gameplay changes;
- artwork generation and image mass optimization.
