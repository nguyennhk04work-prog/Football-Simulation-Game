# DOC-086 — Swept Ball–Player Contact Response

- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** Implemented; GitHub Actions #57/#58 SUCCESS.
- **Scope:** Single earliest time-of-impact response for a moving ball sphere against a linearly translating player capsule.

## 1. API and behavior

`resolveSweptBallPlayerContact()` combines the translating-capsule CCD query with the existing normal and Coulomb friction impulse primitives.

Inputs include the ball start/end positions and radius, the player's capsule at the start of the interval and its linear displacement, both bodies' velocity/inverse-mass states, restitution and friction coefficient. The ball is the first body; the player is the second body. The body velocities must describe the same simulation interval as the supplied displacement.

If the sweep misses, the result preserves both input velocities and reports no hit. If a hit is found, the function resolves a normal impulse at the earliest contact, then evaluates tangential friction using post-normal velocities and the supplied friction coefficient. It returns resulting velocities and the swept contact/time fraction without mutating inputs.

No positional correction is performed: the CCD result is an ideal zero-depth time-of-impact contact. The caller remains responsible for advancing positions and integrating the remainder of the simulation step after the impact.

## 2. Tests and CI

Added tests for:
- A fast-moving ball crossing a stationary player capsule, checking time of impact and equal-mass inelastic velocity response.
- A translating player capsule reaching a stationary ball, checking the response from relative motion.
- A swept miss, confirming both body velocities remain unchanged.
- Tangential motion during swept impact, confirming Coulomb friction runs after the normal impulse and transfers tangential velocity.
- A dynamic ball impacting a static player with nonzero restitution, checking the expected rebound velocity.

GitHub Actions [run #59](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049532245) SUCCESS on test commit `a3872e518baa0343086088f1675107742f69681f`. CMake Configure, warning-as-error Build and all CTest suites passed. GitHub Actions [run #60](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049704538) SUCCESS on commit `6670f0684bd902f52f93c839881d0cdb6eaf945e`.

GitHub Actions [run #57](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049189116) SUCCESS on implementation commit `523bc0642d8f45fedbc9005fa422df10189b8941`; [run #58](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049231462) SUCCESS on test commit `2a6ce8e7ff701caf3a22e048758a45ba007491b2`. CMake Configure, warning-as-error Build and all CTest suites passed.

## 3. Boundaries

This is a single-contact, linear-translation primitive. It does not provide iterative multi-contact solving, angular impulse/torque, rotating or deforming capsule motion, substep scheduling, positional correction after impact, animation/rig integration, empirical coefficient calibration or a complete player/world collision manager.
