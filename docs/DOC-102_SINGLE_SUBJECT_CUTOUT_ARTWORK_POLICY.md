# DOC-102 — Single-Subject Cutout Artwork Policy

- Version: 1.2.0
- Status: REQUIRED POLICY — APPROVED BY PROJECT OWNER
- Date: 2026-12-24
- Depends on: DOC-095, DOC-099, DOC-100, DOC-101.

## 1. Non-negotiable output

Final Player/Manager card artwork must have one clearly dominant intended subject: the card's player or manager. It does not have to contain only one person. A carefully selected/cropped historical group photograph may retain teammates or other people when they are integral to the iconic moment and the card composition remains unmistakably focused on the target player.

Background removal remains the default production treatment for isolated cutout artwork. For an intentional contextual/group composition, the artwork may preserve supporting people and the photographic context needed to communicate the moment; crop and composition must keep the target player visually dominant. This contextual mode is an explicit exception to the single-person cutout rule, not permission to use arbitrary crowded photographs.

## 2. Source image acceptance

### 2A. Approved contextual group-composition exception

A source photograph may intentionally contain multiple teammates when it has exceptional historical, symbolic or season-specific value (for example, the FC Barcelona MSN Big Time campaign in eFootball).

- The final individual card artwork may retain other people from the source photograph; removing every teammate is NOT mandatory in this mode.
- Crop and compose the image so the card's target player is clearly the primary visual subject. Supporting players must reinforce the same moment/story rather than compete with or obscure the target.
- Preserve the iconic group interaction when it is part of the moment (for example, linked-arm celebration or teammates celebrating together).
- Background removal remains preferred where it improves the card artwork, but a contextual photographic background may be retained when it is integral to the composition and the target remains dominant.
- Record the composition mode and primary subject in metadata. Preserve the source reference and group/set relationship.
- Do not fabricate, move, replace or reconstruct people or anatomy. If the target is obscured or the crop cannot establish clear visual priority without synthesis, reject or send for manual review.
- A separate isolated cutout remains available as another artwork treatment, but is not mandatory for every contextual group composition.



- Prefer a photograph containing only the intended player/manager.
- A photograph containing other people may be used only if all other people can be removed cleanly and completely.
- If another person overlaps, occludes or touches the target such that clean separation would require inventing/reconstructing pixels of the target, reject the source.
- Do not retain other players, referees, staff, spectators, photographers, or fragments/shadows of them in the final cutout.
- Keep only the target subject and directly associated equipment (e.g. a ball controlled by that subject) where appropriate.
- Never replace the subject with an AI-generated person or use generative fill to reconstruct anatomy, face, clothing, pose or occluded regions.

## 3. Processing contract

For contextual group composition, QA the crop/composition for target dominance, relevance of supporting people, absence of accidental clutter, and faithful preservation of the source moment. For isolated cutout mode, retain the strict one-person transparent-alpha gates.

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
- compositionMode (isolated_cutout or contextual_group)
- primarySubjectId
- targetSubjectCount and nonTargetPeopleRemaining (required for isolated_cutout; contextual_group may retain supporting people)
- cutoutMethod and cutoutToolVersion
- maskRevision
- cutoutQaPassed (must be true)
- master and cutout SHA-256 checksums

These are validation facts, not self-attested defaults. Missing or contradictory values block approval.

## 6. Scope

This policy applies to Player and Manager card artwork, discovery, downloads, review, rendition generation, catalog resolution and presentation. Search providers may return group photos as candidates. They may become final contextual_group artwork only after crop/composition review confirms clear primary-subject focus and faithful context; raw unreviewed candidates must never be rendered as final card artwork.
