# Session 03 — IFAB 2026/27 Source-to-Scenario Crosswalk (75 Match Rules cases)

- Date: 2026-12-29
- Status: PROPOSED — SOURCE TRACEABILITY / NOT LEGAL APPROVAL
- Workstream: AI Perception & Match Rules Specification
- Parent: S03-DOC-004 Match Rules Detailed Acceptance
- Branch: `docs/session-03-referee-specification-draft-20261229`
- Source edition: IFAB Laws of the Game 2026/27, effective 1 July 2026.
- Official source: https://downloads.theifab.com/downloads/laws-of-the-game-202627-double-pages?l=en
- Official document index: https://theifab.com/laws-of-the-game-documents/

## 1. Purpose and scope

This document maps every scenario heading in the 75-case Match Rules Detailed Acceptance supplement to the relevant IFAB law/protocol family and classifies whether the scenario tests a normative law, referee judgement, competition configuration, official guidance, technology option, or software integrity.

It does not restate the complete Laws, provide legal advice, select a competition ruleset, approve optional measures, freeze simulation contracts, or claim scenario execution. The row-level mapping is a source-navigation aid; the exact clause must be rechecked against the pinned edition when a scenario is implemented.

## 2. Source and interpretation rules

1. Use the English IFAB 2026/27 text as the authoritative wording where language versions diverge.
2. The edition states an effective date of 1 July 2026. The fixture must still pin the competition's adopted edition/effective-date transition; do not infer it solely from the current calendar date.
3. IFAB states the same Laws apply across matches, subject only to modifications IFAB permits. Category-specific modifications and competition regulations must be represented explicitly, not treated as arbitrary tuning.
4. A competition option is not a universal rule. If disabled, its absence is not a defect.
5. A referee judgement/discretion clause must not be converted into a false deterministic numeric threshold. The simulation may need a reproducible decision policy, but that policy is a product/design choice and must be labelled separately from the Law.
6. Duplicate suppression, replay, event causality, state ownership, evidence provenance and terminal-state protection are system requirements. They may support compliance but are not themselves IFAB clauses.
7. VAR is not universally available: Law 5 requires compliant implementation and written FIFA permission. The corner-award review is a competition option; second-yellow dismissal and mistaken identity are within the reviewable categories under the protocol.

## 3. Classification vocabulary

| Class | Meaning | Implementation treatment |
|---|---|---|
| BASELINE LAW | Normative IFAB rule for the adopted edition | Implement as rule oracle when edition/effective date applies |
| REFEREE DISCRETION | Law assigns an evaluative decision to the referee | Model decision factors and provenance; do not invent numeric thresholds |
| COMPETITION CONFIGURATION | Law delegates a value, format, or permitted choice to competition rules/organiser | Load from a sourced ruleset; no universal hard-coded value |
| CONDITIONAL FORMAT / MODIFICATION | Applies only to a defined match category or IFAB-permitted modification | Gate by category and explicit adoption |
| OFFICIAL GUIDANCE | Practical positioning or teamwork guidance, not a direct match-state rule | Use for behaviour/evidence design, not automatic legal verdict |
| TECHNOLOGY / VAR OPTION | Requires approved deployment or competition option | Evidence channel unavailable unless enabled and authorized |
| SYSTEM INTEGRITY | Idempotency, replay, correction, event order, or evidence-quality requirement | Keep separate from the legal oracle |

## 4. 75-case row-level crosswalk

The source scenario IDs and titles below are extracted from S03-DOC-004. Every row maps to the primary Law family; where a scenario is mainly an integrity test, the classification says so rather than pretending that the Law prescribes an implementation mechanism.

