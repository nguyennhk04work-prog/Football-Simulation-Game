"""Runtime construction and enforcement for registry-backed UFDIS providers."""
from __future__ import annotations

import asyncio
from typing import Any, Mapping, Sequence

from .circuit_breaker import CircuitBreakerPolicy, CircuitBreakerSearchProvider, SQLiteCircuitBreakerLedger
from .discovery import DiscoveryQuery, SearchHit
from .fallback import FallbackSearchProvider, SQLiteFallbackEventLedger
from .provider_quota import ProviderQuotaPolicy, QuotaGovernedSearchProvider, SQLiteProviderQuotaLedger
from .provider_registry import ProviderPolicy, ProviderRegistry
from .config_audit import SQLiteProviderConfigurationStore


class ProviderConcurrencyLimit:
    """Per-provider semaphore and result cap applied before a raw provider is invoked."""
    def __init__(self, provider: Any, *, max_concurrency: int, result_limit: int):
        self.provider = provider
        self.provider_id = provider.provider_id
        self.result_limit = result_limit
        self._semaphore = asyncio.Semaphore(max_concurrency)

    async def search(self, query: DiscoveryQuery, *, limit: int = 10) -> Sequence[SearchHit]:
        effective_limit = min(limit, self.result_limit)
        async with self._semaphore:
            hits = await self.provider.search(query, limit=effective_limit)
        return tuple(hits[:effective_limit])


class ProviderRuntimeFactory:
    """Build only registry-authorized provider stacks with explicit quota/circuit bindings."""
    def __init__(
        self,
        registry: ProviderRegistry,
        *,
        quota_ledger: SQLiteProviderQuotaLedger,
        circuit_ledger: SQLiteCircuitBreakerLedger,
        fallback_ledger: SQLiteFallbackEventLedger,
        quota_profiles: Mapping[str, ProviderQuotaPolicy],
        circuit_profiles: Mapping[str, CircuitBreakerPolicy],
        configuration_store: SQLiteProviderConfigurationStore | None = None,
    ) -> None:
        self.registry = registry
        self.quota_ledger = quota_ledger
        self.circuit_ledger = circuit_ledger
        self.fallback_ledger = fallback_ledger
        self.quota_profiles = dict(quota_profiles)
        self.circuit_profiles = dict(circuit_profiles)
        self.configuration_store = configuration_store
        self._validate_profiles()

    def _validate_profiles(self) -> None:
        for policy in self.registry.policies():
            if not policy.enabled:
                continue
            if not policy.quota_profile_id or policy.quota_profile_id not in self.quota_profiles:
                raise ValueError(f"provider_quota_profile_unresolved:{policy.provider_id}")
            if not policy.circuit_policy_id or policy.circuit_policy_id not in self.circuit_profiles:
                raise ValueError(f"provider_circuit_policy_unresolved:{policy.provider_id}")

    def build_provider(self, raw_provider: Any) -> ProviderConcurrencyLimit:
        policy = self.registry.get(raw_provider.provider_id)
        if policy is None:
            raise ValueError(f"provider_policy_missing:{raw_provider.provider_id}")
        if not policy.enabled:
            raise ValueError(f"provider_disabled:{raw_provider.provider_id}")
        quota = QuotaGovernedSearchProvider(
            raw_provider, self.quota_ledger, self.quota_profiles[policy.quota_profile_id]
        )
        circuit = CircuitBreakerSearchProvider(
            quota, self.circuit_ledger, self.circuit_profiles[policy.circuit_policy_id]
        )
        return ProviderConcurrencyLimit(
            circuit, max_concurrency=policy.max_concurrency, result_limit=policy.result_limit
        )

    def build(self, raw_providers: Sequence[Any], *, run_id: str | None = None,
              actor: str = "runtime-system",
              reason: str = "provider runtime configuration snapshot") -> FallbackSearchProvider:
        raw_by_id = {provider.provider_id: provider for provider in raw_providers}
        if len(raw_by_id) != len(raw_providers):
            raise ValueError("runtime_provider_ids_must_be_unique")
        configured_enabled = {
            policy.provider_id for policy in self.registry.policies() if policy.enabled
        }
        if set(raw_by_id) != configured_enabled:
            missing = sorted(configured_enabled - set(raw_by_id))
            unknown = sorted(set(raw_by_id) - configured_enabled)
            raise ValueError(f"runtime_provider_set_mismatch:missing={missing}:unknown={unknown}")
        wrapped = [self.build_provider(raw_by_id[policy.provider_id])
                   for policy in self.registry.policies() if policy.enabled]
        if not wrapped:
            raise ValueError("no_enabled_runtime_providers")
        if self.configuration_store is not None:
            published = self.configuration_store.publish_runtime(
                self.registry, self.quota_profiles, self.circuit_profiles,
                actor=actor, reason=reason,
            )
            if run_id is not None:
                self.configuration_store.bind_run(run_id, published["snapshotId"])
        return FallbackSearchProvider(wrapped, self.fallback_ledger)
