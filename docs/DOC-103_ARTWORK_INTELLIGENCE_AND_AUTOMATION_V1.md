# DOC-103 — ARTWORK INTELLIGENCE & AUTOMATION V1.1

- Version: 1.1.0
- Status: IMPLEMENTED CANDIDATE — CI VALIDATION REQUIRED
- Scope: deterministic local processing of real football photographs for Card Seasons.

## 1. Product invariants

1. Source photographs are immutable masters.
2. The pipeline does not identify or authenticate a footballer. Identity and historical-moment matching remain human-reviewed against PSCIS and the intended Card Variant.
3. No generative fill, inpainting, body reconstruction, pose transfer, face replacement, or synthetic people.
4. Isolated cutout and contextual-group composition are separate, explicit modes. Contextual groups are not forced through background removal.
5. A derivative is a candidate until the normal identity, moment, DOC-095, composition and visual QA attestations are completed.

## 2. Implemented processing

`tools/card_seasons/process_artwork.py` supplies deterministic local operations:

- `contextual_group`: normalized crop of the source photograph; people and relevant background within the crop remain unchanged.
- `isolated_cutout`: applies an operator-supplied, human-reviewed grayscale mask of exactly the master dimensions and writes an RGBA PNG with alpha.

Both modes preserve the master, constrain paths to the asset root, compute SHA-256, and report that human review remains required. Invalid dimensions or crop geometry fail closed.

## 3. Why the mask is explicit

A generic person segmentation model can segment people but cannot reliably establish which player is the intended PSCIS subject, whether teammates should remain, or whether a partly occluded body may be safely extracted. Therefore automated model masks, if introduced later, are proposals only. They must not bypass human subject selection and QA. The current processor intentionally avoids facial recognition, identity inference, cloud uploads, and generative reconstruction. Mask proposals now refuse source aliases, symbolic-link destinations and pre-existing output files; they are published atomically so a prior human-reviewed mask cannot be silently replaced. Proposal reports record the rembg package version alongside source and mask checksums.

## 4. Approval gates

For `approved_for_prototype` or `imported` isolated cutouts, the validator requires:
- backgroundRemoved=true and transparentAlpha=true;
- exactly one target subject and zero non-target people remaining;
- cutoutQaPassed=true;
- master and derivative paths within the asset root and both files present;
- method/tool version/mask revision provenance;
- SHA-256 values matching both actual files;
- derivative decodes and contains non-opaque alpha.

Contextual groups continue to require primarySubjectDominant=true and supportingPeopleRelevant=true, in addition to the shared identity/moment/DOC-095/visual review gates.

## 5. Limitations and next engineering step

This milestone is not an automatic background-removal engine and does not claim automated player identity verification. Human-reviewed masks are required for isolated cutouts. Optional local segmentation models are available only as mask-proposal tools. Their output remains untrusted until manually selected and reviewed; benchmark edge quality and CPU/GPU requirements before choosing a default, and retain the same approval gates. No model dependency is mandatory in CI.

## 6. Verification boundary

Unit tests cover deterministic crop behavior, mask dimension rejection, alpha output, path constraints and validator approval gates. Passing CI establishes software behavior on fixtures only; it does not establish photographic identity, composition quality, or production artwork approval.