| Scenario | Scenario subject | RULE group | IFAB source / clause family | Applicability class | Boundary / oracle note |
|---|---|---|---|---|---|
| CLK-001 | Normal period progression | RULE-001 | Law 7 §§1–4; Law 5 timekeeping authority | BASELINE LAW + REFEREE DISCRETION | Period length/additional time follow the selected format and referee authority; replay/clock mechanics are engineering controls, not IFAB rules. |
| CLK-002 | Stoppage-time accounting | RULE-001 | Law 7 §§1–4; Law 5 timekeeping authority | BASELINE LAW + REFEREE DISCRETION | Period length/additional time follow the selected format and referee authority; replay/clock mechanics are engineering controls, not IFAB rules. |
| CLK-003 | Stoppage and restart | RULE-001 | Law 7 §§1–4; Law 5 timekeeping authority | BASELINE LAW + REFEREE DISCRETION | Period length/additional time follow the selected format and referee authority; replay/clock mechanics are engineering controls, not IFAB rules. |
| CLK-004 | Period end with ball in play | RULE-001 | Law 7 §§1–4; Law 5 timekeeping authority | BASELINE LAW + REFEREE DISCRETION | Period length/additional time follow the selected format and referee authority; replay/clock mechanics are engineering controls, not IFAB rules. |
| CLK-005 | Period end during penalty sequence | RULE-001 | Law 7 §4 (penalty kick at end of period); penalty sequence under Law 14 | BASELINE LAW + REFEREE DISCRETION | Period length/additional time follow the selected format and referee authority; replay/clock mechanics are engineering controls, not IFAB rules. |
| CLK-006 | Clock pause/resume and replay | RULE-001 | Law 7 §§1–4; Law 5 timekeeping authority | BASELINE LAW + REFEREE DISCRETION | Period length/additional time follow the selected format and referee authority; replay/clock mechanics are engineering controls, not IFAB rules. |
| BAL-001 | Ball wholly crosses touchline | RULE-002 | Law 9 §§1–2; Laws 8, 15–17 for resulting restart | BASELINE LAW | Whole-ball crossing and referee stoppage are normative; uncertainty, sampling and deduplication are evidence/system design. |
| BAL-002 | Ball touches or overlaps line | RULE-002 | Law 9 §§1–2; Laws 8, 15–17 for resulting restart | BASELINE LAW | Whole-ball crossing and referee stoppage are normative; uncertainty, sampling and deduplication are evidence/system design. |
| BAL-003 | Ball leaves after deflection | RULE-002 | Law 9 §§1–2; Laws 8, 15–17 for resulting restart | BASELINE LAW | Whole-ball crossing and referee stoppage are normative; uncertainty, sampling and deduplication are evidence/system design. |
| BAL-004 | Boundary crossing candidate without confirmation | RULE-002 | Law 9 §§1–2; Laws 8, 15–17 for resulting restart | BASELINE LAW | Whole-ball crossing and referee stoppage are normative; uncertainty, sampling and deduplication are evidence/system design. |
| BAL-005 | Ball exits after play has already stopped | RULE-002 | Law 9 §§1–2; Laws 8, 15–17 for resulting restart | BASELINE LAW | Whole-ball crossing and referee stoppage are normative; uncertainty, sampling and deduplication are evidence/system design. |
| BAL-006 | Simultaneous or ambiguous last touch | RULE-002 | Law 9 §§1–2; Laws 8, 15–17 for resulting restart | BASELINE LAW | Whole-ball crossing and referee stoppage are normative; uncertainty, sampling and deduplication are evidence/system design. |
| CARD-001 | Caution decision | RULE-007 | Law 12; Law 5; Law 3 §1 where player-count consequence applies | BASELINE LAW + CASE-SPECIFIC AUTHORITY | Sanction category/timing follows Law 12; correction lineage and duplicate suppression are system integrity, not extra laws. |
| CARD-002 | Sending-off offence | RULE-007 | Law 12; Law 5; Law 3 §1 where player-count consequence applies | BASELINE LAW + CASE-SPECIFIC AUTHORITY | Sanction category/timing follows Law 12; correction lineage and duplicate suppression are system integrity, not extra laws. |
| CARD-003 | Second caution | RULE-007 | Law 12; Law 5; Law 3 §1 where player-count consequence applies | BASELINE LAW + CASE-SPECIFIC AUTHORITY | Sanction category/timing follows Law 12; correction lineage and duplicate suppression are system integrity, not extra laws. |
| CARD-004 | Wrong-player identity correction | RULE-007 | Law 12; Law 5; Law 3 §1 where player-count consequence applies | SYSTEM INTEGRITY / AUTHORIZED CORRECTION (not a separate IFAB rule) | Sanction category/timing follows Law 12; correction lineage and duplicate suppression are system integrity, not extra laws. |
| CARD-005 | Duplicate card event | RULE-007 | Law 12; Law 5; Law 3 §1 where player-count consequence applies | SYSTEM INTEGRITY / IDEMPOTENCY (not a separate IFAB rule) | Sanction category/timing follows Law 12; correction lineage and duplicate suppression are system integrity, not extra laws. |
| CARD-006 | Card and advantage | RULE-007 | Law 12; Law 5; Law 3 §1 where player-count consequence applies | BASELINE LAW + CASE-SPECIFIC AUTHORITY | Sanction category/timing follows Law 12; correction lineage and duplicate suppression are system integrity, not extra laws. |
| CARD-007 | Player sent off and team player-count threshold | RULE-007 | Law 12; Law 5; Law 3 §1 where player-count consequence applies | BASELINE LAW + CASE-SPECIFIC AUTHORITY | Sanction category/timing follows Law 12; correction lineage and duplicate suppression are system integrity, not extra laws. |
| CARD-008 | Card decision near match completion | RULE-007 | Law 12; Law 5; Law 3 §1 where player-count consequence applies | BASELINE LAW + CASE-SPECIFIC AUTHORITY | Sanction category/timing follows Law 12; correction lineage and duplicate suppression are system integrity, not extra laws. |
| FK-001 | Direct free kick award | RULE-009 | Laws 12–13; Law 8 restart lifecycle | BASELINE LAW + REFEREE DISCRETION | Restart type, location and procedure are normative; quick restart and encroachment require the exact Law 13 conditions. |
| FK-002 | Indirect free kick award | RULE-009 | Laws 12–13; Law 8 restart lifecycle | BASELINE LAW + REFEREE DISCRETION | Restart type, location and procedure are normative; quick restart and encroachment require the exact Law 13 conditions. |
| FK-003 | Restart location and boundary | RULE-009 | Laws 12–13; Law 8 restart lifecycle | BASELINE LAW + REFEREE DISCRETION | Restart type, location and procedure are normative; quick restart and encroachment require the exact Law 13 conditions. |
| FK-004 | Opponent distance and encroachment | RULE-009 | Laws 12–13; Law 8 restart lifecycle | BASELINE LAW + REFEREE DISCRETION | Restart type, location and procedure are normative; quick restart and encroachment require the exact Law 13 conditions. |
| FK-005 | Quick free kick | RULE-009 | Laws 12–13; Law 8 restart lifecycle | BASELINE LAW + REFEREE DISCRETION | Restart type, location and procedure are normative; quick restart and encroachment require the exact Law 13 conditions. |
| FK-006 | Invalid or premature execution | RULE-009 | Laws 12–13; Law 8 restart lifecycle | BASELINE LAW + REFEREE DISCRETION | Restart type, location and procedure are normative; quick restart and encroachment require the exact Law 13 conditions. |
| TI-001 | Valid throw-in | RULE-010 | Law 15; IFAB 2026/27 five-second throw-in countdown protocol | BASELINE LAW | The five-second countdown applies to unfair/deliberate delay, not every throw-in; once started, apply the prescribed signal and opposing-team restart. |
| TI-002 | Incorrect thrower or team | RULE-010 | Law 15; IFAB 2026/27 five-second throw-in countdown protocol | BASELINE LAW | The five-second countdown applies to unfair/deliberate delay, not every throw-in; once started, apply the prescribed signal and opposing-team restart. |
| TI-003 | Invalid throw-in procedure | RULE-010 | Law 15; IFAB 2026/27 five-second throw-in countdown protocol | BASELINE LAW | The five-second countdown applies to unfair/deliberate delay, not every throw-in; once started, apply the prescribed signal and opposing-team restart. |
| TI-004 | Ball not in play until valid release | RULE-010 | Law 15; IFAB 2026/27 five-second throw-in countdown protocol | BASELINE LAW | The five-second countdown applies to unfair/deliberate delay, not every throw-in; once started, apply the prescribed signal and opposing-team restart. |
| TI-005 | Five-second countdown for unfair/deliberate delay | RULE-010 | Law 15 + 2026/27 countdown protocol; only triggered by unfair/deliberate delay | BASELINE LAW | The five-second countdown applies to unfair/deliberate delay, not every throw-in; once started, apply the prescribed signal and opposing-team restart. |
| TI-006 | Duplicate or interrupted throw-in | RULE-010 | Law 15; IFAB 2026/27 five-second throw-in countdown protocol | SYSTEM INTEGRITY / RESTART LIFECYCLE | The five-second countdown applies to unfair/deliberate delay, not every throw-in; once started, apply the prescribed signal and opposing-team restart. |
| CG-001 | Corner entitlement | RULE-011 | Law 17; Law 9 whole-ball/last-touch test | BASELINE LAW | Goal-kick and corner entitlement/procedure are distinct; countdown applies to unfair/deliberate delay, not every goal kick. |
| CG-002 | Goal-kick entitlement | RULE-011 | Law 16; Law 9 whole-ball/last-touch test | BASELINE LAW | Goal-kick and corner entitlement/procedure are distinct; countdown applies to unfair/deliberate delay, not every goal kick. |
| CG-003 | Goal-kick execution and ball-in-play | RULE-011 | Law 16 §1: stationary ball, goal-area location, ball in play when kicked and clearly moves | BASELINE LAW | Goal-kick and corner entitlement/procedure are distinct; countdown applies to unfair/deliberate delay, not every goal kick. |
| CG-004 | Corner execution | RULE-011 | Law 17 procedure | BASELINE LAW | Goal-kick and corner entitlement/procedure are distinct; countdown applies to unfair/deliberate delay, not every goal kick. |
| CG-005 | Five-second countdown for unfair/deliberate goal-kick delay | RULE-011 | Law 16 + 2026/27 countdown protocol; failed delayed goal kick awards corner on the prescribed side | BASELINE LAW | Goal-kick and corner entitlement/procedure are distinct; countdown applies to unfair/deliberate delay, not every goal kick. |
| CG-006 | Restart interrupted or repeated | RULE-011 | Laws 16–17 as applicable; restart identity/retry is system integrity | SYSTEM INTEGRITY / RESTART LIFECYCLE | Goal-kick and corner entitlement/procedure are distinct; countdown applies to unfair/deliberate delay, not every goal kick. |
| CG-007 | Goal-line crossing with unclear last touch | RULE-011 | Law 9 boundary + Laws 16–17 entitlement from last touch | BASELINE LAW | Goal-kick and corner entitlement/procedure are distinct; countdown applies to unfair/deliberate delay, not every goal kick. |
| CG-008 | Goal or offence before restart resolution | RULE-011 | Laws 8, 9, 16–17; distinguish restart authorization/execution and event ordering | BASELINE LAW + EVENT-ORDERING INTEGRITY | Goal-kick and corner entitlement/procedure are distinct; countdown applies to unfair/deliberate delay, not every goal kick. |
| KO-001 | Match and period start | RULE-012 | Law 8 §1; Law 7 for period context | BASELINE LAW | Kick-off conditions and ball-in-play moment are prescribed; match-start orchestration and duplicate protection are system controls. |
| KO-002 | Post-goal kick-off | RULE-012 | Law 8 §1; Law 7 for period context | BASELINE LAW | Kick-off conditions and ball-in-play moment are prescribed; match-start orchestration and duplicate protection are system controls. |
| KO-003 | Incorrect player positions | RULE-012 | Law 8 §1; Law 7 for period context | BASELINE LAW | Kick-off conditions and ball-in-play moment are prescribed; match-start orchestration and duplicate protection are system controls. |
| KO-004 | Ball not correctly put in play | RULE-012 | Law 8 §1; Law 7 for period context | BASELINE LAW | Kick-off conditions and ball-in-play moment are prescribed; match-start orchestration and duplicate protection are system controls. |
| KO-005 | Wrong team or duplicate kick-off | RULE-012 | Law 8 §1; Law 7 for period context | SYSTEM INTEGRITY / IDEMPOTENCY | Kick-off conditions and ball-in-play moment are prescribed; match-start orchestration and duplicate protection are system controls. |
| SUB-001 | Eligible substitution | RULE-013 | Law 3; Law 5; Time-limited substitution and off-field treatment protocols | BASELINE LAW + COMPETITION CONFIGURATION / EXCEPTIONS | Substitute limits, named substitutes and opportunities require competition rules; time limits and injury/safety exceptions must follow the exact protocol. |
| SUB-002 | Substitution limit exceeded | RULE-013 | Law 3; Law 5; Time-limited substitution and off-field treatment protocols | BASELINE LAW + COMPETITION CONFIGURATION / EXCEPTIONS | Substitute limits, named substitutes and opportunities require competition rules; time limits and injury/safety exceptions must follow the exact protocol. |
| SUB-003 | Incorrect player enters/leaves | RULE-013 | Law 3; Law 5; Time-limited substitution and off-field treatment protocols | BASELINE LAW + COMPETITION CONFIGURATION / EXCEPTIONS | Substitute limits, named substitutes and opportunities require competition rules; time limits and injury/safety exceptions must follow the exact protocol. |
| SUB-004 | Simultaneous substitutions | RULE-013 | Law 3; Law 5; Time-limited substitution and off-field treatment protocols | BASELINE LAW + COMPETITION CONFIGURATION / EXCEPTIONS | Substitute limits, named substitutes and opportunities require competition rules; time limits and injury/safety exceptions must follow the exact protocol. |
| SUB-005 | Half-time substitution | RULE-013 | Law 3; Law 5; Time-limited substitution and off-field treatment protocols | BASELINE LAW + COMPETITION CONFIGURATION / EXCEPTIONS | Substitute limits, named substitutes and opportunities require competition rules; time limits and injury/safety exceptions must follow the exact protocol. |
| SUB-006 | Time-limited exit protocol | RULE-013 | Law 3 + time-limited substitution protocol; ten-second exit, one-minute timing and stated exceptions | BASELINE LAW + COMPETITION CONFIGURATION / EXCEPTIONS | Substitute limits, named substitutes and opportunities require competition rules; time limits and injury/safety exceptions must follow the exact protocol. |
| SUB-007 | Substitute enters before outgoing player leaves | RULE-013 | Law 3; Law 5; Time-limited substitution and off-field treatment protocols | BASELINE LAW + COMPETITION CONFIGURATION / EXCEPTIONS | Substitute limits, named substitutes and opportunities require competition rules; time limits and injury/safety exceptions must follow the exact protocol. |
| SUB-008 | Duplicate, cancelled or interrupted substitution | RULE-013 | Law 3; Law 5; Time-limited substitution and off-field treatment protocols | SYSTEM INTEGRITY / SUBSTITUTION LIFECYCLE | Substitute limits, named substitutes and opportunities require competition rules; time limits and injury/safety exceptions must follow the exact protocol. |
| SUB-009 | Off-field treatment and assessment protocol | RULE-013 | Law 5 + off-field treatment and assessment protocol; explicit injury/offence exceptions | BASELINE LAW + COMPETITION CONFIGURATION / EXCEPTIONS | Substitute limits, named substitutes and opportunities require competition rules; time limits and injury/safety exceptions must follow the exact protocol. |
| ABN-001 | Temporary suspension | RULE-014 | Law 5 powers/duties; Law 3 §1; Law 7 §5 abandoned match | BASELINE LAW + COMPETITION REGULATIONS | Referee authority and minimum-player floor are rule-based; final result, replay/forfeit disposition may be controlled by competition rules/organiser. |
| ABN-002 | Abandonment decision | RULE-014 | Law 5 authority + Law 7 §5: abandoned match replay default unless competition rules/organiser determine otherwise | BASELINE LAW + COMPETITION REGULATIONS | Referee authority and minimum-player floor are rule-based; final result, replay/forfeit disposition may be controlled by competition rules/organiser. |
| ABN-003 | Minimum player threshold | RULE-014 | Law 3 §1: baseline minimum seven players; permitted category-specific modifications and exact temporary exceptions must be resolved from the adopted ruleset | BASELINE LAW + COMPETITION REGULATIONS | Referee authority and minimum-player floor are rule-based; final result, replay/forfeit disposition may be controlled by competition rules/organiser. |
| ABN-004 | External interference or safety incident | RULE-014 | Law 5 powers/duties; Law 3 §1; Law 7 §5 abandoned match | BASELINE LAW + COMPETITION REGULATIONS | Referee authority and minimum-player floor are rule-based; final result, replay/forfeit disposition may be controlled by competition rules/organiser. |
| ABN-005 | Abandonment after match has ended | RULE-014 | Law 5 / Law 7 §5; terminal-state correction behavior beyond legal match disposition is system integrity | COMPETITION DISPOSITION + SYSTEM INTEGRITY | Referee authority and minimum-player floor are rule-based; final result, replay/forfeit disposition may be controlled by competition rules/organiser. |
| ABN-006 | Duplicate abandonment and replay | RULE-014 | Law 5 powers/duties; Law 3 §1; Law 7 §5 abandoned match | SYSTEM INTEGRITY / IDEMPOTENCY | Referee authority and minimum-player floor are rule-based; final result, replay/forfeit disposition may be controlled by competition rules/organiser. |
| REF-POS-001 | Referee sightline unobstructed | RULE-016 | Laws 5–6; Practical Guidelines for Match Officials (positioning, movement and teamwork) | OFFICIAL POSITIONING GUIDANCE (not a fixed law oracle) | Positioning guidance is not a deterministic legal oracle; assistant/additional officials and technology exist only when appointed/approved. |
| REF-POS-002 | Referee sightline obstructed | RULE-016 | Laws 5–6; Practical Guidelines for Match Officials (positioning, movement and teamwork) | OFFICIAL POSITIONING GUIDANCE (not a fixed law oracle) | Positioning guidance is not a deterministic legal oracle; assistant/additional officials and technology exist only when appointed/approved. |
| REF-POS-003 | Referee distance and viewing angle | RULE-016 | Laws 5–6; Practical Guidelines for Match Officials (positioning, movement and teamwork) | OFFICIAL POSITIONING GUIDANCE (not a fixed law oracle) | Positioning guidance is not a deterministic legal oracle; assistant/additional officials and technology exist only when appointed/approved. |
| REF-POS-004 | Assistant referee or additional official evidence | RULE-016 | Laws 5–6; Practical Guidelines for Match Officials (positioning, movement and teamwork) | CONDITIONAL ON OFFICIAL APPOINTMENT | Positioning guidance is not a deterministic legal oracle; assistant/additional officials and technology exist only when appointed/approved. |
| REF-POS-005 | Technology-assisted evidence | RULE-016 | Law 5 / VAR protocol and Laws 9, 11; use only approved and deployed technology | COMPETITION/TECHNOLOGY APPROVAL DEPENDENT | Positioning guidance is not a deterministic legal oracle; assistant/additional officials and technology exist only when appointed/approved. |
| REF-POS-006 | Conflicting or missing observer evidence | RULE-016 | Laws 5–6; Practical Guidelines for Match Officials (positioning, movement and teamwork) | EVIDENCE QUALITY / SYSTEM INTEGRITY | Positioning guidance is not a deterministic legal oracle; assistant/additional officials and technology exist only when appointed/approved. |
| ADV-001 | Advantage candidate without material benefit | RULE-006 | Law 5 powers/duties; Law 12 advantage provisions | BASELINE LAW + REFEREE DISCRETION | Advantage is an evaluative referee decision; do not impose invented fixed-duration or purely geometric thresholds. |
| ADV-002 | Advantage materializes | RULE-006 | Law 5 powers/duties; Law 12 advantage provisions | BASELINE LAW + REFEREE DISCRETION | Advantage is an evaluative referee decision; do not impose invented fixed-duration or purely geometric thresholds. |
| ADV-003 | New offence during advantage | RULE-006 | Law 5 powers/duties; Law 12 advantage provisions | BASELINE LAW + REFEREE DISCRETION | Advantage is an evaluative referee decision; do not impose invented fixed-duration or purely geometric thresholds. |
| ADV-004 | Advantage with disciplinary sanction | RULE-006 | Law 5 powers/duties; Law 12 advantage provisions | BASELINE LAW + REFEREE DISCRETION | Advantage is an evaluative referee decision; do not impose invented fixed-duration or purely geometric thresholds. |
| ADV-005 | Advantage near period end | RULE-006 | Law 5 powers/duties; Law 12 advantage provisions | BASELINE LAW + REFEREE DISCRETION | Advantage is an evaluative referee decision; do not impose invented fixed-duration or purely geometric thresholds. |
| ADV-006 | Duplicate advantage lifecycle event | RULE-006 | Law 5 powers/duties; Law 12 advantage provisions | SYSTEM INTEGRITY / IDEMPOTENCY | Advantage is an evaluative referee decision; do not impose invented fixed-duration or purely geometric thresholds. |
| VAR-011 | Clearly incorrect corner award (competition option) | RULE-015 | Law 5 §4 / VAR Protocol: clearly incorrect corner only as COMPETITION OPTION, immediately and without delaying restart | COMPETITION OPTION + APPROVED VAR IMPLEMENTATION | VAR requires approved implementation and FIFA written permission; second-yellow and mistaken identity are reviewable within protocol; corner review is a competition option and must be immediate without delaying restart. |
| VAR-012 | Clearly incorrect second-yellow-card dismissal | RULE-015 | Law 5 §4 / VAR Protocol: clearly incorrect second caution leading to dismissal is reviewable | APPROVED VAR IMPLEMENTATION | VAR requires approved implementation and FIFA written permission; second-yellow and mistaken identity are reviewable within protocol; corner review is a competition option and must be immediate without delaying restart. |
| VAR-013 | Mistaken identity involving either team | RULE-015 | Law 5 §4 / VAR Protocol: mistaken identity where wrong player cautioned/sent off | APPROVED VAR IMPLEMENTATION | VAR requires approved implementation and FIFA written permission; second-yellow and mistaken identity are reviewable within protocol; corner review is a competition option and must be immediate without delaying restart. |

