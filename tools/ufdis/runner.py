"""Async acquisition runner with publisher limits, retries and checkpoints."""
from __future__ import annotations

import asyncio
from collections import defaultdict
from typing import Protocol, Sequence

from .adapter import SourceAdapter
from .models import (
    AcquisitionRequest,
    FetchStatus,
    SnapshotDescriptor,
    TaskResult,
)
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
    ) -> None:
        if max_concurrency < 1 or per_publisher_concurrency < 1:
            raise ValueError("concurrency_limits_must_be_positive")
        if max_retries < 0 or backoff_base_seconds < 0:
            raise ValueError("retry_configuration_invalid")
        self.snapshot_store = snapshot_store
        self.checkpoints = checkpoint_store or InMemoryCheckpointStore()
        self.global_limit = asyncio.Semaphore(max_concurrency)
        self.publisher_limit_size = per_publisher_concurrency
        self.publisher_limits: dict[str, asyncio.Semaphore] = {}
        self.max_retries = max_retries
        self.backoff_base_seconds = backoff_base_seconds

    def _publisher_semaphore(self, publisher_id: str) -> asyncio.Semaphore:
        if publisher_id not in self.publisher_limits:
            self.publisher_limits[publisher_id] = asyncio.Semaphore(self.publisher_limit_size)
        return self.publisher_limits[publisher_id]

    async def run(self, adapter: SourceAdapter, request: AcquisitionRequest) -> TaskResult:
        if request.source_id != adapter.source_id or request.publisher_id != adapter.publisher_id:
            raise ValueError("request_adapter_source_mismatch")

        checkpoint_key = f"{request.source_id}:{request.task_id}"
        checkpoint = await self.checkpoints.get(checkpoint_key)
        snapshots: list[SnapshotDescriptor] = []
        pages = 0
        attempts = 0
        warnings: list[str] = []
        final_status = FetchStatus.SUCCEEDED

        await adapter.preflight(request)
        async with self.global_limit, self._publisher_semaphore(adapter.publisher_id):
            while True:
                page = None
                for retry_index in range(self.max_retries + 1):
                    attempts += 1
                    page = await adapter.fetch_page(request, checkpoint)
                    if page.status != FetchStatus.RETRYABLE_FAILURE:
                        break
                    if retry_index >= self.max_retries:
                        break
                    delay = page.retry_after_seconds
                    if delay is None:
                        delay = self.backoff_base_seconds * (2 ** retry_index)
                    await asyncio.sleep(max(0.0, delay))

                assert page is not None
                warnings.extend(page.warnings)
                if page.status not in (FetchStatus.SUCCEEDED, FetchStatus.PARTIAL):
                    final_status = page.status
                    return TaskResult(
                        request.task_id, final_status, tuple(snapshots), pages,
                        attempts, checkpoint, page.error_code, tuple(warnings)
                    )

                pages += 1
                if page.content is not None:
                    snapshots.append(self.snapshot_store.put(
                        source_id=request.source_id,
                        run_id=request.run_id,
                        content=page.content,
                        content_type=page.content_type,
                        locator=page.locator,
                    ))

                # Persist only after the page content is durably stored.
                if page.next_checkpoint is not None:
                    if page.next_checkpoint == checkpoint:
                        return TaskResult(
                            request.task_id, FetchStatus.PERMANENT_FAILURE,
                            tuple(snapshots), pages, attempts, checkpoint,
                            "checkpoint_did_not_advance", tuple(warnings)
                        )
                    await self.checkpoints.set(checkpoint_key, page.next_checkpoint)
                    checkpoint = page.next_checkpoint
                else:
                    await self.checkpoints.set(checkpoint_key, None)

                if page.status == FetchStatus.PARTIAL:
                    final_status = FetchStatus.PARTIAL
                if page.next_checkpoint is None:
                    break

        return TaskResult(
            request.task_id, final_status, tuple(snapshots), pages,
            attempts, checkpoint, None, tuple(warnings)
        )

    async def run_many(
        self, jobs: Sequence[tuple[SourceAdapter, AcquisitionRequest]]
    ) -> list[TaskResult | Exception]:
        """Run independent jobs concurrently; isolate a failed job from peers."""
        async def guarded(adapter: SourceAdapter, request: AcquisitionRequest):
            try:
                return await self.run(adapter, request)
            except Exception as exc:  # surfaced per task; does not cancel peers
                return exc

        return list(await asyncio.gather(*(guarded(a, r) for a, r in jobs)))
