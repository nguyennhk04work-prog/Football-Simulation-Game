# Session 03 — Match Rules Detailed Acceptance v0.2

- Date: 2026-12-29
- Workstream: AI Perception & Match Rules Specification
- Status: PROPOSED — NOT APPROVED
- Version: Draft v0.2
- Parent draft: `SESSION_03_REFEREE_DECISION_AND_ACCEPTANCE_SPEC_2026-12-29.md`
- Branch: `docs/session-03-referee-specification-draft-20261229`

> This is a specialist acceptance-design artifact. Scenario definitions are not implemented tests, and this document does not approve architecture, event schemas, numeric tolerances, competition settings, or runtime behavior.

## 1. Purpose and test contract

This document expands the remaining Match Rules coverage into testable scenario definitions. Every scenario must be executed against an authoritative simulation harness, with World State available to the harness for assertion only. The referee/rules decision path must consume only the evidence and state legitimately available to it.

### 1.1 Required scenario record

Each executable test must provide:

1. Scenario ID and requirement reference.
2. Initial Match State and competition ruleset identity/version.
3. World State setup (test harness only; never injected as omniscient referee knowledge).
4. Evidence inputs, timestamps and provenance.
5. Logical event sequence.
6. Expected referee decision and sanction/restart.
7. Expected authoritative Match State transition.
8. Forbidden behavior.
9. Telemetry/assertions.
10. Acceptance evidence and deterministic replay reference.

### 1.2 Global PASS/FAIL rules

A scenario is PASS only if:
- The decision follows the configured Laws/ruleset version.
- The evidence used is valid, time-aligned and traceable.
- The correct authoritative state owner applies the state change once.
- Duplicate delivery cannot duplicate a sanction, score or restart.
- Replay can reproduce the same decision under the same supported deterministic conditions.
- No hidden World State is read by a decision component unless explicitly exposed through an authorized evidence channel.

A plausible result based on prohibited information is FAIL. Documentation completion is not test execution.

### 1.3 Competition ruleset configuration

Before running a scenario, the harness must identify at least:
- Competition and ruleset identity/version/effective date.
- Match format and period structure.
- Substitution allowance and opportunities.
- Extra time and penalty shootout configuration.
- VAR and other technology options.
- Any permitted competition-specific adjustments.
- Abandonment/result handling policy.

Do not hard-code these as universal constants in the Match Rules engine.

## 2. Match clock — RULE-001

### CLK-001 — Normal period progression
- **Setup:** Match in InPlay during a configured period.
- **World State:** Simulation clock advances monotonically.
- **Evidence:** Authoritative simulation-time ticks and current period identity.
- **Events:** PeriodStarted → clock progression → PeriodEnded when the authorized end condition is reached.
- **Expected:** Clock advances only under the configured clock policy; period transition is applied once.
- **Forbidden:** Wall-clock time controls match duration; client frame rate changes elapsed match time.
- **Telemetry:** Simulation tick/time, period ID, clock state, transition reason.
- **PASS:** The recorded simulation-time sequence, period ID, clock-policy version and authorized end-condition evidence produce the same ordered clock-state transitions on supported replay; no wall-clock or presentation-frame input appears in decision provenance.

### CLK-002 — Stoppage-time accounting
- **Setup:** A period includes one or more time-loss incidents.
- **World State:** Substitution, injury assessment, disciplinary action, goal celebration, VAR delay or restart delay occurs.
- **Evidence:** Each approved time-loss category and interval, with provenance.
- **Events:** TimeLossStarted/Recorded (logical only) → period-end evaluation.
- **Expected:** Time allowance follows the active law and competition policy; no time-loss interval is silently lost or counted twice.
- **Forbidden:** Treating the displayed allowance as an unconditional exact extension regardless of referee/competition rules.
- **Telemetry:** Loss category, start/end, overlap handling, allowance decision.
- **PASS:** Each time-loss interval records category, start/end, overlap identity and inclusion decision; overlapping/repeated reports follow the adopted accounting policy and re-delivery does not change the aggregate allowance.

### CLK-003 — Stoppage and restart
- **Setup:** Match enters Stoppage then RestartPending.
- **World State:** Ball is out or an offence stops play.
- **Evidence:** Authoritative stoppage and restart authorization.
- **Events:** MatchSuspended/Stoppage → RestartAwarded → RestartAuthorized → RestartExecuted.
- **Expected:** Clock behavior follows the configured simulation policy; the ball cannot be treated as in play before a valid restart.
- **Forbidden:** A restart animation or player movement independently resumes authoritative play.
- **Telemetry:** Clock state, Match State, restart ID, authorization and execution timestamps.
- **PASS:** Every committed transition records clock state, Match State, stoppage/restart identity and order; live-ball interaction is impossible in Stoppage/RestartPending and restart execution resumes play only after valid authorization.

### CLK-004 — Period end with ball in play
- **Setup:** Period reaches its nominal end while the ball remains in play.
- **World State:** No other incident is active.
- **Evidence:** Period clock and applicable period-end law/policy.
- **Events:** Period-end evaluation → PeriodEnded when legally due.
- **Expected:** End-of-period behavior follows the applicable law and any active exception; it is not decided by a presentation timer.
- **Forbidden:** Unconditional immediate stop at a UI countdown reaching zero.
- **Telemetry:** Period-end trigger, pending incident, final state.
- **PASS:** The oracle records Law/ruleset version, period-end trigger, ball/play state and legally relevant pending incident; identical supported inputs resolve identically, while a presentation countdown alone causes no authoritative transition.

### CLK-005 — Period end during penalty sequence
- **Setup:** A penalty kick is pending or in execution at period end.
- **World State:** Penalty sequence has not reached a legally complete outcome.
- **Evidence:** Penalty state, execution event and period clock.
- **Events:** Period-end evaluation ↔ PenaltyExecuted → PenaltyOutcomeRecorded → PeriodEnded.
- **Expected:** Apply the specific law governing completion of the penalty; do not truncate or extend by an invented generic rule.
- **Forbidden:** Treating every pending restart as an automatic period extension.
- **Telemetry:** Penalty execution identity, period-end decision, outcome.
- **PASS:** The evidence identifies the penalty sequence and applicable Law clause; legally required completion is preserved, exactly one outcome and period-end transition are recorded, and replay creates no duplicate.

### CLK-006 — Clock pause/resume and replay
- **Setup:** Match is suspended and later resumed.
- **World State:** External interruption or authorized stoppage.
- **Evidence:** Suspend/resume decisions and simulation clock.
- **Events:** MatchSuspended → MatchResumed → clock progression.
- **Expected:** No time is added or removed outside the approved clock policy.
- **Forbidden:** Client pause, application backgrounding or replay playback mutates match time.
- **Telemetry:** Clock snapshots, suspend/resume reason, replay checkpoint.
- **PASS:** Checkpoints before suspension, at suspension, at resumption and after progression reproduce identical simulation-time values; client pause/background/replay playback causes no authoritative clock mutation.

## 3. Ball in/out — RULE-002

### BAL-001 — Ball wholly crosses touchline
- **Setup:** Ball approaches and crosses a touchline.
- **World State:** Ball's full volume crosses the boundary plane.
- **Evidence:** Authoritative ball position/geometry at crossing, field boundary definition.
- **Events:** BallOutOfPlayCandidate → BallOutOfPlayConfirmed → RestartAwarded.
- **Expected:** Ball is out only when the whole ball has crossed the boundary.
- **Forbidden:** Triggering out based on centre point alone where the ball still overlaps the field.
- **Telemetry:** Ball geometry, boundary reference, crossing time, last-touch evidence.
- **PASS:** The harness records the ball's full geometric extent relative to the boundary; out-of-play is committed only when the whole ball has crossed, and replay yields the same crossing classification.

### BAL-002 — Ball touches or overlaps line
- **Setup:** Ball rests on or overlaps the touchline/goal line.
- **World State:** Part of the ball remains over the field.
- **Evidence:** Ball extent relative to boundary.
- **Events:** Candidate may be recorded; no confirmed out event.
- **Expected:** Ball remains in play.
- **Forbidden:** Treating line contact as out.
- **Telemetry:** Minimum signed distance/geometry evidence (units/schema TBD).
- **PASS:** The boundary oracle compares the ball's full geometric extent with the field boundary at each evaluated sample; while any part of the ball remains on or over the field, no BallOutOfPlay transition is committed, and the first valid whole-ball crossing is the only eligible boundary transition.

### BAL-003 — Ball leaves after deflection
- **Setup:** Ball is deflected by a player and then crosses a boundary.
- **World State:** Multiple contacts occur before crossing.
- **Evidence:** Ordered contact history and boundary crossing.
- **Events:** BallDeflected → BallOutOfPlayConfirmed → RestartAwarded.
- **Expected:** Restart entitlement is determined from the legally relevant last-touch evidence.
- **Forbidden:** Using a stale pre-deflection possession owner as last-touch truth.
- **Telemetry:** Contact sequence, contact confidence/provenance, last-touch resolution.
- **PASS:** The ordered contact ledger identifies the final legally relevant touch before crossing with timestamp/provenance; restart entitlement matches that touch and stale possession ownership cannot override it.

### BAL-004 — Boundary crossing candidate without confirmation
- **Setup:** Fast-moving ball near a boundary; evidence is incomplete or asynchronous.
- **World State:** Harness knows the true path; decision component receives incomplete evidence.
- **Evidence:** Partial samples or unsynchronized observations.
- **Events:** BallOutOfPlayCandidate only until confirmation criteria are met.
- **Expected:** No irreversible restart until authoritative confirmation.
- **Forbidden:** Converting a candidate into confirmed out based on missing evidence.
- **Telemetry:** Candidate/confirmed distinction, sample timestamps, evidence quality.
- **PASS:** Unknown evidence remains unknown; harness detects no premature state mutation.

### BAL-005 — Ball exits after play has already stopped
- **Setup:** A whistle/authoritative stoppage precedes boundary crossing.
- **World State:** Ball continues moving physically after play is stopped.
- **Evidence:** Stoppage timestamp and subsequent ball motion.
- **Events:** Match Stoppage precedes physical boundary crossing.
- **Expected:** Later physical crossing does not replace the restart already awarded for the stoppage.
- **Forbidden:** Awarding a second restart from post-stoppage motion.
- **Telemetry:** Event ordering, stoppage identity, boundary timestamp.
- **PASS:** Stoppage and later physical boundary crossing retain distinct timestamps/identities; only the restart authorized from the first stoppage commits, with no second restart from post-stoppage motion.

### BAL-006 — Simultaneous or ambiguous last touch
- **Setup:** Two players contact the ball near a boundary within the evidence resolution window.
- **World State:** Harness retains exact contact ordering; decision evidence may be ambiguous.
- **Evidence:** Contact timestamps and source quality.
- **Events:** Contact candidates → evidence resolution → restart decision.
- **Expected:** Use the best authoritative evidence and defined tie/uncertainty policy; never fabricate a certain last touch.
- **Forbidden:** Arbitrary selection based on team priority or player ID.
- **Telemetry:** Competing evidence, uncertainty status, decision rationale.
- **PASS:** Competing contacts, timestamp precision and source quality are retained; unresolved evidence remains uncertain, the configured tie policy is applied, and no definitive attribution is fabricated.

## 4. Cards and disciplinary sanctions — RULE-007

### CARD-001 — Caution decision
- **Setup:** A cautionable offence or misconduct candidate occurs.
- **World State:** Player identity and incident context are known to the harness.
- **Evidence:** Incident evidence, prior disciplinary state, applicable law.
- **Events:** Incident → RefereeDecisionConfirmed → CardAwarded.
- **Expected:** Caution is issued only when the configured law conditions are met.
- **Forbidden:** Automatic yellow card for every foul or collision.
- **Telemetry:** Player identity, incident reference, rule basis, card state.
- **PASS:** The committed card references one incident, one referee decision and the player identity supported at incident time; prior/current disciplinary state and rule basis are inspectable.

### CARD-002 — Sending-off offence
- **Setup:** A sending-off offence is established.
- **World State:** Player is eligible participant at incident time.
- **Evidence:** Evidence supporting the relevant sending-off category.
- **Events:** Incident → decision → CardAwarded/PlayerSentOff → Match State update.
- **Expected:** Player is sent off once and becomes ineligible for further participation as defined by rules.
- **Forbidden:** Treating a red-card decision as merely a visual effect.
- **Telemetry:** Sanction type, player eligibility before/after, decision reference.
- **PASS:** The sending-off references the confirmed offence and participant; authoritative roster eligibility changes once at the effective point, and duplicate delivery causes no second transition.

