# SESSION 03 — State Transition Assertion Oracle Matrix v0.1

- Date: 2026-12-29
- Status: PROPOSED — LOGICAL ASSERTION ORACLES / NOT EXECUTED
- Owner: Session 03
- Branch: `docs/session-03-referee-specification-draft-20261229`
- Dependencies: Session 02 state/event/clock/replay ownership; Session 04 ruleset identity and effective applicability; Session 05 player identity/availability; Session 07 consumer reconciliation; Session 01 product policy.
- Authority: Simulation remains authoritative. This matrix proposes test oracles only; it does not approve physical schemas, event IDs, state owners, ordering guarantees, clock representation, numeric tolerances or implementation.

## 1. Purpose

Turn the existing state-transition and fixture principles into explicit, reviewable assertions: what may change, what must not change, what evidence justifies the transition, and what a duplicate, stale input or correction must do.

The oracle is evaluated against authoritative before/after state and causal evidence. A numerically or visually plausible final value is insufficient if authority, preconditions, provenance or transition lineage are absent.

## 2. Oracle vocabulary

| Term | Meaning |
|---|---|
| Authoritative state | State snapshot/history exposed by the owner designated in the approved Session 02 contract; until then, a harness reference only |
| Allowed delta | State dimensions explicitly permitted to change for the transition |
| Protected dimensions | State dimensions that must remain unchanged |
| Candidate | Unconfirmed evidence/incident; cannot commit a gameplay mutation |
| Effective transition | One authorized committed change, not merely a request, notification or animation |
| Duplicate | Repeated representation of the same logical cause; distinct offences/actions must not be collapsed |
| Correction | Authorized supersession with preserved original decision and explicit lineage |
| Unknown | Evidence/state unavailable; never silently coerced to false, zero or absence |

A test record must label each expected fact as **known**, **unknown**, **not applicable** or **withheld**. The test harness may inspect World State; runtime agents may inspect only their permitted Agent Knowledge.

## 3. Cross-cutting assertion gates

Every state-changing test applies the following gates where relevant:

1. **Authority:** exactly the owner designated by the approved contract may commit the transition.
2. **Precondition:** all required state and admissible evidence exist before commitment.
3. **Allowed delta:** only declared state dimensions change.
4. **Protected dimensions:** unrelated state does not change as a side effect.
5. **Causality:** transition references the action, evidence, rule decision or lifecycle event that justifies it.
6. **Temporal integrity:** event/reference time is not silently replaced by delivery or processing time.
7. **Idempotency:** duplicate representation of the same cause does not duplicate the effective mutation.
8. **Distinct-cause preservation:** separate offences, actions or incidents remain separate even if close in time.
9. **Provenance:** source, authority, ruleset context and uncertainty remain auditable.
10. **Correction lineage:** supersession preserves original and corrected records and reconciles one current effective state.
11. **Knowledge isolation:** no agent gains harness-only/global evidence through test instrumentation or consumer projections.
12. **Consumer isolation:** Presentation/replay/telemetry cannot originate gameplay state changes.

## 4. State-transition oracle matrix

