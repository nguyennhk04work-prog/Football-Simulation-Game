"""Lease-owned lifecycle orchestration for the UFDIS parse/review stage.

The manager acquires one run lease, supervises renewal while parsing runs, and
uses the same SQLite lease authority to fence lifecycle transitions. Snapshot
processing receives the lease and must use LeaseFencedParseArtifactStore.
"""
from __future__ import annotations

import asyncio
from contextlib import suppress
from typing import Any

from .fenced_processing_repository import FencedProcessingRepository
from .lifecycle_processing import (
    ProcessingLifecycleError,
    RunLifecycleProcessingManager,
    _now,
)
from .processing_lease import (
    ProcessingLeaseError,
    ProcessingLeaseHeartbeat,
    SQLiteProcessingLeaseStore,
)


async def _run_thread_to_completion(function, /, *args, **kwargs):
    """Do not release a lease while a cancelled caller's worker thread still writes."""
    task = asyncio.create_task(asyncio.to_thread(function, *args, **kwargs))
    try:
        return await asyncio.shield(task)
    except asyncio.CancelledError:
        # asyncio.to_thread cannot stop its underlying thread. Defer cancellation
        # until that thread has exited, preserving lease ownership during writes.
        while not task.done():
            try:
                await asyncio.shield(task)
            except asyncio.CancelledError:
                continue
            except BaseException:
                break
        with suppress(BaseException):
            task.result()
        raise