### CARD-003 — Second caution
- **Setup:** Player already has one caution in the same match and receives another cautionable offence.
- **World State:** Disciplinary history includes first caution.
- **Evidence:** Current incident and verified prior card history.
- **Events:** New caution decision → second caution → sending-off resolution.
- **Expected:** Apply the applicable second-caution consequence and record both cautions distinctly.
- **Forbidden:** Losing the first caution or counting the second caution twice.
- **Telemetry:** Card history, sequence, dismissal reason.
- **PASS:** Replay reconstructs first caution, second caution and dismissal as causally linked records in order; both cautions remain auditable and dismissal is applied once.

### CARD-004 — Wrong-player identity correction
- **Setup:** Initial sanction is attributed to the wrong player; correction process is authorized.
- **World State:** Harness knows actual participant identity.
- **Evidence:** Identity evidence and authorized correction.
- **Events:** Original CardAwarded → correction decision → corrected disciplinary state.
- **Expected:** Correct identity while preserving original decision and correction history.
- **Forbidden:** Deleting the original event or silently moving the card without an audit link.
- **Telemetry:** Original/corrected player IDs, correction reference, state reconciliation.
- **PASS:** For the identified player and incident, the authoritative disciplinary ledger contains exactly one active sanction attribution after resolution; prior attribution records remain immutable and ordered, and replay or duplicate delivery creates no additional active sanction.

### CARD-005 — Duplicate card event
- **Setup:** Same card event is delivered more than once.
- **World State:** One underlying incident.
- **Evidence:** Stable incident/decision identity.
- **Events:** CardAwarded repeated with same identity.
- **Expected:** One disciplinary state mutation.
- **Forbidden:** Duplicate caution count or duplicate dismissal.
- **Telemetry:** Deduplication result and original event reference.
- **PASS:** The identified card decision produces one authoritative disciplinary-state mutation for the referenced player/incident; replay and duplicate delivery leave the mutation count and effective sanction unchanged, while the audit ledger retains the original decision identity.

### CARD-006 — Card and advantage
- **Setup:** A cautionable/sending-off offence occurs but play continues under advantage where permitted.
- **World State:** Advantage lifecycle remains active.
- **Evidence:** Original offence evidence and subsequent play.
- **Events:** FoulCommitted → AdvantagePlayed → later disciplinary decision at lawful opportunity.
- **Expected:** Sanction timing and continuation follow the applicable law; advantage does not erase misconduct.
- **Forbidden:** Losing the offence because play continued, or stopping play automatically where advantage is lawfully applied.
- **Telemetry:** Offence identity, advantage state, sanction timing.
- **PASS:** The offence retains its identity through advantage and later disciplinary resolution; sanction category/timing cite the applicable Law, and continuation neither drops nor duplicates the sanction.

### CARD-007 — Player sent off and team player-count threshold
- **Setup:** Sending-off changes a team's active-player count around the applicable minimum-player floor.
- **World State:** Active-player eligibility and any temporary exception/protocol state are authoritative.
- **Evidence:** Dismissal, roster state, match format and sourced ruleset/modification.
- **Events:** PlayerSentOff → player-count evaluation → continue/stop/no-resume decision.
- **Expected:** Apply the Law 3 seven-player minimum after excluding only the expressly stated temporary statuses: temporary dismissals and one-minute periods off the field connected with the Time-limited substitution protocol or Off-field treatment and assessment protocol. Apply any sourced IFAB-permitted category modification. A deliberate departure below seven does not require an immediate stop solely for that departure, but play must not resume after the ball goes out while the team remains below the applicable minimum; delegated result/forfeit consequences follow competition regulations.
- **Forbidden:** Treating an arbitrary competition-configured threshold as the default Law, or letting Presentation decide whether play continues.
- **Telemetry:** Active-player counts, temporary status, source clause/modification, decision.
- **PASS:** The count evidence enumerates eligible players and narrowly defined excluded temporary statuses, identifies the effective Law 3 text/category modification and deliberate-departure condition, and derives continuation without an arbitrary threshold.

### CARD-008 — Card decision near match completion
- **Setup:** Misconduct occurs during a stoppage or near period end.
- **World State:** Incident time and period state are distinct.
- **Evidence:** Incident timestamp and referee authority.
- **Events:** Incident → disciplinary decision → period/match completion as applicable.
- **Expected:** Sanction and match completion follow the applicable law; no timing shortcut suppresses the decision.
- **Forbidden:** Dropping a valid disciplinary event because the UI already transitioned to full-time.
- **Telemetry:** Incident time, decision time, period state, sanction.
- **PASS:** The decision history contains the incident evidence, referee decision, rule basis, affected player identity, effective disciplinary state and causal order; replay reconstructs the same sequence without deleting or duplicating a decision.

## 5. Free kicks — RULE-009

### FK-001 — Direct free kick award
- **Setup:** A direct-free-kick offence is confirmed.
- **World State:** Offence location and team identities are available to the rules harness.
- **Evidence:** Offence type, location, time and player identity.
- **Events:** FoulCommitted → RestartAwarded(DirectFreeKick) → RestartPositionDetermined.
- **Expected:** Correct team and restart type are awarded.
- **Forbidden:** Selecting restart type from animation or generic foul label alone.
- **Telemetry:** Offence-to-restart mapping and location provenance.
- **PASS:** The restart record links confirmed offence category and team attribution to direct-free-kick subtype and resolved location; each cites its rule basis and source evidence.

### FK-002 — Indirect free kick award
- **Setup:** An indirect-free-kick offence is confirmed.
- **World State:** Offence context satisfies the applicable indirect-free-kick law.
- **Evidence:** Offence category and restart context.
- **Events:** Decision → RestartAwarded(IndirectFreeKick) → setup.
- **Expected:** Indirect restart is distinguished from direct restart; required signal/procedure is represented by the referee state.
- **Forbidden:** Treating all free kicks identically.
- **Telemetry:** Restart subtype and required referee signal state.
- **PASS:** The record identifies the indirect-free-kick offence category, required referee signal and execution preconditions; it cannot be committed as direct or enter live play prematurely.

### FK-003 — Restart location and boundary
- **Setup:** Offence occurs at a location requiring a special restart location rule.
- **World State:** Offence coordinates and field geometry are known to harness.
- **Evidence:** Offence location and applicable law.
- **Events:** RestartAwarded → RestartPositionDetermined.
- **Expected:** Location follows the applicable law, including special location handling where relevant.
- **Forbidden:** Blindly placing the ball at the detected contact point in every case.
- **Telemetry:** Original incident location, resolved restart location, rule basis.
- **PASS:** The restart location is derived from the confirmed offence location and applicable free-kick location rule; the recorded coordinates are checked against that rule-defined region, with any numerical tolerance supplied only by an approved implementation policy and not invented by this scenario.

### FK-004 — Opponent distance and encroachment
- **Setup:** Free kick setup includes opponents near the required distance.
- **World State:** Player positions at the relevant setup/execution moment.
- **Evidence:** Ball location, opponent positions and restart procedure.
- **Events:** RestartSetupStarted → distance evaluation → RestartAuthorized.
- **Expected:** Required distance and any applicable exception are enforced.
- **Forbidden:** Authorizing an invalid restart based only on visual overlap or player animation.
- **Telemetry:** Distance evidence, exception, authorization.
- **PASS:** Authorization records required distance rule, relevant player positions and applicable exception; it is withheld when evidence fails adopted policy and never relies on animation proxy.

### FK-005 — Quick free kick
- **Setup:** Team takes a quick free kick before opponents fully retreat, where law permits.
- **World State:** Ball and players move during setup.
- **Evidence:** Restart award, ball stationary/position conditions and relevant opponent conduct.
- **Events:** RestartAwarded → RestartExecuted or invalidation if conditions fail.
- **Expected:** Apply the law governing quick restart; do not automatically require a ceremonial setup in every case.
- **Forbidden:** Referee AI delaying every restart without a legal reason.
- **Telemetry:** Restart mode, opponent distance, referee intervention reason.
- **PASS:** Evidence records restart award, ball status/location, taking team/player action and opponent-distance context; decision cites the quick-restart rule without imposing an unsupported wait.

### FK-006 — Invalid or premature execution
- **Setup:** Kick occurs before authorization or with invalid ball placement/conditions.
- **World State:** Harness knows actual execution state.
- **Evidence:** Authorization, ball location and kick time.
- **Events:** RestartExecutedCandidate → validation → accepted or RestartInvalidated.
- **Expected:** Invalid execution is resolved according to the applicable law; no ordinary InPlay state is assumed prematurely.
- **Forbidden:** Treating any ball movement as valid restart.
- **Telemetry:** Invalidity reason, restart identity, resulting restart.
- **PASS:** The attempted execution is linked to its restart ID and fails authorization/procedure checks; no BallInPlay, possession or live interaction transition commits.

## 6. Throw-ins — RULE-010

### TI-001 — Valid throw-in
- **Setup:** Ball wholly crosses touchline and last-touch evidence establishes entitlement.
- **World State:** Thrower and ball are at a legal restart location.
- **Evidence:** Last touch, crossing point, thrower procedure.
- **Events:** BallOutOfPlayConfirmed → RestartAwarded(ThrowIn) → RestartExecuted.
- **Expected:** Correct team and valid throw-in execution.
- **Forbidden:** Awarding based on stale possession owner.
- **Telemetry:** Last-touch evidence, thrower identity, execution validity.
- **PASS:** Evidence separately proves throw-in entitlement and that thrower, position, handling and release satisfy adopted Law 15; entitlement alone cannot authorize invalid execution.

### TI-002 — Incorrect thrower or team
- **Setup:** Wrong team/player attempts the throw-in.
- **World State:** Restart entitlement is authoritative.
- **Evidence:** Awarded team and active-player identity.
- **Events:** RestartSetupStarted → invalid execution → law-defined resolution.
- **Expected:** Apply the applicable law for incorrect throw-in execution.
- **Forbidden:** Silently switching the awarded team to match the actor.
- **Telemetry:** Awarded team, actual thrower, resolution.
- **PASS:** The decision cites the observed defect and lawful consequence; no undisclosed team/player/location correction changes outcome without an authorized correction record.

### TI-003 — Invalid throw-in procedure
- **Setup:** Thrower violates one or more required procedural conditions.
- **World State:** Body/ball motion is captured by simulation evidence.
- **Evidence:** Thrower foot/contact and ball-release evidence, subject to approved evidence capability.
- **Events:** ThrowInExecutionCandidate → procedure evaluation → accepted/invalid.
- **Expected:** Apply the law-defined outcome for the identified procedural offence.
- **Forbidden:** Approximating procedure solely from a third-person animation tag.
- **Telemetry:** Procedure evidence, rule evaluation, resulting restart.
- **PASS:** Each invalid-procedure finding references the observable Law 15 criterion, timestamp and evidence source; absent/ambiguous evidence remains unresolved rather than fabricated.

### TI-004 — Ball not in play until valid release
- **Setup:** Thrower begins motion but has not completed a valid release.
- **World State:** Ball remains in thrower's hands.
- **Evidence:** Ball/hand relationship and release event.
- **Events:** SetupStarted → no RestartExecuted until valid release.
- **Expected:** Match remains in restart state until ball is legally in play.
- **Forbidden:** AI opponents reacting as if the ball is live before release.
- **Telemetry:** Restart state, release timestamp, InPlay transition.
- **PASS:** The lifecycle records authorization, execution and ball-in-play condition in order; earlier interactions cannot change score, possession or Match State.

