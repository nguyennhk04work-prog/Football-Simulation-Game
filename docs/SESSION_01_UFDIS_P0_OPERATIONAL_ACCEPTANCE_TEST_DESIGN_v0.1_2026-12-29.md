# SESSION 01 — UFDIS P0 OPERATIONAL ACCEPTANCE TEST DESIGN v0.1
- Date: 2026-12-29 (UTC+7)
- Owner: Session 01 — Project Control & Game Director
- Status: PROPOSED TEST DESIGN — NOT EXECUTED; RB-01..03 remain BLOCKED
- Related audit: docs/SESSION_01_UFDIS_T001_T029_EVIDENCE_RECONCILIATION_2026-12-29.md
- Scope: define evidence needed to close coordinated backup/restore, migration/rollback and authorization/RBAC. This document does not approve product/security policy or claim implementation exists.

## 1. Common execution evidence contract
Every executed scenario must record exact commit and source state; schema/migration and test-plan version; fixture/data-set identity and whether synthetic or representative; OS/filesystem/runtime/SQLite version; start/end timestamps; expected and observed result; logs, database integrity output, file manifests and checksums; cleanup/quarantine outcome; and independent reviewer disposition.

A source-code inspection, unit-test name, CI success on an unrelated feature, or synthetic happy-path run cannot close these gates. RPO/RTO and supported platform/filesystem matrix must be approved before operational acceptance; no numeric thresholds are invented here.

## 2. RB-01 — coordinated SQLite + immutable snapshot backup/restore

### 2.1 Required capability boundary
One backup generation must represent a consistent recovery point across: (1) SQLite database and WAL/checkpoint state; (2) content-addressed snapshot bytes; (3) descriptor/catalog references; (4) publication intents; and (5) run/task/checkpoint/review lifecycle state.

A backup manifest must identify generation, database/schema identity, snapshot-root identity, included object paths and SHA-256 digests, creation metadata and integrity result. Restore must occur into an isolated destination and must not overwrite the source backup or live data before verification.

### 2.2 Acceptance scenarios

| ID | Scenario | Required oracle |
|---|---|---|
| UOPS-BR-001 | Consistent backup with active WAL and referenced snapshots | SQLite opens; integrity/FK checks pass; every referenced snapshot exists and hash matches. |
| UOPS-BR-002 | Restore into empty isolated root | DB and snapshot bytes reconcile; descriptors resolve; run/task/checkpoint/review state matches manifest. |
| UOPS-BR-003 | Snapshot missing from backup set | Restore fails closed or reports explicit recoverable gap; never reports complete. |
| UOPS-BR-004 | Snapshot corrupted after backup | Hash mismatch detected; object quarantined/rejected; source backup unchanged. |
| UOPS-BR-005 | Backup interrupted during DB copy or snapshot enumeration | Incomplete generation is never published as complete; retry is safe and deterministic. |
| UOPS-BR-006 | Crash after manifest creation but before all bytes durable | Recovery detects incomplete object set and refuses restore. |
| UOPS-BR-007 | Pending publication intent at backup point | Restore preserves intent and reconciles to recovered/retry_required/corrupt from verified bytes and lease state. |
| UOPS-BR-008 | Orphan snapshot bytes not referenced by DB | Orphan reported/quarantined separately; never silently bound to a record. |
| UOPS-BR-009 | Restore same backup twice into separate destinations | Both states equivalent; no duplicate event/task/reward side effects. |
| UOPS-BR-010 | Backup while writes are active | Coordinated freeze/checkpoint yields consistent set, or backup is refused/deferred; no mixed-time DB/filesystem set. |
| UOPS-BR-011 | Wrong database/snapshot-root pair | Generation identity mismatch detected; restore rejected. |
| UOPS-BR-012 | Backup retention/cleanup | Only complete verified generations eligible for deletion; referenced snapshots protected. |

### 2.3 Required closeout evidence
Approved consistency boundary and generation protocol; restore tool/procedure and machine-readable manifest; integrity/FK/hash/reference verification; successful rehearsal on representative persisted data; injected failure evidence; approved RPO/RTO, retention and platform matrix.

Stop conditions: a copied database file alone, a snapshot-folder copy alone, or process-restart recovery tests do not close RB-01.

## 3. RB-02 — schema migration and rollback/recovery

### 3.1 Required capability boundary
The system must identify installed schema version and ordered migrations. Each migration needs stable identity/checksum and durable applied status. A migration must complete safely or leave a deterministic resumable/recoverable state. The project must explicitly choose whether rollback means reverse migration or restore from a verified pre-migration backup; reverse migration is not assumed safe.

### 3.2 Acceptance scenarios

