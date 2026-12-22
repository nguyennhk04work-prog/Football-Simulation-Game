# DOC-079 — Normal Collision Response and Positional Correction

- Code: DOC-079
- Version: 0.1.0
- Status: ENGINEERING SLICE — GITHUB ACTIONS #27 SUCCESS
- Scope: single-contact normal impulse and mass-weighted positional correction.

## API

### `resolveNormalImpulse(first, second, contact, restitution)`

- Each body supplies velocity and inverse mass.
- Inverse mass 0 represents a static body.
- Contact normal must be unit length and point from the second body toward the first.
- Restitution is explicitly supplied by the caller in [0, 1].
- The resolver computes only the normal impulse for an approaching pair.
- Separating or non-closing pairs receive no impulse.
- Two static bodies receive no impulse.
- Tangential velocity is unchanged; friction is not implemented.
- The result contains updated velocities, scalar normal impulse and an applied flag.
- The function does not mutate inputs.

For relative velocity (v_r = v_1-v_2) and normal (n), if (v_r\cdot n < 0):

`j = -(1 + e)(v_r · n) / (invMass1 + invMass2)`

Velocity changes are `+n*j*invMass1` and `-n*j*invMass2`.

### `computePositionalCorrection(...)`

- Computes separation offsets weighted by inverse mass.
- Caller supplies penetration slop and correction percentage in [0, 1].
- Only penetration beyond slop is corrected.
- Static bodies receive no offset; two static bodies or zero correction return no-op.
- The function returns offsets; caller applies them to body positions.
- It does not alter velocity or contact geometry.

## Tests

- Equal-mass elastic head-on collision and momentum component conservation.
- Zero-restitution collision against a static body.
- Separating pair and two-static-body no-op.
- Inverse-mass-weighted positional correction.
- Slop threshold and static-pair correction no-op.
- Invalid normal, restitution and inverse mass rejection.

## Limitations

- Single contact only; no iterative multi-contact solver, manifold, stacking or constraint graph.
- No friction, spin, angular velocity, inertia tensor, off-center impulse or torque.
- No CCD time-of-impact integration or automatic position rewind/advance.
- No collision world, broad phase, pair filtering integration or event lifecycle.
- Restitution, slop and correction percentage are caller inputs, not calibrated game constants.
- Not yet connected to ball/player gameplay or Unreal.
- This is an engineering primitive, not a claim of realistic match physics.

## CI verification

GitHub Actions [C++ Simulation Core run #27](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51041042513) completed **SUCCESS** on commit `e4726a8874408c6b6ef63817c647cd00ad12c7d4`. CMake Configure, warning-as-error Build and all CTest suites passed (3/3). This verifies the implemented normal-impulse and positional-correction primitives only, not a multi-contact solver or gameplay physics.