### TI-005 — Five-second countdown for unfair/deliberate delay
- **Setup:** Under the adopted 2026/27 Law 15, a team/player unfairly or deliberately delays its throw-in; include slow ball retrieval and incorrect throw-in position as delay patterns, plus a control case without unfair delay.
- **World State:** Throw-in is awarded and not yet taken.
- **Evidence:** Referee's delay assessment, whistle/hand-arm signal, visual countdown, ball-in-play moment and whether the player is already in the act of throwing.
- **Events:** Referee initiates countdown with prescribed whistle and signal → visual five-second countdown → valid throw-in or expiry resolution.
- **Expected:** The countdown is not a universal timer for every throw-in. If the ball is not in play at expiry, award the opposing team a throw-in from the same position. Do not penalise a player who is in the process of taking the throw as the countdown expires. A caution is not automatic at expiry; it applies only if the player/team then excessively delays the opponent's restart.
- **Forbidden:** Treating the protocol as a competition opt-in, starting it without the referee's prescribed signal, awarding a different restart, or automatically cautioning solely for countdown expiry.
- **Telemetry:** Adopted Law version, delay reason, signal/start/end, action-in-progress state, expiry result and any later caution basis.
- **PASS:** The trigger record proves unfair/deliberate delay, captures the prescribed referee signal and visible five-second countdown, and records expiry consequence for the correct opposing restart; an action already in progress is exempt, and expiry alone creates no automatic caution.

### TI-006 — Duplicate or interrupted throw-in
- **Setup:** Duplicate execution event or stoppage interrupts setup.
- **World State:** One awarded restart.
- **Evidence:** Restart identity and interruption ordering.
- **Events:** RestartSetupStarted → interruption/duplicate → final resolution.
- **Expected:** One valid execution or one law-defined re-award; no double restart.
- **Forbidden:** Two separate InPlay transitions for one throw-in.
- **Telemetry:** Restart ID, execution count, interruption reason.
- **PASS:** The throw-in incident resolves to one terminal restart record identifying the entitled team, restart type, restart location and execution identity; duplicate, stale or conflicting attempts cannot create a second authoritative restart or change the resolved entitlement.

## 7. Corner kicks and goal kicks — RULE-011

### CG-001 — Corner entitlement
- **Setup:** Ball wholly crosses goal line, not a goal, and last touch meets corner conditions.
- **World State:** Goal-line crossing and last-touch order are known to harness.
- **Evidence:** Crossing, last-touch and goal/no-goal evaluation.
- **Events:** BallOutOfPlayConfirmed → RestartAwarded(Corner).
- **Expected:** Corner awarded to the correct team.
- **Forbidden:** Using the attacking direction or possession estimate as a substitute for last-touch evidence.
- **Telemetry:** Last touch, boundary, restart side.
- **PASS:** The corner-versus-goal-kick decision identifies the last legally relevant touch, goal-line crossing and applicable ruleset; the awarded team and restart subtype match that evidence, and no restart is committed while entitlement remains unresolved.

### CG-002 — Goal-kick entitlement
- **Setup:** Ball wholly crosses goal line, not a goal, and last touch meets goal-kick conditions.
- **World State:** Goal-line crossing and last-touch order are known to harness.
- **Evidence:** Crossing and last-touch history.
- **Events:** BallOutOfPlayConfirmed → RestartAwarded(GoalKick).
- **Expected:** Goal kick awarded to correct team.
- **Forbidden:** Confusing goal kick with corner under ambiguous possession.
- **Telemetry:** Evidence and restart resolution.
- **PASS:** Goal-line crossing and last-touch evidence identify entitled restart/team; replay reproduces the same decision and unresolved evidence remains explicitly uncertain.

### CG-003 — Goal-kick execution and ball-in-play
- **Setup:** Goal kick is awarded and prepared.
- **World State:** Ball placement and execution are tracked.
- **Evidence:** Ball placement, kick/contact and movement.
- **Events:** RestartSetupStarted → RestartAuthorized → RestartExecuted.
- **Expected:** Apply the configured law's ball-in-play condition; transition to InPlay only when satisfied.
- **Forbidden:** Treating goalkeeper animation start as execution.
- **Telemetry:** Ball state, execution timestamp, state transition.
- **PASS:** The execution record satisfies the relevant Law 16/17 ball-in-play condition before InPlay; setup or animation completion alone cannot trigger it.

### CG-004 — Corner execution
- **Setup:** Corner awarded; ball placement and player positions are established.
- **World State:** Corner arc and field boundaries available to harness.
- **Evidence:** Ball placement, restart authorization and execution.
- **Events:** RestartSetupStarted → RestartAuthorized → RestartExecuted.
- **Expected:** Valid corner procedure and restart.
- **Forbidden:** Restart from an invalid location without law-defined resolution.
- **Telemetry:** Restart location, execution evidence.
- **PASS:** The goal-kick location, ball placement and execution satisfy the selected ruleset's Law 16 conditions; the evidence records the applicable configuration and pre-execution checks, and setup/presentation completion alone cannot authorize the restart.

### CG-005 — Five-second countdown for unfair/deliberate goal-kick delay
- **Setup:** Under the adopted 2026/27 Law 16, a team/player unfairly or deliberately delays its goal kick; include slow retrieval and incorrect ball placement as delay patterns, plus a control case without unfair delay.
- **World State:** Goal kick is awarded and not yet taken.
- **Evidence:** Referee's delay assessment, whistle/hand-arm signal, visual countdown, original goal-kick location and whether the player is already in the act of kicking.
- **Events:** Referee initiates countdown with prescribed whistle and signal → visual five-second countdown → valid goal kick or expiry resolution.
- **Expected:** The countdown is not a universal timer for every goal kick. If the ball is not in play at expiry, award a corner kick to the opposing team on the side closest to where the goal kick was to be taken. Do not penalise a player who is in the process of taking the kick as the countdown expires. A caution is not automatic at expiry; it applies only if the player/team then excessively delays the opponent's restart.
- **Forbidden:** Treating the protocol as a competition opt-in, starting it without the referee's prescribed signal, awarding a corner on the wrong side, or automatically cautioning solely for countdown expiry.
- **Telemetry:** Adopted Law version, delay reason, signal/start/end, action-in-progress state, original restart position, expiry result and any later caution basis.
- **PASS:** The trigger record proves unfair/deliberate goal-kick delay, captures the prescribed signal and visible five-second countdown, and records the opposing corner on the side closest to the original goal-kick location at expiry; an action already in progress is exempt and expiry alone creates no automatic caution.

### CG-006 — Restart interrupted or repeated
- **Setup:** Corner/goal-kick setup is interrupted or event is delivered twice.
- **World State:** One pending restart identity.
- **Evidence:** Interruption and restart execution history.
- **Events:** Setup → interruption/duplicate → re-setup or final execution.
- **Expected:** Preserve one authoritative restart lifecycle.
- **Forbidden:** Duplicate restart execution or conflicting restart teams.
- **Telemetry:** Restart lifecycle and deduplication.
- **PASS:** Each interruption/retry references the same restart identity and a reasoned terminal status; duplicate or stale execution cannot create a second restart, and replay preserves the single authorized outcome.

### CG-007 — Goal-line crossing with unclear last touch
- **Setup:** Multiple contacts precede goal-line crossing.
- **World State:** Harness knows actual contact sequence.
- **Evidence:** Available contact evidence may be ambiguous.
- **Events:** Candidate crossing → evidence evaluation → corner/goal kick/goal decision.
- **Expected:** Do not fabricate last-touch certainty; apply approved uncertainty policy.
- **Forbidden:** Defaulting to corner or goal kick based on arbitrary team priority.
- **Telemetry:** Candidate contacts, confidence/provenance, resolved outcome.
- **PASS:** The ball-crossing geometry, last-touch candidates, source confidence and referee decision are retained; the awarded goal-line restart follows the resolved evidence, or remains uncertain/BLOCKED where evidence is insufficient.

### CG-008 — Goal or offence before restart resolution
- **Setup:** A goal candidate or offence is reported while a corner/goal kick is still pending.
- **World State:** No valid restart execution has occurred.
- **Evidence:** Restart state and incident timestamp.
- **Events:** Pending restart → attempted incident → validation.
- **Expected:** No goal or ordinary live-play offence is accepted before a valid restart puts ball in play.
- **Forbidden:** Presentation-triggered goal while Match State is RestartPending.
- **Telemetry:** Restart authorization/execution and incident ordering.
- **PASS:** The restart-resolution state and incident ordering prove that no goal, possession, score or InPlay mutation is accepted before a valid restart outcome; the pre-restart attempt is rejected and remains auditable.

## 8. Kick-off — RULE-012

### KO-001 — Match and period start
- **Setup:** PreMatch/half-time/extra-time break transitions to kick-off pending.
- **World State:** Teams and kickoff entitlement are set by match setup.
- **Evidence:** Match initialization, period identity, authorized kickoff team.
- **Events:** MatchReady → KickOffPending → RestartAuthorized → MatchStarted/PeriodStarted.
- **Expected:** Correct team and period start; match becomes InPlay only after valid kick-off execution.
- **Forbidden:** Starting clock or live play solely because players are positioned.
- **Telemetry:** Period, kickoff team, authorization, execution.
- **PASS:** Match/period start references valid kick-off authorization and execution, commits once and cannot be triggered by whistle/animation or duplicate delivery.

### KO-002 — Post-goal kick-off
- **Setup:** Goal is confirmed.
- **World State:** Score and scoring team are authoritative.
- **Evidence:** GoalConfirmed and restart entitlement.
- **Events:** GoalConfirmed → RestartAwarded(KickOff) → KickOffExecuted.
- **Expected:** Opposing team receives the restart according to the Laws.
- **Forbidden:** Awarding kickoff before goal confirmation.
- **Telemetry:** Goal decision reference, kickoff team, score snapshot.
- **PASS:** A kick-off is authorized only after a confirmed goal and identifies the team entitled to restart under the applicable Law 8 sequence; disallowed, pending or duplicate goal candidates cannot create a kick-off authorization or mutate the score.

### KO-003 — Incorrect player positions
- **Setup:** One or more players are not in required positions at kick-off.
- **World State:** Player positions at authorization/execution.
- **Evidence:** Position data and applicable procedure.
- **Events:** Setup → position evaluation → authorization or correction.
- **Expected:** Enforce the configured kick-off procedure and applicable consequences.
- **Forbidden:** Starting play while required conditions are unmet.
- **Telemetry:** Position checks and authorization reason.
- **PASS:** Setup evidence checks each applicable player-position condition at execution; any failed condition prevents InPlay and identifies the offending condition.

### KO-004 — Ball not correctly put in play
- **Setup:** Kick-off taker moves/touches ball without satisfying the required execution condition.
- **World State:** Ball stationary/movement and contact evidence.
- **Evidence:** Kick contact and ball movement.
- **Events:** KickOffExecutionCandidate → validation → accepted or invalidated.
- **Expected:** Apply the correct law-defined restart consequence.
- **Forbidden:** Treating any animation or input as valid kick-off.
- **Telemetry:** Execution evidence and resolution.
- **PASS:** The kick-off record proves the required ball movement/ball-in-play condition under Law 8; presentation events and inferred intention cannot substitute.

### KO-005 — Wrong team or duplicate kick-off
- **Setup:** Wrong team attempts kickoff or duplicate kickoff event is delivered.
- **World State:** One authorized kickoff entitlement.
- **Evidence:** Team entitlement and stable restart identity.
- **Events:** Attempt → validation/deduplication → one terminal outcome.
- **Expected:** Reject/resolve invalid attempt under law; never start two match periods.
- **Forbidden:** Duplicate MatchStarted/PeriodStarted transitions.
- **Telemetry:** Authorized team, actor team, restart identity.
- **PASS:** The start record references entitled team and unique execution identity; wrong-team/duplicate attempts create no second transition and preserve original lineage.

## 9. Substitutions — RULE-013

### SUB-001 — Eligible substitution
- **Setup:** Team requests a substitution during a permitted opportunity.
- **World State:** Player is eligible to leave and substitute is eligible to enter.
- **Evidence:** Request, roster, competition allowance and referee authorization.
- **Events:** SubstitutionRequested → Validated → Authorized → PlayerExit → SubstituteEntry → SubstitutionCompleted.
- **Expected:** Roster and active-player state update only through the authorized process.
- **Forbidden:** Changing active roster on UI button press alone.
- **Telemetry:** Outgoing/incoming IDs, opportunity count, authorization.
- **PASS:** Outgoing/incoming identities, eligibility, allowance/opportunity and referee authorization are evidenced; exactly one roster transition and one ledger increment commit.

### SUB-002 — Substitution limit exceeded
- **Setup:** Team has exhausted permitted substitute count or opportunities.
- **World State:** Ruleset-specific counters are authoritative.
- **Evidence:** Prior completed substitutions and opportunity history.
- **Events:** SubstitutionRequested → eligibility check → rejected.
- **Expected:** Reject request when limits are exceeded, unless a configured exception applies.
- **Forbidden:** Using a universal fixed limit independent of competition rules.
- **Telemetry:** Ruleset limit, current count, rejection reason.
- **PASS:** The decision cites competition/ruleset version, allowance and opportunities consumed; acceptance/rejection follows that configuration, not a universal hard-coded limit.

