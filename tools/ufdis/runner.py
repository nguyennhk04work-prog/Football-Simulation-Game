"""Async acquisition runner with publisher limits, retries and checkpoints."""
from __future__ import annotations

import asyncio
import hashlib
import uuid
from typing import Any, Protocol, Sequence

from .adapter import SourceAdapter
from .models import AcquisitionRequest, FetchStatus, SnapshotDescriptor, TaskResult
from .snapshot_store import ImmutableSnapshotStore


class CheckpointStore(Protocol):
    async def get(self, key: str) -> str | None: ...
    async def set(self, key: str, value: str | None) -> None: ...


class InMemoryCheckpointStore:
    """Test/development checkpoint store; production persistence is a later phase."""

    def __init__(self) -> None:
        self._values: dict[str, str] = {}
        self._lock = asyncio.Lock()

    async def get(self, key: str) -> str | None:
        async with self._lock:
            return self._values.get(key)

    async def set(self, key: str, value: str | None) -> None:
        async with self._lock:
            if value is None:
                self._values.pop(key, None)
            else:
                self._values[key] = value


class AcquisitionRunner:
    def __init__(
        self,
        snapshot_store: ImmutableSnapshotStore,
        checkpoint_store: CheckpointStore | None = None,
        *,
        max_concurrency: int = 8,
        per_publisher_concurrency: int = 2,
        max_retries: int = 3,
        backoff_base_seconds: float = 0.05,
        max_retry_delay_seconds: float = 30.0,
        run_ledger: Any | None = None,
        provenance_store: Any | None = None,
        task_lease_seconds: float = 60.0,
    ) -> None:
        if max_concurrency < 1 or per_publisher_concurrency < 1:
            raise ValueError("concurrency_limits_must_be_positive")
        if max_retries < 0 or backoff_base_seconds < 0 or max_retry_delay_seconds < 0:
            raise ValueError("retry_configuration_invalid")
        self.snapshot_store = snapshot_store
        self.checkpoints = checkpoint_store or InMemoryCheckpointStore()
        self.global_limit = asyncio.Semaphore(max_concurrency)
        self.publisher_limit_size = per_publisher_concurrency
        self.publisher_limits: dict[str, asyncio.Semaphore] = {}
        self.max_retries = max_retries
        self.backoff_base_seconds = backoff_base_seconds
        self.max_retry_delay_seconds = max_retry_delay_seconds
        self.run_ledger = run_ledger
        self.provenance_store = provenance_store
        if task_lease_seconds <= 0:
            raise ValueError("task_lease_duration_invalid")
        self.task_lease_seconds = task_lease_seconds

    async def _finish_result(self, request: AcquisitionRequest, result: TaskResult,
                             lease_owner_id: str = "", lease_generation: int = 0) -> TaskResult:
        if self.run_ledger is not None:
            payload = {"pagesFetched": result.pages_fetched, "attempts": result.attempts,
                       "snapshotIds": [item.snapshot_id for item in result.snapshots],
                       "errorCode": result.error_code, "warnings": list(result.warnings)}
            if lease_owner_id and hasattr(self.run_ledger, "finish_task_and_release_lease"):
                committed = await self.run_ledger.finish_task_and_release_lease(
                    request.run_id, request.task_id, result.status.value,
                    owner_id=lease_owner_id, generation=lease_generation, result=payload)
                if not committed:
                    raise RuntimeError("task_lease_lost_before_completion")
            else:
                await self.run_ledger.finish_task(
                    request.run_id, request.task_id, result.status.value, result=payload)
        return result
    def _publisher_semaphore(self, publisher_id: str) -> asyncio.Semaphore:
        if publisher_id not in self.publisher_limits:
            self.publisher_limits[publisher_id] = asyncio.Semaphore(self.publisher_limit_size)
        return self.publisher_limits[publisher_id]

    async def run(self, adapter: SourceAdapter, request: AcquisitionRequest) -> TaskResult:
        if request.source_id != adapter.source_id or request.publisher_id != adapter.publisher_id:
            raise ValueError("request_adapter_source_mismatch")
        if self.run_ledger is None:
            return await self._run_claimed(adapter, request, "", 0)
        if not hasattr(self.run_ledger, "claim_task_lease"):
            raise RuntimeError("durable_task_lease_store_required")
        owner_id = uuid.uuid4().hex
        lease = await self.run_ledger.claim_task_lease(
            request.run_id, request.task_id, request.source_id,
            owner_id, self.task_lease_seconds)
        if lease is None:
            raise RuntimeError("task_lease_already_owned")
        generation = int(lease["generation"])
        work = asyncio.create_task(
            self._run_claimed(adapter, request, owner_id, generation))
        heartbeat = asyncio.create_task(
            self._supervise_task_lease(request, owner_id, generation))
        try:
            done, _ = await asyncio.wait(
                {work, heartbeat}, return_when=asyncio.FIRST_COMPLETED)
            if heartbeat in done:
                error = heartbeat.exception()
                if error is not None:
                    work.cancel()
                    await asyncio.gather(work, return_exceptions=True)
                    raise error
                raise RuntimeError("task_lease_supervisor_stopped")
            result = await work
            return result
        finally:
            heartbeat.cancel()
            await asyncio.gather(heartbeat, return_exceptions=True)
            await self.run_ledger.release_task_lease(
                request.run_id, request.task_id, owner_id, generation)

    async def _supervise_task_lease(self, request: AcquisitionRequest,
                                    owner_id: str, generation: int) -> None:
        interval = max(0.01, self.task_lease_seconds / 3.0)
        while True:
            await asyncio.sleep(interval)
            renewed = await self.run_ledger.heartbeat_task_lease(
                request.run_id, request.task_id, owner_id, generation,
                self.task_lease_seconds)
            if not renewed:
                raise RuntimeError("task_lease_lost")

    async def _renew_task_lease(self, request: AcquisitionRequest,
                                owner_id: str, generation: int) -> None:
        if self.run_ledger is None:
            return
        renewed = await self.run_ledger.heartbeat_task_lease(
            request.run_id, request.task_id, owner_id, generation,
            self.task_lease_seconds)
        if not renewed:
            raise RuntimeError("task_lease_lost")

    async def _persist_checkpoint(self, key: str, value: str | None,
                                  request: AcquisitionRequest, owner_id: str,
                                  generation: int) -> None:
        if self.run_ledger is not None and hasattr(self.checkpoints, "set_if_lease_owned"):
            committed = await self.checkpoints.set_if_lease_owned(
                key, value, run_id=request.run_id, task_id=request.task_id,
                owner_id=owner_id, generation=generation)
            if not committed:
                raise RuntimeError("task_lease_lost_before_checkpoint")
            return
        if self.run_ledger is not None and not await self.run_ledger.owns_task_lease(
            request.run_id, request.task_id, owner_id, generation):
            raise RuntimeError("task_lease_lost_before_checkpoint")
        await self.checkpoints.set(key, value)

    async def _run_claimed(self, adapter: SourceAdapter, request: AcquisitionRequest,
                           lease_owner_id: str, lease_generation: int) -> TaskResult:
        if request.source_id != adapter.source_id or request.publisher_id != adapter.publisher_id:
            raise ValueError("request_adapter_source_mismatch")

        # Bind the immutable provider configuration before any acquisition work.
        if self.provenance_store is not None:
            binding = await asyncio.to_thread(self.provenance_store.bind_run, request.run_id)
            if self.run_ledger is not None and hasattr(self.run_ledger, "update_run_manifest"):
                await self.run_ledger.update_run_manifest(request.run_id, {
                    "configurationSnapshotId": binding["snapshotId"],
                    "provenanceEnabled": True,
                })

        checkpoint_key = f"{request.source_id}:{request.task_id}"
        checkpoint = await self.checkpoints.get(checkpoint_key)
        snapshots: list[SnapshotDescriptor] = []
        pages = 0
        attempts = 0
        warnings: list[str] = []
        final_status = FetchStatus.SUCCEEDED

        if self.run_ledger is not None:
            await self.run_ledger.start_task(request.run_id, request.task_id, request.source_id)
        try:
            await adapter.preflight(request)
        except Exception as exc:
            if self.run_ledger is not None:
                await self.run_ledger.record_attempt(
                    request.run_id, request.task_id, 1, "preflight_failed",
                    error_code=type(exc).__name__, detail={"message": str(exc)},
                )
            if self.provenance_store is not None:
                await self.provenance_store.record_provider_attempt(
                    request.run_id, adapter.adapter_id, "preflight_failed",
                    error_code=type(exc).__name__,
                    detail={"sourceId": request.source_id, "publisherId": request.publisher_id,
                            "message": str(exc)},
                )
                await self.run_ledger.finish_task(
                    request.run_id, request.task_id, "preflight_failed",
                    result={"errorCode": type(exc).__name__, "message": str(exc)},
                )
            raise
        async with self.global_limit, self._publisher_semaphore(adapter.publisher_id):
            while True:
                page = None
                for retry_index in range(self.max_retries + 1):
                    await self._renew_task_lease(request, lease_owner_id, lease_generation)
                    attempts += 1
                    page = await adapter.fetch_page(request, checkpoint)
                    if self.run_ledger is not None:
                        await self.run_ledger.record_attempt(
                            request.run_id, request.task_id, attempts, page.status.value,
                            error_code=page.error_code,
                            detail={"checkpoint": checkpoint, "locator": page.locator,
                                    "warnings": list(page.warnings)},
                        )
                    if self.provenance_store is not None:
                        await self.provenance_store.record_provider_attempt(
                            request.run_id, adapter.adapter_id, page.status.value,
                            query_id=request.task_id, error_code=page.error_code,
                            detail={"sourceId": request.source_id, "publisherId": request.publisher_id,
                                    "attemptNumber": attempts, "checkpoint": checkpoint,
                                    "locator": page.locator, "warnings": list(page.warnings)},
                        )
                    if page.status != FetchStatus.RETRYABLE_FAILURE:
                        break
                    if retry_index >= self.max_retries:
                        break
                    delay = page.retry_after_seconds
                    if delay is None:
                        delay = self.backoff_base_seconds * (2 ** retry_index)
                    await asyncio.sleep(min(max(0.0, delay), self.max_retry_delay_seconds))

                assert page is not None
                warnings.extend(page.warnings)
                published_snapshot_id = None
                if page.status not in (FetchStatus.SUCCEEDED, FetchStatus.PARTIAL):
                    final_status = page.status
                    return await self._finish_result(request, TaskResult(
                        request.task_id, final_status, tuple(snapshots), pages,
                        attempts, checkpoint, page.error_code, tuple(warnings)),
                        lease_owner_id, lease_generation)

                pages += 1
                if page.content is not None:
                    if self.run_ledger is not None and not await self.run_ledger.owns_task_lease(
                        request.run_id, request.task_id, lease_owner_id, lease_generation):
                        raise RuntimeError("task_lease_lost_before_snapshot_publication")
                    digest = hashlib.sha256(page.content).hexdigest()
                    snapshot_id = f"sha256:{digest}"
                    storage_path = str(self.snapshot_store.root / digest[:2] / digest[2:])
                    if self.run_ledger is not None and hasattr(
                        self.run_ledger, "begin_snapshot_publication"
                    ):
                        intent_created = await self.run_ledger.begin_snapshot_publication(
                            request.run_id, request.task_id, request.source_id,
                            lease_owner_id, lease_generation, snapshot_id, storage_path)
                        if not intent_created:
                            raise RuntimeError("task_lease_lost_before_snapshot_intent")
                    descriptor = self.snapshot_store.put(
                        source_id=request.source_id, run_id=request.run_id,
                        content=page.content, content_type=page.content_type, locator=page.locator,
                    )
                    published_snapshot_id = descriptor.snapshot_id
                    snapshots.append(descriptor)
                    if self.provenance_store is not None:
                        await self.provenance_store.link_snapshot(
                            request.run_id, descriptor.snapshot_id, request.source_id
                        )

                # Persist only after the page content is durably stored.
                if page.next_checkpoint is not None:
                    if page.next_checkpoint == checkpoint:
                        return await self._finish_result(request, TaskResult(
                            request.task_id, FetchStatus.PERMANENT_FAILURE, tuple(snapshots),
                            pages, attempts, checkpoint, "checkpoint_did_not_advance", tuple(warnings)),
                            lease_owner_id, lease_generation)
                    if published_snapshot_id and self.run_ledger is not None and hasattr(
                        self.run_ledger, "commit_snapshot_checkpoint"
                    ):
                        committed = await self.run_ledger.commit_snapshot_checkpoint(
                            request.run_id, request.task_id, lease_owner_id,
                            lease_generation, published_snapshot_id,
                            checkpoint_key, page.next_checkpoint)
                        if not committed:
                            raise RuntimeError("snapshot_checkpoint_commit_rejected")
                    else:
                        await self._persist_checkpoint(
                            checkpoint_key, page.next_checkpoint, request,
                            lease_owner_id, lease_generation)
                    checkpoint = page.next_checkpoint
                else:
                    if published_snapshot_id and self.run_ledger is not None and hasattr(
                        self.run_ledger, "commit_snapshot_checkpoint"
                    ):
                        committed = await self.run_ledger.commit_snapshot_checkpoint(
                            request.run_id, request.task_id, lease_owner_id,
                            lease_generation, published_snapshot_id, checkpoint_key, None)
                        if not committed:
                            raise RuntimeError("snapshot_checkpoint_commit_rejected")
                    else:
                        await self._persist_checkpoint(
                            checkpoint_key, None, request, lease_owner_id, lease_generation)

                if page.status == FetchStatus.PARTIAL:
                    final_status = FetchStatus.PARTIAL
                if page.next_checkpoint is None:
                    break

        return await self._finish_result(request, TaskResult(
            request.task_id, final_status, tuple(snapshots), pages,
            attempts, checkpoint, None, tuple(warnings)),
            lease_owner_id, lease_generation)

    async def run_many(
        self, jobs: Sequence[tuple[SourceAdapter, AcquisitionRequest]]
    ) -> list[TaskResult | Exception]:
        """Run independent jobs concurrently; isolate a failed job from peers."""
        async def guarded(adapter: SourceAdapter, request: AcquisitionRequest):
            try:
                return await self.run(adapter, request)
            except Exception as exc:  # surfaced per task; does not cancel peers
                if self.run_ledger is not None:
                    try:
                        current_status = await self.run_ledger.get_task_status(request.run_id, request.task_id)
                        if current_status == "running":
                            await self.run_ledger.finish_task(
                                request.run_id, request.task_id, "runner_exception",
                                result={"errorCode": type(exc).__name__, "message": str(exc)},
                            )
                    except Exception:
                        pass
                return exc

        return list(await asyncio.gather(*(guarded(a, r) for a, r in jobs)))
