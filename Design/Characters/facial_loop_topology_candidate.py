"""Deterministic quad-loop patch generator for facial topology blockout review.

Produces separate concentric quad patches around eye and mouth landmarks.
These are topology studies, NOT a connected production head mesh, rig, or
deformation-approved asset. Blender-independent for reproducible inspection.
"""
from __future__ import annotations

import json
import math
from pathlib import Path
from typing import Any


def _is_finite_number(value: Any) -> bool:
    """Return False for non-numbers and integers too large for finite floats."""
    if isinstance(value, bool) or not isinstance(value, (int, float)):
        return False
    try:
        return math.isfinite(value)
    except (OverflowError, TypeError, ValueError):
        return False


def ring_patch(
    cx: float,
    cy: float,
    rx: float,
    ry: float,
    levels: int = 4,
    segments: int = 24,
) -> dict[str, Any]:
    if (
        not all(_is_finite_number(v) for v in (cx, cy, rx, ry))
        or rx <= 0.0
        or ry <= 0.0
        or levels < 2
        or segments < 8
    ):
        raise ValueError("invalid loop patch parameters")

    vertices: list[list[float]] = []
    for level in range(levels):
        scale = 1.0 + 0.22 * level
        for index in range(segments):
            angle = 2.0 * math.pi * index / segments
            vertices.append([
                cx + rx * scale * math.cos(angle),
                cy + ry * scale * math.sin(angle),
                0.0,
            ])

    quads: list[list[int]] = []
    for level in range(levels - 1):
        inner = level * segments
        outer = (level + 1) * segments
        for index in range(segments):
            following = (index + 1) % segments
            quads.append([
                inner + index,
                inner + following,
                outer + following,
                outer + index,
            ])

    return {
        "vertices": vertices,
        "quads": quads,
        "segments": segments,
        "levels": levels,
    }


def _count_connected_components(regions: dict[str, Any]) -> int:
    """Count connected components across the complete multi-region candidate."""
    adjacency: dict[tuple[str, int], set[tuple[str, int]]] = {}
    for name, patch in regions.items():
        # Malformed geometry is reported by _validate_patch. The topology
        # summary must remain total over untrusted candidate data and must not
        # turn a useful validation error into a TypeError.
        if not isinstance(patch, dict):
            continue
        vertices = patch.get("vertices", [])
        if not isinstance(vertices, list):
            continue
        quads = patch.get("quads", [])
        for index in range(len(vertices)):
            adjacency[(name, index)] = set()
        if not isinstance(quads, list):
            continue
        for face in quads:
            if not isinstance(face, list) or len(face) != 4:
                continue
            if any(not isinstance(index, int) or isinstance(index, bool)
                   or index < 0 or index >= len(vertices) for index in face):
                continue
            for corner, index in enumerate(face):
                following = face[(corner + 1) % 4]
                adjacency[(name, index)].add((name, following))
                adjacency[(name, following)].add((name, index))

    components = 0
    unseen = set(adjacency)
    while unseen:
        components += 1
        stack = [unseen.pop()]
        while stack:
            current = stack.pop()
            neighbours = adjacency[current] & unseen
            unseen.difference_update(neighbours)
            stack.extend(neighbours)
    return components


def build_candidate() -> dict[str, Any]:
    regions = {
        "left_eye": ring_patch(-0.34, 0.24, 0.13, 0.075),
        "right_eye": ring_patch(0.34, 0.24, 0.13, 0.075),
        "mouth": ring_patch(0.0, -0.22, 0.23, 0.085, levels=5, segments=32),
    }
    return {
        "schema_version": 1,
        "candidate_type": "disconnected_facial_loop_topology_study",
        "disposition": "HOLD_FOR_EVIDENCE",
        "topology_metrics": {
            "connected_components": _count_connected_components(regions),
            "connected_production_mesh": False,
        },
        "regions": regions,
    }


def _boundary_loop_sizes(edges: list[tuple[int, int]]) -> list[int] | None:
    """Return boundary component sizes only when every boundary vertex has degree two."""
    adjacency: dict[int, set[int]] = {}
    for first, second in edges:
        if first == second:
            return None
        adjacency.setdefault(first, set()).add(second)
        adjacency.setdefault(second, set()).add(first)
    if not adjacency or any(len(neighbours) != 2 for neighbours in adjacency.values()):
        return None

    unseen = set(adjacency)
    sizes: list[int] = []
    while unseen:
        stack = [unseen.pop()]
        size = 0
        while stack:
            current = stack.pop()
            size += 1
            neighbours = adjacency[current] & unseen
            unseen.difference_update(neighbours)
            stack.extend(neighbours)
        sizes.append(size)
    return sorted(sizes)


