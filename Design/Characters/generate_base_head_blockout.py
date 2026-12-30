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
    return vertices, faces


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
        "Created PL base-head blockout candidate. Separate facial proxy volumes "
        "are not production topology; review frontal, 3/4 and profile silhouettes."
    )


if __name__ == "__main__":
    build_scene()