## 5. High-risk applicability and wording checks

### 5.1 Period length, additional time and penalty at period end
- Law 7 establishes the baseline period structure and the referee's timekeeping/additional-time duties; competition rules and permitted match categories may alter defined organisational aspects.
- A penalty kick that must be taken or retaken extends the half until that kick is completed.
- CLK-005 must not generalise this to every pending restart or every incident.

### 5.2 Ball boundary and restart entitlement
- Law 9: ball out only when the whole ball passes over the goal/touchline or play is stopped by the referee (plus the stated match-official-touch exceptions).
- Restart entitlement then depends on the relevant restart Law and evidence of the last touch.
- Candidate/confirmed event stages, uncertainty handling and duplicate suppression are system design, not additional legal criteria.

### 5.3 Seven-player minimum and exceptions
- The 2026/27 baseline Law 3 says a match may not start or continue if either team has fewer than seven players.
- Law 3 contains special handling where players deliberately leave; the match need not be stopped immediately, but must not resume after the ball goes out if a team remains below the minimum.
- IFAB-permitted modifications for youth, veterans, disability and grassroots football can alter the number of players.
- The 2026/27 Law 3 minimum-player clause does not itself state a blanket exemption for temporary dismissal, delayed substitute entry or off-field injury. Those protocols have their own scope and exceptions, but this crosswalk must not silently convert them into exceptions to the seven-player floor. Their interaction requires an explicit authoritative interpretation/ruleset decision before acceptance.
- Therefore ABN-003 and CARD-007 must not use an arbitrary competition-defined threshold. Baseline is seven, subject only to a sourced IFAB-permitted category modification; temporary protocol states remain a separate legal clarification rather than an assumed exemption. Result/forfeit consequences remain competition-regulation-dependent.

