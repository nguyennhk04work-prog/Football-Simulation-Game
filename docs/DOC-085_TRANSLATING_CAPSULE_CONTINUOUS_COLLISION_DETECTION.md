# DOC-085 — Translating Capsule Continuous Collision Detection

- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** Implemented; GitHub Actions #54/#55 SUCCESS.
- **Scope:** Linear translational motion of a capsule target during a sphere sweep, without capsule rotation or deformation.

## 1. Relative-motion query

`sweepSphereAgainstTranslatingCapsule()` accepts a moving sphere's start/end centers, radius, a capsule at the start of the step, and the capsule's world-space translation over the same normalized interval [0,1].

The query transforms the sphere path into the capsule's relative-motion frame by subtracting the capsule translation from the sphere end position, then reuses the established stationary sphere/capsule CCD routine. When a hit is found, it transforms the contact point back into world space at the reported time of impact. The contact normal and time fraction are preserved.

`SweptBallFootActionInput` now includes `footDisplacement`. A zero displacement retains stationary-foot behavior; a nonzero displacement represents linear translation of the capsule over the step. The ball and foot are both allowed to move linearly.

## 2. Tests and CI

Added integration tests for:
- A translating foot capsule reaching a stationary ball, with earliest impact time, normal and world-space contact point checked.
- A foot capsule moving away from a stationary ball, which must not create a false contact or permit a kick.

- Added a validation test confirming non-finite foot translation is rejected.

GitHub Actions [run #54](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048487893) SUCCESS on commit `3dde28f10e610da508408e502e76402afe00ce66`, [run #55](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048518569) SUCCESS on commit `21f7c8cd6f6fa3e1302c46369c222601d2a1108f`, and [run #56](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048752156) SUCCESS on commit `f0c83c207d882216c85af2972fdcbc021ae24954`. CMake Configure, warning-as-error Build and all CTest suites passed.

## 3. Boundaries

Only constant linear translation is supported. Capsule rotation, changing segment length/radius, curved/accelerated motion, animated limb geometry, full collision response and empirical calibration remain outside scope. The query does not claim to eliminate every possible tunneling case.
