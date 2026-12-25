# UFDIS Concurrent Publication Reconciliation & Safe Quarantine V6

## Scope
V6 adds a durable quarantine protocol for corrupt content-addressed snapshot objects. It does not change source approval, provider policy, football data semantics, gameplay, physics, or OVR.

## Protocol
1. A publication must already be classified `corrupt` by the existing reconciliation flow.
2. The manager validates the canonical digest-derived source path and computes the observed bytes' SHA-256.
3. In a SQLite `BEGIN IMMEDIATE` transaction it confirms the publication is corrupt, confirms no unexpired task lease exists, and inserts one durable `prepared` quarantine intent. The unique publication ID prevents duplicate intents.
4. It atomically renames the corrupt object into a quarantine directory on the same filesystem.
5. It fsyncs both containing directories and marks the intent `quarantined`.
6. If the process crashes after intent creation but before state finalization, reconciliation inspects source and destination hashes and completes the intent.

## Safety properties
- Original corrupt bytes are preserved; quarantine is not deletion.
- The target is deterministic per publication and cannot be overwritten by a second publication intent.
- An active task lease blocks quarantine.
- A changed source or mismatched destination fails closed.
- If both source and destination exist, recovery reports a conflict instead of deleting either.
- Independent processes serialize intent creation through SQLite.
- Repeated reconciliation is idempotent for completed intents.

## Limits and explicit non-guarantees
- SQLite and filesystem rename are not one distributed transaction; the durable intent bridges the crash boundary.
- Same-filesystem rename atomicity is assumed. Cross-device moves are not attempted.
- This is single-host/shared-SQLite-file coordination, not multi-host distributed locking.
- The implementation does not automatically delete quarantined data.
- A prepared intent with a missing source and missing destination remains unresolved for operator review.
- Existing publication reconciliation and quarantine require an operator-triggered invocation; no background daemon is implied.

## Tests
Synthetic local fixtures cover quarantine byte preservation, crash recovery after intent creation, active-lease blocking, and two independent processes racing to quarantine the same publication.