### 5.4 Five-second throw-in and goal-kick countdown
- In 2026/27, the five-second protocol is for unfair/deliberate delay, not every throw-in or goal kick.
- The referee initiates the countdown with the prescribed whistle/signal and visual count. If the ball is not in play at expiry, the prescribed opposing restart applies: opposing throw-in from the same position, or corner on the side closest to the original goal-kick position.
- A caution is not automatic merely because the countdown expired; the protocol limits caution to excessive delay of the opponent's restart.
- If the player is in the process of taking the throw/kick as the countdown expires, the player should not be penalised.
- TI-005 and CG-005 must test all of these branches.

### 5.5 Substitution and injury protocols
- Substitution numbers, named substitutes and opportunities depend on Law 3 and competition regulations; do not infer a universal count from a generic scenario.
- The time-limited substitution protocol uses a ten-second exit window and specified start point, safety/security/injury exceptions, and restrictions on substitute entry after failure.
- The off-field treatment/assessment protocol has its own one-minute and exception logic. Do not collapse it into the substitution timer.
- SUB-006, SUB-007 and SUB-009 need protocol-specific timing and exception oracles before implementation.

### 5.6 Referee positioning and evidence
- Law 5 and Law 6 establish referee/other match official duties and assistance; practical guidelines provide positioning/movement/teamwork guidance.
- REF-POS-001..003 are not exact geometric legal tests. REF-POS-004 applies only to officials appointed under the competition structure. REF-POS-005 requires an approved technology deployment. REF-POS-006 is an evidence-integrity test.
- The harness may know ground truth; referee decision inputs must still be limited to authorized evidence.

