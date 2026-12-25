"""Common source adapter protocol and governed registry wrapper."""
from __future__ import annotations

from typing import Any, Protocol

from .models import AcquisitionRequest, PageResult


class SourceAdapter(Protocol):
    adapter_id: str
    adapter_version: str
    source_id: str
    publisher_id: str

    async def preflight(self, request: AcquisitionRequest) -> None:
        """Raise an explicit error if scope/access policy is not approved."""

    async def fetch_page(
        self, request: AcquisitionRequest, checkpoint: str | None
    ) -> PageResult:
        """Fetch one bounded source unit using only the approved collection path."""


class RegistryGuardedAdapter:
    """Fail-closed wrapper enforcing the registered source manifest at runtime."""

    def __init__(self, adapter: SourceAdapter, registry: Any) -> None:
        self.adapter = adapter
        self.registry = registry
        self.adapter_id = adapter.adapter_id
        self.adapter_version = adapter.adapter_version
        self.source_id = adapter.source_id
        self.publisher_id = adapter.publisher_id

    async def preflight(self, request: AcquisitionRequest) -> None:
        record = await self.registry.get(self.source_id)
        if record is None:
            raise PermissionError("source_not_registered")
        manifest = record["manifest"]
        if manifest.get("status") != "approved_for_collection":
            raise PermissionError("source_not_approved_for_collection")
        publisher = manifest.get("publisher", {})
        adapter = manifest.get("adapter", {})
        if publisher.get("publisherId") != self.publisher_id:
            raise PermissionError("publisher_binding_mismatch")
        if adapter.get("adapterId") != self.adapter_id or adapter.get("version") != self.adapter_version:
            raise PermissionError("adapter_version_not_registered")
        if request.source_id != self.source_id or request.publisher_id != self.publisher_id:
            raise PermissionError("request_source_binding_mismatch")
        requested_claims = request.scope.get("claimTypes", request.scope.get("claim_types", []))
        if not isinstance(requested_claims, (list, tuple, set)):
            raise ValueError("request_claim_types_must_be_a_collection")
        supported_claims = set(manifest.get("supportedClaimTypes", []))
        if not set(requested_claims).issubset(supported_claims):
            raise PermissionError("requested_claim_type_not_supported_by_source")
        await self.adapter.preflight(request)

    async def fetch_page(self, request: AcquisitionRequest, checkpoint: str | None) -> PageResult:
        return await self.adapter.fetch_page(request, checkpoint)
