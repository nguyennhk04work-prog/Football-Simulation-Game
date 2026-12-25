"""Declarative, provider-neutral capability and routing policy for UFDIS."""
from __future__ import annotations
from dataclasses import dataclass, field
from typing import Iterable
from .discovery import DiscoveryQuery

@dataclass(frozen=True)
class ProviderCapabilities:
    countries: frozenset[str] = frozenset()
    competitions: frozenset[str] = frozenset()
    seasons: frozenset[str] = frozenset()
    entity_types: frozenset[str] = frozenset()
    claim_types: frozenset[str] = frozenset()
    languages: frozenset[str] = frozenset({"en"})

    def supports(self, query: DiscoveryQuery) -> bool:
        dimensions = (
            (self.countries, query.country), (self.competitions, query.competition),
            (self.seasons, query.season), (self.entity_types, query.entity_type),
            (self.claim_types, query.claim_type), (self.languages, query.language),
        )
        return all(not allowed or value is None or value in allowed
                   for allowed, value in dimensions)

@dataclass(frozen=True)
class ProviderPolicy:
    provider_id: str
    enabled: bool = True
    priority: int = 100
    capabilities: ProviderCapabilities = field(default_factory=ProviderCapabilities)
    max_concurrency: int = 2
    result_limit: int = 10
    quota_profile_id: str | None = None
    circuit_policy_id: str | None = None

    def __post_init__(self) -> None:
        if not self.provider_id.strip():
            raise ValueError("provider_id_required")
        if self.max_concurrency < 1 or self.result_limit < 1:
            raise ValueError("provider_limits_must_be_positive")
        for value in (self.quota_profile_id, self.circuit_policy_id):
            if value is not None and not value.strip():
                raise ValueError("policy_reference_must_not_be_blank")

class ProviderRegistry:
    """Immutable validated policy registry; it never creates or approves providers."""
    def __init__(self, policies: Iterable[ProviderPolicy]) -> None:
        items = tuple(policies)
        ids = [item.provider_id for item in items]
        if len(ids) != len(set(ids)):
            raise ValueError("provider_policy_ids_must_be_unique")
        self._policies = {item.provider_id: item for item in items}

    def get(self, provider_id: str) -> ProviderPolicy | None:
        return self._policies.get(provider_id)

    def policies(self) -> tuple[ProviderPolicy, ...]:
        return tuple(sorted(self._policies.values(), key=lambda p: (p.priority, p.provider_id)))

    def eligible_provider_ids(self, query: DiscoveryQuery) -> tuple[str, ...]:
        return tuple(p.provider_id for p in self.policies()
                     if p.enabled and p.capabilities.supports(query))

    def validate_runtime_providers(self, provider_ids: Iterable[str]) -> None:
        missing = sorted(set(provider_ids) - set(self._policies))
        if missing:
            raise ValueError("runtime_providers_missing_policy:" + ",".join(missing))

    def export(self) -> dict:
        return {"schemaVersion": "1.0.0", "providers": [
            {"providerId": p.provider_id, "enabled": p.enabled, "priority": p.priority,
             "capabilities": {"countries": sorted(p.capabilities.countries),
                 "competitions": sorted(p.capabilities.competitions),
                 "seasons": sorted(p.capabilities.seasons),
                 "entityTypes": sorted(p.capabilities.entity_types),
                 "claimTypes": sorted(p.capabilities.claim_types),
                 "languages": sorted(p.capabilities.languages)},
             "maxConcurrency": p.max_concurrency, "resultLimit": p.result_limit,
             "quotaProfileId": p.quota_profile_id, "circuitPolicyId": p.circuit_policy_id}
            for p in self.policies()]}