### 5.7 Advantage
- Advantage is a referee decision under Law 5/Law 12, informed by the incident and the likely benefit to the non-offending team.
- The scenario suite must not create an arbitrary fixed-duration threshold or assume any continuation automatically means advantage materialized.
- Replay repeatability is a simulation guarantee to be agreed with Session 02, not a requirement that the Law itself defines a deterministic algorithm.

### 5.8 VAR
- VAR implementation requires compliance with the IFAB VAR Handbook and written FIFA permission.
- Review categories include goal/no goal, penalty/no penalty, red card (including clearly incorrect second caution), and mistaken identity. The 2026/27 change adds clearly incorrect corner award only where the competition opts in and correction can occur immediately without delaying the restart.
- VAR-011 is therefore a competition option; VAR-012/013 remain conditional on an approved VAR competition implementation.
- The referee retains the final decision; the presentation layer must not become the decision authority.

## 6. Findings and required corrections

| Finding | Affected cases | Required treatment | Owner |
|---|---|---|---|
| The phrase “configured minimum threshold” risks implying an arbitrary threshold; temporary protocol interactions are not a stated blanket exception in Law 3 | CARD-007, ABN-003, LAW26-27-013 | Set baseline to seven players; allow only sourced IFAB-authorised category modification; do not infer an exception for temporary dismissal, delayed substitute entry or injury absence without authoritative clarification | Session 03 proposal; Session 04 ruleset/legal interpretation |
| Five-second countdown can be mistaken for a universal timer | TI-005, CG-005 | Gate on unfair/deliberate delay; include prescribed signal, expiry restart, caution limitation and in-progress action exception | Session 03 |
| Substitution count/opportunities are not universal | SUB-001, SUB-002, SUB-004, SUB-005 | Require sourced competition values and format; retain IFAB permitted modification boundaries | Session 04 |
| Referee positioning may be mistaken for hard legal geometry | REF-POS-001..006 | Mark practical guidance vs appointed official vs approved technology vs evidence-integrity | Session 03 / Session 04 |
| Advantage and clock are evaluative, not a fixed timer | ADV-001..005, CLK-002..005 | Keep referee judgement and period-end law separate from product replay policy | Session 03 / Session 02 |
| VAR is not a default universal capability | VAR-011..013, REF-POS-005 | Require FIFA permission, compliant implementation and competition option where applicable | Session 04 / Session 01 |

