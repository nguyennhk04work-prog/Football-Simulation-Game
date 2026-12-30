# Difficulty Profile Runtime Contract v0.1

- Project: Pitch's Legends
- Date: 2026-12-30 (UTC+7)
- Status: IMPLEMENTED CONTRACT / INITIAL RUNTIME FOUNDATION
- Scope: immutable difficulty profile, validation and deterministic perception scan cadence in engine-independent FootballSimCore.
- Related: DOC-013, DOC-038, DOC-043, PerceptionSensor, PerceptionMemory.

## 1. Why this is a runtime foundation, not eight separate AIs

All eight product levels use the same perception and decision pipeline. A profile supplies bounded policy capabilities and explicit resource/time budgets. It does not select a different simulation, action set, player roster or ruleset.

DifficultyProfile is an immutable, versioned snapshot identified by profileId, schemaVersion, revision and level ordinal. A match/replay can pin the exact profile identity and revision. A changed profile is a new revision, never an in-place mutation.

The implementation deliberately does not ship eight numeric presets. The eight-level progression is an approved working direction, but final labels, default level and numerical calibration are not approved. Callers must supply an explicit policy definition; no hidden default profile is synthesized.

## 2. Policy dimensions and meaning

Eight normalized policy dimensions are represented independently:
- perception quality;
- prediction quality;
- decision quality;
- tactical quality;
- coordination quality;
- adaptation quality;
- execution consistency;
- risk-management quality.

These values are policy capabilities, not footballer attributes. They must not be copied into Player DNA, physical/technical ratings, stamina, movement parameters, collision dimensions or ball physics.

Explicit runtime budgets are separately represented:
- scan interval;
- maximum prediction horizon;
- maximum candidate decisions evaluated;
- coordination-signal budget;
- adaptation evidence window.

The profile validator checks identity/version/revision/level, finite normalized quality values, positive scan interval, non-negative prediction horizon and a non-empty candidate budget. Zero coordination/adaptation budgets explicitly disable those optional capabilities.

## 3. Perception scan scheduling

PerceptionScanScheduler consumes only the profile's scan interval. The first call is eligible immediately; subsequent calls are eligible only when the configured interval has elapsed. Time must be finite, non-negative and monotonic. A successful scan restarts the cadence from the supplied time.

The scheduler only decides when a scan may run. It does not reveal targets, bypass visibility or alter the sensor's geometric rules. Every scheduled scan still passes through PerceptionSensor range, field-of-view and occlusion filtering; only emitted legal observations may enter PerceptionMemory.

This separation prevents a higher difficulty from acquiring omniscient information. It also allows a lower difficulty to scan less frequently without changing the information boundary.

## 4. Runtime boundary and current integration state

The current MatchRuntime consumes MatchPlayerCommand; its documented scope excludes tactical AI. Therefore this increment does not insert tactical decisions into authoritative match simulation. The AI/controller layer is upstream and will use the profile to schedule perception, bound prediction and decision work, then emit ordinary legal MatchPlayerCommand values.

The scheduler is the first live consumer in this increment. Prediction, decision, tactical coordination and adaptation dimensions are stored and validated but are not yet wired to a football decision engine. They must be connected through subsequent independently tested policy components; they must not be treated as already implemented merely because the profile carries those fields.

## 5. Determinism, replay and lifecycle

- Profile identity is the tuple (profileId, schemaVersion, revision).
- The profile is immutable after construction.
- Scan decisions are deterministic for a given profile and monotonic time sequence.
- Replay diagnostics should record the profile identity and the scan timestamps/eligible decisions.
- A tuning change creates a new revision; existing match/replay references continue to identify the original snapshot.
- No persistence format, network replication protocol or save migration is declared by this library contract.

## 6. Player DNA and fairness invariants

Difficulty may change the policy's information refresh cadence, reasoning budget and decision quality. It must not:
- alter canonical player attributes or Player DNA;
- grant access to occluded/out-of-range entities or future state;
- bypass PlayerMotion, ball physics, action constraints or referee rules;
- inflate acceleration, speed, stamina, strength, technique or execution probability;
- force match outcomes or use hidden score/minute-based rubber-banding.

The same profile contract is usable for AI-vs-AI and user-controls-one-player modes. The upstream controller applies it to AI-controlled players on either side. Human input is not silently rewritten by the AI profile; AI teammates and opponents use the same legal observation and policy rules.

## 7. Tests delivered

DifficultyProfileTests covers:
- immutable snapshot identity and source-definition isolation;
- schema, revision and level validation;
- normalized policy range and finite-value validation;
- scan/prediction budget validation;
- explicit disabling of optional coordination/adaptation budgets;
- immediate first scan, cadence gating, due-time eligibility and monotonic-time rejection.

The existing PerceptionSensor remains responsible for range/FOV/occlusion. These unit tests do not prove tactical intelligence, scenario quality, calibration of the eight levels, match balance, persistence or Unreal integration.

## 8. Next runtime components

1. Bounded prediction policy that consumes only EntityBelief values and records uncertainty/age; no future-state leakage.
2. Situation/option generation for support, pass lanes, runs, pressing and defensive cover, with feasibility based on current beliefs and physical reachability.
3. Decision policy that separates detected options from chosen options and emits an intent before action execution.
4. Team coordination signals with explicit team scope, expiry and deterministic conflict resolution.
5. Scenario harness for both autonomous teams and AI teammates around a user-controlled player.
6. Paired difficulty evaluation with identical player attributes, tactics, seed and physics; assess individual decision quality separately from match result.

No numeric tuning or production default is approved by this document.
