# DOC-080 — Coulomb Tangential Friction Impulse

- Code: DOC-080
- Version: 0.1.0
- Status: ENGINEERING SLICE — GITHUB ACTIONS #34 SUCCESS
- Scope: single-contact tangential friction impulse after a normal impulse is available.

## API

`resolveFrictionImpulse(first, second, contact, normalImpulseMagnitude, frictionCoefficient)`

- Uses the same velocity/inverse-mass body state and unit contact normal contract as DOC-079.
- The caller supplies a non-negative normal impulse magnitude and a non-negative friction coefficient.
- Tangential relative velocity is isolated by removing its normal component.
- The unconstrained impulse cancels tangential relative speed for the current single-contact pair.
- Coulomb limit clamps the magnitude to `frictionCoefficient * normalImpulseMagnitude`.
- The resulting impulse is applied in opposite directions weighted by inverse mass.
- No impulse is applied for zero normal impulse, zero coefficient, no tangential relative motion, or two static bodies.
- Returns updated velocities, impulse magnitude and applied flag; inputs are not mutated.

This is a single-step Coulomb friction approximation. It is not a full static/dynamic friction cone solver.

## Tests

- Coulomb clamp limits friction impulse magnitude.
- Below-limit case applies the unconstrained tangential cancellation impulse.
- Normal velocity component remains unchanged by this tangential impulse.
- Zero normal impulse and static-pair no-op.
- Negative friction coefficient rejected.

## Limitations

- No angular velocity, inertia tensor, spin transfer, off-center contact or rolling resistance torque.
- No distinction between static and dynamic friction coefficients.
- No iterative solver, multiple simultaneous contacts, contact manifold or persistent warm-starting.
- Coefficient and normal impulse are caller supplied and are not calibrated to ball, boot, turf or player materials.
- Must be sequenced after normal collision impulse; caller owns contact lifecycle and state integration.
- Not yet connected to ball/player gameplay or Unreal.

## CI verification

GitHub Actions [C++ Simulation Core run #34](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51041466137) completed **SUCCESS** on commit `4964a1cb4eb44813b441685c4921665d3be28444`. Configure, warning-as-error Build and all CTest suites passed (3/3). This verifies the single-contact friction primitive and covered tests only.
