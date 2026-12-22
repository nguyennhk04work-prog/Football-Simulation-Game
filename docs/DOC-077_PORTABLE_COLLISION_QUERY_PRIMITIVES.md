# DOC-077 — Portable Collision Query Primitives

- Code: DOC-077
- Version: 0.1.0
- Status: IMPLEMENTED CANDIDATE — GITHUB ACTIONS VALIDATION PENDING
- Scope: engine-independent narrow-phase geometry queries for the simulation core.

## Goal

Add deterministic, testable contact geometry primitives needed before ball/player interaction. This slice answers whether two supported shapes touch/overlap and, if so, returns a contact normal, a point on the second shape and penetration depth. It does not move bodies or apply impulses.

## Implemented API

- `CollisionFilter`: category and mask bitfields. Collision is enabled only when both objects mutually accept the other's category.
- `SphereCollider`: finite center and strictly positive radius.
- `CapsuleCollider`: finite segment endpoints and strictly positive radius; a zero-length segment is permitted and behaves as a sphere.
- `ContactGeometry`: normal, contact point and non-negative penetration.
- `querySphereSphereContact`: sphere/sphere overlap or exact-touch query.
- `querySphereCapsuleContact`: sphere/capsule query using the closest point on the capsule's center segment, clamped to segment endpoints.

## Geometry conventions

- All geometry uses the caller's world-unit convention; this module chooses no unit scale or gameplay dimensions.
- Contact normal points from the second shape toward the first shape.
- Contact point lies on the second shape's surface.
- Exact touching is a contact with zero penetration.
- Separated shapes return no contact.
- Coincident centers / sphere center on capsule axis use a deterministic +X fallback normal. This is a stable degeneracy policy, not a physically inferred direction.
- Invalid/non-finite centers, endpoints or non-positive/non-finite radii are rejected.

## Tests

- Mutual category/mask filtering, including one-sided mismatch and disabled mask.
- Sphere/sphere overlap, exact touch, separation and coincident-center degeneracy.
- Sphere/capsule interior segment contact, endpoint-cap contact and zero-length segment.
- Invalid geometry rejection.

## Explicit non-goals and limitations

- No collision response, positional correction, restitution, friction or impulse generation.
- No sphere/OBB, capsule/capsule, mesh, post, net or pitch-surface queries yet.
- No broad-phase spatial index, object IDs, pair deduplication or stable event lifecycle.
- Collision filters are a standalone predicate and are not yet wired into a world/scene collision manager.
- No continuous collision detection (CCD), swept tests or bounded substep policy.
- No player skeletal/limb collider mapping, hit zones, kick/trap/contact action model or Unreal integration.
- This geometry slice is not empirical validation and contains no calibrated body dimensions or tuning values.

## Acceptance gate

- C++20 warning-as-error build passes.
- CTest runs the existing player and ball suites plus the collision query suite.
- GitHub Actions result must be recorded before marking this document CI-verified.
- Next engineering gate: add swept sphere queries / CCD design and explicit collision-pair lifecycle before integrating contact response or gameplay actions.