def _validate_patch(name: str, patch: dict[str, Any]) -> list[str]:
    errors: list[str] = []
    vertices = patch.get("vertices")
    quads = patch.get("quads")
    segments = patch.get("segments")
    levels = patch.get("levels")

    if not isinstance(segments, int) or isinstance(segments, bool) or segments < 8:
        return [f"{name}: segments must be an integer >= 8"]
    if not isinstance(levels, int) or isinstance(levels, bool) or levels < 2:
        return [f"{name}: levels must be an integer >= 2"]
    if not isinstance(vertices, list) or len(vertices) != segments * levels:
        return [f"{name}: vertex count mismatch"]
    if not isinstance(quads, list) or not quads:
        return [f"{name}: quad faces are required"]

    vertices_are_valid = True
    for index, vertex in enumerate(vertices):
        if (
            not isinstance(vertex, list)
            or len(vertex) != 3
            or any(not _is_finite_number(value) for value in vertex)
        ):
            errors.append(f"{name}: vertex {index} must contain three finite coordinates")
            vertices_are_valid = False

    edge_use: dict[tuple[int, int], int] = {}
    vertex_adjacency = [set() for _ in vertices]
    winding_sign: int | None = None

    for face_index, face in enumerate(quads):
        if (
            not isinstance(face, list)
            or len(face) != 4
            or any(not isinstance(vertex, int) or isinstance(vertex, bool)
                   or vertex < 0 or vertex >= len(vertices) for vertex in face)
            or len(set(face)) != 4
        ):
            errors.append(f"{name}: face {face_index} is not a valid four-vertex quad")
            continue

        if not vertices_are_valid:
            continue

        area_twice = 0.0
        for corner, vertex_index in enumerate(face):
            next_index = face[(corner + 1) % 4]
            first = vertices[vertex_index]
            second = vertices[next_index]
            area_twice += first[0] * second[1] - second[0] * first[1]
            edge = (min(vertex_index, next_index), max(vertex_index, next_index))
            edge_use[edge] = edge_use.get(edge, 0) + 1
            vertex_adjacency[vertex_index].add(next_index)
            vertex_adjacency[next_index].add(vertex_index)

        if not math.isfinite(area_twice):
            errors.append(f"{name}: face {face_index} has non-finite projected area")
        elif abs(area_twice) <= 1e-12:
            errors.append(f"{name}: face {face_index} has zero projected area")
        else:
            sign = 1 if area_twice > 0.0 else -1
            if winding_sign is None:
                winding_sign = sign
            elif sign != winding_sign:
                errors.append(f"{name}: inconsistent quad winding at face {face_index}")

    if edge_use:
        non_manifold = [edge for edge, count in edge_use.items() if count > 2]
        if non_manifold:
            errors.append(f"{name}: non-manifold edges found ({len(non_manifold)})")
        boundary = [edge for edge, count in edge_use.items() if count == 1]
        if len(boundary) != 2 * segments:
            errors.append(
                f"{name}: expected two open boundary loops ({2 * segments} edges), "
                f"found {len(boundary)}"
            )
        else:
            loop_sizes = _boundary_loop_sizes(boundary)
            if loop_sizes != [segments, segments]:
                errors.append(
                    f"{name}: boundary edges must form exactly two closed loops "
                    f"of {segments} edges each"
                )

    if vertex_adjacency:
        isolated_vertices = [
            index for index, neighbours in enumerate(vertex_adjacency)
            if not neighbours
        ]
        if isolated_vertices:
            errors.append(
                f"{name}: unused vertices found ({len(isolated_vertices)})"
            )
        else:
            visited = set()
            stack = [0]
            while stack:
                current = stack.pop()
                if current in visited:
                    continue
                visited.add(current)
                stack.extend(vertex_adjacency[current] - visited)
            if len(visited) != len(vertices):
                errors.append(f"{name}: quad patch is disconnected")

    return errors


def validate(data: Any) -> list[str]:
    if not isinstance(data, dict):
        return ["candidate root must be an object"]
    errors: list[str] = []
    schema_version = data.get("schema_version")
    if not isinstance(schema_version, int) or isinstance(schema_version, bool) or schema_version != 1:
        errors.append("unsupported schema")
    if data.get("disposition") != "HOLD_FOR_EVIDENCE":
        errors.append("candidate must remain held")

    regions = data.get("regions")
    required = {"left_eye", "right_eye", "mouth"}
    if not isinstance(regions, dict) or set(regions) != required:
        return errors + ["required eye and mouth regions missing"]

    for name, patch in regions.items():
        if not isinstance(patch, dict):
            errors.append(f"{name}: patch must be an object")
            continue
        errors.extend(_validate_patch(name, patch))

    metrics = data.get("topology_metrics")
    if isinstance(regions, dict) and all(isinstance(patch, dict) for patch in regions.values()):
        actual_components = _count_connected_components(regions)
        if not isinstance(metrics, dict):
            errors.append("whole-candidate topology metrics are required")
        else:
            reported_components = metrics.get("connected_components")
            if (not isinstance(reported_components, int) or
                    isinstance(reported_components, bool) or
                    reported_components != actual_components):
                errors.append(
                    "whole-candidate connected component count does not match mesh data"
                )
            if metrics.get("connected_production_mesh") is not (actual_components == 1):
                errors.append(
                    "whole-candidate connected-production-mesh flag does not match mesh data"
                )
        if data.get("candidate_type") == "disconnected_facial_loop_topology_study" and actual_components < 2:
            errors.append("candidate is labelled disconnected but mesh data is connected")
    return errors


def main() -> None:
    import argparse

    parser = argparse.ArgumentParser()
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    candidate = build_candidate()
    errors = validate(candidate)
    if errors:
        raise SystemExit("\n".join(errors))
    args.output.write_text(
        json.dumps(candidate, indent=2, sort_keys=True) + "\n",
        encoding="utf-8",
    )
    print(f"wrote held topology study: {args.output}")


if __name__ == "__main__":
    main()
