# UFDIS Source Adapter Contract v1

- Date: 2026-12-25
- Status: IMPLEMENTATION CONTRACT — no live adapter is approved by this document.
- Parent: UFDIS Architecture and Technical Specification v1.

## 1. Purpose

A source adapter is a versioned, isolated integration for one publisher/source family. It translates the common acquisition request into permitted source operations and emits immutable snapshot candidates plus provenance metadata. It must not decide canonical identity or approve factual claims.

## 2. Adapter declaration

Every adapter must declare:
- adapter_id and semantic version;
- source_id and publisher namespace;
- supported entity and claim types;
- supported collection method (documented API, official feed, official download, permitted public page or manual capture);
- pagination mode (none, page, cursor, offset, file manifest);
- incremental-fetch capability;
- maximum concurrency and request budget;
- expected freshness and historical coverage limitations;
- terms/robots/access review reference;
- parser version and supported source schema version.

An adapter is disabled unless the linked source manifest is approved_for_collection and its access policy is approved.

## 3. Common request envelope

A collection request contains:
- run_id and task_id;
- source_id and adapter_id/version;
- requested scope (country, competition, season, club, entity type, claim types);
- cutoff timestamp where policy has approved one;
- cursor/checkpoint from the previous successful page;
- request budget and per-publisher concurrency token;
- idempotency key;
- requested output mode (metadata-only, permitted snapshot, structured export).

No adapter may broaden the requested scope silently.

## 4. Common response envelope

Each adapter operation returns:
- status: succeeded, partial, retryable_failure, permanent_failure, access_blocked, policy_blocked or unsupported;
- zero or more snapshot descriptors;
- next checkpoint/cursor, if any;
- source-native record count only when the source provides a defensible count;
- warnings and structured error codes;
- request/response timing and rate-limit metadata where available.

A successful empty response is distinct from a failed request and from a source that does not expose the requested data.

## 5. Required lifecycle operations

Conceptual interface:
1. `describe()` — return immutable adapter capabilities and source binding.
2. `preflight(request)` — validate scope, access approval, rate budget and required parameters without collecting data.
3. `fetch_page(request, checkpoint)` — fetch one bounded page/file/feed unit.
4. `parse(snapshot)` — emit source-native records with exact locators and parser version.
5. `checkpoint(response)` — return a resumable cursor only after durable snapshot persistence.
6. `health_check()` — report reachable/degraded/unavailable and schema-drift signals without assuming factual completeness.

The runtime must persist a snapshot before advancing a checkpoint. A crash between fetch and persistence must not skip source data.

## 6. Error taxonomy

- TRANSIENT_NETWORK: bounded retry with exponential backoff and jitter.
- RATE_LIMITED: obey Retry-After or source-specific reset; reduce concurrency.
- AUTH_REQUIRED: stop and request authorized configuration; never bypass.
- ACCESS_DENIED: stop; mark policy/access blocked.
- TERMS_RESTRICTED: stop; do not attempt an alternate prohibited route.
- NOT_FOUND: record source response; distinguish missing resource from unsupported scope.
- SCHEMA_DRIFT: preserve snapshot if permitted, quarantine parse output and open adapter-maintenance task.
- INVALID_REQUEST: permanent until request corrected.
- INCOMPLETE_PAGINATION: mark partial; do not claim source or population completeness.
- UNKNOWN_FAILURE: bounded retry, then dead-letter with diagnostics.

## 7. Idempotency and checkpoint rules

- Idempotency key must include source_id, adapter version, requested scope, source cursor/page identity and relevant cutoff.
- Snapshot content hash is SHA-256 of the exact captured bytes, not normalized JSON.
- Duplicate snapshots may reference the existing blob when hashes match, but each run keeps its own acquisition event.
- Checkpoint advances only after snapshot metadata and content are durably committed.
- Reprocessing the same snapshot with the same parser version must be deterministic.
- Parser changes create a new parser-output version; they do not mutate the raw snapshot.

## 8. Safety and source policy

- Use documented and permitted collection methods only.
- Respect terms, robots directives, authentication, rate limits and retention restrictions.
- No CAPTCHA, paywall, anti-bot, authentication or access-control bypass.
- No scraping personal data beyond the approved scope.
- Do not store content when the source license or terms prohibit it; use a permitted reference/metadata record and document the limitation.
- Never expose credentials in logs, snapshots, fixtures or PRs.

## 9. Test obligations

Every adapter must include:
- deterministic parser fixtures;
- pagination-completeness tests;
- checkpoint-resume tests;
- rate-limit and retry tests;
- schema-drift tests;
- missing/empty/partial response tests;
- provenance locator tests;
- scope isolation tests;
- terms/access-block behavior tests;
- deterministic rerun tests.

Synthetic fixtures must be marked synthetic and cannot be included in production data exports.

## 10. Prohibited adapter behavior

An adapter must not:
- mint canonical IDs;
- approve claims or season profiles;
- infer legal registration from squad membership;
- infer appearance from roster membership;
- invent missing pagination or denominators;
- silently drop unknown source fields;
- rewrite raw source values;
- collect outside the approved scope;
- claim complete coverage from a partial page or a provider's limited statistics view.
