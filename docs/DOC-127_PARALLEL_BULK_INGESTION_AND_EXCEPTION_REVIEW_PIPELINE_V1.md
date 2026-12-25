# DOC-127 — Parallel Bulk Ingestion and Exception-Driven Review Pipeline v1

- Date: 2026-12-25
- Version: 1.0.0
- Status: **PIPELINE DESIGN / CANDIDATE TRIAGE ONLY — NOT DATA ACCEPTANCE**
- Parent: DOC-119, DOC-120, DOC-121, DOC-122, DOC-123, DOC-124, DOC-125, DOC-126
- Governing decisions: DEC-024 (five 2026/27 leagues), DEC-025 (SS 26/27 initial card-system season)
- Implementation branch: `data/season-catalog-completion-v1-20261224`
- Scope: parallel collection and batch processing of source-backed season data.
- Explicit non-scope: canonical approval, invented records, numerical player ratings, OVR, DNA scoring, gameplay/runtime/physics changes, card-family release approval, image generation and mass image optimization.

## 1. Decision and objective

Replace the serial, club-by-club workflow with five concurrent league workstreams and a common ingestion/triage layer. The objective is to reduce repeated manual work while preserving the evidence and approval standard.

The pipeline automates:
1. source manifest execution and collection scheduling;
2. immutable source snapshot capture and provenance;
3. schema validation and field normalization without overwriting raw values;
4. deterministic duplicate detection and candidate crosswalk generation;
5. conflict/anomaly detection and exception queue creation;
6. coverage, freshness, failure and review-effort reporting;
7. reproducible reruns from the same source snapshot.

The pipeline does **not** decide that a player is legally registered, that a manager is incumbent, that an appearance occurred, that a tactical interpretation is true, or that an identity is canonical merely because an automated match looks strong.

## 2. Parallel workstreams

Run these workstreams concurrently under the same frozen scope and evidence-policy version:

| Workstream | Population | Collection focus | Current known status |
|---|---|---|---|
| Premier League | 20 clubs | Official squad lists, club profiles, match/appearance sources, manager appointments | 22 Arsenal first-team name candidates and provider-native crosswalk pilot; not complete |
| La Liga | 20 clubs | Official club squad pages, competition records, match/appearance sources, manager appointments | Source family identified; bulk club capture outstanding |
| Bundesliga | 18 clubs | Official DFB/club squad pages, competition records, match/appearance sources, manager appointments | Source family identified; bulk club capture outstanding |
| Serie A | 20 clubs | Official club squad pages, corroboration and stable snapshots | Roma page held under DOC-124 source-quality review; do not bulk-ingest its 31 displayed names |
| Ligue 1 | 18 clubs | Official club first-team pages, competition records, match/appearance sources | Monaco and Marseille page families found; remaining club capture outstanding; Data Zone statistics are not registration rosters |

Arsenal remains a pilot for testing crosswalk quality, not a gate that blocks other league workstreams. A source-quality hold in one league must not stop independent work in other leagues.

## 3. Work graph and gates

```text
Approved scope + source policy + snapshot cutoff
                    |
        +-----------+-----------+-----------+-----------+
        |           |           |           |           |
       PL         La Liga    Bundesliga   Serie A     Ligue 1
        |           |           |           |           |
   source capture / immutable snapshots / source health
        +-----------+-----------+-----------+-----------+
                    |
         normalize + validate + hash + deduplicate
                    |
       entity candidate matching + claim-level evidence
                    |
       +------------+-------------------------------+
       |                                            |
  batch-review-ready                         exception/quarantine
       |                                            |
  sampled QA + reviewer                         human resolution
       +----------------------+---------------------+
                              |
                  reviewed candidate dataset
                              |
          completeness / coverage / unresolved report
                              |
                    owner acceptance gate
                              |
                     ten real previews
                              |
                user approval of ten previews
                              |
                scale image optimization
```

A workstream can progress independently through collection and structural QA. The final data-completion acceptance remains a shared gate for card design and previews.

## 4. Frozen run manifest

Every ingestion run must record:
- immutable `run_id`, pipeline version and code commit;
- scope decision references (DEC-024/025);
- exact `source_cutoff_at` in UTC, once approved;
- evidence-policy version and normalization-rule version;
- requested league, club, source adapter and claim types;
- source terms/access constraints, rate limits and allowed collection method;
- run start/end timestamps, status and per-source checkpoints;
- source snapshot IDs, retrieval timestamps, content hashes and archive locations;
- retry count, failure class and quarantined records;
- output artifact hashes and reviewer decisions.

Do not invent the cutoff timestamp or eligibility rule. DOC-120's unresolved temporal and eligibility policy fields remain blocking for affected approval claims.

## 5. Source adapters and safe collection

Use adapters with a common interface, but keep source-specific parsing isolated:
- official league/competition adapter;
- official club roster/profile adapter;
- official federation/association adapter;
- approved statistics-provider adapter;
- match/appearance evidence adapter;
- manager appointment/tenure adapter.

