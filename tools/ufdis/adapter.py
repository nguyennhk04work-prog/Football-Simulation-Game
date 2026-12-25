"""Common source adapter protocol. Implementations remain publisher-specific."""
from __future__ import annotations

from typing import Protocol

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
