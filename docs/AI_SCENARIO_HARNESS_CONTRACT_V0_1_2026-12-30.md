# AI Scenario Harness Contract v0.1

Date: 2026-12-30

## Purpose and scope

Define a deterministic, engine-independent acceptance harness for the shared football AI pipeline in two operating modes: autonomous team-vs-team and a user-controlled actor surrounded by AI teammates/opponents. This contract is not evidence that either harness or gameplay AI is implemented.

## Shared pipeline

Both modes MUST call the same Perception -> Belief Memory -> Prediction -> Candidate Generation -> Team Coordination -> Command Adapter pipeline. The only mode-specific input is actor-control ownership and the arbitration policy for the human-controlled actor. AI teammates and opponents remain fully active in both modes.

## Scenario fixture

Each fixture records: schema version, stable scenario ID, fixed simulation seed, pitch/rule configuration revision, player initial transforms and attributes, team tactical intent, ball state, possession owner, difficulty profile ID/revision, observation cadence, and expected invariant set. Fixtures MUST distinguish authored ground truth from each actor's observation/belief input. The AI may consume only its observation/belief view.

## Required scenario families

1. Ball carrier under pressure: retain/protect possession, release pass, or carry into space.
2. Forward run timing: early/on-time/late windows and offside-line context supplied by rules layer.
3. Pass choice: compare safe support, progressive lane, and pressured target; vary belief age and occlusion.
4. Defensive transition: nearest-player press, cover shadow, second defender balance, recovery shape.
5. Off-ball support: create width/depth/third-player option without clustering around ball.
6. Shot selection: compare lane exposure, goalkeeper belief, range/angle and teammate option.
7. Human actor mode: AI teammates create options and maintain shape while opponents press/cover; user command owns only the controlled actor.

## Metrics and hard invariants

Record per decision: candidate set, selected intent, target, belief ages/confidences, predicted horizon, coordination signals, emitted command, command rejection reason, decision latency and deterministic replay hash. Scenario-level metrics include possession retention where applicable, useful passing options, spacing/shape error, press-cover duplication, unassigned threat, offside/rule violations reported by the authoritative rules layer, and idle/inert actor duration.

Hard invariants: no hidden-state reads; no fabricated confidence; no stat/physics boosts by difficulty; no invalid command accepted; no duplicate exclusive press assignment; no non-controlled actor frozen in human mode; identical seed/config/profile produces identical decision trace.

## Difficulty progression

Run the same fixture at all eight levels. Compare policy budgets/quality parameters only; do not encode separate AI implementations. Tests assert monotonic budget constraints where configured, not monotonic match outcomes. No default level or numeric presets are established here.

## Acceptance

Store baseline traces and report distributions across repeated seeds. A scenario passes only when hard invariants pass and authored behavioral assertions meet reviewed thresholds. Thresholds require calibration evidence and must not be invented by the harness. Failed scenarios retain seed, inputs, trace and first divergence.

## Non-goals

No Unreal Engine dependency, runtime integration, DDA, rubber-banding, referee implementation, or claim of human-like intelligence.