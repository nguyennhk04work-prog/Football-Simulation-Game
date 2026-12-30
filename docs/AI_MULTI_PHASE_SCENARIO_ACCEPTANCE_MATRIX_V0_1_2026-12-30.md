# AI Multi-Phase Scenario Acceptance Matrix v0.1

- Project: Pitch's Legends / Football Simulation Game
- Date: 2026-12-30 (UTC+7)
- Status: TEST DESIGN / GAP BASELINE — not a claim of full-match AI behavior
- Source anchors: Workbook V2.2 sheets 08_BO_MAY_AI, 09_HANH_VI_AI, 10_HLV_CHIEN_THUAT, 13_THI_DAU_KIEM_THU and 37_AUD002_TRACE_SUBSYSTEM.
- Runtime scope: portable FootballSimCore only; Unreal Engine 5.9 remains HOLD.

## 1. Why this matrix exists

The current tests establish deterministic candidate generation, observer-limited perception, bounded team-coordination signals, command translation and selected MatchRuntime execution. They do not yet demonstrate that 22 agents behave coherently across a changing football sequence.

The next AI quality gate must evaluate outcomes and failure modes across multiple decision frames. Candidate counts, trace determinism and movement counts are diagnostics, not intelligence scores.

## 2. Current implementation evidence and limits

| Area | Existing portable evidence | Current limit |
|---|---|---|
| AI_PER | PerceptionSensor and PerceptionMemory; scan cadence/occlusion tests | Perception snapshots do not constitute complete match understanding |
| AI_ANT | EntityPredictor over observed beliefs | Predictions are bounded estimates, not known future truth |
| AI_EVAL / AI_DEC | FootballDecision emits Support, Pass, Press, Cover and Recover candidates | Candidate generation does not prove the selected action is tactically correct |
| On-ball | OnBallDecision emits Carry and Shoot only for confirmed possession | It is not a complete receive/first-touch/pass/shield/dribble execution chain |
| AI_TEAM | TeamCoordination arbitrates bounded PressTarget, CoverThreat, OfferSupport and RecoverShape signals | Not a formation, role, instruction, assignment or set-piece runtime |
| AI_EXEC | FootballCommandAdapter translates selected intents into legal MatchPlayerCommand | Does not by itself prove animation/footwork/contact quality |
| Human ownership | 22-agent human-owned actor integration protects one human actor while 21 agents continue | Existing scenario evidence is not a full match with rules, substitutions and restart flow |
| MatchRuntime | Fixed-step 22-player execution and replay/benchmark tests | Stateless 11-v-11 slice; no referee/restart/roster lifecycle |

Workbook behavior IDs are design/test anchors, not proof that the corresponding behavior is already implemented:
- Possession: BH_POS_01 through BH_POS_07.
- Off-ball: BH_OFF_01 through BH_OFF_03.
- Defending: BH_DEF_01 through BH_DEF_04.
- AI error causes: AI_ERROR in sheet 08; errors must be explainable from perception, prediction, evaluation, decision or execution limits.

## 3. Multi-phase scenario matrix

| Phase | Workbook behavior anchors | Required AI pipeline evidence | Outcome metrics | Failure cases |
|---|---|---|---|---|
| A. Build-up / support | BH_POS_01, BH_POS_05, BH_OFF_02, BH_OFF_03 | Scan/visibility → beliefs → pass/support candidates → coordination → command | Count of genuinely reachable passing options; pass-lane risk calibration; support spacing; teammate movement that opens rather than duplicates a lane | Pass to unseen/occluded target; support crowding; all agents moving toward ball; candidate exists but no executable command |
| B. Final-third choice | BH_POS_04, BH_POS_06, BH_POS_07 | On-ball candidate gate using confirmed possession; pressure and shot-lane beliefs | Carry-vs-shot option validity; shot-lane risk ordering; action availability only for possessor; candidate ranking changes when visible pressure/goal geometry changes | Shoot without possession; shoot through a clearly occupied lane; carry into pressure without accounting for it; identical choice under materially different observations |
| C. Loss / transition to defence | BH_DEF_01, BH_DEF_03, BH_DEF_04 | Updated perception → Press/Cover/Recover → team arbitration → command | Time to first legal pressure command; no duplicate exclusive press assignment; cover-threat assignment distinct from presser; recovery direction and spacing | Multiple players chase same target; no cover behind presser; press trigger ignored; stale pre-turnover intent persists |
| D. Defensive block / recovery | BH_DEF_02, BH_DEF_04, BH_OFF_03 | Belief update → recover/cover decisions → coordination | Team shape error over successive frames; number of players recovering toward relevant lanes; exposed central/weak-side gaps | Players return to nominal points through occupied lanes; all defenders collapse to ball; one recovery command conflicts with cover responsibility |
| E. Human-owned actor | Workbook TEST_AI / TEST_REPLAY and command ownership contract | Human command for owned actor; AI pipeline remains active for other 21; one owner per player/tick | Exactly one accepted command per actor/tick; 21 AI decision paths remain active; human actor is never overwritten; deterministic replay checksum | AI writes human actor command; teammate AI stops when human controls one player; duplicate/stale tick commands |
| F. Restart / set piece | MATCH_RULE; MGR_SET | Not yet available as a complete runtime path | Define acceptance only after referee/restart lifecycle, roster availability and set-piece snapshots exist | Do not fabricate restart state inside MatchRuntime or claim free-kick/corner behavior from generic movement candidates |

