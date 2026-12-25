# UFDIS Bound Intent Execution V1

## Purpose

PR #73 validates an intent against a RegistryGuardedAdapter and returns an
AcquisitionRequest. That function alone cannot guarantee that a caller later
passes the same adapter object to AcquisitionRunner.

This milestone adds `execute_bound_intent`, which performs both operations in
one call:

1. Validate the intent's explicit adapter ID/version.
2. Require a RegistryGuardedAdapter.
3. Bind the actual caller-supplied UFDIS run ID and source/publisher identity.
4. Pass the exact same adapter object and resulting AcquisitionRequest to
   `AcquisitionRunner.run`.

## Safety boundary

- The helper does not construct or select adapters.
- The helper does not approve sources or alter the source registry.
- AcquisitionRunner still calls the guarded adapter's `preflight` before
  `fetch_page`; RegistryGuardedAdapter checks the current registry manifest.
- Raw adapters and binding mismatches fail before runner execution.
- The caller remains responsible for supplying the intended runner and
  already-constructed guarded adapter.

## Validation

Synthetic async tests verify:
- the exact guarded adapter object reaches `runner.run`;
- the caller's actual run ID is bound;
- raw adapters are rejected before runner execution;
- adapter-version mismatch is rejected before runner execution.

No live source is contacted. This is an execution seam, not an acquisition
pilot or source approval.
