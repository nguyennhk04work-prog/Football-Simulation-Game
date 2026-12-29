# DOC-106 — Artwork Discovery Quality and Human Review V3

- **Version:** 1.0.0
- **Status:** IMPLEMENTED CANDIDATE — CI RUN #51540413795 SUCCESS, 52/52 TESTS PASS; REAL-PHOTO BENCHMARK PENDING
- **Depends on:** DOC-095, DOC-101, DOC-102, DOC-103, DOC-105.

## Purpose

Improve candidate triage without pretending metadata can verify player identity or a historical moment. DOC-095 remains authoritative: correct player and moment first; iconic moment second; strongest authentic pose third; general visual quality fourth.

## Discovery query expansion

The ranking helper emits four query variants per target: match action/full body, celebration/stadium, iconic photograph, and team moment. This supports isolated cutouts and contextual group imagery, including iconic multi-player compositions.

## Ranking contract

- Hard-reject explicit portrait/headshot/profile-photo terms, clearly non-photographic/avatar terms, and images below minimum dimensions.
- Soft-score text match for player and moment, pixel resolution, aspect ratio, action/full-body/context keywords, pose keywords, and lighting keywords.
- Portrait-like aspect ratios receive a penalty; aspect ratio alone is not proof of a portrait.
- Scores are triage only. No automated identity, event, pose, authenticity, or historical-moment verification.
- Every result remains candidate. Human review is mandatory before approval.

## Contact-sheet review

The contact-sheet utility creates a local visual contact sheet and JSON manifest from inbox metadata. It records source page URLs and candidate scores. It never changes metadata status or review flags.

## Composition policy

- isolated_cutout: one selected subject, manually reviewed mask, transparent alpha.
- contextual_group: retain relevant teammates and photographic context; crop and focal framing must keep the target player visually dominant.
- A team photograph is not rejected merely because supporting players remain.
- Never use generative synthesis to fabricate, move, replace, or reconstruct people or anatomy.

## Benchmark boundary

Unit tests validate deterministic scoring and contact-sheet behavior only. They do not establish image quality, player identity, moment correctness, or segmentation quality on real photographs. A real-photo benchmark must use a human-labelled sample set and measure false accepts, false rejects, mask edge defects, and review time before any quality claim.
