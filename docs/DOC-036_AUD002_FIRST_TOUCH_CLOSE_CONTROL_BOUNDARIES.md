# DOC-036 — AUD-002 OVL-001 First-Touch and Close-Control Boundary Proposal

- **Document ID:** DOC-036
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO MEASURE CONTRACT APPROVED
- **Source basis:** Workbook V2.1 sheets 18, 24 and 27.
- **Related cluster:** OVL-001 in DOC-035.

## 1. Scope and source-defined intent

This review covers six attributes whose event windows may touch the same ball-reception sequence:

| Attribute | Source-defined construct | Proposed event window | Primary distinction |
|---|---|---|---|
| ATTR_TECH_01 — Kiểm soát bóng | Retaining possession/control in a pressured possession context | A possession phase, potentially multiple touches | Overall possession retention under pressure; not a single-touch quality measure |
| ATTR_TECH_02 — Chạm bước một | Direction and force adjustment on the first contact after receiving | Exactly the first receiving contact and immediate ball response | First-contact placement/force and setup for the next action |
| ATTR_TECH_03 — Khống chế bóng gần | Keeping the ball within short operating distance through small repeated touches in tight space | A multi-touch close-control sequence | Sustained ball proximity/control during movement, not necessarily beating an opponent |
| ATTR_BALL_01 — Chất lượng tiếp xúc bóng đầu tiên | Cleanliness/quality of initial ball contact | Contact instant and immediate post-contact state | Contact execution quality; does not by itself define the intended direction |
| ATTR_BALL_02 — Hướng đỡ bóng | Selecting and producing a useful exit direction on the receiving touch | First touch plus the resulting ball vector relative to the useful space | Directional intent and contextual suitability, not contact cleanliness |
| ATTR_BALL_04 — Độ ổn định khi chạm bóng | Consistency of contact quality over repeated equivalent trials | A set of matched repetitions | Variability/repeatability, not the best single attempt |

The source dictionary already contains several boundary statements. This proposal preserves them and makes their event windows explicit; it does not supersede the workbook.

## 2. Candidate event decomposition

Use one common reception scenario family, then define separate observation windows rather than creating one blended reception score.

### A. Initial contact event
Record:
- incoming ball state at a defined pre-contact frame: position, velocity, spin/trajectory class;
- player pose and receiving-foot/body-surface selection;
- contact timestamp and contact point;
- immediate post-contact ball velocity/vector and displacement;
- whether the contact is technically clean under an agreed observable definition.

Candidate relevance: ATTR_TECH_02, ATTR_BALL_01, ATTR_BALL_02.

### B. First-touch outcome window
From contact to a fixed, pre-registered post-contact horizon or the next intentional action, whichever rule is selected before testing. Record:
- ball displacement and directional error relative to the declared target/useful-space reference;
- ball-control distance relative to the player;
- whether the ball remains playable for the intended next action;
- whether an opponent or teammate changes the feasible target space.

Candidate relevance: ATTR_TECH_02 and ATTR_BALL_02; avoid automatically attributing all next-action success to the first touch.

### C. Close-control sequence
A distinct multi-touch task with defined duration/path and pressure geometry. Record:
- ball-to-player distance distribution;
- touch frequency and correction touches;
- ball displacement outside the controllable envelope;
- loss-of-control events;
- path and speed constraints.

Candidate relevance: ATTR_TECH_03. Do not count each touch as an independent player-level sample without accounting for within-sequence dependence.

### D. Possession phase
A longer scenario with pressure and available support options. Record:
- possession retained/lost under eligible opportunities;
- pressure intensity and direction;
- support availability and legal exit options;
- whether the player chose to protect, pass, turn or carry.

Candidate relevance: ATTR_TECH_01. The outcome is contextual and should not be copied into first-touch or close-control measures as if it were the same event.

### E. Repeatability layer
Repeat matched trials while controlling incoming ball and scenario conditions. Record:
- within-player dispersion for each selected raw outcome;
- between-trial drift and fatigue/order effects;
- measurement error and tracking reliability.

