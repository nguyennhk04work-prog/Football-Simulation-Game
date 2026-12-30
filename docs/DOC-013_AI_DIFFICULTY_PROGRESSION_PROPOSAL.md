# DOC-013 — AI Difficulty Progression and Adaptive Challenge

- Document ID: DOC-013
- Version: 0.1.0
- Date: 2026-12-30
- Status: DESIGN PROPOSAL — NOT APPROVED FOR RUNTIME IMPLEMENTATION
- Owner: Session 01 integration; Session 03 domain owner
- Related: DOC-012 (AI perception and decision), DOC-038 (passing/perception boundaries), DOC-043 (defensive anticipation/perception/action boundaries)

## 1. Purpose

Define a fair, explainable and testable difficulty system for football AI. Difficulty must change the quality, consistency, coordination and depth of football reasoning—not grant hidden information, supernatural physical abilities or arbitrary success bonuses.

The system must work in both match modes:
- both teams controlled autonomously by AI;
- the user controls one or more players while AI controls teammates and opponents.

Difficulty is a policy/configuration layer over shared football intelligence capabilities. It must not fork the match simulation or alter authoritative football rules.

## 2. Non-negotiable principles

1. **Fair information:** every difficulty uses the same legitimate perception boundaries. No omniscient access to hidden player state, unseen runs or future ball trajectories.
2. **No supernatural attributes:** physical speed, acceleration, strength, stamina, technical execution and player ratings remain governed by player data and simulation. Difficulty must not silently inflate them.
3. **Football intelligence first:** higher levels improve observation prioritization, prediction calibration, option evaluation, tactical execution and coordination.
4. **Human-readable mistakes:** lower levels make plausible, attributable errors (missed cues, late scans, poor estimates, suboptimal choices, coordination delay), not random nonsense.
5. **Consistent rules:** referee, offside, fouls, ball physics and match laws are identical at every difficulty.
6. **Player identity preserved:** Player DNA, role, skill and tactical instructions remain meaningful at every level.
7. **Deterministic diagnostics:** scenario tests must record seeds, observations, beliefs, choices, action outcomes and difficulty profile.
8. **No rubber-banding by default:** do not secretly weaken/strengthen AI based on score, minute or player performance. Any optional adaptive challenge feature is separate, explicit, opt-in and disclosed.
9. **Shared capability model:** difficulty applies consistently whether AI controls one team or both; team context changes the available objectives, not the underlying fairness rules.
10. **No difficulty-as-cheating:** never change collision outcomes, goal probability, referee decisions or opponent input latency to manufacture challenge.

## 3. Difficulty dimensions

Difficulty is multidimensional; do not implement it as a single global reaction-time multiplier.

| Dimension | Lower difficulty | Higher difficulty | Guardrail |
|---|---|---|---|
| Perception & scanning | Less frequent/less prioritized scans; misses some non-obvious cues | Better scan timing and cue prioritization | Same field-of-view, occlusion and information-access rules |
| State estimation | Noisier estimates and slower updates | More accurate, better-calibrated estimates | Error must be explainable and bounded |
| Prediction | Shorter horizon, weaker uncertainty calibration | Better anticipation of runs, passes and transitions | No future-state access |
| Decision quality | Overlooks some viable options; less context-sensitive | Compares more viable options and trade-offs | Same action set and player abilities |
| Tactical understanding | Simpler role/phase interpretation | Better role discipline and phase-specific choices | Obey manager instructions and role constraints |
| Off-ball movement | Late or less effective support and space creation | Better timing, spacing, decoy runs and support angles | Do not teleport or ignore physical reachability |
| Team coordination | Slower handovers, less synchronized pressing/support | Better cover, compactness, rotations and pressing triggers | Coordination must use explicit legal communication/shared team signals |
| Adaptation | Slow recognition of repeated patterns | Detects and counters repeated patterns over time | Adapt only from observed evidence; avoid perfect countering |
| Execution consistency | More technique errors under pressure | Better execution selection and composure | Physical/technical outcomes still bounded by attributes and physics |
| Risk management | Poorer risk/reward choices | Better context-aware risk selection | No guaranteed success |

Higher difficulty does not mean every player always chooses the optimal action. Player personality, ability, fatigue, pressure and role continue to influence behavior.

## 4. Proposed player-facing levels

Names are placeholders for product review, not final localization.

| Level | Profile | Expected football behavior |
|---|---|---|
| 1 — Beginner | Basic awareness and simple action selection | Understands immediate ball context; misses many secondary options; slow support and recovery |
| 2 — Casual | Basic role awareness | Makes simple passes, follows nearby play, occasional useful support; inconsistent spacing |
| 3 — Amateur | Functional team behavior | Recognizes common passing options, maintains rough shape, reacts to obvious threats |
| 4 — Semi-Pro | More reliable situational reading | Better scanning, support runs, defensive cover and phase transitions |
| 5 — Professional | Strong role and tactical execution | Uses space, pressure and risk context; coordinated pressing and build-up |
| 6 — Expert | Advanced anticipation and coordination | Reads likely patterns, creates overloads, tracks threats and adjusts team behavior |
| 7 — World Class | High-quality contextual decisions | Strong multi-option evaluation, synchronized team behavior and opponent-specific responses |
| 8 — Elite / Legendary | Highest fair challenge | Excellent but fallible football reasoning, varied tactical solutions and robust adaptation |

The level count and labels require product/user approval. Do not map levels directly to fixed player attributes or guarantee that level 8 always wins.

## 5. Architecture proposal

Separate configuration from intelligence implementation:

