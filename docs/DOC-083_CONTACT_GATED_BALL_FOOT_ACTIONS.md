# DOC-083 — Contact-Gated Ball–Foot Actions

- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** Implemented; GitHub Actions #51 SUCCESS.
- **Scope:** Engine-independent gate connecting existing kick/pass/trap primitives to a capsule-based foot/ankle contact query.

## 1. Geometry and action gate

`applyBallFootAction()` builds a ball sphere from `action.ball.position` and caller-supplied `ballRadius`, then queries it against a caller-supplied capsule foot proxy using the existing sphere/capsule contact routine.

Kick, pass or trap is applied only when the ball sphere and foot capsule overlap or exactly touch. A separated pair returns no contact, preserves the original ball state and discards the candidate action response. The existing action API is still used to validate and compute the candidate response without side effects.

The returned contact normal points from the foot proxy toward the ball, following the existing first-shape/second-shape convention.

## 2. Inputs and constraints

Ball radius, foot-proxy segment endpoints/radius, ball state, player velocity, impulse/mass and trap retention are caller supplied. The foot proxy is a simplified capsule segment; it can represent an elongated foot/ankle region more flexibly than a sphere, but it is not a leg rig, shoe mesh or anatomically accurate contact patch.

## 3. Tests

Dedicated `ball_foot_action_tests` covers overlapping kick, separated pass rejection, exact-touch trap acceptance, contact-normal orientation, invalid ball radius and capsule segment contact, including closest-point contact along the capsule segment.

## 4. CI verification

GitHub Actions [run #51](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51047311802) completed SUCCESS on commit `9e24b23f35fda612d43ec1efe4999359205059b5`. CMake Configure, warning-as-error Build and all CTest suites passed, including the capsule-based `ball_foot_action_tests`. CMake Configure, warning-as-error Build and all CTest suites passed, including `ball_foot_action_tests`.

## 5. Boundaries

This slice does not calculate foot motion, limb animation, contact timing, strike direction from foot orientation, impulse from player swing speed, spin/curve, pass aiming, tactical choice or empirical collider/physics calibration. It is a narrow geometric gate, not a complete kicking system.
