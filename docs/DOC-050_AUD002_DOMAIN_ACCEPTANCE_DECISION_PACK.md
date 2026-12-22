# DOC-050 — AUD-002 Domain Acceptance Decision Pack

- **Document ID:** DOC-050
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DECISION PACK — AWAITING PROJECT OWNER REVIEW
- **Basis:** AUD-002 V2.1; DOC-035..049; workbook cross-sheet audit in DOC-049.
- **Purpose:** Convert the 14-cluster documentary review and final consistency findings into a small set of explicit project-owner decisions. No decision is assumed approved by publication of this pack.

## 1. What is complete — and what is not

Complete at draft/documentary level:
- 14/14 overlap-cluster reviews have candidate boundary documents (DOC-036..049).
- 88/88 source IDs align across dictionary, mapping and subsystem trace.
- 88/88 mapping storage layers align with trace data layers; 88/88 value directions align with the measurement matrix.
- OVR remains excluded by default for all 88; runtime binding remains unauthorized for all 88.

Not complete:
- 0/88 attributes have empirical validation.
- 53/88 measurement rows still use generic/underspecified measurement templates.
- 6/88 have pilot validator coverage; 82/88 do not.
- No production DDL/database integration or gameplay ablation has been verified.
- G02–G09 are not passed.

## 2. Decisions requested

### D-01 — Definition authority and versioning

**Recommended default**
1. Sheet 04 / Attribute Dictionary owns stable attribute ID and canonical display name.
2. Approved, versioned operational definition owns construct meaning and near-neighbor boundary.
3. Approved measurement contract owns observable, event window, unit, opportunity denominator, context controls, missingness and validator.
4. Sheet 37 / subsystem trace owns consumer/access contract only; it cannot redefine the attribute or authorize runtime binding.

**Decision:** Approve this authority hierarchy, or return it for revision.

### D-02 — Status of OVL-001..014 candidate boundaries

**Recommended default**
- Accept DOC-036..049 as candidate domain boundaries for continued measurement design.
- Do not merge, split or rename attributes based on the documentary review alone.
- Keep open questions and composite ablation requirements visible.
- Any proposed structural change must receive its own evidence-backed change request.

**Decision:** Accept as candidate boundaries, return selected clusters for revision, or commission a merge/split study.

### D-03 — Special data-class safeguards

**Recommended default**
- Preserve the current 88 data classes and storage layers.
- Keep the two composite attributes disabled pending ablation.
- Keep the foot-profiled attribute action/foot-scoped only.
- Keep descriptive data out of ability scoring.
- Keep profile parameters separate from current runtime state.
- Keep injury risk separate from ability and require horizon/exposure/model version.
- Keep state response parameter separate from the current state value/output.

**Decision:** Confirm these safeguards or identify a specific exception with rationale.

### D-04 — Validator coverage plan

**Recommended default**
- First establish an attribute → measurement contract → scenario fixture → validator → evidence artifact trace for every attribute.
- Prioritize validators by gameplay criticality, measurement readiness, overlap/double-count risk and ability to generate ground truth in the prototype.
- Do not invent scores for unvalidated attributes; preserve UNKNOWN/MISSING semantics.
- Treat the six existing pilot validators as initial coverage only, not acceptance.

**Decision:** Approve this prioritization rule. The exact first-wave attribute list will be proposed after a coverage inventory, not guessed in advance.

### D-05 — Measurement and cohort strategy

**Recommended default**
- Replace generic measurement rows with attribute-specific contracts before collecting calibration data.
- Use licensed, provenance-tracked telemetry/tracking or controlled prototype ground truth.
- Determine sample sizes through power analysis for the intended reliability/validity question; prototype repeat counts are not research sample-size approval.
- Require uncertainty, opportunity denominators, role/context controls, holdouts and subgroup checks.
- Do not assign 0–99 anchors before cohort and reliability evidence exist.

**Decision:** Approve this sequence and evidence standard.

### D-06 — OVR/G10 and runtime binding gates

**Recommended default**
- Keep OVR/G10 locked.
- Keep all 88 runtime bindings disabled.
- Require measurement, calibration, discriminant/ablation, subsystem safety and rollback evidence plus explicit approval before any activation.

**Decision:** Confirm the lock remains in force.

## 3. Suggested approval response

A concise approval can say:
- “Duyệt toàn bộ các phương án mặc định D-01 đến D-06.”
- Or identify only the decision IDs to change and the desired alternative.

Approval of this decision pack authorizes governance direction and planning only. It does not pass any empirical, schema, calibration, fairness, ablation or gameplay acceptance gate.

## 4. Work after approval

1. Freeze the definition-authority/versioning rule and record it in the project decision log.
2. Mark the 14 boundary reviews with explicit acceptance/revision status; retain all unresolved questions.
3. Build a validator coverage inventory for 88 attributes, including the six pilot validators and 82 uncovered attributes.
4. Prioritize the first validator wave and write attribute-specific measurement contracts for that wave.
5. Keep OVR/G10 and runtime binding locked until their evidence gates pass.

## 5. Explicit non-decisions

This pack does not change any attribute ID, name, definition, data class, storage layer, measure ID, unit, threshold, 0–99 anchor, schema implementation, OVR weight or runtime binding. It does not claim empirical validation or prototype readiness.