Candidate relevance: ATTR_BALL_04. This is a reliability/consistency layer over a defined task, not a synonym for a high mean score.

## 3. Proposed construct separation tests

| Pair | Separation test | Evidence needed before keeping separate |
|---|---|---|
| TECH_02 vs BALL_01 | Hold target direction constant; vary contact execution quality. Then hold contact quality band constant and vary intended direction. | Distinct response to controlled perturbations and acceptable discriminant validity |
| TECH_02 vs BALL_02 | Hold incoming ball and target space constant; manipulate contact cleanliness separately from directional choice/space. | Directional outcome adds information beyond contact error |
| TECH_02 vs TECH_03 | Compare one-touch reception tasks against multi-touch tight-space sequences. | Different event windows and incremental predictive value |
| BALL_01 vs BALL_04 | Repeat the same contact task; compare mean quality with within-player variance. | Repeatability measure is reliable and not merely a transformed mean |
| TECH_03 vs TECH_01 | Use tight-space ball-proximity tasks without possession contest, then pressured possession tasks with opponent/support decisions. | Close-control mechanics remain distinct from possession retention under pressure |
| BALL_02 vs TECH_01 | Freeze the receiving action and compare directional utility with longer possession outcomes. | Directional quality is not inferred solely from eventual possession success |

These are proposed experimental contrasts, not completed experiments.

## 4. Important confounds and controls

- Incoming ball speed, spin, height, direction and bounce.
- Receiving foot, body orientation, stance, movement speed and balance.
- Player role, pressure direction/intensity, opponent distance and support availability.
- Intended target or useful-space reference, which must be set before observing the outcome to prevent hindsight labels.
- Animation, input latency, assist settings and ball-physics version in the game simulation.
- Repeated-trial dependence, fatigue, learning/order effects and tracking noise.

A single success/failure label is insufficient to represent all six constructs. No-touch/no-opportunity cases must not be scored as failed touches.

## 5. Candidate review disposition

| Attribute | Provisional review posture | Rationale |
|---|---|---|
| ATTR_TECH_01 | KEEP DISTINCT — pending evidence | Possession-phase construct with opponent/support context |
| ATTR_TECH_02 | KEEP DISTINCT — pending evidence | First-contact placement/force and setup |
| ATTR_TECH_03 | KEEP DISTINCT — pending evidence | Multi-touch close-control sequence |
| ATTR_BALL_01 | CONDITIONAL — pending operational definition | Contact quality may be separately observable from direction and outcome |
| ATTR_BALL_02 | KEEP DISTINCT — pending evidence | Directional utility of first touch |
| ATTR_BALL_04 | DESCRIPTIVE/CONDITIONAL — pending reliability study | Repeatability is a distribution/profile property, not simply ability mean |

These are provisional review postures only. They do not change registry status or approve a scalar score. In particular, BALL_04 must not be reduced to a consistency rating until measurement error is separated from true within-player variability.

## 6. Open domain-review decisions

1. What exact frame/horizon closes the first-touch outcome window?
2. How is intended direction/useful space annotated without hindsight?
3. What observable definition distinguishes a clean contact from a useful but technically imperfect contact?
4. Should BALL_04 remain an attribute-level descriptive profile or become a reliability modifier attached to task-specific measures?
5. Which reception conditions are mandatory strata, and which are separate task families?
6. How should game assists and animation selection be held constant or modeled?

## 7. Explicit non-decisions

No measure IDs, units, numerator/denominator, thresholds, scoring formula, 0–99 anchors, OVR weights, runtime bindings, merge decisions or empirical validation are approved by this document.


## 8. Structural check

The updated OVL-001 membership is included in `data/measurement_contract/overlap_review.csv`. GitHub Actions run #16 (50986801021), commit `302e525e809906bd95d601cf05c8faf34bfa72bb`, completed successfully: 35/35 unit tests passed; the attribute registry passed 88/88 structural checks; candidate brief coverage passed 88/88; overlap review passed 14/14. This confirms ledger integrity only, not the construct hypotheses in this document.
