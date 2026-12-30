# Core-to-Unreal Coordinate Convention — Proposal v0.1

- Project: Pitch's Legends
- Date: 2026-12-30 (UTC+7)
- Status: PROPOSED — PROJECT OWNER SIGN-OFF REQUIRED
- Authority: Gate A IR-05. This proposal does not open Gate A or authorize UE 5.9 work.
- Scope: portable adapter convention only; no Unreal source/project/config is changed.

## 1. Evidence and assumptions

The current FootballSimCore model stores player positions and velocities in a 2D `Vec2` pitch plane, ball position/velocity in `Vec3`, and uses a +Z static ground plane. MatchRuntime fixtures place the two goal lines at X=0 and X=105, with pitch centre Y=34; player capsule radius/height and ball radius use values consistent with metre-scale authoring.

The code does not yet contain a formally signed project-wide statement that every Core distance is in metres, nor a signed UE handedness/yaw convention. The assumptions below must therefore remain PROPOSED until approved and verified in the first controlled UE experiment.

## 2. Proposed axis mapping

| Core axis | Proposed meaning | Unreal axis | Transform |
|---|---|---|---|
| +X | Along pitch length, from one goal line toward the other | +X | Identity |
| +Y | Across pitch width | +Y | Identity |
| +Z | Up from the pitch surface | +Z | Identity |

- No axis swap, reflection or handedness-changing transform is proposed.
- Core heading is authored as `atan2(directionY, directionX)` in radians in the XY plane.
- Proposed Unreal yaw is the same geometric angle converted to degrees: `yawDeg = headingRad * 180 / pi`.
- The positive-yaw direction must be verified against Unreal's actual transform behavior before Gate B acceptance. If it differs, the adapter must use an explicit documented sign/basis conversion; never patch the visual actor ad hoc.

## 3. Proposed units

- Proposed Core distance unit: metre.
- Unreal distance unit: centimetre.
- Conversion: `100 Unreal cm / 1 Core unit`.
- Position: `UE = UEOrigin + 100 * CorePosition`.
- Velocity: `UEVelocity = 100 * CoreVelocity`; no origin offset applies to vectors.
- Ball radius, player capsule radius/height and all other linear dimensions use the same scale.
- Angular values remain radians in Core; convert to degrees only at the Unreal API boundary.

The metre assumption is strongly suggested by the existing ball/player/pitch fixture scales, but must be confirmed as a project-wide Core contract before production data is authored.

## 4. Origin policy

The adapter keeps origin explicit through `PresentationCoordinateConfig.engineOrigin`; it does not hardcode pitch dimensions.

Recommended scene placement: put the pitch centre at Unreal world origin. If a configured Core pitch has length `L` and width `W`, and Core (0,0) is the pitch corner, set:

```text
engineOrigin = (-0.5 * L * 100, -0.5 * W * 100, 0)
```

For the 105 m × 68 m integration fixture only, this evaluates to (-5250, -3400, 0) cm. These fixture dimensions are not a final product pitch-size decision.

## 5. Round-trip and orientation checks

The portable `EngineAdapterContract` tests already cover scale/origin position round-trip, velocity round-trip and identity-axis heading round-trip. Gate B must additionally verify:

1. Core origin and pitch centre map to the intended UE world positions.
2. +X, +Y and +Z basis vectors point along the intended scene axes.
3. Cardinal headings 0, +pi/2, pi and -pi/2 produce the expected actor yaw direction.
4. A player velocity of (1,0) Core units/s renders as 100 cm/s along UE +X; (0,1) renders along UE +Y.
5. Ball radius and capsule dimensions render at the same scale.
6. Transforming UE positions back to Core reproduces the original state within a declared floating-point tolerance.

No Chaos body or UE movement component may become an independent simulation authority during these checks.

## 6. Required owner decisions

- [ ] Confirm Core linear units are metres.
- [ ] Approve Core +X pitch length, +Y pitch width, +Z up.
- [ ] Approve identity axis mapping to UE X/Y/Z, with no reflection.
- [ ] Approve pitch-centred UE world origin with caller-supplied offset.
- [ ] Approve the same-sign yaw mapping as a provisional adapter rule; Gate B must verify cardinal headings in UE before any gameplay vertical slice.

## 7. Gate sequencing

To avoid a circular dependency, owner approval of this proposal is a design-level approval of the provisional mapping, not proof that Unreal implements the expected yaw behavior.

1. Once the owner approves units, axes, origin and the provisional heading rule, Gate A IR-05 may be marked MET at the portable-contract/design level and Project Control may open a narrowly scoped UE coordinate-verification experiment.
2. That first UE experiment is limited to basis vectors, origin, scale and cardinal yaw directions. It does not authorize gameplay, animation, physics or full vertical-slice testing.
3. Gate B records the observed UE yaw sign and transform behavior. If it differs from the proposal, update the adapter explicitly and repeat the coordinate checks before gameplay integration.

Until the owner signs the provisional convention, Gate A IR-05 remains PARTIAL and UE 5.9 remains HOLD.
