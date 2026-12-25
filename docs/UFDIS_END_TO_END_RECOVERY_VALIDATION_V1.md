# UFDIS End-to-End Recovery Validation V1

## Purpose

Exercise the durable acquisition-to-finalization path using synthetic local
snapshot bytes only. The test uses separate operating-system child processes
that terminate with `os._exit` after selected durable commits; the parent then
constructs fresh managers and SQLite connections to recover the same run.

## Covered pipeline

1. A content-addressed synthetic snapshot is persisted and its immutable
   descriptor is registered in the snapshot catalog.
2. The lease-managed processing manager replays the persisted descriptor.
3. The lease-fenced artifact store publishes the parse artifact and review
   queue rows.
4. Human review dispositions are recorded through the lease-managed manager.
5. Human review is completed only after every queue item has a disposition.
6. Base run finalization atomically commits the terminal lifecycle state and
   terminal event.
7. The separate run-ledger projection is reconciled after restart.

## Process termination points

The integration test terminates a child process at two important boundaries:

- After artifact publication and queue insertion have committed, before the
  processing lifecycle can advance from `parsing_running`.
- After human-review completion and its lifecycle event have committed, before
  the caller observes success or releases its lease.
- After base lifecycle finalization and its event have committed, before the
  run-ledger projection is updated.

A fresh manager replays the same snapshot after the first crash. Artifact
identity and queue uniqueness must prevent duplicate artifacts or queue rows.
After the review-completion crash, a fresh manager recognizes the completed
review state without adding another completion event. After the finalization
crash, a fresh manager recognizes the existing terminal event and synchronizes
the run-ledger projection without adding another finalization event.

The test also verifies that an expired lease generation cannot finalize after
a replacement generation has taken ownership.

## Explicit boundaries

- Synthetic local JSON fixture only; no live network or external source is
  contacted.
- The test validates OS process termination and restart, not power-loss or
  storage-device failure.
- It covers the durable boundaries listed above, not every machine instruction
  or every individual SQLite statement.
- Review dispositions remain triage outcomes, not approval or canonicalization.
- SQLite coordination is single-host only; this does not establish multi-host
  distributed locking or a distributed transaction with the run ledger.