class LeaseManagedRunLifecycleProcessingManager(RunLifecycleProcessingManager):
    """Run parse/review under a durable lease and fenced SQLite transitions."""

    def __init__(
        self,
        lifecycle_manager: Any,
        processing_runner: Any,
        artifact_store: Any,
        processing_store: Any,
        lease_store: SQLiteProcessingLeaseStore,
        *,
        worker_id: str,
        ttl_seconds: float = 60,
        heartbeat_interval_seconds: float | None = None,
    ) -> None:
        super().__init__(lifecycle_manager, processing_runner, artifact_store, processing_store)
        if not worker_id.strip():
            raise ValueError("processing_worker_id_required")
        lifecycle_path = lifecycle_manager.store.database_path
        processing_path = processing_store.path
        artifact_path = artifact_store.database.path
        if not (lifecycle_path == processing_path == artifact_path == lease_store.path):
            raise ValueError("lifecycle_artifact_processing_and_lease_databases_must_match")
        self.lease_store = lease_store
        self.worker_id = worker_id
        self.ttl_seconds = ttl_seconds
        self.heartbeat_interval_seconds = heartbeat_interval_seconds
        self.fenced_repository = FencedProcessingRepository(
            lease_store, processing_path, artifact_path)

    async def process_acquired_run(
        self,
        run_id: str,
        *,
        actor: str,
        reason: str = "replay_persisted_snapshots",
    ) -> dict:
        base = await self.lifecycle.store.get(run_id)
        if base is None or base["state"] != "acquisition_completed":
            raise ProcessingLifecycleError("run_must_be_acquisition_completed")

        # A crash can occur after the fenced transition to review_pending but
        # before lease release. That durable state is already complete; do not
        # replay parsing merely to clean up an expired lease.
        existing = await self.processing_store.get(run_id)
        if existing is not None and existing.get("state") in {"review_pending", "review_completed"}:
            return existing

        lease = await self.lease_store.acquire(
            run_id, self.worker_id, ttl_seconds=self.ttl_seconds)
        heartbeat = ProcessingLeaseHeartbeat(
            self.lease_store,
            lease,
            ttl_seconds=self.ttl_seconds,
            interval_seconds=self.heartbeat_interval_seconds,
        )
        await heartbeat.start()
        # Set this before dispatch: cancellation may arrive after the SQLite
        # transaction commits but before the awaiting coroutine resumes.
        stage_started = True
        try:
            await _run_thread_to_completion(
                self.fenced_repository.begin_lifecycle,
                lease,
                actor=actor,
                reason=reason,
                now=_now(),
            )

            # Parsing is synchronous. Running it in a worker thread keeps the
            # event loop available for heartbeat renewals.
            artifacts = await _run_thread_to_completion(
                self.processing_runner.process_persisted_run,
                run_id=run_id,
                lease=lease,
            )
            await heartbeat.assert_healthy()
            artifact_ids = [item["artifactId"] for item in artifacts]
            await _run_thread_to_completion(
                self.fenced_repository.transition_lifecycle,
                lease,
                expected_state="parsing_running",
                target_state="review_pending",
                actor=actor,
                reason="snapshot_replay_and_parse_completed",
                metadata={"artifactIds": artifact_ids},
                now=_now(),
            )
            await heartbeat.stop()
            await self.lease_store.release(heartbeat.lease)
            return await self.processing_store.get(run_id)
        except BaseException as exc:
            # A failed or superseded lease must never write a failure transition.
            if stage_started:
                with suppress(Exception):
                    await heartbeat.assert_healthy()
                    await _run_thread_to_completion(
                        self.fenced_repository.transition_lifecycle,
                        heartbeat.lease,
                        expected_state="parsing_running",
                        target_state="failed",
                        actor="system",
                        reason="snapshot_parse_failed",
                        metadata={
                            "failureType": type(exc).__name__,
                            "failureMessage": str(exc),
                        },
                        now=_now(),
                    )
            with suppress(Exception):
                await heartbeat.stop()
            with suppress(ProcessingLeaseError):
                await self.lease_store.release(heartbeat.lease)
            raise

    async def record_human_review_event(
        self,
        run_id: str,
        *,
        queue_item_id: str,
        reviewer_id: str,
        disposition: str,
        idempotency_key: str,
        note: str = "",
    ) -> int:
        """Record one human disposition under a short-lived run-scoped lease."""
        lease = await self.lease_store.acquire(
            run_id, f"reviewer:{reviewer_id}", ttl_seconds=self.ttl_seconds)
        try:
            return await _run_thread_to_completion(
                self.fenced_repository.record_human_review_event,
                lease,
                queue_item_id=queue_item_id,
                reviewer_id=reviewer_id,
                disposition=disposition,
                note=note,
                idempotency_key=idempotency_key,
                now=_now(),
            )
        finally:
            with suppress(ProcessingLeaseError):
                await self.lease_store.release(lease)

    async def complete_human_review(
        self,
        run_id: str,
        *,
        reviewer_id: str,
        reason: str,
    ) -> dict:
        """Atomically validate the inbox and fence review_pending -> completed."""
        lease = await self.lease_store.acquire(
            run_id, f"reviewer:{reviewer_id}", ttl_seconds=self.ttl_seconds)
        try:
            result = await _run_thread_to_completion(
                self.fenced_repository.complete_human_review,
                lease,
                reviewer_id=reviewer_id,
                reason=reason,
                now=_now(),
            )
            return await self.processing_store.get(run_id) or result
        finally:
            with suppress(ProcessingLeaseError):
                await self.lease_store.release(lease)


    async def finalize_run(self, run_id: str, *, actor: str, reason: str,
                           run_outcome: str | None = None) -> dict:
        """Finalize under the run lease, then reconcile the run-ledger projection.

        If the process crashes after the fenced lifecycle transaction, a later
        invocation observes the durable finalized event and safely retries the
        idempotent ledger synchronization.
        """
        lease = await self.lease_store.acquire(
            run_id, f"finalizer:{self.worker_id}", ttl_seconds=self.ttl_seconds)
        try:
            result = await _run_thread_to_completion(
                self.fenced_repository.finalize_base_run,
                lease,
                actor=actor,
                reason=reason,
                run_outcome=run_outcome,
                now=_now(),
            )
            ledger = self.lifecycle.run_ledger
            expected_manifest = {
                "status": result["run_outcome"],
                "lifecycleState": "finalized",
                "runOutcome": result["run_outcome"],
            }
            projection = await ledger.get_run(run_id) if hasattr(ledger, "get_run") else None
            projection_complete = (
                projection is not None
                and projection.get("finished_at") is not None
                and projection.get("status") == result["run_outcome"]
                and all(
                    projection.get("manifest", {}).get(key) == value
                    for key, value in expected_manifest.items()
                )
                and projection.get("manifest", {}).get("finishedAt") == projection.get("finished_at")
            )
            if not projection_complete:
                await ledger.finish_run(
                    run_id,
                    result["run_outcome"],
                    manifest_updates={
                        "lifecycleState": "finalized",
                        "runOutcome": result["run_outcome"],
                    },
                )
            return result
        finally:
            with suppress(ProcessingLeaseError):
                await self.lease_store.release(lease)
