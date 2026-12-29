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
| Offside candidate → confirmed/not offside | Reference moment, player position, active involvement and applicable law evidence | Offside decision and resulting stoppage/restart only when confirmed | Static position alone or later involvement cannot rewrite the reference moment; AI suspicion cannot commit offence | Preserve reference moment, involvement evidence, source timing and decision rationale; unknown stays unknown | RULE-004; OFF-001..009; XSYS-003 |\n| Foul candidate → confirmed/not foul | Contact/behavior evidence, actor identity, context and applicable law | Foul decision, sanction and restart path as applicable | Collision alone, player appeal or AI suspicion cannot commit offence | Candidate and final decision distinct; evidence and classification rationale retained | RULE-005; FOU-001..012; XSYS-002/004 |
| Foul → advantage played/ended | Confirmed offence and applicable advantage evaluation | Advantage lifecycle and later sanction/restart resolution where required | Do not erase offence history or apply duplicate sanctions | Trace links offence, advantage, subsequent play and final resolution | RULE-006; ADV; XSYS-004 |
| Discipline: no sanction → caution/send-off | Confirmed offence, correct identity, disciplinary context and applicable competition rules | Relevant disciplinary record and player availability/status | Duplicate notification cannot duplicate sanction; wrong identity cannot be silently substituted | One effective sanction per offence/decision; identity and ruleset provenance retained | RULE-007; CARD; XSYS-002/010; EDI-001 |
| Penalty incident → awarded/not awarded → execution/outcome | Offence location, penalty-area boundary, eligible offence and applicable restart/disciplinary context | Penalty decision and resulting restart/shot outcome only through authorized lifecycle | Incident candidate or proximity alone cannot award penalty; encroachment/keeper conditions cannot be silently ignored | Evidence, offence identity/location, decision, retake/restart and outcome lineage remain linked | RULE-008; PEN-001..012; XSYS-009 |\n| Restart awarded → pending/setup → authorized/executed | Confirmed incident, correct restart type/team/location, required setup and authorization | Restart lifecycle; live state only after valid execution | Award/request/animation alone cannot resume play; no second effective restart from duplicate | One coherent restart lineage; before/after state proves gate progression | RULE-008..012; FK/TI/CG/KO/PEN; XSYS-009/011 |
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

This table expands shorthand ranges into explicit IDs and uses the authoritative rule-group mapping in the Referee Decision Specification.

| Rule ID | Rule group | State/evidence oracle row | Detailed acceptance source |
|---|---|---|---|
| RULE-001 | Match Clock | Match phase, period/clock lifecycle, live/stoppage/suspension boundaries | CLK-001..006; phase and clock transition evidence |
| RULE-002 | Ball In/Out | Ball in play → out of play; restart eligibility | BAL-001..006; whole-ball boundary evidence |
| RULE-003 | Goal | Goal candidate → confirmed/disallowed; single score effect | GOAL-001..010; validity and score integrity |
| RULE-004 | Offside | Offside candidate → confirmed/not offside | OFF-001..009; reference moment and involvement |
| RULE-005 | Fouls | Foul candidate → confirmed/not foul | FOU-001..012; evidence and classification |
| RULE-006 | Advantage | Foul → advantage played/ended and offence materialization | ADV-001..006; advantage lifecycle |
| RULE-007 | Cards | Discipline: no sanction → caution/send-off | CARD-001..008; identity and disciplinary state |
| RULE-008 | Penalty | Penalty incident → awarded/not awarded → execution/outcome | PEN-001..012; location, infringement and outcome |
| RULE-009 | Free Kick | Restart awarded → pending/setup → authorized/executed (free kick subtype) | FK-001..006; type, location and execution |
| RULE-010 | Throw-in | Restart awarded → pending/setup → authorized/executed (throw-in subtype) | TI-001..006; team, position and execution |
| RULE-011 | Corner/Goal Kick | Restart awarded → pending/setup → authorized/executed (corner/goal-kick subtype) | CG-001..008; last touch and entitlement |
| RULE-012 | Kick-off | Match/period start and restart authorization | KO-001..005; kick-off lifecycle |
| RULE-013 | Substitution | Substitution requested → approved/exit/entry/completed | SUB-001..009; eligibility, procedure and limits |
| RULE-014 | Abandonment | Live → suspended/resumed; suspended → abandoned/result finalized | ABN-001..006; suspension, abandonment and result |
| RULE-015 | VAR | Original referee decision → corrected effective decision | VAR-001..013; eligibility, correction and replay |
| RULE-016 | Referee Positioning | Referee evidence acquisition and reconciliation | REF-POS-001..006; observation and evidence access |

RULE-009..012 share the generic restart state lifecycle in §4, but their subtype-specific eligibility and execution oracles remain separate as mapped above. This preserves a single lifecycle model without collapsing distinct legal restart conditions.


### 7.3 Detailed-suite scope and complete RULE-001..016 coverage boundary

The 75-case IFAB crosswalk is the expanded **supplemental Match Rules suite**, not the entire Session 03 referee/rules inventory. It covers the detailed families CLK-001..006, BAL-001..006, CARD-001..008, FK-001..006, TI-001..006, CG-001..008, KO-001..005, SUB-001..009, ABN-001..006, REF-POS-001..006, ADV-001..006 and VAR-011..013. The core Referee Decision Specification separately owns GOAL-001..010, OFF-001..009, FOU-001..012, PEN-001..012 and VAR-001..010. The LAW26-27-001..019 source-amendment assertions are a third, supplemental layer and are not part of either scenario count unless explicitly cross-referenced.

Static reconciliation on the current draft branch found 75/75 unique detailed-suite IDs, 75/75 matching rows in S03-DOC-019, exactly one primary RULE mapping per row, and no missing/orphan IDs. The complete rule-group table in §7.2 contains RULE-001..016 (16/16); the fact that the 75-row detailed supplement does not itself contain dedicated GOAL/OFF/FOU/PEN families is therefore a scope split, not a coverage omission. RULE-015 is intentionally split between core VAR-001..010 and detailed supplement VAR-011..013. RULE-009..012 retain distinct subtype oracles while sharing the generic restart lifecycle.

This is static documentation reconciliation only. It does not prove legal correctness, implementation, execution, CI, runtime behavior or owner acceptance; all linked suites remain PROPOSED / NOT RUN.