| ID | Scenario | Required oracle |
|---|---|---|
| UOPS-MG-001 | Fresh install to current schema | Migrations apply in order; target version reached; integrity/FK checks pass. |
| UOPS-MG-002 | Representative prior-version DB to current | IDs, revisions, constraints, provenance and semantics preserved; migration report recorded. |
| UOPS-MG-003 | Re-run already-applied migration | No duplicate/destructive effects; recorded migration checksum stable. |
| UOPS-MG-004 | Interrupt before transaction commit | DB remains old version or enters explicit recoverable state; retry deterministic. |
| UOPS-MG-005 | Interrupt after commit before acknowledgement | Restart recognizes applied migration; no duplicate effects. |
| UOPS-MG-006 | Migration checksum differs from recorded checksum | Fail closed; explicit repair/approval required. |
| UOPS-MG-007 | Runtime opens newer unsupported schema | Refuse writes/downgrade; clear incompatibility report. |
| UOPS-MG-008 | Migration violates FK/semantic invariant | Transaction rolls back or recovery plan activates; pre-migration backup remains usable. |
| UOPS-MG-009 | Restore pre-migration backup | Restored DB and snapshot references pass RB-01 verification. |
| UOPS-MG-010 | Migration touches descriptor-linked data | Descriptor identity/hash remains valid; reference changes explicit and audited. |
| UOPS-MG-011 | Concurrent workers attempt migration | One migration authority proceeds; others wait/refuse safely; no mixed-schema writes. |
| UOPS-MG-012 | Unsupported downgrade requested | Reject or invoke explicitly approved restore-based rollback procedure. |

### 3.3 Required closeout evidence
Schema-version registry and ordered migration manifest; checksums/audit; representative fixtures for every supported source version; interruption/retry tests; rollback/restore evidence; semantic data comparison; integrity/FK output; explicit downgrade policy and operator runbook.

Stop conditions: CREATE TABLE IF NOT EXISTS, schema fixture validation, or version-mismatch rejection alone is not migration/rollback acceptance.

## 4. RB-03 — authenticated role-based authorization

### 4.1 Required capability boundary
Authentication establishes the principal; authorization decides whether that principal may perform an action on a target scope. Actor/reviewer strings and task leases are not identity or role proof. Protected operations default-deny when principal, role, scope or policy cannot be resolved.

Operator, reviewer, steward and admin remain candidate role labels from S04's blocker proposal only. Permissions, separation-of-duty rules, assignment authority and emergency override require explicit policy approval before the matrix is executable.

### 4.2 Candidate protected action inventory (not a permission grant)
- Register/edit source candidate; submit/review source access policy; approve/restrict/reject source.
- Register/change provider or adapter policy; create acquisition intent/start governed acquisition.
- Record human-review disposition; complete human review.
- Export candidate data; approve canonical publication.
- Administer role assignments/policy; inspect audit evidence; perform recovery operations.

### 4.3 Acceptance scenarios

| ID | Scenario | Required oracle |
|---|---|---|
| UOPS-AZ-001 | Unauthenticated caller invokes protected action | Deny before mutation; auditable denial. |
| UOPS-AZ-002 | Authenticated principal has no assigned role | Deny by default; no fallback to caller-supplied actor string. |
| UOPS-AZ-003 | Role lacks requested action permission | Deny; no DB/filesystem side effect. |
| UOPS-AZ-004 | Permission exists but resource scope is wrong | Deny cross-run/source/tenant access. |
| UOPS-AZ-005 | Reviewer attempts source-policy administration | Follow approved matrix; unauthorized mutation denied and audited. |
| UOPS-AZ-006 | Operator attempts human-review disposition | Follow approved matrix; unauthorized mutation denied and audited. |
| UOPS-AZ-007 | Reviewer attempts canonical publication | No publication unless explicit permission and separate publication gate both pass. |
| UOPS-AZ-008 | Self-approval / same-principal case | Enforce approved separation rule; record principal and policy decision. |
| UOPS-AZ-009 | Session or role assignment expired/revoked | Subsequent action denied according to approved revocation semantics. |
| UOPS-AZ-010 | Unknown action or malformed role/policy | Deny by default and emit audit event. |
| UOPS-AZ-011 | Authorization service/policy store unavailable | Fail closed for protected mutations. |
| UOPS-AZ-012 | Audit sink unavailable during protected mutation | Follow approved fail-closed policy; no unaudited privileged mutation. |
| UOPS-AZ-013 | Concurrent role revocation and action | Defined linearization point; request after effective revocation denied. |
| UOPS-AZ-014 | Caller forges reviewer_id/actor field | Identity comes from authenticated principal; forged payload rejected/ignored. |
| UOPS-AZ-015 | Admin emergency override | Explicit scope, reason, expiry and immutable audit; no silent bypass. |

### 4.4 Required closeout evidence
Approved principal/authentication source and role/action/resource matrix; enforcement points for every protected API/CLI/job; deny-by-default and separation-of-duty policy; positive/negative end-to-end tests; revocation/cache behavior; audit evidence and security review.

Stop conditions: non-empty reviewer_id, source review metadata, lease ownership or audit actor fields do not close RB-03.

## 5. Execution order and dependencies
1. Approve operational threat model, data sensitivity and supported storage topology.
2. Define backup consistency boundary and migration/rollback strategy. RB-02 depends on verified RB-01 restore if rollback is restore-based.
3. Approve principal/role/action/scope matrix before implementing RB-03 tests.
4. Implement behind explicit gates; keep candidate/canonical publication policy separate.
5. Run synthetic failure injection, then representative persisted-data rehearsals.
6. Record CI and operational rehearsal separately; close only after independent review.

## 6. Status
- UOPS-BR-001..012: TEST DESIGN ONLY / NOT RUN.
- UOPS-MG-001..012: TEST DESIGN ONLY / NOT RUN.
- UOPS-AZ-001..015: TEST DESIGN ONLY / NOT RUN.
- RB-01, RB-02 and RB-03 remain BLOCKED.
- This document is not security policy, production runbook, schema freeze, implementation request or owner approval.
