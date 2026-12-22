# DOC-035 — AUD-002 Cross-Attribute Overlap and Construct Boundary Review

- **Document ID:** DOC-035
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO COMPONENT APPROVAL
- **Basis:** Workbook V2.1 sheet 27, attribute dictionary sheet 04, candidate briefs DOC-020..DOC-033.
- **Purpose:** Identify likely construct overlap before any component IDs or scoring formulas are created.

## 1. Review rule

A shared telemetry field or scenario does not prove that two attributes are the same construct. Conversely, assigning separate attribute names does not prove they are empirically distinct. Each proposed pair must be tested for:
1. different operational definitions and event boundaries;
2. incremental information after controlling for shared context;
3. discriminant validity and reliability;
4. ablation impact on downstream gameplay/ratings;
5. opportunity/exposure fairness across roles and positions.

The overlap levels below are risk flags for review, not statistical findings.

## 2. High-priority overlap clusters

| Cluster | Attributes | Overlap risk | Candidate boundary to test | Required review |
|---|---|---|---|---|
| First touch and close control | ATTR_TECH_01, ATTR_TECH_02, ATTR_TECH_03, ATTR_BALL_01, ATTR_BALL_02, ATTR_BALL_04 | HIGH | First-contact action quality vs sustained close-control stability vs general possession retention | Define separate event windows: initial contact, post-contact stabilization, subsequent controlled touches. Avoid counting the same touch outcome in multiple attributes without an explicit multi-label model. |
| Dribbling, shielding and pressure escape | ATTR_TECH_04, ATTR_TECH_05, ATTR_BALL_03, ATTR_ATTACK_06 | HIGH | Ball-carrier movement past opponent vs body-position protection vs escape-option creation under pressure | Fix whether success is opponent bypass, possession retention, or creation of a viable next action. Separate technical execution from tactical choice. |
| Passing execution and passing perception | ATTR_TECH_06, ATTR_TECH_07, ATTR_TECH_08, ATTR_TECH_09, ATTR_TECH_10 | HIGH | Ball-delivery execution by pass class vs selecting/recognizing a viable passing lane | Freeze target/lane for execution tests; evaluate vision/selection in scenarios with multiple available options and control execution skill. |
| Shooting outcome and shot mechanics | ATTR_TECH_11, ATTR_TECH_12, ATTR_TECH_13, ATTR_TECH_14, ATTR_TECH_15, ATTR_TECH_16 | HIGH | General finishing vs distance-specific shot execution vs ball velocity, spin, aerial contact and volley technique | Separate shot selection, target accuracy, ball speed/spin, contact technique and conversion outcome. Goals alone are noisy and strongly context-dependent. |
| Acceleration and movement agility | ATTR_PHY_01, ATTR_PHY_03, ATTR_MOVE_03, ATTR_MOVE_04, ATTR_MOVE_01 | HIGH | Linear acceleration vs reactive/planned direction change vs turn geometry vs first-step movement | Standardize start cue and movement path; measure reaction latency separately from movement time. Do not use one sprint/change-of-direction score for all constructs. |
| Strength, power and jumping | ATTR_PHY_05, ATTR_PHY_06, ATTR_PHY_08 | HIGH | Maximal force capacity vs jump outcome vs rate/peak of force production | Use distinct tasks and outputs; do not combine N, W, W/kg and jump height into one raw component without a validated model. |
| Endurance, fatigue and recovery | ATTR_PHY_07, ATTR_PHY_11, ATTR_MOVE_06, ATTR_COND_02 | HIGH | Sustained workload capacity vs performance decrement under repeated load vs recovery kinetics vs movement economy | Define workload and rest schedule; distinguish output maintenance from recovery time and energy cost. A single repeated-sprint test cannot automatically represent all four. |
| Defensive anticipation and action | ATTR_DEF_01, ATTR_DEF_02, ATTR_DEF_03, ATTR_DEF_07, ATTR_DEF_08, ATTR_DEF_09, ATTR_MENTAL_02, ATTR_MENTAL_05, ATTR_MENTAL_06 | HIGH | Cue detection/interpretation vs positioning choice vs lane interception vs marking execution vs tackle timing | Separate perception, decision, positioning and motor execution by freezing downstream stages in controlled scenarios. |
| Tackling and ball-winning | ATTR_DEF_04, ATTR_DEF_05, ATTR_DEF_09 | MEDIUM-HIGH | Sliding tackle technique vs standing tackle technique vs timing/decision to challenge | Use separate legal-contact task classes; report foul/miss cost and opportunity denominator. |
| Goalkeeper high-ball control | ATTR_GK_03, ATTR_GK_07, ATTR_GK_08, ATTR_GK_10 | HIGH | Catching technique vs claim/command decision vs punching execution vs coming-off-line decision | Stratify catchable, punchable and non-intervenable balls; separate choice from execution and avoid penalizing correct non-claim decisions. |
| Goalkeeper response and shot stopping | ATTR_GK_01, ATTR_GK_02, ATTR_GK_05, ATTR_GK_06 | MEDIUM-HIGH | Post-stimulus response vs dive reach/execution vs trajectory anticipation vs 1v1 decision/action | Separate pre-release information from post-release reaction; freeze shot trajectory or starting position as appropriate. |
| Cognitive constructs | ATTR_MENTAL_02, ATTR_MENTAL_03, ATTR_MENTAL_05, ATTR_MENTAL_06, ATTR_MENTAL_07, ATTR_MENTAL_08, ATTR_MENTAL_10 | HIGH | Judgement, decision, awareness, spatial awareness, tactical thought, risk assessment and adaptation | Establish mutually exclusive task definitions and test discriminant validity. Do not infer these constructs from one generic success rate. |
| Attacking space and movement | ATTR_ATTACK_01, ATTR_ATTACK_02, ATTR_ATTACK_03, ATTR_ATTACK_04, ATTR_ATTACK_05 | MEDIUM-HIGH | Static/phase positioning vs off-ball movement vs box movement vs run timing vs exploitation of space | Define state/event boundaries and tactical objective; use counterfactual or matched scenarios to separate movement quality from teammate/pass availability. |
| Weak-foot proficiency | ATTR_TECH_19, ATTR_BALL_05 | MEDIUM-HIGH | General execution asymmetry across actions vs first-touch/contact proficiency using non-dominant foot | Define foot-specific opportunity and task coverage; avoid treating one weak-foot action family as global weak-foot ability. |