Each adapter must declare:
- publisher and source authority category;
- supported claim types (e.g. squad-list membership is not legal registration);
- source URI patterns and exact locators;
- extraction method and version;
- pagination and completeness semantics;
- update cadence / freshness expectation;
- terms, robots, authentication and rate-limit constraints;
- fields that are explicitly unavailable.

No blanket scraping of all sites is authorized by this design. Prefer official APIs, feeds, downloadable files or documented pages. Respect access controls, source terms, robots directives and rate limits. If a source cannot be collected safely or reproducibly, create a manual snapshot task rather than bypassing controls.

## 6. Immutable raw layer and normalized layer

Keep three distinct representations:

1. **Raw source snapshot** — byte-for-byte response or approved export, source URI, retrieval timestamp, publisher, HTTP/content metadata where available, SHA-256 and archive pointer. Never overwrite a prior snapshot.
2. **Normalized candidate** — parsed fields, normalized aliases, source-native IDs, source record locator, parser version and link to raw snapshot. Preserve original strings and source values.
3. **Reviewed claim** — explicit claim type, subject/object/scope, evidence links, confidence, reviewer, decision and decision timestamp.

A corrected parser creates a new normalized output linked to the same raw snapshot. A changed source creates a new snapshot. Do not silently mutate historical evidence.

## 7. Deterministic deduplication and entity resolution

- Exact duplicate source records are detected using source namespace + source record key + normalized payload hash.
- Candidate entity matching may use provider IDs, official profile links, exact names, aliases, date/context and club/season scope.
- Names, shirt numbers, nationality or position alone are never canonical identity keys.
- Keep provider IDs namespaced; do not mint internal canonical IDs during ingestion.
- Never merge two people solely because their names match.
- Preserve source aliases, diacritics, transliteration and original display labels.
- Transfers are time-bounded club affiliations on one player identity, not duplicate Player records.
- A match candidate is a suggestion, not an identity decision.

## 8. Claim-specific evidence boundaries

The pipeline must not collapse these claims into one generic “verified player” status:

| Claim type | Suitable evidence | What it does not prove |
|---|---|---|
| Competition/club participation | Governing-body competition records | Individual player registration |
| Official squad-list membership | Official league/club squad list with date and category | Legal registration interval, match availability or appearance |
| Legal player registration | Explicit official registration/eligibility record and effective dates | Appearance or season-long tactical role |
| Match appearance/minutes | Official match sheet or reputable event data with match ID and definitions | Full legal registration history |
| Position/role | Approved vocabulary plus match sample/source evidence | Canonical identity by itself |
| Manager appointment/tenure | Official club/league appointment and exit evidence | Tactical philosophy or current incumbency after source date |
| Tactical behavior | Representative match samples and analyst review | A permanent trait or an automatic game modifier |
| Image identity/moment | Source image and claim-specific player/match context | Rights clearance or permission for commercial use |

A source only supports the claim it actually contains. Publication date, retrieval date, event date and effective registration dates remain separate.

## 9. Triage classes and human review

The pipeline uses workflow classes, not a false universal probability score:

- **BATCH_REVIEW_READY** — required structural fields and provenance are present; no deterministic conflict found. This means eligible for batch review, not approved.
- **NEEDS_CORROBORATION** — evidence is partial, provider-native only where independent confirmation is required, or claim scope is narrower than the requested conclusion.
- **CONFLICT** — two or more credible records disagree on identity, club, date, category or claim value.
- **QUARANTINED** — missing mandatory provenance, malformed source data, prohibited collection path, ambiguous identity or unresolved source-quality anomaly.
- **DUPLICATE** — same source record and same normalized content already captured; retain link to the original snapshot/record.
- **REJECTED** — reviewer has explicitly rejected the record with reason; never delete its audit history.

High-quality official source data may be placed into a batch-review queue, but **no confidence tier automatically creates canonical IDs or approved season profiles**. Independent corroboration requirements remain claim-specific. Human effort is concentrated on conflicts, ambiguous identity, legal registration, material tactical claims, source anomalies and sampled QA.

## 10. Exception-driven review policy

Create review tasks for:
- name collision or uncertain alias;
- multiple possible profile IDs;
- conflicting club/season/date evidence;
- player transfer or overlapping registration interval;
- U21 vs first-team category discrepancy;
- provider profile taxonomy conflict (as in DOC-126 Saliba note);
- dynamic page with unstable or implausible roster output (DOC-124);
- manager caretaker/interim/permanent ambiguity;
- source outage, changed page structure or incomplete pagination;
- missing claim locator or non-reproducible snapshot;
- source rights/terms uncertainty for artwork.

Every task must contain the conflicting values, source links, snapshot hashes, exact locators, reason code, recommended next evidence and reviewer outcome. Never ask reviewers to rediscover the source from scratch.

## 11. Idempotency, checkpoints and failure handling

