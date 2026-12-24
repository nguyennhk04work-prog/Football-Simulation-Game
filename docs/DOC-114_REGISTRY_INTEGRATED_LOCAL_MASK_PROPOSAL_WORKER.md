# DOC-114 — REGISTRY-INTEGRATED LOCAL MASK PROPOSAL WORKER

- Version: 1.0.0
- Date: 2026-12-24
- Status: IMPLEMENTED CANDIDATE — CODE CI PASSED
- Parent: DOC-104, DOC-113, PR #63

## Scope

Add an opt-in segmentation-mask proposal stage to the persistent artwork registry. It reuses the existing local rembg/ONNX mask proposer; it does not replace human subject selection, interactive refinement, artwork processing, or DOC-095 review.

## Files

- `tools/card_seasons/propose_artwork_mask.py`: reusable `generate_mask(...)` API plus existing CLI.
- `tools/card_seasons/enqueue_artwork_mask_proposal.py`: enqueue one candidate's mask proposal with a deterministic fingerprint.
- `tools/card_seasons/run_artwork_registry_worker.py`: handles `mask_proposal`.
- `tools/card_seasons/tests/test_artwork_registry_worker.py`: mocked local inference test.
- `tools/card_seasons/README.md`: operator instructions.

## Queue contract

The enqueue fingerprint binds:
- Registered source SHA-256.
- Pinned `u2net_human_seg` model.
- Proposal processor identity and version.
- DOC-104 policy version.

The stage is opt-in. Discovery import does not enqueue it automatically, avoiding optional model downloads or CPU inference for every candidate.

## Worker behavior

1. Resolve source inside configured asset root.
2. Recompute and compare source SHA-256 against sidecar.
3. Run the local allowlisted ONNX model using rembg `only_mask`.
4. Reject dimension mismatch; never silently resize a mask.
5. Write grayscale PNG under `mask_proposals/<asset-id>/<job-id>.png`.
6. Persist source and mask checksums, dimensions, model and provenance.
7. Finish as `manual_review`, not `completed`, because a human must select/refine the subject and inspect edges.

The result explicitly records:
- `identityVerified=false`
- `targetPlayerSelected=false`
- `humanReviewRequired=true`
- `approvalGranted=false`
- `mayApproveAutomatically=false`

If the optional rembg/ONNX dependency is missing, the job is retried with a delay. Other inference or integrity errors are rejected. The master image is never modified.

## Operator usage

Install optional dependencies from `requirements-artwork-ai.txt`, then:

```bash
python tools/card_seasons/enqueue_artwork_mask_proposal.py \
  --db ./artwork_assets/registry.sqlite3 \
  --asset-id <registered-candidate-id>

python tools/card_seasons/run_artwork_registry_worker.py \
  --db ./artwork_assets/registry.sqlite3 \
  --asset-root ./artwork_assets \
  --worker-id mask-worker-01
```

Inspect the generated grayscale proposal locally with `subject_mask_review.html`. Export a human-refined mask, then use `process_artwork.py isolated_cutout`. A proposal must never be passed directly into production as an approved alpha cutout.

## Validation boundary

The worker test mocks rembg and verifies the deterministic local proposal path, file creation, and manual-review state. It does not benchmark model quality or claim the model reliably segments footballers. Real-photo mask IoU/boundary benchmark and visual audit remain outstanding.

Exact-head GitHub Actions run for commit `807caf83ae5eece3064c6e8775e30177d2e6cbdb`:
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51559995780

Final result: SUCCESS. The validator job reports 103/103 unit tests PASS; card-preview-render and messi-card-layout-studies also SUCCESS; msn-candidate-binary-probe SKIPPED intentionally. The later DOC-114 documentation-only commit is a separate HEAD and its workflow run is tracked independently.

## Non-goals / remaining work

- No automatic player identity or target-player selection.
- No mask refinement or browser review automation.
- No transparent cutout generation from an unreviewed proposal.
- No automatic rendition/card rendering.
- No taxonomy or season-profile mapping.
- No 10-image user test batch yet.
- No 100k benchmark or scale-readiness claim.
