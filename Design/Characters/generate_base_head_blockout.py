#!/usr/bin/env python3
"""Create an engine-independent Blender base-head blockout candidate.

Run from Blender's Scripting workspace. The generated mesh is a proportion/
silhouette blockout, not production facial topology or a shippable asset.
"""
from __future__ import annotations

import math
from typing import Sequence

# z, half-width, half-depth, front/back centre offset (Y)
HEAD_RINGS: tuple[tuple[float, float, float, float], ...] = (
    (-1.00, 0.30, 0.30, 0.02),  # neck base
    (-0.62, 0.34, 0.32, 0.01),  # neck
    (-0.25, 0.43, 0.39, 0.00),  # jaw/neck transition
    ( 0.05, 0.51, 0.46, 0.00),  # chin and jaw
    ( 0.38, 0.65, 0.52, 0.00),  # jaw angle
    ( 0.78, 0.70, 0.55, 0.00),  # cheek / midface
    ( 1.12, 0.64, 0.53, 0.01),  # temple
    ( 1.48, 0.62, 0.51, 0.02),  # forehead
    ( 1.78, 0.52, 0.45, 0.02),  # upper cranium
    ( 1.96, 0.30, 0.28, 0.02),  # crown
)
RING_SEGMENTS = 32


def build_head_mesh(
    rings: Sequence[tuple[float, float, float, float]] = HEAD_RINGS,
    segments: int = RING_SEGMENTS,
) -> tuple[list[tuple[float, float, float]], list[tuple[int, ...]]]:
    """Return a closed, quad-dominant loft mesh with deterministic indexing."""
    if len(rings) < 4 or segments < 8:
        raise ValueError("head blockout needs >=4 profile rings and >=8 segments")
    previous_z = -math.inf
    for z, width, depth, centre_y in rings:
        if not all(math.isfinite(v) for v in (z, width, depth, centre_y)):
            raise ValueError("head profile contains a non-finite value")
        if z <= previous_z or width <= 0.0 or depth <= 0.0:
            raise ValueError("head profile must rise monotonically with positive radii")
        previous_z = z

    vertices: list[tuple[float, float, float]] = []
    for z, width, depth, centre_y in rings:
        for index in range(segments):
            angle = (2.0 * math.pi * index) / segments
            vertices.append((
                width * math.cos(angle),
                centre_y - depth * math.sin(angle),
                z,
            ))

    faces: list[tuple[int, ...]] = []
    for ring_index in range(len(rings) - 1):
        lower = ring_index * segments
        upper = (ring_index + 1) * segments
        for index in range(segments):
            nxt = (index + 1) % segments
            faces.append((lower + index, lower + nxt, upper + nxt, upper + index))

    bottom_center = len(vertices)
    vertices.append((0.0, rings[0][3], rings[0][0]))
    top_center = len(vertices)
    vertices.append((0.0, rings[-1][3], rings[-1][0]))
    top_ring = (len(rings) - 1) * segments
    for index in range(segments):
        nxt = (index + 1) % segments
        faces.append((bottom_center, nxt, index))
        faces.append((top_center, top_ring + index, top_ring + nxt))
    # Consistent outward winding is required for correct DCC/engine normal handling.
    return vertices, [tuple(reversed(face)) for face in faces]


def _dense_profile(
    rings: Sequence[tuple[float, float, float, float]],
    subdivisions: int = 4,
) -> list[tuple[float, float, float, float]]:
    if subdivisions < 1:
        raise ValueError("profile subdivisions must be positive")
    dense: list[tuple[float, float, float, float]] = []
    for index in range(len(rings) - 1):
        start = rings[index]
        end = rings[index + 1]
        for step in range(subdivisions):
            alpha = step / subdivisions
            dense.append(tuple(
                start[axis] + (end[axis] - start[axis]) * alpha
                for axis in range(4)
            ))
    dense.append(rings[-1])
    return dense


def _gaussian(
    x: float, z: float, center_x: float, center_z: float,
    radius_x: float, radius_z: float,
) -> float:
    dx = (x - center_x) / radius_x
    dz = (z - center_z) / radius_z
    return math.exp(-0.5 * (dx * dx + dz * dz))