### SUB-003 — Incorrect player enters/leaves
- **Setup:** A player other than the authorized substitute enters or the outgoing player is misidentified.
- **World State:** Actual field participants known to harness.
- **Evidence:** Authorized substitution record and player identity evidence.
- **Events:** Entry attempt → identity validation → correction or law-defined sanction.
- **Expected:** Active roster reflects only legally completed substitution.
- **Forbidden:** Silently reconciling roster to the animation.
- **Telemetry:** Authorized vs observed player IDs, state before/after.
- **PASS:** Entry/exit evidence identifies actual participants and announced pair; mismatch is surfaced, blocks unauthorized roster mutation and preserves original evidence.

### SUB-004 — Simultaneous substitutions
- **Setup:** Multiple players are substituted in one stoppage.
- **World State:** Competition rules determine how counts/opportunities are consumed.
- **Evidence:** All requests and one shared stoppage identity.
- **Events:** Multiple requests → batch validation → authorized transitions.
- **Expected:** Count substitution opportunities as required by configured rules; prevent partial duplicate processing.
- **Forbidden:** Counting each player as a separate opportunity where rules treat the same stoppage as one.
- **Telemetry:** Batch ID, player pairs, opportunity accounting.
- **PASS:** Each simultaneous substitution is counted against adopted rules and recorded as one stoppage batch; all authorized changes commit consistently or a recoverable failure leaves no partial roster.

### SUB-005 — Half-time substitution
- **Setup:** Substitution occurs during half-time.
- **World State:** Match is in HalfTime.
- **Evidence:** Roster eligibility and competition policy.
- **Events:** Request → validation → completion before next period.
- **Expected:** Apply the applicable half-time substitution rules and accounting.
- **Forbidden:** Treating half-time as an ordinary live-play stoppage without checking policy.
- **Telemetry:** Match State, opportunity accounting, roster.
- **PASS:** The half-time roster snapshot reconciles authorized participants and eligibility; next-period start references it with no unapproved roster delta.

### SUB-006 — Time-limited exit protocol
- **Setup:** The 2026/27 Law 3 protocol is effective for this competition; a substitution signal is issued.
- **World State:** Outgoing player exit, incoming substitute and running match clock are tracked.
- **Evidence:** Signal/board time, exit time, boundary location, safety/injury exception and restart time.
- **Events:** Substitution signal → ten-second exit window → exit or timeout → restart → one-minute running-clock interval → first eligible stoppage/entry authorization.
- **Expected:** Outgoing player must leave as quickly as possible even after timeout; substitute cannot enter until the first stoppage after one minute of running time has elapsed following the restart and the referee signals. The substitution cannot be cancelled or the substitute changed. Apply the stated injury/safety exceptions and allow entry if the player is already very close to/crossing the boundary as countdown ends.
- **Forbidden:** Allowing substitute entry immediately after timeout; cancelling/changing the substitution; applying timeout despite a recognized exception; using wall-clock time.
- **Telemetry:** Ruleset/effective date, signal, countdown, exit location/time, exception, running-clock interval, restart and entry signal.
- **PASS:** Timeline records indication, each exit window, exceptions, substitute-entry restriction and first eligible stoppage; protocol consequences match the named rule and no early entry occurs.

### SUB-007 — Substitute enters before outgoing player leaves
- **Setup:** Incoming player attempts entry before required exit/authorization.
- **World State:** Both players' field status is known to harness.
- **Evidence:** Entry/exit crossing events and referee authorization.
- **Events:** Entry attempt → validation → law-defined resolution.
- **Expected:** Apply substitution procedure and any applicable disciplinary/restart consequence.
- **Forbidden:** Counting both players as a valid completed substitution without authorization.
- **Telemetry:** Field-entry/exit timestamps, roster transition.
- **PASS:** Event sequence proves outgoing-player exit before substitute activation unless expressly permitted; active-player count remains unchanged until lawful entry.

### SUB-008 — Duplicate, cancelled or interrupted substitution
- **Setup:** Duplicate request, cancellation or injury/interruption occurs mid-process.
- **World State:** Substitution lifecycle is partially complete.
- **Evidence:** Request identity, authorization and player entry/exit events.
- **Events:** Request → cancellation/interruption/duplicate → final lifecycle resolution.
- **Expected:** Preserve an explicit state; do not count incomplete operation as completed unless rules require it.
- **Forbidden:** Double-counting a substitution or losing the outgoing player's status.
- **Telemetry:** Lifecycle state, request ID, final roster.
- **PASS:** Cancellation/interruption/duplicate inputs resolve to one terminal substitution status per identity; roster and opportunity count reconcile to that status, and replay preserves original-to-terminal lineage.

### SUB-009 — Off-field treatment and assessment protocol
- **Setup:** Under the 2026/27 protocol, a player receives an on-field injury assessment, or an injury causes play to be stopped.
- **World State:** Injured player, team roster, stoppage and restart are authoritative.
- **Evidence:** Assessment/stop reason, player identity, restart time and running match clock.
- **Events:** InjuryAssessment/PlayStoppedForInjury → player required to leave field → restart → one-minute running-clock restriction → re-entry eligibility evaluation.
- **Expected:** Player leaves the field and remains off for one minute of running time after play restarts, subject to the exact protocol and applicable exceptions. Track this separately from a substitution; do not silently remove the player from roster or count a substitution.
- **Forbidden:** Using wall-clock time; allowing early return; treating temporary off-field status as a completed substitution or permanent unavailability.
- **Telemetry:** Injury incident, assessment flag, exit, restart, running-clock interval, re-entry authorization.
- **PASS:** Timeline records one-minute interval, Law 5 exceptions, substitution status and re-entry opportunity; availability changes only at authorized transitions and substitution history changes only on completed substitution.

## 10. Match suspension and abandonment — RULE-014

### ABN-001 — Temporary suspension
- **Setup:** Referee suspends play due to an interruption.
- **World State:** Match is InPlay or Stoppage.
- **Evidence:** Authorized suspension reason and time.
- **Events:** MatchSuspended → MatchResumed.
- **Expected:** Match remains incomplete; clock and restart state follow configured policy.
- **Forbidden:** Treating every suspension as abandonment or match completion.
- **Telemetry:** Suspension reason, start/end, state snapshots.
- **PASS:** Suspension/resumption share match identity and ordered history; clock, score, disciplinary state and restart context reconcile to suspension checkpoint without duplicate events.

### ABN-002 — Abandonment decision
- **Setup:** Circumstances meet the applicable abandonment policy.
- **World State:** Match cannot continue under the applicable conditions.
- **Evidence:** Authorized referee/competition decision and ruleset.
- **Events:** MatchSuspended → MatchAbandoned → result disposition pending/authorized.
- **Expected:** Abandonment is distinct from normal completion; result handling follows competition policy.
- **Forbidden:** Automatically awarding a win or final score without authority/ruleset.
- **Telemetry:** Decision authority, reason, ruleset clause, result status.
- **PASS:** Abandonment records authorized decision, cause, effective time, terminal status and competition disposition; unresolved result stays explicitly unresolved.

### ABN-003 — Minimum player threshold
- **Setup:** Team falls below the minimum player requirement.
- **World State:** Active player count is authoritative and timestamped.
- **Evidence:** Dismissals, injuries, departures and applicable law.
- **Events:** PlayerUnavailable/PlayerSentOff → player-count evaluation → continue/stop decision.
- **Expected:** Apply the seven-player baseline while excluding temporary dismissals and one-minute periods off the field connected with the Time-limited substitution protocol or Off-field treatment and assessment protocol, as expressly stated in 2026/27 Law 3. Apply only sourced IFAB-permitted category modifications. Where a team deliberately leaves and its count excluding those stated statuses falls below seven, play need not stop immediately solely for that departure, but must not resume after the ball goes out while it remains below the applicable minimum. Competition regulations govern delegated result/forfeit consequences.
- **Forbidden:** Treating the minimum as an arbitrary competition slider, inferring active-player count from visual visibility, or applying a temporary exception outside its stated scope.
- **Telemetry:** Team counts, deliberate-departure state, temporary protocol/exception, rule source, competition consequence and decision.
- **PASS:** Player-count evidence applies seven-player baseline after only express Law 3 exclusions, records qualifying category modification and deliberate departure, and separates no-resume from competition result/forfeit disposition.

### ABN-004 — External interference or safety incident
- **Setup:** External agent, environment or safety incident interrupts match.
- **World State:** Match simulation detects an interruption condition.
- **Evidence:** Authorized referee/official decision; event classification.
- **Events:** MatchSuspended → resume or abandonment decision.
- **Expected:** Choose temporary suspension or abandonment according to authority and competition rules.
- **Forbidden:** AI inventing a competition result or treating external agent as a player.
- **Telemetry:** Incident category, authority, decision path.
- **PASS:** Interference/safety evidence, decision authority and competition disposition clause link to suspension/abandonment; every state/result change has one cause and auditable effective time.

### ABN-005 — Abandonment after match has ended
- **Setup:** A post-match report or event is received after MatchCompleted/ResultFinalized.
- **World State:** Match is already terminal.
- **Evidence:** Event timestamp and authorized correction policy.
- **Events:** MatchCompleted → late report → correction/review path if permitted.
- **Expected:** Do not reopen or rewrite terminal state without an explicit authorized procedure.
- **Forbidden:** Silent score/result mutation.
- **Telemetry:** Terminal-state guard, late event, correction reference.
- **PASS:** After terminal completion, stale suspension/abandonment inputs cause no mutation; an authorized correction must identify authority, reason, target state and link to the immutable original terminal record.

### ABN-006 — Duplicate abandonment and replay
- **Setup:** Same abandonment decision is delivered more than once or replayed.
- **World State:** One abandonment incident.
- **Evidence:** Stable decision identity and provenance.
- **Events:** MatchAbandoned repeated/replayed.
- **Expected:** One terminal transition and consistent result disposition.
- **Forbidden:** Duplicate abandonment records with conflicting outcomes.
- **Telemetry:** Deduplication, terminal-state snapshot, replay hash/reference.
- **PASS:** Repeated abandonment with the same identity/checkpoint leaves exactly one terminal result and one terminal transition; conflicting identities are surfaced for resolution rather than merged or counted twice.

## 11. Referee positioning and observation capability — RULE-016

> These tests evaluate whether the referee can obtain usable evidence. They do not require the referee to be omniscient or to physically simulate every human officiating convention. Any assistant referee, additional assistant referee, goal-line technology or VAR capability must be explicitly enabled by the competition configuration.

### REF-POS-001 — Referee sightline unobstructed
- **Setup:** Incident occurs within the referee's configured observation capability.
- **World State:** Harness knows exact incident.
- **Evidence:** Referee position/orientation and available observation channels.
- **Events:** Incident → observation/evidence capture → rule evaluation.
- **Expected:** Evidence can be acquired through an authorized channel.
- **Forbidden:** Reading hidden World State directly.
- **Telemetry:** Observer pose, channel, evidence provenance.
- **PASS:** Evidence identifies referee observation sources, timestamps and authorized channels; no unobserved World State fact appears in decision provenance.

### REF-POS-002 — Referee sightline obstructed
- **Setup:** Players or other objects occlude the incident.
- **World State:** Incident is known only to harness unless another authorized observer captures it.
- **Evidence:** Occlusion and alternate observer evidence if enabled.
- **Events:** Incident → partial/failed observation → other authorized evidence or uncertainty.
- **Expected:** Referee decision reflects available evidence; no omniscient certainty.
- **Forbidden:** Automatically knowing the exact contact/foul because it exists in World State.
- **Telemetry:** Occlusion, confidence/quality, evidence source.
- **PASS:** Occluded fact is unavailable to decision path unless an authorized assistant/technology/communication channel supplies it; direct observation is distinguished from inference/unavailability.

