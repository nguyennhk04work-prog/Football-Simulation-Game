# DOC-084 — Swept Ball–Foot Contact-Gated Actions

- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** Implemented; GitHub Actions #53 SUCCESS.
- **Scope:** Continuous linear sweep of a ball sphere against a stationary capsule foot proxy, gating an existing kick/pass/trap action at the earliest detected contact.

## 1. API and behavior

`applySweptBallFootAction()` accepts an action, start/end ball positions, a caller-supplied capsule foot proxy and ball radius. It delegates time-of-impact detection to the existing `sweepSphereAgainstCapsule()` query.

When a hit is found, the result includes the swept contact and normalized time fraction. The action is evaluated with the ball position interpolated to that impact point. An initial overlap is reported at time zero by the underlying CCD query.

When no hit is found, the candidate action is rejected: the returned ball keeps its original velocity and is placed at the supplied end-of-step position. Action parameters are still validated through the existing action primitive.

## 2. Tests and CI

Dedicated `ball_foot_action_tests` adds:
- Fast pass-through: a ball travels from one side of a stationary capsule to the other within one step; the sweep detects the earliest impact and permits the kick.
- Clear miss: a path outside the combined radii rejects the pass and preserves velocity while retaining the end position.

GitHub Actions [run #52](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048068611) SUCCESS on implementation commit `f2503fb03d8563e1346a317a6e74a1ba6ea6cb85`. GitHub Actions [run #53](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048098387) SUCCESS on test commit `7facf5b273f25690ea94e48a13a3f68615f736e7`. CMake Configure, warning-as-error Build and all CTest suites passed.

## 3. Boundaries

The foot capsule is stationary during this sweep and supplied in world space. The ball follows a linear path over the step. Moving/rotating foot proxies, accelerated trajectories, animation synchronization, physical strike generation, spin, aiming, and empirical calibration are not included. This CCD gate improves detection of fast linear crossings; it is not a complete contact solver or a claim that all tunneling is eliminated.
