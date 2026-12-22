# DOC-059 — Owner Decision Pack: ATTR_TECH_02 vs ATTR_BALL_01

- **Document ID:** DOC-059
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** OWNER DECISION RECORDED — OPTION C APPROVED
- **Parent:** DOC-016, DOC-054, DOC-057, DOC-058
- **Decision scope:** Construct ownership and measurement separation only. No source change is applied by this pack.

## 1. Decision required

The authoritative AUD-002 V2.1 source definitions overlap materially:

- **ATTR_TECH_02 — Chạm bước một:** direction and force control of the first contact after receiving the ball, placing it in a useful region for the next action.
- **ATTR_BALL_01 — Chất lượng tiếp xúc bóng đầu tiên:** controlled first contact after receiving the ball, producing a favorable post-contact state; the source explicitly references error from a target state and ability to continue the next action.
- **ATTR_BALL_02 — Hướng đỡ bóng:** intentional exit direction/usefulness, which is already adjacent to both constructs.

DOC-057's proposed division ("BALL_01 = contact cleanliness; TECH_02 = controllable outcome") is not authorized by the current definitions. It is therefore suspended as a candidate distinction pending this decision.

## 2. Options

### Option A — Keep both as separate abilities, but approve a strict construct split

Potential split for domain review:
- TECH_02 owns the receiving action's first-touch execution toward a useful next-action region (direction/force/ball-state control), under defined receiving tasks.
- BALL_01 would need an explicitly approved narrower definition limited to contact-mechanics quality (e.g. contact-point/impact-state consistency) independent of target selection and next-action usefulness.
- BALL_02 continues to own intentional exit-direction choice/usefulness.

**Consequences:** preserves both attribute IDs and may retain richer gameplay differentiation, but requires explicit source-definition revision, discriminant tests and proof that BALL_01 adds incremental information beyond TECH_02/BALL_02. Separate scoring remains locked until evidence supports it.

### Option B — Treat one as a non-scoring measurement descriptor, not a second ability

Potential direction:
- Keep TECH_02 as the primary ability construct for first-touch execution.
- Retain BALL_01 ID/history for traceability, but reclassify its content as a raw event/measurement descriptor or supporting telemetry rather than an independent ability score.
- Preserve BALL_02 for intentional directional usefulness.

**Consequences:** reduces double-counting and simplifies scoring, but changes BALL_01's role/data class/storage/consumer assumptions. Requires formal owner approval and downstream workbook/schema impact analysis. No deletion or silent ID reuse.

### Option C — Defer the distinction; keep both source rows unchanged and disable independent scoring

- Preserve both source definitions and IDs exactly as they are.
- Record both as unresolved/overlapping candidates.
- Telemetry may be collected for research, but do not create separate normalized scores, OVR contributions or independent gameplay modifiers.
- Revisit after controlled tests and ablation identify whether a stable discriminant split exists.

**Consequences:** safest and fully reversible; delays separate gameplay effects and leaves the overlap explicitly unresolved rather than inventing a distinction.

## 3. Recommendation

**Recommend Option C as the interim governance choice.** It preserves the approved source baseline and avoids manufacturing discriminant validity. It does not prevent telemetry collection or controlled research. A later decision can adopt A or B after evidence and a change proposal.

This recommendation is not an applied decision. The project owner must select an option.

## 4. Invariants for every option

- Do not change IDs, names, taxonomy, data classes, source definitions or workbook content until the selected option is explicitly approved.
- No formal measure IDs or separate validator/scoring contracts that imply distinct constructs before resolution.
- No 0–99 anchors, OVR/G10 contribution or runtime binding.
- Keep raw event observations, inferred intent, action outcome and normalized ability estimates separate.
- Do not use a future goal/save/turnover as ground truth for the actor's hidden intent.
- Any eventual split must pass pairwise discriminant tests and incremental-validity/ablation review.

## 5. Exact owner response

Select one:
- **A** — Keep both as distinct abilities, subject to a formal source-definition change proposal.
- **B** — Make BALL_01 a non-scoring descriptor/supporting telemetry; TECH_02 remains the primary first-touch ability.
- **C** — Preserve both unchanged and disable separate scoring pending evidence (**recommended interim option**).

No workbook or source changes will be made until the owner decision is recorded.


## 6. Owner decision record

- **Selected option:** C — Preserve both source definitions and IDs unchanged; defer construct separation and disable independent scoring pending evidence.
- **Approval source:** Explicit project-owner response in the project conversation: "C. Duyệt. Tiếp tục."
- **Approval date:** 2026-12-22.
- **Governance effect:** This decision authorizes an interim hold only. It does not approve a permanent merge, split, deletion, reclassification, source-definition rewrite, formal measure ID, validator, normalized score, OVR/G10 contribution or runtime binding.
- **Required future evidence:** controlled matched-reception tests, discriminant validity, incremental validity/ablation against TECH_02/BALL_02 and a reviewed construct map.
- **Reopen condition:** only through a new documented proposal supported by evidence and explicit owner approval.