| Domain / transition | Preconditions and admissible evidence | Allowed delta | Protected dimensions / forbidden mutation | Core oracle and evidence | Related coverage |
|---|---|---|---|---|---|
| Match phase: scheduled/ready → live | Valid match setup, period context and authorized restart lifecycle | Phase/live status and related clock lifecycle as defined by owner contract | Score, sanctions, roster and unrelated incidents unchanged | One valid phase transition linked to authorization and restart evidence | RULE-001/012; CLK/KO; XSYS-011 |
| Live → stoppage | Confirmed stoppage trigger under active ruleset | Live/stoppage status and incident context | Candidate alone cannot stop play; no automatic score/card/restart | Evidence identifies confirmed trigger and legal reference moment | RULE-001/002/005; BAL/FOU; XSYS-002/011 |
| Ball in play → out of play | Complete boundary-crossing evidence under applicable geometry/rules | Ball status and pending restart context | Touching/overlapping boundary or visual cue alone cannot commit out | Boundary evidence and decision provenance; no premature restart | RULE-002/010/011; BAL; XSYS-007 |
| Referee evidence acquisition and reconciliation | RULE-016; REF-POS-001..006 | Authorized observer/technology capability, competition enablement, observation provenance and conflict handling | Referee may use only enabled, authorized channels; occlusion/missing evidence preserves uncertainty; conflicting sources are not silently merged or overwritten | Observer pose/role, channel enablement, source identity/time, evidence quality/validity, conflict set and decision rationale | Session 04 competition options; Session 02 observation/evidence provenance; prototype perception validation |
| Possession/control A → B or loose | Authoritative physical/control criteria; distinguish contact, proximity, intent and control | Controller/team or unresolved/loose state | Pass intent, animation, proximity, AI belief or stale event cannot alone change authoritative control | Before/after control evidence and causal interaction; mutually exclusive committed control outcome per approved model | STATE-02/03; XSYS-001/002/005/006; EVT |
| Goal candidate → confirmed goal | Full goal-line crossing and all required validity checks, including prior offence/restart context | Score and goal record once; match/restart lifecycle as authorized | Candidate, duplicate delivery, invalid restart or presentation cue cannot increment score | Goal decision references evidence/ruleset; score delta exactly corresponds to one effective goal | RULE-003; GOAL; XSYS-007/008/010; EDI-001/007 |
| Goal candidate → disallowed/no goal | Evidence or prior offence invalidates goal under applicable law | Decision status and required restart resolution | No score increment; no deletion of original evidence/candidate history | Explicit rationale and restart lineage; no contradictory current effective goal | RULE-003; GOAL; XSYS-008; EDI-005 |
| Incident candidate → foul/offside confirmed | Required incident evidence, timing, actor and ruleset evaluation; involvement criteria for offside | Confirmed incident, sanction/restart path as applicable | Collision, position alone, or AI suspicion cannot commit offence | Candidate and final decision distinct; unknown evidence stays unknown | RULE-004/005; OFF/FOU; XSYS-002/003 |
| Foul → advantage played/ended | Confirmed offence and applicable advantage evaluation | Advantage lifecycle and later sanction/restart resolution where required | Do not erase offence history or apply duplicate sanctions | Trace links offence, advantage, subsequent play and final resolution | RULE-006; ADV; XSYS-004 |
| Discipline: no sanction → caution/send-off | Confirmed offence, correct identity, disciplinary context and applicable competition rules | Relevant disciplinary record and player availability/status | Duplicate notification cannot duplicate sanction; wrong identity cannot be silently substituted | One effective sanction per offence/decision; identity and ruleset provenance retained | RULE-007; CARD; XSYS-002/010; EDI-001 |
| Restart awarded → pending/setup → authorized/executed | Confirmed incident, correct restart type/team/location, required setup and authorization | Restart lifecycle; live state only after valid execution | Award/request/animation alone cannot resume play; no second effective restart from duplicate | One coherent restart lineage; before/after state proves gate progression | RULE-008..012; FK/TI/CG/KO/PEN; XSYS-009/011 |
| Substitution requested → completed | Eligible request, player exit/entry and timing/competition conditions | Roster/availability/substitution record only on completion | Request or UI change cannot alter active roster; substitution count not double incremented | Request, approval, exit, entry and completion are distinct evidenced stages | RULE-013; SUB; FMR-020 |
| Match live → suspended/resumed | Authorized match/official/competition condition and pending-work policy | Match phase and permitted lifecycle state | Presentation, player input or stale consumer cannot suspend/resume authoritative match | Authority and pending action/review handling explicit; no silent finalization | RULE-001/014; ABN; FMR-029 |
| Suspended → abandoned/result finalized | Authorized abandonment and applicable competition result policy | Abandonment record, then result only when separately authorized | No inferred default score/result; abandonment does not itself imply result | Separate decision and result-finalization lineage | RULE-014; ABN |
| Original referee decision → corrected effective decision | Eligible review category, authorized reviewer, admissible evidence and ruleset/competition option | Superseding decision and reconciled affected state | Do not erase original; no double reversal, duplicate sanction or duplicate restart | Original/corrected IDs or logical links, reason, authority, before/after delta and consumer convergence | RULE-015; VAR; XSYS-007..010/012; EDI-005..012; EVT |
| Authoritative state → consumer projection | Valid authoritative notification/snapshot and consumer contract | Consumer-local projection/cursor only | Consumer cannot mutate simulation; stale projection cannot feed back as truth | Consumer eventually reflects approved authoritative reference; stale/rejected/reconciled states are observable | PRES-01; XSYS-010/012; EDI-003/004/008 |
| Replay/checkpoint → restored projection/state | Declared replay support, compatible inputs/config/ruleset and approved persistence contract | Only state permitted by replay/restore owner contract | No claim of unsupported cross-platform identity; no invented missing event or action | Compare within declared replay scope; report divergence and environment | REP-01; EDI-006/011/012; FMR-024/028 |

