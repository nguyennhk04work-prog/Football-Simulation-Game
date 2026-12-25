# UFDIS Source Discovery Engine v1

- Status: first executable discovery slice; candidate-only.
- Branch: `feat/ufdis-foundation-v1`.
- Scope: query planning, provider-neutral contract, search-observation intake and technical triage.

## Responsibilities

1. Generate bounded, deterministic search queries from an explicit country/competition/season/entity/claim scope.
2. Accept search observations through a provider-neutral asynchronous interface.
3. Normalize and deduplicate HTTPS candidate URLs conservatively.
4. Preserve provider/query/snippet/publication-time observations separately from the candidate URL.
5. Apply technical triage without asserting publisher authority or factual correctness.
6. Hand a candidate to the existing Source Registry only after a separate human access/authority review.

## Safety and governance

- Search results are leads, not evidence that a claim is true.
- Search ranking is not an authority score.
- This module does not fetch candidate URLs.
- HTTP, credential-bearing URLs and local hostnames are rejected.
- It does not bypass login, paywalls, robots directives, CAPTCHAs or rate limits.
- Terms, robots, publisher identity, supported claim types and retention must be reviewed before registry approval.
- Candidate evaluation always returns `collectionApproved=false`, `authorityClass=unknown` and an empty supported-claim list.
- Search-provider implementations are injected; no single provider is hard-coded.

## Persistence

`SourceCandidateIntake` stores:
- one deduplicated candidate per normalized URL;
- one observation per candidate/provider/query;
- first/last seen timestamps;
- title and publisher hint;
- technical evaluation and outstanding review checks.

This SQLite implementation is a local durable intake store, not a distributed production service. A future migration can move the same repository contract to a shared database.

## Explicit non-goals

- No live search provider is bundled.
- No candidate URL crawling or acquisition.
- No source approval or SourceRegistry mutation.
- No claim verification, canonical identity creation or PSCIS export.
- No real football data is included in tests; all fixtures are synthetic.

## Acceptance

- deterministic query planning and a hard query-count bound;
- HTTPS-only conservative URL normalization;
- candidate deduplication across providers;
- independent preservation of search observations;
- no authority inference or automatic collection approval;
- async intake API and durable SQLite persistence.
