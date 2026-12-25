"""Bind the PR69 wire envelope to the existing UFDIS AcquisitionRequest model.

This is a shape adapter only. It does not resolve or instantiate source adapters and
does not bypass RegistryGuardedAdapter.preflight.
"""
from __future__ import annotations

from typing import Any

from .models import AcquisitionRequest


def acquisition_request_from_intent(
    intent: dict[str, Any],
    *,
    run_id: str,
) -> AcquisitionRequest:
    if not isinstance(intent, dict):
        raise ValueError("acquisition_intent_must_be_object")
    request = intent.get("request")
    if not isinstance(request, dict):
        raise ValueError("acquisition_intent_request_missing")
    if not isinstance(run_id, str) or not run_id.strip():
        raise ValueError("bound_run_id_required")

    required = {
        "taskId": "task_id",
        "sourceId": "source_id",
        "publisherId": "publisher_id",
        "scope": "scope",
        "idempotencyKey": "idempotency_key",
    }
    values: dict[str, Any] = {}
    for wire_name, model_name in required.items():
        if wire_name not in request:
            raise ValueError(f"acquisition_request_missing:{wire_name}")
        values[model_name] = request[wire_name]

    for field in ("task_id", "source_id", "publisher_id", "idempotency_key"):
        if not isinstance(values[field], str) or not values[field].strip():
            raise ValueError(f"acquisition_request_invalid:{field}")
    if not isinstance(values["scope"], dict):
        raise ValueError("acquisition_request_invalid:scope")

    return AcquisitionRequest(
        run_id=run_id.strip(),
        task_id=values["task_id"].strip(),
        source_id=values["source_id"].strip(),
        publisher_id=values["publisher_id"].strip(),
        scope=values["scope"],
        idempotency_key=values["idempotency_key"].strip(),
    )