## 5. Negative mutation catalogue

The following are explicit failure oracles, not merely documentation warnings:

- **NEG-01 Candidate leakage:** candidate incident changes score, sanction, possession or restart before confirmation.
- **NEG-02 Authority spoofing:** a non-owner or consumer commits a gameplay mutation.
- **NEG-03 Intent-as-outcome:** selected/requested action is recorded as executed without execution evidence.
- **NEG-04 Duplicate effect:** same logical cause changes score, card, possession or restart more than once.
- **NEG-05 Over-deduplication:** two distinct offences/actions are collapsed because they share an actor, time window or broad category.
- **NEG-06 Temporal rewrite:** delayed delivery changes the legal reference moment or makes an agent appear to have known information earlier.
- **NEG-07 Unknown coercion:** missing evidence becomes false, zero, absent or a default player value.
- **NEG-08 Unjustified side effect:** transition changes unrelated match phase, clock, roster, score or disciplinary state.
- **NEG-09 Correction erasure:** original decision/history is deleted or loses provenance after supersession.
- **NEG-10 Double correction:** repeated correction applies the same reversal/restart/sanction removal more than once.
- **NEG-11 Presentation feedback:** visual animation, replay or stale UI state changes authoritative gameplay.
- **NEG-12 Knowledge contamination:** AI receives harness World State, referee-only evidence or another agent's private information without an authorized communication/observation path.

## 6. Required per-transition evidence record

For each transition under test, capture:
- scenario and requirement references; fixture revision;
- initial authoritative state and relevant harness-only World State;
- each participating agent's separate Knowledge view, if applicable;
- transition authority and source contract/version (or mark **UNRESOLVED**);
- precondition result and admissible evidence/provenance;
- allowed delta and protected dimensions;
- causal references and logical temporal context;
- before/after state assertions;
- duplicate/distinct-cause test result, where applicable;
- correction lineage and consumer reconciliation, where applicable;
- build/config/harness identity, verdict, evidence pointers and defect reference.

If the authoritative owner or contract is unresolved, the test may validate only a harness-local logical oracle and must be marked **BLOCKED for cross-system acceptance**.

## 7. Coverage crosswalk

| Oracle area | Existing suites | Additional assertion emphasis |
|---|---|---|
| Match phase, clock, stoppage and restart | RULE-001/002/008..012; CLK/BAL/FK/TI/CG/KO/PEN; XSYS-009/011; EDI/EVT | Allowed delta vs protected dimensions at each phase boundary |
| Possession/control | STATE-02/03; XSYS-001/002/005/006; EVT-001..012 | Distinguish physical contact, control evidence, AI belief and committed controller |
| Goal/score | RULE-003; GOAL; XSYS-007/008/010; EDI-001/005/007 | Candidate rejection, duplicate goal and correction must not double mutate |
| Foul/offside/advantage/discipline | RULE-004..007; OFF/FOU/ADV/CARD; XSYS-002..004 | Distinct incidents, identity, delayed evidence and sanction lineage |
| Substitution/abandonment | RULE-013/014; SUB/ABN; FMR-020/029 | Request vs completion; abandonment vs result finalization |
| VAR/correction | RULE-015; VAR; XSYS-007..010/012; EDI-005..012; EVT | One effective state after correction, preserved history, consumer convergence |
| AI knowledge and action lifecycle | PER/TEAM/INT-AI; ADV-AI/ACT; XSYS-001/005/006 | No global leakage; request vs execution vs physical outcome |
| Referee observation/evidence capability | RULE-016; REF-POS-001..006 | Referee Decision Spec; Match Rules Detailed Acceptance | Explicit channel enablement, authorized observer identity, occlusion, source conflict and uncertainty retention |
| Consumer/replay | PRES/REP; XSYS-010/012; EDI; FMR-024..026 | Consumer-only delta; declared replay scope and explicit divergence |

This crosswalk reuses existing scenarios. It does not claim the suites are independently additive or executed.

## 8. Ownership and unresolved contracts

- **Session 02:** authoritative state owner, mutation API/contract, event identity/causality, clock/reference moments, duplicate handling, replay and snapshot semantics.
- **Session 04:** ruleset identity/version/effective date, competition options, disciplinary/substitution/VAR/abandonment applicability.
- **Session 05:** player identity, availability and approved Player DNA semantics; no new attributes or default values are proposed.
- **Session 07:** consumer cursor, stale-state indication, correction and resynchronization behavior; no gameplay authority.
- **Session 01:** product policy and review/adoption of the Session 03 proposal.

