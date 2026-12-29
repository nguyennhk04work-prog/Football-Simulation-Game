"""Typed models for the UFDIS acquisition vertical slice."""
from __future__ import annotations

from dataclasses import dataclass, field
from enum import Enum
from typing import Optional


class FetchStatus(str, Enum):
    SUCCEEDED = "succeeded"
    PARTIAL = "partial"
    RETRYABLE_FAILURE = "retryable_failure"
    PERMANENT_FAILURE = "permanent_failure"
    ACCESS_BLOCKED = "access_blocked"
    POLICY_BLOCKED = "policy_blocked"
    UNSUPPORTED = "unsupported"


@dataclass(frozen=True)
class AcquisitionRequest:
    run_id: str
    task_id: str
    source_id: str
    publisher_id: str
    scope: dict[str, object]
    idempotency_key: str


@dataclass(frozen=True)
class PageResult:
    status: FetchStatus
    content: Optional[bytes] = None
    content_type: str = "application/octet-stream"
    locator: Optional[str] = None
    next_checkpoint: Optional[str] = None
    retry_after_seconds: Optional[float] = None
    error_code: Optional[str] = None
    warnings: tuple[str, ...] = field(default_factory=tuple)


@dataclass(frozen=True)
class SnapshotDescriptor:
    snapshot_id: str
    source_id: str
    run_id: str
    content_sha256: str
    byte_length: int
    content_type: str
    locator: Optional[str]
    storage_path: str


@dataclass(frozen=True)
class TaskResult:
    task_id: str
    status: FetchStatus
    snapshots: tuple[SnapshotDescriptor, ...]
    pages_fetched: int
    attempts: int
    checkpoint: Optional[str]
    error_code: Optional[str] = None
    warnings: tuple[str, ...] = field(default_factory=tuple)
