# DOC-102 — Single-Subject Cutout Artwork Policy

- Version: 1.1.0
- Status: REQUIRED POLICY — APPROVED BY PROJECT OWNER
- Date: 2026-12-24
- Depends on: DOC-095, DOC-099, DOC-100, DOC-101.

## 1. Non-negotiable output

Every final Player/Manager card artwork must contain exactly one intended human subject: the card's player or manager. The final artwork must have its background removed and be delivered as a transparent cutout (alpha channel). A source photograph with a stadium/background is never a final card asset.

## 2. Source image acceptance

### 2A. Approved coordinated-group exception

A source photograph may intentionally contain multiple teammates when the image has exceptional historical, symbolic or season-specific value (for example, a celebrated attacking trio such as MSN). This is an exception to source-photo preference, not an exception to final cutout requirements.

- Treat the group photograph as a shared source/master for a coordinated artwork set.
- Create a separate derivative for each intended player/card: isolate one named target per derivative, remove every other person and remove the complete background.
- Each derivative must independently pass the normal single-subject, transparent-alpha and manual-QA gates. Never place the uncut group photograph into an individual player card.
- Preserve the shared source relationship in metadata/catalog so the individual cutouts can be recognized as belonging to the same iconic moment or coordinated set.
- Keep the original group composition only where a future explicitly designed group/team artwork requires it; that is a distinct asset type and must not be misclassified as an individual Player Card cutout.
- If clean isolation damages/guesses any target anatomy, clothing, pose or equipment, do not reconstruct it; reject that target extraction or retain it for manual review.



- Prefer a photograph containing only the intended player/manager.
- A photograph containing other people may be used only if all other people can be removed cleanly and completely.
- If another person overlaps, occludes or touches the target such that clean separation would require inventing/reconstructing pixels of the target, reject the source.
- Do not retain other players, referees, staff, spectators, photographers, or fragments/shadows of them in the final cutout.
- Keep only the target subject and directly associated equipment (e.g. a ball controlled by that subject) where appropriate.
- Never replace the subject with an AI-generated person or use generative fill to reconstruct anatomy, face, clothing, pose or occluded regions.

## 3. Processing contract

For a coordinated-group source, repeat the extraction and QA process independently for every intended target. One successful cutout does not approve the other subjects.

1. Preserve the downloaded/source master unchanged.
2. Create a separate foreground mask/cutout derivative using segmentation/matting, not generative image synthesis.
3. Remove the complete background and all non-target people.
4. Export transparent PNG or lossless WebP with alpha.
5. Record master checksum, derivative checksum, processing tool/version, mask revision, and dimensions.
6. Run alpha/transparency and image-integrity validation.
7. Human QA checks single-subject isolation, hair/finger/limb edges, equipment boundaries, residual people/fragments, and accidental subject deletion.
8. Only after QA may the derivative be approved for card use.

## 4. Fail-closed rules

- No transparent alpha output => not final.
- More than one person remains => reject or reprocess.
- Target subject was damaged, clipped or reconstructed => reject.
- Occlusion cannot be separated without synthesis => reject source.
- Background-removal tool unavailable or uncertain => keep candidate; never show raw source as final artwork.
- No automatic approval based only on detector confidence or successful file conversion.

## 5. Metadata additions

The artwork metadata must record:
- masterAssetPath
- cutoutAssetPath
- backgroundRemoved (must be true for approved card artwork)
- transparentAlpha (must be true)
- targetSubjectCount (must equal 1)
- nonTargetPeopleRemaining (must equal 0)
- cutoutMethod and cutoutToolVersion
- maskRevision
- cutoutQaPassed (must be true)
- master and cutout SHA-256 checksums

These are validation facts, not self-attested defaults. Missing or contradictory values block approval.

## 6. Scope

This policy applies to Player and Manager card artwork, discovery, downloads, review, rendition generation, catalog resolution and presentation. Search providers may return group photos as candidates, but raw candidates must never be rendered as final card artwork.