No unresolved contract is filled by an assumed implementation detail.

## 9. Verdict rules

- **NOT RUN:** no executable evidence.
- **BLOCKED:** an owner contract, harness capability or required fixture is unavailable.
- **INCONCLUSIVE:** evidence cannot determine the oracle.
- **FAIL:** an assertion is demonstrably violated.
- **PASS:** every required assertion passes against authoritative evidence for the named build/config and declared support.
- **ACCEPTED:** authorized owner accepts the result and scope.

Current status: all oracles are **DEFINED / PROPOSED / NOT RUN**. A harness-only pass cannot be represented as cross-system acceptance. No CI, runtime, Unreal build, rules certification or production readiness is claimed.

## 10. Review questions

1. Does Session 02 expose a source-backed owner/contract for each state domain and transition?
2. Are allowed deltas and protected dimensions compatible with the authoritative Match State model?
3. Which transitions require atomic multi-domain resolution, and which are explicitly staged?
4. What is the approved distinction between duplicate cause and distinct cause?
5. What consumer reconciliation evidence can Session 07 provide without implying transport guarantees?
6. Which rule-specific preconditions require Session 04 competition configuration?
7. Are player identity/availability assertions compatible with Session 05 semantics?

Until answered with source/version references, these questions remain open.

## 11. Status

**PROPOSED — LOGICAL ASSERTION ORACLES / NOT EXECUTED.** This matrix strengthens testability and negative coverage without changing canonical Project Control or claiming owner approval.


### 7.1 RULE-016 coverage closure

RULE-016 (referee positioning and observation capability) is represented by a dedicated transition/evidence oracle and maps to REF-POS-001..006. The oracle is limited to authorized, competition-enabled observers and technology. It explicitly rejects omniscient harness truth, unapproved visibility thresholds, arbitrary source priority and silent conflict overwrite. This closes the prior omission of RULE-016 from the state-transition oracle matrix; it does not validate the perception model or approve numeric parameters.


### 7.2 Explicit RULE-001..016 mapping

This table expands shorthand ranges into explicit IDs so the coverage can be checked without interpreting range notation.

| Rule ID | State/evidence oracle row | Detailed acceptance source |
|---|---|---|
| RULE-001 | Match phase: scheduled/ready → live; live → stoppage; live → suspended/resumed | Match phase and clock lifecycle scenarios |
| RULE-002 | Live → stoppage; ball in play → out of play | Boundary and stoppage evidence scenarios |
| RULE-003 | Goal candidate → confirmed goal; goal candidate → disallowed/no goal | Goal validity and single-score-effect scenarios |
| RULE-004 | Incident candidate → foul/offside confirmed | Foul/incident evidence scenarios |
| RULE-005 | Incident candidate → foul/offside confirmed | Offside reference moment and involvement/evidence scenarios |
| RULE-006 | Foul → advantage played/ended | Advantage lifecycle scenarios |
| RULE-007 | Discipline: no sanction → caution/send-off | Identity, sanction and disciplinary state scenarios |
| RULE-008 | Restart awarded → pending/setup → authorized/executed | Restart lifecycle and authorization scenarios |
| RULE-009 | Restart awarded → pending/setup → authorized/executed | Free-kick/corner/goal-kick restart setup scenarios, as applicable |
| RULE-010 | Ball in play → out of play; restart lifecycle | Boundary evidence and restart transition scenarios |
| RULE-011 | Ball in play → out of play; restart lifecycle | Ball-out/restart-type and execution scenarios |
| RULE-012 | Match phase and restart lifecycle | Kick-off/period-start and restart authorization scenarios |
| RULE-013 | Substitution requested → completed | Substitution eligibility, exit/entry and completion scenarios |
| RULE-014 | Match live → suspended/resumed; suspended → abandoned/result finalized | Suspension, resumption, abandonment and result-finalization scenarios |
| RULE-015 | Original referee decision → corrected effective decision | VAR/review eligibility, correction and reconciliation scenarios |
| RULE-016 | Referee evidence acquisition and reconciliation | REF-POS-001..006 |

RULE-009..012 are mapped at the shared restart lifecycle level here because the state-transition oracle intentionally avoids encoding competition-specific restart subtypes as separate authoritative state machines. Their detailed subtype conditions remain in the Match Rules acceptance source and require Session 04 applicability review.