- Re-running the same source snapshot and parser version must produce the same candidate IDs, hashes and triage output.
- Use stable source-record keys and content hashes; never rely on row order.
- Checkpoint per source page/file/club and resume from the last confirmed checkpoint.
- Retry transient failures with bounded exponential backoff and jitter; do not retry permanent 4xx/permission/terms failures blindly.
- A failed source adapter must not cancel other league adapters.
- Record partial success explicitly; never label a league complete because one page succeeded.
- Parser changes require a version bump and reproducible reprocessing from raw snapshots.
- A changed record is a new version with a link to its predecessor; retain the old record and its review history.
- Use concurrency limits per publisher and global worker caps; do not overload official sites.

## 12. Coverage and throughput reporting

Generate reports by league, club, source, claim type and data layer:
- clubs discovered / expected scope denominator / source coverage;
- squad candidate rows and unique source-native IDs;
- player identity candidates / reviewed / canonicalized;
- registration claims supported / unresolved / conflicting;
- match appearance coverage and evidence freshness;
- manager candidates / tenure claims / tactical profiles;
- source pages attempted / succeeded / failed / stale;
- exact duplicates / probable duplicates / conflicts / quarantined;
- records awaiting batch review and median review age;
- percentage of records requiring human exception handling;
- processing throughput (records/hour) and source failure rate;
- unresolved policy blockers from DOC-120;
- data completeness by required deliverable.

Always display numerator and denominator. If the denominator is unknown, display **UNKNOWN**, not 100% or a guessed total. Report source coverage separately from real-world population completeness.

## 13. Parallel execution plan

### Wave A — infrastructure and source manifests
- Freeze only the already-approved scope; do not invent cutoff/eligibility policy.
- Register source adapters and source-specific collection constraints for all five leagues.
- Build raw snapshot store, normalized candidate format, deterministic hashes and run ledger.
- Run parser fixtures and synthetic test cases only; label them synthetic.

### Wave B — five concurrent collection streams
- Capture official competition and club participation evidence for all five leagues.
- Capture club roster/squad sources in parallel, with one adapter per source family.
- Capture official manager appointment sources in parallel.
- Preserve partial coverage and source-quality holds; continue unaffected clubs/leagues.
- Arsenal pilot continues as one QA sample, not the critical path for all others.

### Wave C — bulk normalization and matching
- Normalize names and source labels while retaining originals.
- Extract source-native IDs and URLs.
- Deduplicate exact records and flag likely duplicates.
- Generate candidate crosswalks and exception queues.
- Do not assign internal canonical IDs automatically.

### Wave D — evidence enrichment and review
- Enrich candidates with independent official profiles where required.
- Capture match/appearance evidence separately from roster membership.
- Human-review only exceptions and a statistically/stratified sample of batch-ready records.
- Record review outcomes and sampling methodology.

### Wave E — completeness and acceptance
- Run all structural validators, cross-record checks and coverage reports.
- Publish unresolved claims, source gaps, policy blockers and review sample results.
- Owner accepts or rejects the data-completion report.
- Only after acceptance may the ten real-player/season image preview batch be prepared.
- Only after the user accepts those ten previews may mass image optimization begin.

## 14. Implementation boundary and current limitations

The first implementation is a deterministic snapshot-to-triage processor. It accepts supplied JSONL snapshots and creates reproducible triage output. It does not yet perform live collection from five leagues, because each publisher's permitted access method, stable endpoint, rate limit and source-specific parser must be verified independently.

This is deliberate: a working batch processor is useful now; pretending that a generic crawler can safely and correctly collect every league would create false completeness.

## 15. Acceptance criteria for this pipeline milestone

- [ ] Five league workstreams are represented independently and can progress in parallel.
- [ ] Raw snapshots preserve source URI, retrieval time, locator and content hash.
- [ ] Same input snapshot produces deterministic output on rerun.
- [ ] Exact duplicates are linked, not silently deleted.
- [ ] Conflicting claims are routed to an exception queue.
- [ ] Missing provenance is quarantined.
- [ ] Candidate matching never mints canonical IDs.
- [ ] No candidate status is mistaken for registration, appearance, tactical or card eligibility approval.
- [ ] Partial source failure does not block other workstreams.
- [ ] Coverage metrics show numerator, denominator and unknowns.
- [ ] Existing DOC-120 open policy fields remain explicit blockers.
- [ ] No OVR, DNA taxonomy, attribute measurement, runtime, gameplay or physics changes.
- [ ] No ten-card image preview or mass image optimization is run by this milestone.

## 16. Current execution status

At document creation:
- five-league scope is approved, but full source capture is not complete;
- 78 club display-name candidates exist across four leagues; Ligue 1 club candidate count remains zero in the current intake due to the inspected official endpoint returning no data;
- 40 manager/club candidates exist for Premier League and Serie A, as-of-source-date only;
- 22 Arsenal first-team name candidates exist, with provider-native PL profile IDs; independent Arsenal publisher corroboration is partial;
- Serie A Roma squad-page extraction remains on source-quality hold under DOC-124;
- the player/manager canonical catalogs and complete player-season/manager-season profiles remain unpopulated;
- no real ten-card preview has been generated and no mass image optimization has run.

These counts are a dated repository snapshot, not a claim of current-world roster completeness.