### REF-POS-003 — Referee distance and viewing angle
- **Setup:** Incident occurs at varying distance and angle.
- **World State:** Same incident is replayed under different referee poses.
- **Evidence:** Pose, line of sight, supported perception capabilities.
- **Events:** Observation capture → evidence quality assessment.
- **Expected:** Observation quality may vary according to validated perception model.
- **Forbidden:** Inventing numeric visibility thresholds without prototype evidence.
- **Telemetry:** Pose and qualitative/approved quality measure.
- **PASS:** The fixture records referee location, viewing angle, obstruction and relevant incident evidence; the model's output is compared with the approved qualitative positioning policy, while any unapproved numeric parameter is explicitly excluded from PASS claims.

### REF-POS-004 — Assistant referee or additional official evidence
- **Setup:** An authorized additional official has a different viewpoint.
- **World State:** Multiple observer poses and observation records.
- **Evidence:** Observer identity, role, observation time and source.
- **Events:** ObservationCaptured from multiple sources → evidence reconciliation.
- **Expected:** Use only enabled and authorized officials; retain source identity and conflicting observations.
- **Forbidden:** Treating all observers as interchangeable or merging contradictory evidence without trace.
- **Telemetry:** Source, role, timestamp, conflict resolution.
- **PASS:** Each official contribution records source identity, observation time, communicated content and authority; decision cites only received admissible contributions and preserves conflicts.

### REF-POS-005 — Technology-assisted evidence
- **Setup:** Goal-line technology, VAR or other permitted technology is enabled by ruleset.
- **World State:** Incident is within that technology's authorized scope.
- **Evidence:** Technology output, system identity/version and integrity status.
- **Events:** Technology signal → eligible decision/review process.
- **Expected:** Technology is used only for enabled scope and does not exceed its authority.
- **Forbidden:** Using a goal-line signal to decide an unrelated foul, or invoking VAR when disabled.
- **Telemetry:** Technology capability, version, scope, evidence and decision link.
- **PASS:** Technology evidence is accepted only when enabled and within authorized review scope; source, timing, availability and decision authority are recorded.

### REF-POS-006 — Conflicting or missing observer evidence
- **Setup:** Referee and assistant/technology evidence conflict or one source is unavailable.
- **World State:** Harness knows true event; decision inputs remain conflicting/incomplete.
- **Evidence:** Source-specific observations, freshness and validity.
- **Events:** Evidence collection → conflict/quality evaluation → decision or unresolved state.
- **Expected:** Apply approved evidence hierarchy/process; if none exists, retain uncertainty and flag dependency.
- **Forbidden:** Arbitrary source priority or silent overwrite.
- **Telemetry:** Conflict set, source validity, selected evidence, rationale.
- **PASS:** Missing/conflicting reports remain separately represented with provenance/uncertainty; resolution is reproducible from received evidence without hidden ground truth.

## 12. Advantage — RULE-006 supplementary acceptance

### ADV-001 — Advantage candidate without material benefit
- **Setup:** Foul occurs; play continues briefly but no meaningful benefit follows.
- **World State:** Ball/team context changes after the offence.
- **Evidence:** Original foul and subsequent play context.
- **Events:** FoulCommitted → AdvantagePlayed → AdvantageNotMaterialized → restart resolution.
- **Expected:** Apply the law-defined return-to-offence decision where appropriate.
- **Forbidden:** Assuming any continuation means advantage succeeded.
- **Telemetry:** Offence reference, advantage state transitions, restart.
- **PASS:** Offence candidate, advantage assessment, continuation and eventual sanction/restart share causal incident reference; no invented material-benefit condition and exactly one resolution.

### ADV-002 — Advantage materializes
- **Setup:** Foul occurs and the team obtains a meaningful benefit.
- **World State:** Subsequent play creates a genuine advantage.
- **Evidence:** Foul and subsequent play evidence.
- **Events:** FoulCommitted → AdvantagePlayed → AdvantageMaterialized → AdvantageResolved.
- **Expected:** Continue under the applicable law; do not return to the original offence without a lawful basis.
- **Forbidden:** Automatically stopping play after a fixed arbitrary duration.
- **Telemetry:** Materialization rationale and closure.
- **PASS:** Evidence records offence, advantage decision, subsequent material benefit/lack and resulting state; final state follows applicable Law 5/12 branch without invented fixed duration.

### ADV-003 — New offence during advantage
- **Setup:** A second offence occurs before the first advantage lifecycle resolves.
- **World State:** Two incident identities and sequence.
- **Evidence:** Evidence for both offences.
- **Events:** First Foul → Advantage → Second Incident → rule evaluation.
- **Expected:** Resolve incidents in legally correct order and determine the appropriate sanction/restart.
- **Forbidden:** Overwriting the first offence with the second without causal record.
- **Telemetry:** Incident chain, ordering, final decision.
- **PASS:** Original and subsequent offences retain distinct identities and ordered timestamps; the decision cites the applicable priority/consequence for both, and only the final authorized restart commits.

### ADV-004 — Advantage with disciplinary sanction
- **Setup:** Offence warrants disciplinary action but advantage is applied.
- **World State:** Match continues under advantage.
- **Evidence:** Offence category and subsequent stoppage opportunity.
- **Events:** FoulCommitted → AdvantagePlayed → CardAwarded at lawful time.
- **Expected:** Apply sanction timing under the relevant law.
- **Forbidden:** Dropping the card because play continued.
- **Telemetry:** Offence/card relation, timing and reason.
- **PASS:** Original misconduct and advantage remain linked; deferred sanction is issued at lawful opportunity exactly once and continuation does not erase its basis.

### ADV-005 — Advantage near period end
- **Setup:** Advantage candidate occurs close to period end.
- **World State:** Clock and incident lifecycle overlap.
- **Evidence:** Clock, foul and subsequent play evidence.
- **Events:** Foul → Advantage → period-end evaluation → final resolution.
- **Expected:** Apply both advantage and period-end law; no generic timer shortcut.
- **Forbidden:** Ending period in a way that discards a legally required incident resolution.
- **Telemetry:** Clock/advantage ordering and decision references.
- **PASS:** Period-end/advantage evidence identifies live advantage and resolving event; final result/period state follows active Law and replays from same evidence.

### ADV-006 — Duplicate advantage lifecycle event
- **Setup:** AdvantagePlayed or AdvantageEnded is delivered twice.
- **World State:** One original offence.
- **Evidence:** Stable incident and lifecycle identity.
- **Events:** Duplicate lifecycle event → idempotent handling.
- **Expected:** One advantage state transition per logical transition.
- **Forbidden:** Reopening a resolved advantage or awarding multiple restarts.
- **Telemetry:** Event identity, prior/current state, dedupe result.
- **PASS:** Duplicate lifecycle messages retain one incident/decision identity and produce one terminal advantage outcome; event order, restart and deferred sanction remain auditable after replay.

## 13. VAR-specific acceptance supplement — RULE-015

### VAR-011 — Clearly incorrect corner award (competition option)
- **Setup:** VAR protocol is enabled and the competition has opted into review of clearly incorrect corner-kick awards; review can be completed immediately without delaying the restart.
- **World State:** Corner award is incorrect; harness retains exact last-touch/boundary truth.
- **Evidence:** Authorized review evidence, review eligibility, restart state and timing.
- **Events:** CornerAwarded → immediate VAR check/review → confirm or correct before restart execution.
- **Expected:** Correct only within the enabled competition option and only where clear evidence permits immediate review without delaying the restart; preserve original decision and correction lineage.
- **Forbidden:** Treating corner review as universally available; reviewing after restart execution under this option; overturning on inconclusive evidence.
- **Telemetry:** Competition option, review timing, restart execution state, evidence source, final restart and correction link.
- **PASS:** The record proves VAR deployment/competition option is enabled, the corner decision is within authorized review scope and the error is clearly incorrect; correction occurs immediately before restart without delaying it, otherwise original award stands with full audit history.

### VAR-012 — Clearly incorrect second-yellow-card dismissal
- **Setup:** VAR protocol is enabled; a player is dismissed after a second yellow card and clear evidence establishes that the second caution was clearly incorrect.
- **World State:** Both caution decisions, player identity and dismissal state are authoritative.
- **Evidence:** Original caution decision, incident evidence and review eligibility.
- **Events:** Second CardAwarded → PlayerSentOff → VAR review → confirm/overturn → disciplinary and roster reconciliation.
- **Expected:** Review is available for a clearly incorrect second-yellow-card dismissal under the 2026/27 protocol; correction preserves both original decision and final disciplinary state.
- **Forbidden:** Treating every second-yellow decision as automatically reviewable without clear error; erasing the original card event; restoring player eligibility twice.
- **Telemetry:** Both card identities, dismissal, review evidence, final status and state reconciliation.
- **PASS:** The evidence proves the second caution and dismissal are clearly incorrect within authorized VAR review scope; corrected disciplinary/roster state is committed once and original decision plus correction lineage remain auditable.

### VAR-013 — Mistaken identity involving either team
- **Setup:** A player is cautioned/sent off for an offence committed by another player of either team; VAR protocol is enabled and evidence is clear.
- **World State:** Actual offender and sanctioned player are distinct.
- **Evidence:** Incident evidence, player identities, sanction and review eligibility.
- **Events:** CardAwarded → VAR review → identity correction → disciplinary/roster reconciliation.
- **Expected:** Correct mistaken identity within the 2026/27 VAR scope, including the applicable wrong-team case; retain original decision and correction link.
- **Forbidden:** Restricting review only to a same-team identity error where the protocol permits either team; silently moving the sanction.
- **Telemetry:** Actual offender, originally sanctioned player, teams, review evidence and final attribution.
- **PASS:** The review record identifies the mistaken player and evidence supporting correct identity; only the authorized sanction attribution is corrected, roster/disciplinary state reconciles once, and original/correction lineage remains intact.

## 14. Cross-rule interaction test requirements

All interaction tests must carry both rule references and one causal incident graph.

| ID | Scenario | Required assertions |
|---|---|---|
| INT-001 | Offside then goal | Reference moment, involvement, goal candidate/confirmation and restart agree |
| INT-002 | Foul in penalty area | Offence location and penalty eligibility use same authoritative incident |
| INT-003 | Advantage then goal | Original foul, advantage lifecycle and goal outcome remain linked |
| INT-004 | VAR overturns goal | Score correction is idempotent; original decision remains auditable |
| INT-005 | VAR overturns penalty | Restart and Match State reconcile once |
| INT-006 | Sending-off and minimum-player threshold | Card, active roster and continuation/abandonment agree |
| INT-007 | Ball out near foul | Stoppage ordering and restart entitlement are resolved without double award |
| INT-008 | Goal attempt before valid restart | No goal/live-play mutation before ball is legally in play |
| INT-009 | Period end during penalty | Clock and penalty laws resolve in correct order |
| INT-010 | Multiple decisions from one incident | Each decision has identity, authority and causal link |

## 15. Acceptance execution evidence

Each test run must retain:
- Test harness scenario input and version.
- Competition ruleset identity/version.
- Initial and final authoritative Match State snapshots.
- Evidence records with provenance and timestamps.
- Logical event/decision trace.
- Assertions and pass/fail output.
- Error classification for failures.
- Replay reference or reproducibility record.
- Build/runtime identity when implemented.

Do not claim a scenario PASS from a manually observed animation or a screenshot alone.

## 16. Coverage and traceability

| Rule group | Scenario range | Planned count |
|---|---|---:|
| Match Clock | CLK-001–006 | 6 |
| Ball In/Out | BAL-001–006 | 6 |
| Cards | CARD-001–008 | 8 |
| Free Kicks | FK-001–006 | 6 |
| Throw-ins | TI-001–006 | 6 |
| Corner/Goal Kick | CG-001–008 | 8 |
| Kick-off | KO-001–005 | 5 |
| Substitutions and injury exit/return | SUB-001–009 | 9 |
| VAR protocol additions | VAR-011–013 | 3 |
| Abandonment | ABN-001–006 | 6 |
| Referee Positioning | REF-POS-001–006 | 6 |
| Advantage | ADV-001–006 | 6 |
| **Total expanded in this draft** |  | **75** |

This supplements the earlier OFF/FOU/GOAL/PEN/VAR scenario sets. It does not mean all 16 rule groups are fully accepted; implementation, boundary coverage, interaction execution and replay evidence remain pending.

## 17. Law source and version control

Baseline law reference for this draft: **IFAB Laws of the Game 2026/27**, subject to the competition's effective date and approved ruleset.

