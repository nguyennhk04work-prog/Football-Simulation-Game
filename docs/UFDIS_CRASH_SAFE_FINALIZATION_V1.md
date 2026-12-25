# UFDIS Crash-Safe Finalization V1

## Purpose

Protect the final transition of a UFDIS run after acquisition and, when the run
reached `acquisition_completed`, after the parsing/review stage has reached
`review_completed`.

## Transaction boundary

`FencedProcessingRepository.finalize_base_run` performs the base lifecycle
transition under `SQLiteProcessingLeaseStore.run_fenced_transaction`.
The lease ownership/generation check, current-state validation, lifecycle row
update, and append-only `finalized` event insert share one SQLite
`BEGIN IMMEDIATE` transaction.

Consequences:

- Only the current lease generation can finalize.
- Competing finalizers cannot both enter the protected transaction.
- A crash cannot commit the `finalized` state without its corresponding event,
  or commit the event without the state transition.
- A retry against an already-finalized run verifies that a terminal event
  exists and does not append a duplicate event.
- Finalization from `acquisition_completed` fails closed unless the processing
  lifecycle row is `review_completed`.

## Run-ledger reconciliation

The existing run ledger is a separate projection updated after the lifecycle
transaction. If the process stops after the lifecycle commit but before
`finish_run`, the next call to the lease-managed manager observes the
already-finalized lifecycle event and retries `finish_run`. This is an
at-least-once reconciliation boundary, not a distributed transaction.

The durable lifecycle row and event history are authoritative for the
finalization decision. Callers should use
`LeaseManagedRunLifecycleProcessingManager.finalize_run`; bypassing it and
calling lower-level lifecycle APIs does not receive the new lease fence.

## Validation scope

Synthetic tests cover:

- finalization blocked while human review remains pending;
- atomic terminal state/event creation;
- retry after a simulated crash between lifecycle commit and run-ledger sync;
- one active finalization lease at a time.

No live source acquisition, source/claim/entity approval, canonicalization,
PSCIS export, or multi-host/distributed database behavior is introduced.

SQLite remains a single-host coordination primitive. The run-ledger projection
is synchronized after the lifecycle transaction and is repaired by retry.
