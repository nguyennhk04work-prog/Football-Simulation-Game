<!-- DOC-076 | Ball Motion Kernel M0 | Version 0.1.0 | ENGINE-INDEPENDENT PROTOTYPE BASELINE -->

# DOC-076 — Ball Motion Kernel M0

- Code: DOC-076
- Version: 0.1.0
- Status: ENGINE-INDEPENDENT PROTOTYPE BASELINE — AWAITING PHYSICS VALIDATION

## Goal

Introduce a small, deterministic, engine-independent 3D ball-motion slice that can be built and tested with CMake before engine integration.

## Implemented scope

- `Vec3`, `BallMotionState`, `BallMotionConfig` and `BallMotionSimulator`.
- Semi-implicit Euler free flight with caller-supplied gravity acceleration.
- One horizontal ground plane at a caller-supplied height.
- Ground impact response clamps penetration, applies configured normal restitution and scales tangential velocity by configured retention.
- Resting contact is handled separately: gravity does not inject repeated artificial bounce, and horizontal rolling speed is reduced by explicit rolling deceleration × timestep, clamped at zero.
- Rolling deceleration is applied only while resting on the ground; airborne motion is unaffected.
- Rejects non-finite state/configuration, invalid timestep and coefficients outside their declared ranges.
- Separate `ball_motion_tests` executable registered in CTest.
- `BallMotionStepResult` and `stepWithEvents()` expose `groundImpact` and `restingContact` flags while preserving the original state-only `step()` API.

## Test coverage

- Free-flight integration.
- Ground impact and rebound.
- Tangential velocity retention.
- Zero restitution.
- Deterministic replay.
- Rolling deceleration and stop-without-reversal.
- No rolling resistance while airborne.
- Ground-impact, resting-contact and airborne/no-contact event classification.
- Invalid configuration and state rejection.

GitHub Actions [C++ Simulation Core run #5](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51036729818) completed SUCCESS on commit `4a1d9b97400aa93e0cde48d8cff3a84bb146a5e4`. CMake configure/build passed and CTest ran both player and ball test executables successfully.

GitHub Actions [C++ Simulation Core run #6](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51037578445) completed SUCCESS on commit `6541095d8aa763f859ce6788ff2c9c847e5931aa`. CMake configure/build and both CTest suites passed.

GitHub Actions [C++ Simulation Core run #7](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51037861322) completed SUCCESS on commit `c7403a473619a69d85a62980043cf972ebd52df5`. CMake configure/build and both CTest suites passed.

## Explicit limitations

This is not a complete football ball-physics model. It does not yet model spin, Magnus effect, aerodynamic drag, spin-dependent rolling resistance, pitch slopes/irregularities, post/net collisions, player contact, kicks, trapping, possession or ball animation. Synthetic test coefficients are not calibrated physical measurements or gameplay tuning values.

## Next gates

1. Define contact event outputs and validate collision response scenarios.
2. Expand contact event outputs to include collision surface identity and impact measurements when additional surfaces are implemented.
3. Add kick/trap impulses only after interaction contracts and validation scenarios are specified.
4. Integrate with Unreal only after portable kernel interfaces and scenario tests stabilize.
