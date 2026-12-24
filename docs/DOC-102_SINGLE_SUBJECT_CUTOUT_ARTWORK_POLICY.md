# DOC-102 — Single-Subject Cutout Artwork Policy

- Version: 1.0.0
- Status: REQUIRED POLICY — APPROVED BY PROJECT OWNER
- Date: 2026-12-24
- Depends on: DOC-095, DOC-099, DOC-100, DOC-101.

## 1. Non-negotiable output

Every final Player/Manager card artwork must contain exactly one intended human subject: the card's player or manager. The final artwork must have its background removed and be delivered as a transparent cutout (alpha channel). A source photograph with a stadium/background is never a final card asset.

## 2. Source image acceptance

- Prefer a photograph containing only the intended player/manager.
- A photograph containing other people may be used only if all other people can be removed cleanly and completely.
- If another person overlaps, occludes or touches the target such that clean separation would require inventing/reconstructing pixels of the target, reject the source.
- Do not retain other players, referees, staff, spectators, photographers, or fragments/shadows of them in the final cutout.
- Keep only the target subject and directly associated equipment (e.g. a ball controlled by that subject) where appropriate.
- Never replace the subject with an AI-generated person or use generative fill to reconstruct anatomy, face, clothing, pose or occluded regions.

## 3. Processing contract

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
