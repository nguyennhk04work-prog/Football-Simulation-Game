import json
import tempfile
import unittest
from pathlib import Path

from export_integrated_face_surface_obj import export_obj
from generate_base_head_blockout import build_integrated_face_surface_mesh


class IntegratedFaceSurfaceObjExportTests(unittest.TestCase):
    def test_exports_single_review_candidate_and_manifest(self):
        expected_vertices, expected_faces = build_integrated_face_surface_mesh()
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory) / "integrated-face-surface.obj"
            manifest = export_obj(output)
            text = output.read_text(encoding="utf-8")
            lines = text.splitlines()
            vertices = [line for line in lines if line.startswith("v ")]
            faces = [line for line in lines if line.startswith("f ")]
            objects = [line for line in lines if line.startswith("o ")]

            self.assertEqual(len(vertices), len(expected_vertices))
            self.assertEqual(len(faces), len(expected_faces))
            self.assertEqual(objects, ["o PL_IntegratedFaceSurface_Study_CANDIDATE"])
            self.assertEqual(manifest["review_state"], "NOT_REVIEWED")
            self.assertFalse(manifest["production_accepted"])
            self.assertEqual(manifest["vertices"], len(expected_vertices))
            self.assertEqual(manifest["faces"], len(expected_faces))
            self.assertEqual(manifest["orientation"], "outward_positive_signed_volume")
            self.assertGreater(manifest["signed_volume"], 0.0)

            parsed_manifest = json.loads(output.with_suffix(".json").read_text(encoding="utf-8"))
            self.assertEqual(parsed_manifest, manifest)
            self.assertEqual(parsed_manifest["topology_scope"],
                             "single_connected_closed_surface_relief_study")

    def test_obj_face_indices_are_one_based_and_in_range(self):
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory) / "candidate.obj"
            export_obj(output)
            lines = output.read_text(encoding="utf-8").splitlines()
            vertex_count = sum(line.startswith("v ") for line in lines)
            for line in lines:
                if not line.startswith("f "):
                    continue
                indices = [int(value) for value in line.split()[1:]]
                self.assertTrue(all(1 <= index <= vertex_count for index in indices))
                self.assertIn(len(indices), (3, 4))


if __name__ == "__main__":
    unittest.main()
