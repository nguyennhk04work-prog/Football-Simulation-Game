# SESSION 03 — Integrated Test Fixture & Evidence Bundle Standard v0.1

- Date: 2026-12-29
- Status: PROPOSED — TEST HARNESS GUIDANCE / NOT EXECUTED
- Owner: Session 03
- Applies to: XSYS-001..012 and related AI, Possession, Referee, Match Rules, Replay and Presentation suites.
- Dependencies: Session 02 physical state/event/clock/replay contracts; Session 04 ruleset identity; Session 05 player semantics; Session 07 consumer contract.

## 1. Purpose and non-goals

Provide a repeatable logical fixture and evidence record so scenarios can be implemented consistently once owning contracts exist. This document does not define a serialized schema, API, event ID, clock representation, ordering guarantee, numeric threshold, engine implementation or authoritative owner.

The test harness may inspect full World State as ground truth. Runtime AI/players may consume only their authorized Agent Knowledge. Keep those views explicitly separate in every fixture.

## 2. Fixture manifest (logical fields only)

Every fixture records the following groups. A harness may map them to its own local representation until Session 02 approves shared contracts.

| Group | Required content |
|---|---|
| Identity | Fixture ID, scenario ID, suite/version, test purpose, author/reviewer, source requirement refs |
| Rules | Competition/ruleset identity, version, effective date, enabled options, source/provenance |
| Environment | Match/period context, controlled initial conditions, relevant field/goal geometry, simulation build/config identity |
| World State | Harness-only authoritative initial snapshot; entities, ball, clock and match state relevant to the scenario |
| Agent Knowledge | Per-player observations, memory, communications, provenance, age/freshness and explicitly unknown facts |
| Actors | Player identities/roles/availability and relevant approved profile/DNA inputs; missing/unknown values explicit |
| Actions | Candidate actions, selected action, request, execution result and physical outcome as separate stages |
| Referee | Evidence set, candidate incident, applicable law/rule evaluation, decision, review/correction and resolution |
| Events | Logical causality/lineage, producer/consumer roles, delivery attempts, duplicates, delays and corrections |
| Expected result | State invariants, permitted outcomes, forbidden outcomes and acceptance oracle |
| Reproducibility | Seed/config/build identity where supported, replay/checkpoint reference and known nondeterministic scope |

A fixture must not silently fill unknown values with zero, false, average or a default profile. Record whether a value is absent, unknown, not applicable or intentionally withheld.

## 3. Standard execution phases

1. **Preflight:** validate fixture completeness, ruleset applicability, build/config identity and required capability flags.
2. **Snapshot:** capture initial authoritative World State and separate per-agent Knowledge snapshots.
3. **Stimulus:** apply the controlled player, ball, clock, communication or referee stimulus.
4. **Observe:** record what each agent could legitimately observe and the provenance/freshness of each item.
5. **Reason:** capture Situation Assessment, prediction/uncertainty, candidate actions and selected decision separately.
6. **Execute:** record action request, acceptance/rejection, execution and resulting physical interaction independently.
7. **Resolve:** capture evidence collection, rule evaluation, referee decision and authoritative state resolution.
8. **Publish/consume:** record logical event lineage and consumer observations/acknowledgements where supported.
9. **Verify:** evaluate invariants and expected/forbidden outcomes against authoritative state, not presentation.
10. **Replay/recovery:** where supported, replay from the declared checkpoint and compare the guarantees actually promised by the platform.

A phase may be inapplicable to a scenario, but the fixture must state why rather than silently omit it.

## 4. Required evidence bundle

| Evidence item | Minimum content | What it proves / does not prove |
|---|---|---|
| Fixture manifest | All groups in §2 and immutable fixture identity | Defines test conditions; does not prove execution |
| Initial/final state captures | Relevant authoritative state and provenance | State transition; not agent awareness |
| Agent Knowledge trace | Observation, memory and communication provenance per actor | Information boundary; not world truth |
| AI decision trace | Assessment, candidate set, selected action and rationale | Decision path; not physical success |
| Action execution trace | Request, result, physical outcome | Execution semantics; not referee ruling |
| Referee trace | Evidence, rule/ruleset, evaluation, decision, resolution | Decision provenance; not implementation correctness alone |
| Event lineage | Logical causal links, duplicate/delay/correction metadata | Event integrity; not physical ordering guarantee unless contract says so |
| Consumer trace | Received/applied/rejected/stale/corrected view | Consumer convergence; not authority |
| Replay evidence | Checkpoint, configuration, run identity and comparison result | Only the declared replay scope; not cross-platform bitwise identity |
| Assertion report | Each assertion, observed value, oracle, result and evidence pointer | Test outcome for that build/config only |
| Environment record | Build/commit, runtime, configuration and test harness version | Reproducibility context; not production certification |

Evidence must be immutable or content-addressed where tooling permits. Redaction must preserve enough provenance to audit the result. A screenshot/video may supplement but cannot replace authoritative state and causal traces.

## 5. Assertion catalogue