Relevant source notes:
- Law 7: periods, half-time and allowance for time lost.
- Law 3: player eligibility, minimum players and competition-defined substitution limits/opportunities.
- Law 8: kick-off and restarts.
- 2026/27 changes effective from 1 July 2026 (or earlier where competitions choose to implement) include the five-second throw-in/goal-kick countdown, time-limited substitution exit, off-field injury assessment, and VAR scope changes, including optional immediate review of clearly incorrect corner awards, clearly incorrect second-yellow dismissals and mistaken identity. The incorrectly awarded corner review is explicitly a competition option and must be completed immediately without delaying the restart. The substitution exit protocol includes stated injury/safety exceptions and a one-minute running-clock delay before substitute entry after timeout.

Official references:
- IFAB Laws of the Game documents: https://theifab.com/laws-of-the-game-documents/
- IFAB 2026/27 law changes announcement (28 February 2026): https://www.theifab.com/news/the-ifab-introduces-further-measures-to-improve-match-flow-and-player-behaviour/
- IFAB 2026/27 Law 7 text: https://downloads.theifab.com/downloads/laws-of-the-game-202627-single-pages?l=en#page=93
- IFAB 2026/27 Law 3 text: https://downloads.theifab.com/downloads/laws-of-the-game-202627-single-pages?l=en#page=59
- IFAB 2026/27 Law 8 text: https://downloads.theifab.com/downloads/laws-of-the-game-202627-single-pages?l=en#page=97
- IFAB time-limited substitution protocol: https://theifab.com/laws/latest/time-limited-substitution-protocol/
- IFAB off-field treatment and assessment protocol: https://theifab.com/laws/latest/off-field-treatment-and-assessment-protocol/
- IFAB throw-in and goal-kick countdown protocol: https://theifab.com/laws/latest/throw-in-and-goal-kick-countdown-protocol/

The 2026/27 protocols must be gated by effective date, competition adoption and ruleset configuration. Do not assume every competition enables every optional protocol.

## 18. Open dependencies and non-goals

| Dependency | Required clarification | Owner |
|---|---|---|
| Match clock and event order | Authoritative simulation clock, tick/order and replay semantics | Session 02 |
| State ownership | Match State, roster, score and restart ownership | Session 02 |
| Rule provenance | Ruleset identity, version, effective date and overrides | Session 04 |
| Player identity/availability | Player data semantics and missingness | Session 05 |
| Event consumption | Presentation-facing event and correction handling | Session 07 |
| Competition policy | VAR options, substitutions, abandonment and format | Session 01 |

Explicit non-goals:
- No physical event schema/API freeze.
- No numeric spatial/time tolerances.
- No AI referee perception coefficients.
- No implementation or Unreal changes.
- No CI/runtime acceptance claim.
- No canonical Project Control modification.

## 19. Status

All 75 scenarios in this document are **PROPOSED test definitions**. They have not been implemented or executed. Rule interpretation must be reviewed against the target competition ruleset and Session 04's provenance model. Cross-session contracts remain subject to Session 02/04/05/07 review and Session 01 approval.


## 20. Expanded 75-case assertion and state-transition audit (proposed)

### 20.1 Static completeness result

A structural audit of the 75 expanded scenarios in §10–13 identified exactly 75 scenario headings across the declared ranges. Each of the 75 contains all eight documented elements: Setup, World State, Evidence, Events, Expected, Forbidden, Telemetry and PASS. No scenario was missing one of those eight structural labels in the audited text.

| Scenario family | Count | IDs | Structural result |
|---|---:|---|---|
| Match Clock | 6 | CLK-001..006 | 6/6 complete |
| Ball In/Out | 6 | BAL-001..006 | 6/6 complete |
| Cards | 8 | CARD-001..008 | 8/8 complete |
| Free Kicks | 6 | FK-001..006 | 6/6 complete |
| Throw-ins | 6 | TI-001..006 | 6/6 complete |
| Corner / Goal Kick | 8 | CG-001..008 | 8/8 complete |
| Kick-off | 5 | KO-001..005 | 5/5 complete |
| Substitutions / injury | 9 | SUB-001..009 | 9/9 complete |
| Abandonment | 6 | ABN-001..006 | 6/6 complete |
| Referee positioning | 6 | REF-POS-001..006 | 6/6 complete |
| Advantage | 6 | ADV-001..006 | 6/6 complete |
| VAR 2026/27 supplement | 3 | VAR-011..013 | 3/3 complete |
| **Total** | **75** |  | **75/75 structural labels present** |

This is a source-text structure check only. It does not establish that the law interpretation is correct for every competition, that each oracle is sufficiently observable in an implementation, or that any test has been executed.

### 20.2 Per-scenario verdict mapping

For every ID listed in §20.1, apply the following verdict mapping to that scenario's existing Expected, Forbidden, Evidence, Telemetry and PASS statements:

- **PASS:** all mandatory expected conditions are observed; the scenario's PASS statement is satisfied; no forbidden behavior occurs; applicable ruleset/configuration and authoritative state transition are evidenced.
- **FAIL:** a forbidden behavior occurs, a mandatory expected condition is violated, an unauthorized actor/system changes authoritative state, or the final state contradicts the applicable law/ruleset.
- **BLOCKED:** a required authority, competition option, ruleset provenance, clock/order, state-owner or event contract is not available. Record the exact dependency and owner from §18; do not treat a skipped prerequisite as a pass.
- **INCONCLUSIVE:** the scenario was attempted/reviewed but evidence is insufficient to distinguish PASS from FAIL, including missing observer provenance, pre/post state, causal ordering or replay reference.

Each scenario must retain its own verdict. A family-level or suite-level PASS cannot hide an individual FAIL, BLOCKED or INCONCLUSIVE result. No current scenario receives an execution verdict from this documentation audit.

### 20.3 State-transition assertion overlay

For each scenario, the test record must explicitly compare the following logical checkpoints, as applicable:

1. **Precondition snapshot:** authoritative Match State, ball/restart state, roster/disciplinary state, period/clock and active incident references before the stimulus.
2. **Evidence set:** referee/technology/observer evidence actually available, with source, authority, validity and time; harness-only truth remains separate.
3. **Decision record:** candidate/decision identity, rule reference, ruleset version/effective date, decision authority and rationale/provenance.
4. **Transition request:** requested state change and its causal link to the decision; request is not itself proof of commitment.
5. **Committed transition:** authoritative state owner confirms the resulting state exactly once.
6. **Postcondition snapshot:** resulting state is consistent with the rule, including score, possession/restart, player eligibility, sanctions, period status and incident lifecycle where relevant.
7. **Negative assertions:** no duplicate restart/score/card/substitution/terminal transition; no silent rewrite of historical decision; no state mutation from presentation or unauthorized AI.
8. **Replay/correction:** where replay or correction applies, preserve original decision, correction identity, causal lineage and reconciled final state.

These are logical checkpoints, not a mandated physical event order, API, schema, clock representation or implementation architecture. Session 02 must own the authoritative state/clock/event contracts; Session 04 must own ruleset provenance and competition-law configuration; Session 01 must resolve competition policy where applicable.

### 20.4 Competition and law applicability gate

Before executing a scenario, capture the competition ruleset identity/version, effective date, competition option flags and any approved local competition modifications. In particular, VAR-011 is conditional on the optional corner-review protocol; VAR-012 and VAR-013 require the relevant 2026/27 protocol scope and clear review eligibility. SUB-006 and SUB-009 must use the applicable effective/adopted protocols. TI-005 and CG-005 apply under the adopted 2026/27 Laws when unfair/deliberate delay is identified; they are not competition opt-ins and must not run as unconditional timers.

If applicability cannot be established, verdict is BLOCKED, not PASS. If configuration is known but source evidence or resulting state cannot be inspected, verdict is INCONCLUSIVE. A test fixture must not silently substitute a default competition policy.

### 20.5 Audit limitations and status

- 75/75 scenarios have the eight structural labels listed in §20.1.
- Per-scenario verdict semantics and state-transition checkpoints are now defined by this overlay; physical observation paths and implementation-specific assertion code remain open.
- No numeric tolerance, referee perception coefficient, event schema, state ownership or competition option is approved here.
- All 75 scenarios remain **PROPOSED / NOT RUN**. This audit is not legal sign-off, runtime verification, CI evidence or acceptance.

## 21. IFAB 2026/27 amendment-to-scenario applicability audit (proposed)

### 21.1 Source baseline and classification

This supplement compares the 2026/27 IFAB amendment summary and Circular No. 32 with the existing 75-case supplemental suite and the earlier OFF/FOU/GOAL/PEN/VAR scenario families. It is a **coverage and applicability audit**, not a legal opinion or competition approval.

Classification used below:
- **BASELINE LAW** — apply when the selected competition ruleset has adopted the relevant 2026/27 edition and effective date.
- **CONDITIONAL FORMAT** — applies only to the match category/format stated by IFAB (for example senior ‘A’ international friendlies).
- **COMPETITION OPTION** — enabled only when the competition adopts the option; absence of the option must not be treated as an error.
- **TRANSITIONAL / FUTURE EFFECTIVE DATE** — apply only under the stated effective-date transition or future protocol date.
- **TRIAL / NOT A UNIVERSAL RULE** — do not implement as a universal rule unless a later approved ruleset adopts it.

The 2026/27 edition takes effect on 1 July 2026; competitions starting before that date may implement the changes earlier or delay implementation until no later than the start of their next competition. The ruleset fixture must therefore record the actual competition start/effective-date decision, not infer it from the calendar date alone.

### 21.2 Amendment-to-existing-coverage crosswalk