## 3. Cross-cutting safeguards

- **Opportunity denominator:** Report attempts only where the action was available and appropriate; distinguish no opportunity from failure.
- **Role exposure:** Position, tactical role, team style, match state and opponent behavior can change opportunity frequency.
- **Action attribution:** Separate player-controlled action from teammate quality, pass quality, animation selection, AI assistance and random variation.
- **Temporal leakage:** Do not use post-action outcomes to define pre-action perception/decision labels.
- **Shared telemetry:** A tracking coordinate can support multiple constructs, but each construct needs its own event definition and validity evidence.
- **Composites:** Composite candidates require pre-registered rationale, component correlation checks, ablation and stability analysis.
- **Descriptive fields:** ATTR_MOVE_05 remains descriptive; do not force higher/lower-is-better.
- **Special classes:** ATTR_COND_03 remains a governed risk profile; ATTR_COND_04 a timestamped state; ATTR_COND_05 a state-response parameter; ATTR_GK_07 remains composite-pending-ablation.

## 4. Proposed review disposition (not approval)

For each cluster, domain reviewers should classify each proposed component as:
- **KEEP DISTINCT** — distinct operational construct and incremental validity expected;
- **MERGE CANDIDATE** — likely duplicate, pending evidence and explicit owner approval;
- **CONDITIONAL** — valid only for a named role/task/phase;
- **DESCRIPTIVE ONLY** — preserve raw profile; no scalar ability direction;
- **DEFER** — insufficient definition or evidence.

No merge or removal is authorized by this document.

## 5. Questions requiring domain review

1. Should first touch, ball control and close control remain separate by event window, or should one be a parent construct with child measures?
2. Should passing vision be evaluated only in option-selection scenarios, with execution measured separately?
3. Should general finishing and shot-specific techniques remain separate skill attributes, or should some be contextual profiles?
4. Which movement attributes are intended as physical capacity versus technical movement execution?
5. Should endurance, fatigue resistance, running economy and recovery be four separate constructs?
6. Which cognitive attributes can be operationalized reliably from observable game tasks without conflating hidden mental states?
7. For goalkeepers, which high-ball decisions and execution outcomes need separate opportunity classes?
8. What minimum evidence is required before two highly correlated attributes may be merged or kept distinct?

## 6. Explicit non-decisions

This review does not change the 88-attribute dictionary, mint measure IDs, assign units, create scoring equations, set thresholds, authorize OVR, authorize runtime bindings, or claim empirical validation. All overlap flags remain hypotheses to be tested.


## 7. Structural automation result

The 14-cluster ledger is stored at `data/measurement_contract/overlap_review.csv`. GitHub Actions run #15 (50986627648), commit `b87ad10be7450aa0f2ed91d0ad2a0a3985ad1c7a`, completed successfully: 35/35 unit tests passed; the attribute registry passed 88/88 structural checks; candidate brief coverage passed 88/88; overlap review passed 14/14. The overlap validator also checks that every referenced attribute ID exists in the 88-row registry and that a cluster does not repeat an ID. These are structural checks only; they do not establish that constructs are distinct or overlapping in empirical data.