- **DifficultyProfile:** immutable, versioned set of policy parameters and capability budgets.
- **PerceptionPolicy:** scan scheduling/prioritization and bounded estimation quality.
- **PredictionPolicy:** prediction horizon, candidate generation and uncertainty calibration.
- **DecisionPolicy:** option breadth, evaluation depth, risk sensitivity and decision latency.
- **TacticalPolicy:** role/phase interpretation and tactical-principle execution.
- **CoordinationPolicy:** team communication, assignment, cover and synchronization.
- **AdaptationPolicy:** memory horizon and evidence threshold for opponent-pattern updates.
- **ExecutionPolicy:** selection/consistency modifiers only; never bypasses player attributes, action constraints or physics.
- **DifficultyTelemetry:** records profile/version, available observations, selected options, rationale category, confidence, action and outcome.

Session 03 owns runtime architecture and authoritative AI behavior. Session 01 coordinates product-level level definitions and acceptance. Session 02 reviews contracts, lifecycle and deterministic/persistence implications. Do not implement until owners review boundaries.

## 6. Two-team autonomy and user-controlled-player modes

The same profile must be usable in both modes.

### Both teams AI-controlled
- Difficulty may be assigned per team for test scenarios, but competitive production defaults should be symmetric unless the user explicitly configures otherwise.
- Evaluation must separate individual quality from team-level outcomes.
- Test that stronger difficulty improves decision/coordination metrics, not merely win rate.

### User controls one player; AI controls the rest
- Teammate AI should understand the controlled player's role and plausible intent through legitimate team context.
- Opponent AI must not read user input before it becomes observable through player movement/action.
- Do not let AI teammates automatically know an unexpressed intended pass or run.
- Difficulty must not disable user agency or cause AI teammates to ignore reasonable user actions.

## 7. Fair adaptation versus rubber-banding

The baseline system may adapt its tactical response to observed patterns (for example, repeated use of one flank), but:
- only after enough evidence has been observed;
- with bounded confidence and response;
- without changing physical attributes or match rules;
- with telemetry showing the evidence and adaptation;
- with decay/reset rules between matches or tactical contexts.

A separate optional Dynamic Challenge feature may adjust profile selection between matches or at disclosed checkpoints. It must not secretly manipulate an ongoing match. It requires separate product approval and user-facing controls.

## 8. Calibration and test strategy

Build a controlled scenario suite before tuning level values.

### Scenario families
1. Receiving under pressure: scan, body orientation, safe/forward option selection.
2. Off-ball support: create passing lanes, avoid crowding, time runs.
3. Build-up: retain possession, switch play when appropriate, recognize pressing traps.
4. Final third: select pass, dribble or shot with contextual risk.
5. Defensive block: maintain compactness, track runners, hand over correctly.
6. Pressing: trigger, approach angle, cover shadow and recovery.
7. Transition: counterpress or recover shape according to team instruction.
8. Opponent adaptation: recognize repeated patterns without omniscience.
9. Role conflict: resolve competing player/team instructions predictably.
10. User-controlled teammate support: respond to observable user movement and actions.

### Metrics
- cue detection hit/miss and false-alarm rates;
- scan timing and information freshness;
- state-estimation error and prediction calibration;
- feasible-option recall and false-positive option rate;
- decision quality against scenario-defined utility/regret;
- off-ball spacing, support-lane availability and run timing;
- team compactness, cover and handover errors;
- pressing trigger precision and recovery cost;
- action execution conditional on technical/physical opportunity;
- adaptation latency and overreaction rate;
- human review of plausibility and perceived fairness.

Use opportunity denominators and stratify by role, Player DNA, fatigue, pressure, tactic and scenario. Win rate alone is not an AI-quality metric.

### Acceptance gates
- Every level respects the same information and physics constraints.
- Difficulty ordering is statistically distinguishable on intended metrics, with uncertainty reported.
- Higher difficulty does not reduce basic behavioral plausibility.
- Lower levels remain recognizably football-playing agents, not inert or random agents.
- No level causes systematic impossible movement, perfect prediction or hidden-input exploitation.
- Same seed, scenario, profile and build produce reproducible diagnostic traces to the project's stated determinism standard.
- Human playtests confirm that challenge rises without obvious cheating or arbitrary input reading.

No numeric thresholds are approved in this proposal. They must be calibrated from prototype data and user acceptance.

## 9. Implementation sequence

1. **Audit current baseline:** map implemented perception, decision, tactics, coordination and telemetry against DOC-012. Mark each capability IMPLEMENTED / PARTIAL / DESIGN ONLY / ABSENT with code/test evidence.
2. **Build baseline scenarios:** establish measurable behavior before difficulty tuning.
3. **Implement one shared intelligence pipeline:** avoid separate hard-coded AI per level.
4. **Introduce versioned DifficultyProfile:** parameters should be explicit and inspectable.
5. **Tune dimensions independently:** avoid changing multiple dimensions without attribution.
6. **Add level progression tests:** verify monotonic intended capability trends and fairness invariants.
7. **Conduct human playtests:** compare qualitative plausibility and challenge.
8. **Only then finalize level names, presets and defaults.**

## 10. Explicit non-decisions

This document does not approve final level count/names, numerical parameters, default difficulty, dynamic difficulty adjustment, runtime interfaces, Player DNA changes, production save format, matchmaking, or any gameplay tuning. It does not claim that the proposed capabilities are implemented. All runtime changes require Session 03 review and normal code/CI gates.

## 11. Required owner review

- **Session 03:** validate AI capability decomposition, runtime ownership, observability limits, coordination and scenario design.
- **Session 02:** review profile contracts, versioning, deterministic behavior and lifecycle.
- **Session 01:** approve player-facing level taxonomy, defaults and product acceptance criteria after evidence.
- **Session 05:** review any proposed Player DNA interaction; no player attributes are changed by this document.
