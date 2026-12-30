"""Export the integrated facial surface-relief candidate as a reviewable OBJ."""
from __future__ import annotations

import argparse
import json
import math
from pathlib import Path

from generate_base_head_blockout import build_integrated_face_surface_mesh


def export_obj(output: Path) -> dict[str, object]:
    vertices, faces = build_integrated_face_surface_mesh()
    if not vertices or not faces:
        raise ValueError("integrated face surface mesh must not be empty")
    if any(not math.isfinite(component) for vertex in vertices for component in vertex):
        raise ValueError("integrated face surface contains non-finite coordinates")
    if any(index < 0 or index >= len(vertices) for face in faces for index in face):
        raise ValueError("integrated face surface contains an invalid face index")

    output.parent.mkdir(parents=True, exist_ok=True)
    with output.open("w", encoding="utf-8", newline="\n") as stream:
        stream.write("# Pitch's Legends — integrated facial surface-relief study\n")
        stream.write("# Candidate only; not production facial topology or deformation-approved.\n")
        stream.write("o PL_IntegratedFaceSurface_Study_CANDIDATE\n")
        for x, y, z in vertices:
            stream.write(f"v {x:.12g} {y:.12g} {z:.12g}\n")
        for face in faces:
            stream.write("f " + " ".join(str(index + 1) for index in face) + "\n")

    signed_volume = 0.0
    for face in faces:
        origin = vertices[face[0]]
        for index in range(1, len(face) - 1):
            b = vertices[face[index]]
            c = vertices[face[index + 1]]
            cross = (
                b[1] * c[2] - b[2] * c[1],
                b[2] * c[0] - b[0] * c[2],
                b[0] * c[1] - b[1] * c[0],
            )
            signed_volume += (
                origin[0] * cross[0] +
                origin[1] * cross[1] +
                origin[2] * cross[2]
            ) / 6.0
    if signed_volume <= 0.0:
        raise ValueError("integrated face surface must have outward positive winding")

    minimum = [min(vertex[axis] for vertex in vertices) for axis in range(3)]
    maximum = [max(vertex[axis] for vertex in vertices) for axis in range(3)]
    manifest: dict[str, object] = {
        "candidate_id": "PL_IntegratedFaceSurface_Study_CANDIDATE",
        "review_state": "NOT_REVIEWED",
        "production_accepted": False,
        "topology_scope": "single_connected_closed_surface_relief_study",
        "vertices": len(vertices),
        "faces": len(faces),
        "orientation": "outward_positive_signed_volume",
        "signed_volume": signed_volume,
        "face_types": {
            "quads": sum(1 for face in faces if len(face) == 4),
            "triangles": sum(1 for face in faces if len(face) == 3),
        },
        "bounds": {"min": minimum, "max": maximum},
        "limitations": [
            "No true eyelid, lip-border or nostril edge loops",
            "No deformation or corrective-shape evidence",
            "No UVs, materials, skin shading, rigging or LOD",
            "Not production topology or visual acceptance",
        ],
    }
    output.with_suffix(".json").write_text(
        json.dumps(manifest, indent=2, sort_keys=True) + "\n",
        encoding="utf-8",
    )
    return manifest


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    manifest = export_obj(args.output)
    print(
        "Integrated facial surface OBJ export: PASS "
        f"({manifest['vertices']} vertices, {manifest['faces']} faces; NOT_REVIEWED)"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
