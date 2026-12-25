# UFDIS Lease Heartbeat Supervision & Checkpoint Fencing V2

## Implemented
- AcquisitionRunner now starts an independent heartbeat supervisor for the full task lifetime.
- Heartbeat runs every max(10ms, lease_duration / 3), renews the exact owner/generation and fails closed when ownership is lost.
- If the supervisor loses the lease, the active acquisition coroutine is cancelled and the task fails with `task_lease_lost`.
- Before snapshot publication, runner checks current lease ownership.
- SQLiteCheckpointStore now provides `set_if_lease_owned`: lease validation and checkpoint upsert/delete execute in one `BEGIN IMMEDIATE` transaction against the same SQLite database.
- Runner uses the atomic method when available; legacy checkpoint stores retain ownership-check then set fallback behavior.

## Fencing guarantees and boundary
- Checkpoint writes through SQLiteCheckpointStore are atomically fenced by owner and generation.
- Heartbeat continues during slow fetch calls.
- Lease loss cancels active fetch coroutine; adapter implementations must cooperate with asyncio cancellation.
- Snapshot storage is filesystem content-addressed and cannot participate in the SQLite lease transaction. Runner checks ownership immediately before publication, but a narrow race remains between that check and filesystem hard-link publication. A stale worker could leave an immutable content-addressed orphan object; it cannot pass the subsequent atomic checkpoint fence or be treated as task completion. Atomic cross-resource publication requires a transactional object-store/manifest protocol and is not claimed here.
- SQLite coordination remains single-host/shared-file only.
- External requests remain at-least-once.

## Tests
- Slow fetch survives short lease because background heartbeat renews.
- Simulated heartbeat loss cancels fetch and publishes no snapshot.
- Stale generation cannot commit checkpoint; current generation can.
- Synthetic local fixtures only; no live source collection.
