# UFDIS Acquisition Intent Adapter Binding V1

## Purpose

PR69 emits an explicit `adapterBinding` beside the acquisition request. The
existing PR70 request binder intentionally creates an `AcquisitionRequest`
without selecting an adapter. Before this milestone, callers could therefore
supply a different adapter object without comparing it to the adapter identity
declared in the intent.

## Contract

`tools/ufdis/intent_execution.py` adds
`bind_intent_to_adapter(intent, run_id, adapter)`:

1. Requires an `adapterBinding` object with non-empty adapter ID and version.
2. Requires exact equality with the supplied runtime adapter's `adapter_id`
   and `adapter_version`.
3. Converts the wire request using the existing PR70 binder and the actual
   caller-supplied run ID.
4. Requires exact source ID and publisher ID equality with the supplied adapter.
5. Returns the existing `AcquisitionRequest`; the caller passes that request
   and the same adapter to `AcquisitionRunner.run`.

All mismatches fail closed before acquisition begins.

## Governance boundary

This helper does not approve a source, resolve an adapter, fetch data, or
replace `RegistryGuardedAdapter`. The registry wrapper remains the runtime
authority for source status, publisher identity, adapter ID/version, and
supported claim types. An intent mapping is not an approval.

## Validation

Synthetic unit tests cover matching bindings, missing binding, adapter ID and
version mismatch, and source/publisher mismatch. No live source was contacted.

## Limitations

This is an explicit execution seam, not a full acquisition pilot. A caller must
still construct and pass the approved registry-guarded adapter and an actual
UFDIS run ID. No PR66 CSV was executed against a live provider.