| IFAB amendment / subject | Source law / protocol | Existing candidate coverage | Classification | Audit finding |
|---|---|---|---|---|
| Throw-in five-second countdown and change of restart if delayed | Law 15 / countdown protocol | TI-005 | BASELINE LAW after applicable adoption | Candidate exists; assertion must verify opposing throw-in from the same position, not merely a generic turnover. |
| Goal-kick five-second countdown and corner award if delayed | Law 16 / countdown protocol | CG-005 | BASELINE LAW after applicable adoption | Candidate exists; assert corner side closest to original goal-kick position. |
| Ten-second outgoing-player exit and one-minute running-clock delay before substitute entry | Law 3 / time-limited substitution protocol | SUB-006, SUB-007 | BASELINE LAW after applicable adoption, with stated exceptions | Candidate exists; verify clock start at restart, first eligible stoppage after one minute, and exception handling. |
| Off-field treatment/assessment and one-minute return restriction | Law 5 / off-field treatment protocol | SUB-009 | BASELINE LAW after applicable adoption, with stated exceptions | Candidate exists; exception branches and running-clock semantics need explicit oracle. |
| VAR review of clearly incorrect second-yellow dismissal | VAR protocol | VAR-012 | BASELINE LAW within VAR protocol scope | Candidate exists; must preserve review eligibility and correction lineage. |
| VAR review of mistaken identity where another player committed the offence | VAR protocol | VAR-013 | BASELINE LAW within VAR protocol scope | Candidate exists; must distinguish identity correction from changing the underlying offence decision. |
| Optional immediate review of clearly incorrect corner award | VAR protocol | VAR-011 | COMPETITION OPTION | Candidate exists; option and “immediately / without delaying restart” gate must be explicit. |
| Eight substitutes, or up to eleven by agreement, in senior ‘A’ international friendlies; three substitution opportunities | Law 3 | SUB-001, SUB-002, SUB-004 | CONDITIONAL FORMAT | Existing generic substitution cases do not independently prove this narrow format/consent/opportunity combination. Add LAW26-27-009. |
| Safe, securely covered non-dangerous accessories permitted | Law 4 | No dedicated case in the 75-case set | BASELINE LAW | Coverage gap. Add LAW26-27-001; do not model every accessory as automatically prohibited. |
| Advantage may apply after an incorrectly taken restart once the ball is in play | Law 5 | ADV-001..006, FK/TI/CG restart cases | BASELINE LAW | No dedicated combined oracle. Add LAW26-27-002 to test incorrect restart + ball in play + advantage decision. |
| Dropped ball goes to team that would have retained/gained possession, including team that would have taken restart if ball would have gone out; interference location rule | Law 8 | No dedicated dropped-ball case in the 75-case set | BASELINE LAW | Coverage gap. Add LAW26-27-003 and LAW26-27-004 as distinct possession and interference-location cases. |
| Accidental double touch by penalty taker | Law 10 / Law 14; Circular 31 clarification incorporated | PEN family; no explicit dedicated case identified in 75-case supplement | BASELINE LAW | Coverage gap unless earlier PEN suite explicitly asserts this exact case. Add LAW26-27-005 and LAW26-27-006 for match penalty and shoot-out contexts, keeping their consequence tables distinct. |
| No automatic caution for kicker when kicker and goalkeeper offend simultaneously | Law 10 / Law 14 | PEN family; no explicit dedicated case identified | BASELINE LAW | Coverage gap. Add LAW26-27-007; do not infer an automatic caution from the simultaneous-offence branch. |
| No caution for DOGSO if advantage is played and a goal is scored; attackers added to DOGSO considerations | Law 12 | ADV-002/004 and FOU family | BASELINE LAW | Existing broad cases do not isolate both sanction consequence and attackers consideration. Add LAW26-27-008 as a combined controlled pair or linked assertions. |
| Referee / assistant / fourth-official body cameras | Law 5 / Law 6 | REF-POS-005 | COMPETITION OPTION | Existing technology-assisted evidence case is broad; add optional provenance branch within LAW26-27-010. Camera footage is not automatically available or authoritative in competitions that do not provide it. |
| Technology for VAR, ball in/out (including GLT) and offside (including semi-automated offside) | Laws 5/6 and relevant protocols | REF-POS-005; OFF/GOAL/VAR families | COMPETITION OPTION / approved technology deployment | Candidate exists but needs option-availability and source-authority checks; add LAW26-27-011. Technology must not silently become universal ground truth. |
| ‘Only the captain’ protocol compulsory for all competitions from 1 July 2027 | Law 5 guidelines / IFAB decision | No dedicated case in 75-case set | TRANSITIONAL / FUTURE EFFECTIVE DATE | Not a mandatory 2026/27-season behavior before its stated date. Add LAW26-27-012 as a date-gated configuration test; do not activate early absent approved earlier adoption. |
| Minimum seven players and exceptions for temporary dismissal / temporary substitution and off-field treatment protocols | Law 3 (current 2026/27 text) | ABN-003, SUB-006, SUB-009 | BASELINE LAW with explicit exceptions | ABN-003 must not apply a naive fixed threshold while an IFAB-stated temporary exception is active. Add LAW26-27-013 to verify threshold plus exceptions and competition consequence. |
| Law 12 disciplinary text: current excessive-delay caution examples include feigning a throw-in then leaving it to a team-mate, delaying exit for substitution, excessive restart delay and taking a free kick from the wrong position to force a retake; five-second protocol expiry itself does not create an automatic caution | Law 12; Laws 3, 15, 16 and protocols | CARD-006, TI-005, SUB-006, ADV-002/004 | BASELINE LAW | LAW26-27-014 tests the current examples and separates excessive delay from ordinary setup time and countdown expiry. |
| Competition option: sending-off for covering the mouth while communicating with an opponent in a provocative, derisory or inflammatory manner/situation | Law 12 | CARD / disciplinary cases | COMPETITION OPTION (additional change approved 28 April 2026) | No universal send-off; add LAW26-27-016 and gate by explicit competition adoption. |
| Competition option: sending-off for leaving the field in protest or instructing/encouraging players to leave in protest at a referee decision (including continuation/restart after review); team official instruction/encouragement also in scope | Law 12 | ABN / disciplinary cases | COMPETITION OPTION (additional change approved 28 April 2026) | No universal send-off; add LAW26-27-015 and gate by explicit competition adoption. |
| Abandoned match replay default; competition rules/organisers may determine otherwise; team responsible for abandonment due to fewer than seven players will in principle forfeit, subject to competition regulations | Law 7 | ABN-002, ABN-003 | BASELINE LAW with competition override | Existing generic abandonment case needs explicit replay default and responsible-team consequence; add LAW26-27-017. |
| Multiple substitutions during same stoppage: ten-second exit window measured from the last substitution indicated; safety/security/injury exception | Law 3 / time-limited substitution protocol | SUB-004, SUB-006 | BASELINE LAW after applicable adoption, with stated exceptions | Add LAW26-27-018 to avoid applying the timer independently from each board/signal. |
| Injury exit exception where injury results from physical offence punished by YC/RC; specified Law 5 cases may remain after assessment/treatment | Law 5 / off-field treatment protocol | SUB-009 | BASELINE LAW with explicit exceptions | Add LAW26-27-019 to prevent universal forced exit/one-minute absence where exception applies. |
| Cooling-off periods and other continuing trials | IFAB Circular No. 32, “Other matters” | None | TRIAL / NOT A UNIVERSAL RULE | Explicitly out of baseline implementation unless a later approved competition/ruleset adopts a trial. Do not add as universal match rule. |

### 21.3 Supplemental logical assertion records

The following records close the static coverage gaps identified above. They are **PROPOSED / NOT RUN** and do not freeze physical event schemas, time units, evidence channels or state ownership.

#### LAW26-27-001 — Safe covered accessory
- **Fixture:** Ruleset identifies the 2026/27 edition; player wears a non-dangerous accessory that is safely and securely covered. Include a paired unsafe/uncovered or dangerous case.
- **Stimulus:** Equipment inspection and referee decision.
- **PASS:** Safe, securely covered, non-dangerous accessory is not rejected solely because it is an accessory; a dangerous item must be removed and cannot be made permissible by taping or covering it.
- **FAIL:** All accessories are categorically rejected, or an unsafe item is accepted without the required assessment.
- **Evidence:** Ruleset version, equipment classification, safety/cover assessment, decision and player participation state.
- **BLOCKED:** Safety classification or competition-specific equipment rule is not supplied.
- **INCONCLUSIVE:** Decision is recorded but the relevant item/safety evidence is unavailable.

#### LAW26-27-002 — Advantage after incorrectly taken restart
- **Fixture:** Restart has been incorrectly taken, but the ball is in play; a subsequent offence/advantage opportunity is controlled in a paired scenario.
- **Stimulus:** Referee evaluates whether advantage may be applied under the 2026/27 clarification.
- **PASS:** The incorrect restart does not automatically prevent a lawful advantage decision once the ball is in play; the original restart defect and subsequent decision remain causally linked.
- **FAIL:** System always stops play solely because the restart was incorrect, or treats advantage as proof the original restart was valid.
- **Evidence:** Restart type/procedure, ball-in-play state, incident sequence, advantage decision and final restart/state.
- **BLOCKED:** Ball-in-play or restart-validity authority is unresolved.
- **INCONCLUSIVE:** Causal ordering cannot distinguish restart defect from subsequent incident.

#### LAW26-27-003 — Dropped-ball possession entitlement
- **Fixture:** Play is stopped for a reason not otherwise requiring a restart; controlled cases where one team would have retained/gained possession, including a ball that would have gone out and led to that team's restart.
- **Stimulus:** Referee resolves dropped-ball recipient under the configured Law 8 text.
- **PASS:** Dropped ball is awarded to the team that would have retained/gained possession, including the team that would have taken the restart in the specified would-have-gone-out case.
- **FAIL:** Recipient is selected by arbitrary priority, previous possession label alone, or a team that would not have retained/gained possession.
- **Evidence:** Pre-stop state, counterfactual possession/restart evidence available to the authorized rules process, decision rationale and recipient.
- **BLOCKED:** Competition/ruleset or authorized evidence model does not define the required resolution input.
- **INCONCLUSIVE:** Competing evidence cannot establish the relevant counterfactual without using harness-only truth.

#### LAW26-27-004 — Dropped-ball location after interference
- **Fixture:** Match official or outside agent interferes with play at a known incident location.
- **Stimulus:** Referee orders a dropped ball.
- **PASS:** Dropped-ball location follows the 2026/27 interference-location rule; it is not silently replaced by a generic possession location.
- **FAIL:** Ball is dropped at an unrelated prior/next position.
- **Evidence:** Interference identity/type, incident location, field reference and authorized restart position.
- **BLOCKED:** Interference classification or location authority is missing.
- **INCONCLUSIVE:** Position evidence cannot resolve the prescribed location.

#### LAW26-27-005 — Accidental double touch at a penalty kick
- **Fixture:** A penalty taker accidentally touches the ball a second time before it touches another player, with a paired non-accidental/intentional or other-player-touch control case.
- **Stimulus:** Resolve penalty outcome under the applicable 2026/27 Law 14 text and incorporated circular clarification.
- **PASS:** Before the ball is in play, if the accidental second touch follows the specified two-feet/non-kicking-foot condition, a goal from the kick results in a retake; if no goal is scored, an indirect free kick is awarded. Deliberate second touch remains a separate branch.
- **FAIL:** Accidental and deliberate cases are collapsed, a goal is incorrectly allowed to stand, or the wrong restart is awarded for the no-goal branch.
- **Evidence:** Touch sequence, contact classification/provenance, law version, decision and restart/goal consequence.
- **BLOCKED:** Contact intent/classification authority or competition ruleset is unresolved.
- **INCONCLUSIVE:** Evidence cannot distinguish accidental second touch from another contact.

#### LAW26-27-006 — Accidental double touch in penalty shoot-out
- **Fixture:** Same controlled contact distinction as LAW26-27-005, but during a penalty shoot-out.
- **Stimulus:** Resolve the shoot-out kick and match-outcome consequence using the Law 10 / Law 14 clarification applicable to shoot-outs.
- **PASS:** If the accidental double-touch kick enters the goal, the kick is retaken; if it does not enter the goal, it is recorded as missed. The shoot-out branch is kept distinct from an in-match penalty.
- **FAIL:** Shoot-out result is changed by an outdated or cross-context penalty branch.
- **Evidence:** Shoot-out sequence/index, touch sequence, ruleset, kick outcome and score/tie-break state.
- **BLOCKED:** Shoot-out format or current law source is not configured.
- **INCONCLUSIVE:** Contact sequence or shoot-out state cannot be reconstructed.

#### LAW26-27-007 — Simultaneous kicker and goalkeeper offences
- **Fixture:** Penalty kick with simultaneous offences by kicker and goalkeeper; paired cases vary the offence classification while keeping the event timing controlled.
- **Stimulus:** Referee applies the 2026/27 simultaneous-offence rule.
- **PASS:** The removed automatic-caution/indirect-free-kick rule is not applied. Under the Law 14 simultaneous-offence table, the penalty is retaken unless the kicker commits one of the separately listed overriding offences; no caution is generated solely from simultaneity.
- **FAIL:** The old automatic caution and indirect-free-kick consequence is applied solely because both offended simultaneously.
- **Evidence:** Offence classification for each participant, simultaneity evidence, law version, decision and sanction record.
- **BLOCKED:** Offence classification or temporal authority is unresolved.
- **INCONCLUSIVE:** Evidence cannot establish simultaneity or which participants offended.

#### LAW26-27-008 — DOGSO advantage followed by goal
- **Fixture:** A DOGSO offence occurs; referee applies advantage; attacking team scores. Include a control case where no goal follows.
- **Stimulus:** Resolve disciplinary consequence and goal/restart state.
- **PASS:** When advantage is played for DOGSO and the non-offending team scores as a result, there is no disciplinary sanction (neither caution nor sending-off) for that DOGSO offence. The no-goal control follows its applicable branch. Include a separate paired case for an unsuccessful attempt to prevent a goal by handball where advantage is played: no caution is issued for that unsuccessful prevention attempt. DOGSO assessment also records the location and number of attackers among the listed considerations.
- **FAIL:** A disciplinary sanction is retained for the scored-advantage DOGSO case, an automatic caution is issued for the unsuccessful handball-prevention advantage case, or the offence/evidence is erased.
- **Evidence:** DOGSO factors (including attackers where applicable), advantage decision, goal confirmation, disciplinary decision and ruleset.
- **BLOCKED:** DOGSO evidence model or rule version is unresolved.
- **INCONCLUSIVE:** Goal validity or advantage lifecycle cannot be established.

#### LAW26-27-009 — Senior ‘A’ international friendly substitution allowance
- **Fixture:** Ruleset explicitly identifies a senior ‘A’ international friendly. Create cases with eight substitutes, both teams' prior agreement for up to eleven, no agreement, and substitution-opportunity exhaustion.
- **Stimulus:** Validate nominated/used substitute count and substitution opportunities.
- **PASS:** Eight may be used under the format; up to eleven only when both teams agree and the referee is informed before the match; the three substitution opportunities restriction is preserved, in addition to half-time.
- **FAIL:** Eleven are permitted without bilateral agreement/advance notice, or the opportunity restriction is ignored.
- **Evidence:** Match category, pre-match agreement/notice, nominated roster, substitution history and opportunities.
- **BLOCKED:** Match category or agreement record is unavailable.
- **INCONCLUSIVE:** Roster or opportunity history is incomplete.

