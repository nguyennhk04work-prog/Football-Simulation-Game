# DOC-068 — AUD-002 W1 Implementation Gap Audit

- **Document ID:** DOC-068
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** ENGINEERING GAP AUDIT — REVIEW REQUIRED; NOT A PRODUCTION APPROVAL
- **Parents:** DOC-061 v0.2.0, DOC-062 v0.2.0, DOC-063 v0.4.0, DOC-064 v0.1.0, DOC-067
- **Scope:** Compare the current W1 JSON Schema and semantic validator against the normative field contracts and integrity rules in DOC-063 v0.4.0.

## 1. Executive result

The current W1 implementation is a useful structural-validation candidate, but it does not yet enforce every normative requirement in DOC-063. Passing the three PHY_03 synthetic fixtures proves only that this narrow fixture slice passes the implemented checks. It does not establish full DOC-063 conformance, production provenance, measurement validity, or football-domain correctness.

This audit separates:
- **Implemented:** checked by the current schema/semantic validator and covered by tests.
- **Partial:** some structural checks exist, but the full contract is not enforced.
- **Not implemented:** the contract requires additional rules, evidence, or an approved domain definition.

## 2. Findings

| ID | DOC-063 requirement | Current implementation | Status | Priority |
|---|---|---|---|---|
| GAP-01 | Event and observation timestamps are ISO-8601 UTC | Earlier semantic checks accepted naive/local-offset timestamps. Updated to require explicit UTC; four negative tests added. | UTC FIX + CHRONOLOGY GUARDS APPLIED; CI PASS — RUNS 51004992650 AND 51005254533 | P1 |
| GAP-02 | Assertions declare evidence/adjudication references when domain labels depend on adjudication | Schema now restricts comparison modes and supports evidence/adjudication refs; semantic validator checks assertion IDs and resolves supplied refs. It does not yet infer which domain-dependent assertions must carry evidence, nor validate semantic target paths. | PARTIAL / GAP | P1 |
| GAP-03 | Actor-visible cognitive/perceptual annotations carry visibility evidence and exclude future/omniscient information | Annotation schema requires a generic evidence window, but not a visibility basis, actor-view/occlusion evidence, or adjudication provenance; semantic validator checks references only. | GAP | P1 |
| GAP-04 | Event and annotation evidence windows preserve valid temporal order and causal meaning | Parent-event chronology, parent-graph acyclicity, and annotation evidence-window chronology are now enforced; equal timestamps remain allowed for declared precision/tie cases. | IMPLEMENTED FOR STRUCTURAL ORDER; DOMAIN CAUSALITY STILL REQUIRES REVIEW | P1 |
| GAP-05 | Endpoint-specific states and denominator membership remain consistent | In addition to censoring and eligibility scope checks, endpoint-linked raw observations must now carry the same assessment_state as the endpoint assessment. Other endpoint-state/membership combinations and denominator-definition provenance are not comprehensively checked. | PARTIAL | P1 |
| GAP-06 | Raw observations remain distinct from annotations and derived values | Basic observation references, units and dictionary refs are checked; the implementation does not fully enforce vector coordinate metadata, value-set semantics, derived-value lineage, or prohibition of score-like fields. | PARTIAL | P1 |
| GAP-07 | RATE_OUTCOME denominators declare an approved estimand, numerator and outcome taxonomy | JSON Schema requires reference strings for these fields, but semantic validation does not verify that referenced definitions exist, are approved, or are mutually consistent. | PARTIAL | P1 |
| GAP-08 | Shared TECH_02/BALL_01 first-touch data reuses one reception/event/opportunity and prohibits independent ability-score outputs | The general validator does not yet enforce the attribute-specific DEC-027 invariant. The current PHY_03 slice does not exercise this case. | NOT TESTED | P1 |
| GAP-09 | Source registry and definition versions are exact and traceable | Source fields are structurally required; unavailable sources require a reason. No independent source registry/workbook lookup or provenance verification is performed. | PARTIAL | P1 |
| GAP-10 | Controlled vocabulary and measurement dictionary versions are exact | Fixture-declared references are matched against declared reference lists. The validator does not independently resolve the referenced external definitions or verify their approval status. | PARTIAL | P2 |

## 3. Safe corrections completed

The semantic validator now rejects event and observation timestamps that:
- omit timezone information; or
- specify a non-zero UTC offset.

The implementation accepts explicit UTC timestamps (for example, a trailing `Z` or a zero UTC offset). Four negative tests cover naive and non-UTC-offset timestamps for both event and observation records.

This correction enforces the UTC requirement without introducing any football-domain assumption or changing measurement thresholds. A subsequent additive correction also checks that parent events do not occur after their children, parent-event graphs are acyclic, and annotation evidence windows are chronological. Three additional negative tests cover those cases. A further assertion-contract change restricts comparison modes to DOC-063's four declared values, supports optional evidence/adjudication references, checks assertion-ID uniqueness, and resolves supplied evidence references. Three additional negative tests cover invalid modes, dangling evidence, and duplicate assertion IDs; GitHub Actions run #40 (51006400931) passed. A further endpoint consistency guard requires an endpoint-linked raw observation to carry the same assessment_state as the endpoint assessment; one negative test covers the mismatch. GitHub Actions run #42 (51006545488) passed all nine main steps, including W0, registry, W1 schema/semantic tests and all three PHY_03 CLI fixtures.

## 4. Recommended next implementation sequence

1. **Maintain CI regression coverage.** Runs #37, #40 and #42 confirm UTC/chronology, assertion and endpoint-state guards; preserve these tests as W1 changes continue.
2. **Complete generic assertion contracts.** Define evidence-required assertion classes and validate semantic target paths; current changes cover allowed modes, unique IDs, and resolution of supplied evidence/adjudication refs.
3. **Strengthen temporal integrity.** Check annotation evidence-window ordering, event parent chronology, and cycles. Do not invent ordering for simultaneous events; use declared timestamp precision and an explicit tie policy.
4. **Strengthen endpoint/denominator consistency.** Endpoint-linked raw observations now must match the endpoint assessment state. Add further state-to-membership rules only where DOC-063 explicitly defines them; keep endpoint-specific assessment independent from the opportunity-level summary state.
5. **Add attribute-specific validators.** Implement DEC-027 checks for the shared first-touch track and evidence/visibility checks for cognition only after mapping exact DOC-061/062 fields.
6. **Verify external provenance.** Resolve source, vocabulary, dictionary and protocol references against authoritative project records before claiming source traceability.
7. **Expand fixture coverage only from adjudicated protocol evidence.** Do not fabricate ground truth to increase the fixture count.

## 5. Review boundary and support needed

No user coding or technical review is required. The project owner’s contribution is limited to football-domain decisions when a concrete scenario is presented—for example, whether a defender genuinely had a viable chance to challenge, whether a goalkeeper could reasonably catch a ball, or whether a player had a real choice of movement. Technical translation, test design, implementation, CI and documentation remain engineering responsibilities.

Where domain truth is not independently known, the fixture must remain UNRESOLVED or be quarantined. The validator must not manufacture a football judgment.

## 6. Non-claims

This audit does not approve:
- the W1 contract for production use;
- all 67 DOC-062 scenario rows or all 14 protocol groups;
- empirical measurement validity, reliability, or construct validity;
- source workbook V2.2 provenance beyond what is explicitly verified;
- scoring, normalization, OVR/G10, database migrations, telemetry ingestion, or gameplay runtime integration.

DOC-063 v0.4.0 remains the candidate contract requiring domain and measurement-owner approval. DOC-067 remains the implementation/CI record for the initial W1 slice.