def build_integrated_face_surface_mesh(
    rings: Sequence[tuple[float, float, float, float]] = HEAD_RINGS,
    segments: int = 64,
    profile_subdivisions: int = 4,
) -> tuple[list[tuple[float, float, float]], list[tuple[int, ...]]]:
    """Return a denser single connected head surface with integrated facial relief.

    The eye sockets, brow, cheek, nose, mouth and chin are formed by deterministic
    front-surface displacement. No separate facial proxy mesh is joined, and no
    eyelid/lip edge-loop or deformation approval is implied.
    """
    dense = _dense_profile(rings, profile_subdivisions)
    vertices, faces = build_head_mesh(dense, segments)
    sculpted: list[tuple[float, float, float]] = []
    for ring_index, (z, width, _depth, _center_y) in enumerate(dense):
        for index in range(segments):
            x, y, vertex_z = vertices[ring_index * segments + index]
            angle = (2.0 * math.pi * index) / segments
            front_weight = max(0.0, math.sin(angle)) ** 4
            left_orbit = _gaussian(x, z, -0.30, 0.73, 0.20, 0.13)
            right_orbit = _gaussian(x, z, 0.30, 0.73, 0.20, 0.13)
            left_eye = _gaussian(x, z, -0.30, 0.73, 0.115, 0.065)
            right_eye = _gaussian(x, z, 0.30, 0.73, 0.115, 0.065)
            orbital_rim = 0.065 * (left_orbit + right_orbit)
            eye_recess = 0.180 * (left_eye + right_eye)
            brow = 0.055 * (
                _gaussian(x, z, -0.30, 0.91, 0.19, 0.060) +
                _gaussian(x, z, 0.30, 0.91, 0.19, 0.060)
            )
            cheek = 0.050 * (
                _gaussian(x, z, -0.43, 0.38, 0.17, 0.17) +
                _gaussian(x, z, 0.43, 0.38, 0.17, 0.17)
            )
            nose_bridge = 0.170 * _gaussian(x, z, 0.0, 0.43, 0.105, 0.30)
            nose_tip = 0.220 * _gaussian(x, z, 0.0, 0.24, 0.13, 0.10)
            nasal_ala = 0.045 * (
                _gaussian(x, z, -0.12, 0.15, 0.06, 0.055) +
                _gaussian(x, z, 0.12, 0.15, 0.06, 0.055)
            )
            nostril_recess = 0.065 * (
                _gaussian(x, z, -0.085, 0.115, 0.032, 0.022) +
                _gaussian(x, z, 0.085, 0.115, 0.032, 0.022)
            )
            upper_lip = 0.035 * _gaussian(x, z, 0.0, 0.095, 0.18, 0.030)
            lower_lip = 0.030 * _gaussian(x, z, 0.0, -0.020, 0.18, 0.032)
            mouth_recess = 0.090 * _gaussian(x, z, 0.0, 0.035, 0.22, 0.045)
            chin = 0.040 * _gaussian(x, z, 0.0, -0.12, 0.19, 0.085)
            relief = (
                orbital_rim + brow + cheek + nose_bridge + nose_tip +
                nasal_ala + upper_lip + lower_lip + chin -
                eye_recess - nostril_recess - mouth_recess
            )
            sculpted.append((x, y - front_weight * relief, vertex_z))
    # Preserve the original loft's two pole vertices; the face relief is applied
    # only to ring vertices and must not drop the closed-mesh caps.
    sculpted.extend(vertices[-2:])
    return sculpted, faces


def _add_ellipsoid(bpy, collection, name, location, scale, segments=24, rings=12):
    bpy.ops.mesh.primitive_uv_sphere_add(
        segments=segments, ring_count=rings, location=location
    )
    obj = bpy.context.object
    obj.name = name
    obj.scale = scale
    for polygon in obj.data.polygons:
        polygon.use_smooth = True
    for old_collection in list(obj.users_collection):
        old_collection.objects.unlink(obj)
    collection.objects.link(obj)
    return obj


def build_scene() -> None:
    import bpy

    collection_name = "PL_BaseHead_Blockout_Candidate"
    old = bpy.data.collections.get(collection_name)
    if old is not None:
        for obj in list(old.objects):
            bpy.data.objects.remove(obj, do_unlink=True)
        bpy.data.collections.remove(old)
    collection = bpy.data.collections.new(collection_name)
    bpy.context.scene.collection.children.link(collection)

    vertices, faces = build_head_mesh()
    mesh = bpy.data.meshes.new("PL_BaseHead_Blockout_Mesh")
    mesh.from_pydata(vertices, [], faces)
    mesh.update()
    head = bpy.data.objects.new("PL_BaseHead_Blockout_CANDIDATE", mesh)
    collection.objects.link(head)
    for polygon in mesh.polygons:
        polygon.use_smooth = True

    integrated_vertices, integrated_faces = build_integrated_face_surface_mesh()
    integrated_mesh = bpy.data.meshes.new("PL_IntegratedFaceSurface_Study_Mesh")
    integrated_mesh.from_pydata(integrated_vertices, [], integrated_faces)
    integrated_mesh.update()
    integrated_head = bpy.data.objects.new(
        "PL_IntegratedFaceSurface_Study_CANDIDATE", integrated_mesh
    )
    collection.objects.link(integrated_head)
    for polygon in integrated_mesh.polygons:
        polygon.use_smooth = True
    integrated_head.hide_set(True)

    # Front is -Y. These are separate proxy volumes for proportion review only.
    for side, sign in (("L", -1.0), ("R", 1.0)):
        _add_ellipsoid(bpy, collection, f"EyeSocketProxy_{side}",
                       (0.31 * sign, -0.455, 0.72), (0.19, 0.085, 0.13))
        _add_ellipsoid(bpy, collection, f"EarProxy_{side}",
                       (0.66 * sign, 0.005, 0.37), (0.13, 0.18, 0.27))
        _add_ellipsoid(bpy, collection, f"BrowMassProxy_{side}",
                       (0.30 * sign, -0.475, 0.91), (0.22, 0.075, 0.065))

    _add_ellipsoid(bpy, collection, "NoseBridgeProxy",
                   (0.0, -0.555, 0.43), (0.105, 0.15, 0.30))
    _add_ellipsoid(bpy, collection, "NoseTipProxy",
                   (0.0, -0.675, 0.22), (0.13, 0.12, 0.10))
    _add_ellipsoid(bpy, collection, "MouthVolumeProxy",
                   (0.0, -0.495, 0.035), (0.22, 0.075, 0.065))

    bpy.context.view_layer.objects.active = head
    head.select_set(True)
    for obj in collection.objects:
        obj.select_set(obj == head)
    print(
        "Created PL base-head blockout and hidden integrated facial-surface study. "
        "Toggle PL_IntegratedFaceSurface_Study_CANDIDATE for continuous facial relief; "
        "neither mesh is production topology or deformation-approved."
    )


if __name__ == "__main__":
    build_scene()