## 7. Rule-group coverage result

- Scenario headings extracted: 75.
- Unique scenario IDs: 75.
- Each extracted scenario has one primary law-family mapping.
- Mapping is based on the scenario's subject and is not a legal sign-off.
- Scenario families outside this 75-case supplement (OFF/FOU/GOAL/PEN main referee suite and LAW26-27-001..019 amendment assertions) are not silently included in the 75 count; their separate source mapping remains in the relevant referee/amendment documents.

## 8. Sources and limitations

Primary source:
- IFAB, *Laws of the Game 2026/27*, effective 1 July 2026: https://downloads.theifab.com/downloads/laws-of-the-game-202627-double-pages?l=en
- IFAB official Laws document index: https://theifab.com/laws-of-the-game-documents/

Important source locations in the official edition:
- Notes and modifications / General modifications and protocols: pp. 16–28.
- Law 3: Players; Law 4: Players' Equipment; Law 5: Referee; Law 6: Other Match Officials.
- Law 7: Duration of the Match; Law 8: Start and Restart; Law 9: Ball in and out; Law 10: Determining Outcome; Law 11: Offside; Law 12: Fouls and Misconduct; Laws 13–17: restarts.
- VAR protocol and Law changes 2026/27.
- The exact source clause must be pinned at implementation time; this crosswalk does not replace the IFAB text or local competition regulations.

## 9. Status

PROPOSED — SOURCE TRACEABILITY ONLY / NOT LEGAL APPROVAL / NOT RUN. Session 04 must confirm ruleset provenance, effective date, competition options and permitted modifications. Session 02 remains owner of shared match state, event, clock and replay contracts. Session 01 retains Project Control and competition-policy acceptance.
