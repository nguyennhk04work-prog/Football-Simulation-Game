# Core-to-Unreal Coordinate Convention — Approved v1.0

- Project: Pitch's Legends
- Date: 2026-12-30 (UTC+7)
- Status: **APPROVED BY PROJECT OWNER** — design-level convention.
- Authority: Gate A IR-05. Owner approval resolves the convention decision; it does not prove UE-side transform behavior or authorize UE 5.9 execution.
- Scope: portable adapter convention only; no Unreal source/project/config is changed.

## 1. Approved convention

The project owner approved the following convention on 2026-12-30:

| Concern | Approved rule |
|---|---|
| Core linear unit | metre |
| Unreal linear unit | centimetre |
| Scale | 1 Core metre = 100 Unreal centimetres |
| Core +X | Along pitch length, from one goal line toward the other |
| Core +Y | Across pitch width |
| Core +Z | Up from the pitch surface |
| Axis mapping | Core X/Y/Z → Unreal X/Y/Z, identity; no swap or reflection |
| World origin | Pitch centre is the recommended Unreal world origin; adapter origin remains caller-supplied |
| Heading | Core uses atan2(directionY, directionX) in radians; same-sign yaw is the provisional adapter rule, converted to degrees at the Unreal API boundary |

This is a project-level design decision, not a claim that all historical content has already been audited or that Unreal's observed yaw behavior has been tested.

## 2. Coordinate transforms

- Position: UEPositionCm = UEOriginCm + 100 * CorePositionM.
- Velocity: UEVelocityCmPerSec = 100 * CoreVelocityMPerSec; no origin offset applies to vectors.
- Ball radius, player capsule radius/height and all other linear dimensions use the same scale.
- Angular values remain radians in Core; convert to degrees only at the Unreal API boundary.
- The adapter keeps origin explicit through PresentationCoordinateConfig.engineOrigin; it must not hardcode pitch dimensions.

If Core (0,0) is a pitch corner and the configured pitch length/width are L/W metres, pitch-centred placement uses:

```text
engineOrigin = (-0.5 * L * 100, -0.5 * W * 100, 0) cm
```

For the 105 m × 68 m integration fixture only, this evaluates to (-5250, -3400, 0) cm. These fixture dimensions are not a final product pitch-size decision.

## 3. Evidence and implementation boundary

The existing FootballSimCore model stores player positions/velocities in a 2D Vec2 pitch plane, ball position/velocity in Vec3, and uses a +Z static ground plane. Existing MatchRuntime fixtures use metre-consistent pitch/player/ball scales. This evidence motivated the proposal; the project owner's approval now establishes the convention.

Portable EngineAdapterContract tests cover scale/origin position round-trip, velocity round-trip and identity-axis heading round-trip. Those tests are not a substitute for observing Unreal transforms.

## 4. Gate A IR-05 disposition

**IR-05: MET — owner decision/design-contract level.**

The following are approved and no longer pending owner decision:
- [x] Core linear units are metres.
- [x] Core +X pitch length, +Y pitch width, +Z up.
- [x] Identity axis mapping to Unreal X/Y/Z, with no reflection.
- [x] Pitch-centred Unreal world-origin recommendation with caller-supplied adapter offset.
- [x] Same-sign yaw as the provisional adapter rule, subject to Gate B observation.

IR-05 being MET does not imply Gate A overall is MET, does not certify the full Integration Readiness Gate, and does not authorize UE 5.9 build/editor/Play/runtime work. UE 5.9 remains **HOLD** until the project owner explicitly resumes it.

## 5. Gate B verification criteria — NOT YET RUN

When UE work is explicitly resumed, the first UE experiment is narrowly limited to coordinate verification:

1. Core origin and pitch centre map to the intended UE world positions.
2. +X, +Y and +Z basis vectors point along the intended scene axes.
3. Cardinal headings 0, +π/2, π and -π/2 produce the expected actor yaw direction.
4. A player velocity of (1,0) Core units/s renders as 100 cm/s along UE +X; (0,1) renders along UE +Y.
5. Ball radius and capsule dimensions render at the same scale.
6. Transforming UE positions back to Core reproduces the original state within a declared floating-point tolerance.

No Chaos body or UE movement component may become an independent simulation authority during these checks. If observed yaw behavior differs from the provisional same-sign rule, update the adapter through an explicit documented sign/basis conversion and repeat the checks; never patch the visual actor ad hoc.

## 6. Portable implementation binding

- `kUnrealCentimetersPerCoreMeter` is the named 100.0 scale constant in the portable adapter contract.
- `makeUnrealPresentationCoordinateConfig(engineOrigin)` creates the approved mapping while keeping the world origin caller-supplied.
- Regression tests assert exact 100 cm position and velocity scaling and reject a non-finite origin.
- The lower-level configurable mapping remains available for non-Unreal adapters; Unreal-facing code should use the named factory rather than re-entering the scale manually.

## 7. Governance

- This document supersedes Proposal v0.1 and records the project owner's approval.
- Portable contract/code/test work may proceed under this convention without opening UE.
- UE 5.9 remains HOLD; no editor, build, Play, runtime or project/config/source changes are authorized by this approval alone.
- Gate B remains NOT_RUN until a separate explicit owner instruction resumes UE work.
