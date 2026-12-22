# DOC-081 — Ball–Player Capsule Contact Response

- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** Engineering slice; GitHub Actions #39 SUCCESS.
- **Scope:** Engine-independent orchestration of a spherical ball collider against a capsule player collider.

## 1. Purpose

Combine the existing sphere–capsule contact query with the single-contact collision response primitives. The ball is the first body; the player capsule is the second body. The contact normal therefore points from the player capsule toward the ball.

## 2. Resolution sequence

1. Validate caller-supplied body states and coefficients.
2. Query overlap/touch geometry using `querySphereCapsuleContact`.
3. If no contact exists, return unchanged velocities and empty response outputs.
4. Resolve the normal impulse using caller-supplied restitution.
5. Resolve tangential friction using the post-normal velocities and the normal impulse magnitude, clamped by the caller-supplied Coulomb coefficient.
6. Compute mass-weighted positional correction using caller-supplied penetration slop and correction percentage.

The function does not mutate collider/body inputs. It returns updated velocities and position offsets; the caller applies those offsets to world positions.

## 3. Test coverage

Dedicated `ball_player_contact_tests` covers approaching overlap, no contact, separating contact, static player, tangential friction after normal response, and invalid coefficients even when no geometric contact exists.

## 4. CI verification

GitHub Actions [run #39](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51042057508) completed SUCCESS on commit `181cb5858c944cd15a46caceba66404138f8d634`. CMake configure, warning-as-error build, and all CTest suites including `ball_player_contact_tests` passed.

## 5. Boundaries

This is a single sphere-versus-capsule pair response, not a complete player collision system. It does not model angular velocity, limb-specific animation colliders, spin, rolling torque, static/dynamic friction regimes, contact manifolds, iterative constraints, player-vs-player collision, broad phase, moving-target CCD scheduling, gameplay event lifecycle, or Unreal integration.

No ball/player dimensions, restitution, friction coefficient, inverse mass, slop, or correction percentage are calibrated here. All remain caller supplied. CI success only confirms code/build/test behavior, not empirical football realism.
