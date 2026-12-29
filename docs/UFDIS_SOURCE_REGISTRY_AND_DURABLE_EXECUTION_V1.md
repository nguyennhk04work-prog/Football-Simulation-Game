# UFDIS Source Registry and Durable Execution v1

- Date: 2026-12-25
- Status: IMPLEMENTED FOUNDATION — SQLite local backend; not a production multi-host service.
- Branch: `feat/ufdis-foundation-v1`
- Parent: UFDIS Architecture and Technical Specification v1.

## 1. Scope

This implementation adds two foundations:
1. A governed source registry that records source manifests, version history and state-transition audit events.
2. Durable SQLite checkpoints and ingestion run/task/attempt history, connected to the acquisition runner.

The registry is the runtime gate for a source adapter. Registering a source candidate does not authorize collection.

## 2. Source lifecycle

Supported states and transitions:

- `discovered -> access_review | rejected`
- `access_review -> approved_for_collection | restricted | rejected`
- `approved_for_collection -> degraded | unavailable | restricted`
- `degraded -> access_review | unavailable | restricted`
- `unavailable -> access_review | restricted`
- `restricted -> access_review | rejected`
- `rejected` is terminal.

Approval requires all of the following:
- accessPolicy.reviewStatus = approved;
- termsReviewed = true;
- robotsReviewed = true;
- reviewedAt;
- reviewedBy;
- policyReference.

Every transition records actor, reason, old/new state and timestamp. Each manifest update creates a new immutable version row. Existing source IDs cannot be registered a second time.

The registry does not itself determine whether a publisher is authoritative for a particular factual claim. Supported claim types and source authority remain explicit and reviewable.

## 3. Runtime adapter gate

`RegistryGuardedAdapter` wraps a provider adapter and fails closed unless:
- the source is registered;
- source status is approved_for_collection;
- publisher ID matches;
- adapter ID and exact version match the registered manifest;
- request source/publisher binding matches;
- every requested claim type is in the source's supportedClaimTypes.

Only after those checks does it delegate to the underlying adapter's preflight. It does not bypass the adapter's own source-specific validation.

## 4. Durable execution store

`SQLiteDatabase` initializes a local SQLite database with WAL, foreign keys and a bounded busy timeout. Each operation uses a short-lived connection and closes it deterministically.

Tables:
- `ufdis_checkpoints`: current durable cursor per source/task key;
- `ufdis_runs`: frozen run manifest and terminal state;
- `ufdis_tasks`: current task projection, attempt count and result summary;
- `ufdis_task_attempts`: append-only attempt events;
- `ufdis_sources`: current source manifest and state;
- `ufdis_source_versions`: immutable manifest versions;
- `ufdis_source_events`: append-only state-transition audit.

The acquisition runner can receive `SQLiteCheckpointStore` and `SQLiteRunLedger`. Every fetch attempt is recorded, terminal task outcomes are persisted, and retryable failures remain visible in the attempt history.

The snapshot store still commits content before the runner advances a checkpoint. This preserves the no-skip ordering.

## 5. Local backend boundaries

SQLite is appropriate for deterministic development, single-node pilots and tests. It is not yet the production scale-out backend for a distributed worker fleet or many concurrent hosts.

Before production deployment, replace or adapt the persistence interfaces to a shared transactional database and object store, with:
- migrations and schema versioning;
- backups and restore drills;
- connection pooling;
- worker lease/heartbeat and crash recovery;
- transactional outbox or equivalent event publication;
- unique idempotency constraints across workers;
- retention and deletion policy enforcement;
- operational metrics and alerting.

Do not run independent worker processes against ad hoc local SQLite files and call that distributed coordination.

## 6. Security and governance

- Source collection is disabled until access review is explicitly approved.
- Terms, robots, authentication and rate-limit policy are recorded, not assumed.
- No anti-bot, paywall, login or access-control bypass is allowed.
- Credentials must not be stored in manifests, logs, source snapshots or fixtures.
- Rejected sources cannot be silently reactivated; the lifecycle intentionally makes rejection terminal.
- The registry's approved state is permission to collect within the reviewed method and scope, not proof that source claims are factually correct.

## 7. Tests

The test suite covers:
- checkpoint survival across store recreation;
- durable run and attempt history;
- source registration and immutable version history;
- premature approval rejection;
- successful explicit approval;
- terminal rejected state;
- duplicate source IDs;
- runtime source approval gate;
- publisher and adapter-version binding;
- supported-claim scope enforcement;
- runner-to-ledger integration.

All fixture records are synthetic and do not represent real football data.

## 8. Not implemented

- Live source discovery or crawler.
- Production PostgreSQL/managed database.
- Distributed queue, leases or worker fleet.
- Production object storage.
- Automated source-policy legal interpretation.
- Automated factual claim verification.
- Canonical identity approval.
- PSCIS export.

These remain separate future phases.
