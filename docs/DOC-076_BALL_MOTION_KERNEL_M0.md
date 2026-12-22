<!-- DOC-076 | Ball Motion Kernel M0 | Version 0.4.0 | ENGINE-INDEPENDENT PROTOTYPE BASELINE -->

# DOC-076 — Ball Motion Kernel M0

- Code: DOC-076
- Version: 0.4.0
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
- `GroundImpactEvent` reports flat-ground contact point, upward contact normal, incoming/outgoing velocity and normal velocity change. This velocity change is not itself a physical impulse.
- Exact arrival at the ground plane is classified as an impact.
- `applyImpulse(state, impulse, mass)` changes velocity by impulse divided by mass, leaves position unchanged and rejects invalid mass/state/impulse. The caller must use a consistent unit system; no kick-strength or ball-mass tuning default is imposed.

## Test coverage

- Free-flight integration.
- Ground impact and rebound.
- Tangential velocity retention.
- Zero restitution.
- Deterministic replay.
- Rolling deceleration and stop-without-reversal.
- No rolling resistance while airborne.
- Ground-impact, resting-contact and airborne/no-contact event classification, including contact geometry and incoming/outgoing velocity.
- Impulse response, inverse mass scaling, zero impulse and invalid input rejection.
- Invalid configuration and state rejection.

GitHub Actions [C++ Simulation Core run #5](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51036729818) completed SUCCESS on commit `4a1d9b97400aa93e0cde48d8cff3a84bb146a5e4`. CMake configure/build passed and CTest ran both player and ball test executables successfully.

GitHub Actions [C++ Simulation Core run #6](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51037578445) completed SUCCESS on commit `6541095d8aa763f859ce6788ff2c9c847e5931aa`. CMake configure/build and both CTest suites passed.

GitHub Actions [C++ Simulation Core run #7](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51037861322) completed SUCCESS on commit `c7403a473619a69d85a62980043cf972ebd52df5`. CMake configure/build and both CTest suites passed.

## Explicit limitations

This is not a complete football ball-physics model. It does not yet model spin, Magnus effect, aerodynamic drag, spin-dependent rolling resistance, pitch slopes/irregularities, post/net collisions, player contact, action-specific kick/trap generation, possession or ball animation. `applyImpulse` is a generic momentum interface, not a calibrated kick model. Synthetic test coefficients are not calibrated physical measurements or gameplay tuning values.

## Verified CI

- [C++ Simulation Core run #7](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51037861322) SUCCESS for the contact-event baseline.
- [C++ Simulation Core run #9](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51038445435) SUCCESS for contact geometry, incoming/outgoing velocity and exact ground-plane arrival.

## Next gates

1. Define sphere/capsule geometry and collision filtering for ball-player and ball-post interactions.
2. Add kick/trap action contracts that produce impulses from contact geometry, limb motion and player intent; do not invent gameplay tuning values.
3. Add continuous collision detection or bounded substeps for fast ball motion before trusting high-speed contacts.
4. Integrate with Unreal only after portable kernel interfaces and scenario tests stabilize.


## Generic impulse response — GitHub Actions #10 SUCCESS

- Added `BallMotionSimulator::applyImpulse(state, impulse, mass)`, applying Δv = impulse / mass while preserving position.
- Tests cover three-axis response, inverse-mass scaling, zero impulse, invalid/non-positive mass, non-finite inputs and overflow rejection.
- GitHub Actions [C++ Simulation Core run #10](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51038978280) completed **SUCCESS** on commit `127ad2ca93ce863128bd8814533474d71b2f7cfb`; CMake configure/build and both CTest suites passed.
- This remains a generic momentum primitive, not a kick/pass/trap model. No ball-player contact geometry, collision filtering, continuous collision detection, real-world mass/impulse tuning or Unreal integration is claimed.