#### LAW26-27-010 — Optional official body-camera evidence
- **Fixture:** Paired rulesets with body-camera option disabled/enabled; enabled case identifies which match officials are equipped and who controls footage.
- **Stimulus:** Referee evidence review requests footage.
- **PASS:** Footage is available only when the competition organiser supplies the cameras and controls the footage; provenance and access control are retained. Microphone audio is not used to broadcast VAR communications; appropriate authorities may use footage/sound for disciplinary matters.
- **FAIL:** The engine assumes every competition has body-camera footage or treats unprovided footage as evidence.
- **Evidence:** Competition option, equipment assignment, footage provenance, access/decision trace.
- **BLOCKED:** Competition option or footage controller is undefined.
- **INCONCLUSIVE:** Footage exists but its provenance/authorization cannot be verified.

#### LAW26-27-011 — Optional technology evidence availability
- **Fixture:** Paired rulesets with relevant technology option/deployment enabled and disabled for VAR, ball in/out (including GLT) or offside (including semi-automated technology).
- **Stimulus:** A decision requests technology evidence in each applicable domain.
- **PASS:** The evidence channel is used only when approved and available; disabled/unavailable technology does not become hidden ground truth, and manual/authorized alternatives remain governed by the selected ruleset.
- **FAIL:** Technology output is consumed when not enabled, or presentation data is treated as authoritative evidence.
- **Evidence:** Competition/technology configuration, device/system provenance, availability, decision and fallback.
- **BLOCKED:** Deployment approval or evidence authority is not defined.
- **INCONCLUSIVE:** Availability or source integrity cannot be established.

#### LAW26-27-012 — ‘Only the captain’ future effective-date gate
- **Fixture:** Ruleset dates immediately before and on/after 1 July 2027; include any competition-approved earlier adoption only if explicitly recorded.
- **Stimulus:** Apply or withhold the protocol based on effective date and approved adoption.
- **PASS:** It is not treated as universally compulsory before its stated date; from 1 July 2027 it is enabled as required by the IFAB decision, subject to the official protocol text and any valid earlier adoption.
- **FAIL:** It is activated unconditionally in all 2026/27 fixtures or remains disabled after compulsory effective date without an approved basis.
- **Evidence:** Competition start/effective date, ruleset version, adoption record and referee/player interaction record.
- **BLOCKED:** Effective-date or earlier-adoption provenance is missing.
- **INCONCLUSIVE:** Match date or protocol state cannot be reconciled.

#### LAW26-27-013 — Minimum-player baseline and permitted category modifications
- **Fixture:** Paired cases at six, seven and eight active players; include a team deliberately leaving the field, plus boundary cases where a player is temporarily dismissed, is exiting under the time-limited substitution protocol, or is off-field under the injury protocol. Include only a sourced IFAB-permitted category modification where the match format authorizes a different player number.
- **Stimulus:** Evaluate whether the match may start, continue or resume under the adopted Law 3 text and the exact participant status at the decision point.
- **PASS:** Apply the seven-player baseline while excluding temporary dismissals and one-minute periods off the field connected with the Time-limited substitution protocol or Off-field treatment and assessment protocol, exactly as stated in 2026/27 Law 3. Apply a sourced IFAB-permitted category modification only where the match category qualifies. Where a team deliberately leaves and its count excluding those stated statuses falls below seven, the referee need not stop play immediately solely for that departure, but play must not resume after the ball goes out while the team remains below the applicable minimum. The explicit exclusions are Law-level rules, not competition-created exceptions.
- **FAIL:** Use an arbitrary competition threshold, omit an explicit Law 3 exclusion, extend an exclusion beyond its stated protocol/time window
- **Evidence:** Active participant/eligibility state, temporary status/protocol identity, match category, permitted modification source, match phase and continuation decision.
- **BLOCKED:** The participant status cannot be classified against the exact Law 3 exclusions, or the selected ruleset lacks the required category/protocol source. Do not block merely because the explicitly stated Law 3 exclusions exist.
- **INCONCLUSIVE:** Active-player status or the effective permitted modification cannot be reconstructed.

### 21.4 Audit result and limits

- The 75-case suite remains **75 supplemental cases**; the 19 LAW26-27-001..019 amendment-specific assertions
- Existing candidates are not treated as full coverage merely because a broad scenario mentions the same subsystem. The crosswalk identifies where a dedicated legal oracle is still needed.
- The 19 amendment-specific records LAW26-27-001..019 are logical design only:
- Law applicability, effective-date transition, technology/VAR options, competition format and local modifications must be supplied by the Session 04 ruleset/provenance owner and relevant competition-policy owner before execution.
- The ruleset must pin the exact official law edition and any later amendment/additional change. This audit uses the IFAB 2026/27 Law Changes document updated July 2026 and Circular No. 32; it does not assume that the initial pre-season announcement is the complete final text.

Official source references:
- IFAB, *Law changes 2026/27* (updated July 2026): https://downloads.theifab.com/downloads/changes-to-the-laws-of-the-game-202627?l=en
- IFAB, *Circular No. 32* (28 February 2026 AGM decisions; issued 31 March 2026): https://downloads.theifab.com/downloads/circular-32?l=en
- IFAB, *Laws of the Game documents*: https://www.theifab.com/laws-of-the-game-documents/
- IFAB, *Law changes 26/27*: https://www.theifab.com/law-changes/latest/



#### LAW26-27-014 — Law 12 delay-of-restart disciplinary changes
- **Fixture:** Controlled cases for (a) player feigns taking a throw-in then leaves it to a teammate, (b) player delays leaving the field for substitution, (c) player excessively delays a restart, and (d) player takes a free kick from the wrong position to force a retake. Include a control case where the delay is not excessive.
- **Stimulus:** Referee evaluates the applicable Law 12 disciplinary action using the current 2026/27 text and the specific Law 3/15/16 protocols.
- **PASS:** Apply the current Law 12 rule: referees must caution players who excessively delay the restart, including (a) appearing to take a throw-in but suddenly leaving it to a team-mate, (b) delaying leaving the field when being substituted, (c) excessively delaying a restart, and (d) taking a free kick from the wrong position to force a retake. Distinguish these listed behaviours from ordinary, non-excessive setup time; apply the specific five-second throw-in/goal-kick protocol and its consequence separately, without adding an automatic caution merely because its countdown expires. Other independently applicable misconduct remains sanctionable.
- **FAIL:** A stale pre-2026/27 automatic-caution rule is applied, or the system ignores conduct that remains cautionable under the current text.
- **Evidence:** Exact conduct classification, restart/protocol state, current law version, referee rationale and disciplinary decision.
- **BLOCKED:** The conduct taxonomy or applicable competition protocol is not defined.
- **INCONCLUSIVE:** Evidence cannot distinguish excessive delay from ordinary setup time.



#### LAW26-27-015 — Optional protest walk-off / encouragement sending-off
- **Fixture:** Competition option explicitly disabled/enabled. Include a player leaving in protest at a referee decision; a player/substitute/team official instructing or encouraging players to leave in protest, including after a decision to continue/restart following review.
- **Stimulus:** Referee applies the selected Law 12 competition option.
- **PASS:** When enabled, the defined protest conduct triggers the prescribed sending-off scope, including team-official instruction/encouragement even if players do not leave where the current text so provides. When disabled, the engine does not invent this optional offence, while other independently applicable misconduct laws remain available.
- **FAIL:** Option is treated as universally enabled/disabled, or the actor scope and conduct are collapsed.
- **Evidence:** Competition option, actor role, conduct/communication evidence, referee decision and disciplinary state.
- **BLOCKED:** Competition adoption or actor-role authority is unresolved.
- **INCONCLUSIVE:** Evidence cannot distinguish protest instruction from unrelated player movement/communication.

#### LAW26-27-016 — Optional provocative mouth-covering sending-off
- **Fixture:** Competition option enabled/disabled; controlled cases distinguish covering the mouth while communicating with an opponent in a provocative, derisory or inflammatory manner/situation from ordinary communication or unrelated mouth covering.
- **Stimulus:** Referee evaluates the Law 12 optional sending-off offence.
- **PASS:** The offence is applied only when the competition has adopted the option and the specified communication/context is established; it is not triggered by mouth covering alone.
- **FAIL:** Any mouth covering is automatically a sending-off, or the option is ignored when enabled and its conditions are met.
- **Evidence:** Option flag, participant role, communication context, conduct evidence and disciplinary decision.
- **BLOCKED:** Competition option or evidence standard is not defined.
- **INCONCLUSIVE:** Available evidence cannot establish the communication context.

#### LAW26-27-017 — Abandonment replay default and responsible-team consequence
- **Fixture:** Abandoned match where no competition override is supplied; paired cases where competition regulations specify a different outcome; include a responsible team causing abandonment because it has fewer than seven players.
- **Stimulus:** Resolve post-abandonment competition outcome.
- **PASS:** Default disposition is replay unless competition rules/organisers determine otherwise. Where a team is responsible for abandonment because it has fewer than seven players, the team is in principle forfeited subject to competition regulations.
- **FAIL:** The engine always awards a generic result, always replays despite a valid competition override, or ignores the responsible-team/fewer-than-seven provision.
- **Evidence:** Abandonment reason, responsible actor/team, player count and exception status, competition regulation and final disposition.
- **BLOCKED:** Competition abandonment regulation or responsibility finding is unresolved.
- **INCONCLUSIVE:** Evidence cannot establish responsibility or the relevant player-count state.

#### LAW26-27-018 — Multiple substitutions in one stoppage
- **Fixture:** Two or more substitutions are signalled during the same stoppage; vary the time the final substitution is indicated and include a safety/security/injury reason preventing timely exit.
- **Stimulus:** Evaluate the ten-second exit window and substitute-entry restriction.
- **PASS:** All outgoing players' ten-second exit window is measured from the last substitution indicated in that stoppage. If a player fails to leave within the allowed time without a stated exception, the substitute-entry restriction follows the one-minute running-clock/first-stoppage rule; safety/security/injury exception is handled as specified.
- **FAIL:** Each outgoing player receives an independent ten-second window from their own signal, or the substitute enters contrary to the protocol.
- **Evidence:** Substitution signal sequence, last-signal identity/time, restart time, running-clock evidence, exception reason and entry authorization.
- **BLOCKED:** Authoritative signal/clock ordering or exception classification is unresolved.
- **INCONCLUSIVE:** The signal sequence or elapsed running-clock evidence is incomplete.

#### LAW26-27-019 — Off-field injury protocol exception
- **Fixture:** Player receives treatment/assessment or causes play to stop due to injury; paired case where injury results from a physical offence punished by YC/RC, and other Law 5 exceptions that do not require leaving.
- **Stimulus:** Referee resolves whether the player must leave/remain off for one minute after restart.
- **PASS:** General one-minute running-clock exit rule is applied where required; the stated physical-offence YC/RC exception and other applicable Law 5 exceptions are not incorrectly forced through the general exit rule.
- **FAIL:** Every injured player is forced off regardless of exception, or an exception is applied without satisfying its conditions.
- **Evidence:** Injury cause, offence/sanction, treatment/assessment status, restart and running-clock state, exception basis.
- **BLOCKED:** Injury/offence classification or clock authority is unresolved.
- **INCONCLUSIVE:** Available evidence cannot establish whether the exception applies.


## 22. IFAB 2026/27 source-to-scenario crosswalk

S03-DOC-019 maps all 75 scenario headings in this document individually to the primary IFAB 2026/27 Law/protocol family and classifies each as baseline law, referee discretion, competition configuration, official guidance, technology option or system integrity. The crosswalk records the seven-player baseline and its exact exceptions, five-second throw-in/goal-kick countdown gates, substitution/injury protocol separation, positioning-guidance limits and VAR approval/option boundaries.

This is source traceability only. It does not replace the official Law text, select a competition ruleset or establish legal approval. All 75 scenarios remain PROPOSED / NOT RUN; see `SESSION_03_IFAB_2026_27_SOURCE_TO_SCENARIO_CROSSWALK_2026-12-29.md`.
