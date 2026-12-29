"""Execute an acquisition intent with the exact guarded adapter it was bound to.

This is the narrow execution seam between wire intents and AcquisitionRunner:
binding and execution happen in one call, and the same adapter object is passed
through both steps.
"""
from __future__ import annotations

from typing import Any

from .intent_execution import bind_intent_to_adapter


async def execute_bound_intent(
    runner: Any,
    intent: dict[str, Any],
    *,
    run_id: str,
    adapter: Any,
) -> Any:
    """Bind an intent, then execute it with that exact RegistryGuardedAdapter.

    The helper deliberately accepts the runner as a dependency and does not
    construct adapters, approve sources, or perform source discovery.
    """
    request = bind_intent_to_adapter(intent, run_id=run_id, adapter=adapter)
    return await runner.run(adapter, request)
