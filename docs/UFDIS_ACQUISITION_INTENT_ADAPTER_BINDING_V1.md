# UFDIS Acquisition Intent Adapter Binding V1

## Purpose

PR69 emits an explicit `adapterBinding` beside the acquisition request. The
PR70 request binder creates an `AcquisitionRequest` without selecting an
adapter. This contract binds that request to the exact registry-guarded adapter
that the caller will pass to acquisition.

## Contract

`tools/ufdis/intent_execution.py` adds
`bind_intent_to_adapter(intent, run_id, adapter)`:

1. Requires an actual `RegistryGuardedAdapter`; a raw provider adapter is
   rejected before request binding.
2. Requires an `adapterBinding` object with non-empty adapter ID and version.
3. Requires exact equality with the guarded adapter's ID and version.
4. Converts the wire request using the existing PR70 binder and caller-supplied
   actual run ID.
5. Requires exact source ID and publisher ID equality with the guarded adapter.
6. Returns the existing `AcquisitionRequest`; the caller must pass this
   request and the same guarded adapter instance to `AcquisitionRunner.run`.

All mismatches fail closed before acquisition begins.

## Governance boundary

The helper does not approve a source, resolve an adapter, or fetch data.
`RegistryGuardedAdapter` remains the runtime authority for source status,
publisher identity, adapter ID/version, and supported claim types. The
registry's manifest and approval state are checked during the adapter's
`preflight` immediately before acquisition. An intent mapping is not approval.

## Validation

Synthetic tests cover:
- valid binding to a guarded adapter;
- rejection of a raw adapter that could bypass registry enforcement;
- missing binding;
- adapter ID/version mismatch;
- source/publisher mismatch.

No live source was contacted.

## Limitations

This is an explicit execution seam, not a full acquisition pilot. A caller must
still register and approve a source through the source registry, construct the
approved guarded adapter, and supply an actual UFDIS run ID. No PR66 CSV was
executed against a live provider.
