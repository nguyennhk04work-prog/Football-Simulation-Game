"""Validate the intake's explicit adapter binding before acquisition execution.

The registry-guarded adapter remains the runtime approval authority. This module
ensures the operator mapping in the PR69 intent is not silently ignored.
"""
from __future__ import annotations

from typing import Any

from .models import AcquisitionRequest
from .season_request_binding import acquisition_request_from_intent


def bind_intent_to_adapter(
    intent: dict[str, Any],
    *,
    run_id: str,
    adapter: Any,
) -> AcquisitionRequest:
    if not isinstance(intent, dict):
        raise ValueError("acquisition_intent_must_be_object")
    binding = intent.get("adapterBinding")
    if not isinstance(binding, dict):
        raise ValueError("acquisition_intent_adapter_binding_missing")

    adapter_id = binding.get("adapterId")
    adapter_version = binding.get("adapterVersion")
    if not isinstance(adapter_id, str) or not adapter_id.strip():
        raise ValueError("acquisition_intent_adapter_id_missing")
    if not isinstance(adapter_version, str) or not adapter_version.strip():
        raise ValueError("acquisition_intent_adapter_version_missing")
    if adapter_id.strip() != getattr(adapter, "adapter_id", None):
        raise ValueError("acquisition_intent_adapter_id_mismatch")
    if adapter_version.strip() != getattr(adapter, "adapter_version", None):
        raise ValueError("acquisition_intent_adapter_version_mismatch")

    request = acquisition_request_from_intent(intent, run_id=run_id)
    if request.source_id != getattr(adapter, "source_id", None):
        raise ValueError("acquisition_intent_source_binding_mismatch")
    if request.publisher_id != getattr(adapter, "publisher_id", None):
        raise ValueError("acquisition_intent_publisher_binding_mismatch")
    return request
