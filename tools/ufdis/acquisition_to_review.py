"""Compose guarded intent execution with durable snapshot-to-review processing.

Acquisition and parsing are intentionally separate durable stages. If parsing
fails after acquisition, immutable snapshots remain available for an idempotent
processing retry; this module never repeats network acquisition automatically.
"""
from __future__ import annotations

from dataclasses import dataclass
from typing import Any

from .intent_runner import execute_bound_intent
from .models import TaskResult
from .snapshot_processing import SnapshotProcessingRunner


@dataclass(frozen=True)
class AcquisitionToReviewResult:
    acquisition: TaskResult
    parse_artifacts: tuple[dict[str, Any], ...]


async def execute_intent_to_review(
    acquisition_runner: Any,
    processing_runner: SnapshotProcessingRunner,
    intent: dict[str, Any],
    *,
    run_id: str,
    adapter: Any,
) -> AcquisitionToReviewResult:
    """Run one bound intent, then process only its returned immutable snapshots.

    The same guarded adapter is passed through intent binding and acquisition.
    Parsing is attempted only after AcquisitionRunner returns a TaskResult.
    An empty snapshot result skips the processing stage entirely. Parsing
    failures propagate; callers can retry from the already-published snapshots
    without automatically repeating source acquisition.
    """
    acquisition = await execute_bound_intent(
        acquisition_runner, intent, run_id=run_id, adapter=adapter)
    if not isinstance(acquisition, TaskResult):
        raise TypeError("acquisition_runner_must_return_task_result")
    if not acquisition.snapshots:
        return AcquisitionToReviewResult(
            acquisition=acquisition,
            parse_artifacts=(),
        )
    artifacts = processing_runner.process_task_result(
        acquisition, expected_run_id=run_id)
    return AcquisitionToReviewResult(
        acquisition=acquisition,
        parse_artifacts=tuple(artifacts),
    )