- **STATE-01 — Authority:** only the declared authoritative simulation/state owner commits gameplay state.
- **STATE-02 — Conservation/continuity:** no unexplained disappearance, duplication or teleportation of relevant ball/player/control state across a transition.
- **STATE-03 — Possession:** possession/control changes only when the approved control criteria are satisfied; proximity, pass selection or animation alone is insufficient.
- **STATE-04 — Score:** score changes only on a valid committed goal; a candidate or duplicate cannot increment it.
- **STATE-05 — Restart:** at most one effective restart follows a resolved incident; correction supersedes rather than duplicates prior resolution.
- **STATE-06 — Discipline:** sanctions are applied once and only after the required rule decision.
- **STATE-07 — Clock:** legal reference moments and period boundaries use the authoritative clock policy once defined by Session 02.
- **KNOW-01 — Scope:** runtime agent inputs contain only permitted observations, memory and communications.
- **KNOW-02 — Freshness:** stale information is identifiable and cannot be silently treated as current truth.
- **AI-01 — Stage separation:** perception, assessment, decision, request, execution and outcome are distinguishable.
- **REF-01 — Evidence before decision:** referee resolution references the evidence and ruleset that support it.
- **REF-02 — Candidate separation:** candidate incidents do not mutate authoritative state before confirmation.
- **EINT-01 — Idempotency:** repeated delivery does not repeat a committed mutation.
- **EINT-02 — Lineage:** delayed or corrected information preserves causal relation to the original event/decision.
- **PRES-01 — Non-authority:** presentation/replay consumers cannot mutate match outcomes.
- **REP-01 — Declared scope:** replay comparison is evaluated only against the determinism/reproducibility guarantees explicitly supported by the implementation.

## 6. Per-scenario evidence checklist

For XSYS-001..012, attach:
- [ ] Fixture manifest and ruleset provenance.
- [ ] World State initial/final snapshots.
- [ ] Agent Knowledge snapshot for every participating AI actor.
- [ ] AI assessment/candidate/decision/action request trace, where applicable.
- [ ] Action execution and physical outcome trace, where applicable.
- [ ] Possession/control evidence before and after each relevant interaction.
- [ ] Referee evidence/candidate/evaluation/decision/resolution trace, where applicable.
- [ ] Event causality, delivery and correction lineage.
- [ ] Consumer/replay synchronization evidence, where applicable.
- [ ] Assertion-by-assertion result and defect references.
- [ ] Build/config/harness identity and replay limitations.

## 6A. Assertion completeness gate (proposed)

Before an individual assertion can receive PASS or FAIL, its test record must make the decision mechanically or manually reviewable without relying on an unstated assumption. Record one row per assertion, with these fields:

| Field | Required statement |
|---|---|
| Assertion identity | Stable assertion ID or scenario-local key, linked to requirement and scenario |
| Applicability | Applicable / Not Applicable, with reason; do not silently omit a relevant gate |
| Preconditions | Initial state, required capabilities and evidence that must exist before stimulus |
| Stimulus | Controlled input/action/event and the point at which it is applied |
| Authority | Expected state owner/decision authority, or UNRESOLVED if the contract is not approved |
| Oracle | Exact expected fact or invariant, including permitted delta and protected dimensions |
| Observation | Concrete state field, trace, event lineage or consumer observation used to evaluate the oracle |
| Evidence pointer | Fixture/run/build identity plus stable log, trace, snapshot or report reference |
| PASS condition | Positive condition that must all be true for this assertion to pass |
| FAIL condition | Observable contradiction that is sufficient to fail the assertion |
| BLOCKED condition | Missing owner contract, harness capability, ruleset input or required evidence that prevents evaluation |
| INCONCLUSIVE condition | Evidence exists but cannot distinguish PASS from FAIL |
| Dependency/scope | Owner contract/version and any limitation on harness-only versus cross-system acceptance |

Decision rules:

1. **No observable oracle, no PASS.** A statement such as "behaves correctly" or "converges" is insufficient unless the record identifies what is observed and what constitutes convergence.
2. **Expected/forbidden prose is not automatically a verdict.** Convert each material expected and forbidden outcome into explicit PASS/FAIL conditions or identify it as explanatory only.
3. **Evaluate protected state as well as target state.** A correct target value does not pass if a forbidden side effect occurred.
4. **Unknown remains unknown.** Missing evidence is BLOCKED or INCONCLUSIVE according to cause; it is not a passing negative assertion.
5. **Keep verdict scopes separate.** A harness-local oracle may pass while cross-system acceptance remains BLOCKED by an unresolved owner contract.
6. **Do not infer execution.** A completed assertion definition is DESIGN-COMPLETE only; it remains NOT RUN until build/config/run evidence exists.
7. **Scenario verdict is conjunctive.** Scenario PASS requires every applicable mandatory assertion to PASS; any FAIL fails the scenario, while unresolved mandatory assertions prevent PASS.
8. **Suite verdict cannot mask detail.** Report per-assertion and per-scenario verdicts before any aggregate result.

This gate is a documentation quality rule proposed for Session 03 review. It does not impose a physical test schema, API, event identifier, clock format, numeric tolerance or project-wide test framework.

## 7. Result vocabulary

- **NOT RUN:** no execution evidence.
- **BLOCKED:** required contract, harness capability or fixture dependency unavailable.
- **INCONCLUSIVE:** evidence exists but cannot decide the assertion.
- **FAIL:** one or more required assertions demonstrably violated.
- **PASS:** all required assertions pass with traceable evidence under the named build/config and declared guarantee.
- **ACCEPTED:** authorized owner accepts the result for the stated scope.

A suite-level PASS must not hide an individual failed or blocked scenario. A PASS does not imply production readiness, cross-platform determinism or owner acceptance.

## 8. Ownership handoff

- Session 02: map logical fixture groups to approved state/event/clock/replay contracts.
- Session 04: define ruleset fixture identity, version, effective date and competition options.
- Session 05: define player identity/availability and approved DNA input/missingness semantics.
- Session 07: define consumer correction, stale-state and replay synchronization evidence.
- Session 01: decide whether this standard is adopted into shared Project Control.

**Status: PROPOSED — TEMPLATE ONLY; NO TEST EXECUTED.**