## 4. Scenario harness requirements

The first multi-phase harness may operate on explicit, versioned observation frames and decision ticks above MatchRuntime. It must label itself as a decision/coordination scenario harness, not a full match simulation.

Each frame must carry:
- Scenario ID, phase ID, monotonically increasing decision tick and deterministic seed.
- Actor identity/team/position/orientation and actor ownership.
- Only observer-permitted beliefs, with confidence, observation time, visibility and occlusion provenance.
- Ball location/velocity and possession only when supplied as authoritative fixture state.
- Tactical context and the active profile revision.
- Candidate set, selected intent, coordination signals, translated command envelopes and rejection reason if any.

Do not give AI access to hidden ground-truth entities through the decision context. Ground truth may be held separately by the test oracle to score outcomes, never by the agent.

## 5. Measurement and acceptance

A scenario passes only when all required invariants and behavior-specific assertions pass:
1. **Legality:** all emitted command envelopes validate for the exact target tick and actor.
2. **Ownership:** exactly one command owner per actor/tick; human-owned actor remains human-owned.
3. **Perception honesty:** decisions consume only observed/remembered beliefs; confidence and age are preserved.
4. **Context sensitivity:** controlled changes in visibility, pressure, lane geometry or phase produce explainable candidate/selection changes where expected.
5. **Coordination:** exclusive roles are not duplicated; cover/recovery remain compatible with the selected pressing intent.
6. **Execution:** selected movement commands reach MatchRuntime without teleportation; authoritative runtime output is checked independently.
7. **Replay:** same initial fixture, seed and command stream produce the same deterministic checksum.
8. **Negative cases:** occluded receiver, stale belief, blocked lane, unavailable actor and invalid/stale command are exercised.
9. **Human review:** football-domain reviewer assesses whether the resulting movement/choices make sense; automated PASS is not a substitute.

Report per phase and per team: valid options, chosen intent, pass-lane/interception risk, support spacing, pressure coverage, recovery-shape error, command acceptance/rejection, ownership violations, and replay checksum. Do not collapse these into one opaque “AI intelligence” score.

## 6. Sequencing and boundaries

- First implement phases A–E as a deterministic decision/coordination harness with explicit observation snapshots.
- Integrate with MatchRuntime only where the current runtime contract can execute the resulting legal movement/ball commands without inventing rules or roster state.
- Phase F remains blocked on a real referee/restart lifecycle and roster availability model.
- Do not introduce hidden omniscience, arbitrary stat boosts, rubber-banding, scripted outcomes or uncalibrated difficulty values.
- Eight difficulty levels remain framework-only. No numeric presets, DDA or gameplay defaults are authorized.
- Keep the workbook taxonomy and AUD-002 mappings as source anchors; do not auto-promote them to runtime bindings.

## 7. Exit criteria for the next AI milestone

The next milestone is complete only when:
- At least one reproducible multi-phase scenario covers build-up, on-ball choice, turnover and defensive recovery.
- AI-vs-AI and Human-vs-AI ownership modes are both covered.
- Outcome metrics and negative cases above are recorded per phase.
- Exact-head GCC, Clang and MSVC CI passes.
- A human football review records concrete strengths, failures and follow-up defects.
- Any known gap is reported as a gap, not hidden behind a deterministic trace PASS.
