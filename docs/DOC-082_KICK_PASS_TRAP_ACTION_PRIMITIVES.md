# DOC-082 — Kick, Pass and Trap Action Primitives

- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** Engineering slice; GitHub Actions #43 SUCCESS.
- **Scope:** Engine-independent action primitives for a ball strike (kick/pass) and velocity-relative trap.

## 1. Kick and pass

Both actions apply a caller-supplied impulse to the ball through the existing `BallMotionSimulator::applyImpulse` relation:

`v_next = v_current + impulse / mass`

The caller owns impulse direction/magnitude and consistent units. Pass is represented as a distinct gameplay action identity, but deliberately shares the same physical strike primitive; targeting, teammate selection, pass assistance, curve, foot contact, animation and tactical decisions are not implemented here.

## 2. Trap

Trap damps the ball velocity relative to the supplied player velocity:

`v_next = v_player + retention * (v_ball - v_player)`

The caller supplies retention in [0, 1]. Zero makes ball velocity match player velocity; one is a no-op. This is a controllable prototype response, not a calibrated physical foot/first-touch model.

## 3. Validation and tests

Inputs are checked for finite vectors and positive ball mass. Trap retention must be in [0, 1]. Dedicated `ball_interaction_tests` covers kick impulse/mass, pass action identity, zero impulse, trap full damping, partial retention, no-op retention, and invalid inputs.

## 4. CI verification

GitHub Actions [run #43](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51042536070) completed SUCCESS on commit `6bacfe5578188b3f19179011009dac00adb3b4e7`. CMake configure, warning-as-error build, and all CTest suites including `ball_interaction_tests` passed.

## 5. Boundaries

No aiming/target selection, pass interception, player decision logic, foot/limb collision geometry, animation synchronization, spin/curve, ball deformation, goalkeeper actions, contact timing, or empirical calibration is included. Kick and pass are intentionally not assigned different physical coefficients without evidence.
