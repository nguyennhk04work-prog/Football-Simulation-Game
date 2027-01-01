import copy
import unittest

from facial_loop_topology_candidate import build_candidate, ring_patch, validate


class FacialLoopCandidateTests(unittest.TestCase):
    def test_malformed_candidate_roots_return_errors_without_crashing(self):
        for malformed in (None, [], "candidate"):
            with self.subTest(malformed=malformed):
                self.assertEqual(
                    validate(malformed),
                    ["candidate root must be an object"],
                )

    def test_candidate_is_deterministic_and_held(self):
        first, second = build_candidate(), build_candidate()
        self.assertEqual(first, second)
        self.assertEqual(first["disposition"], "HOLD_FOR_EVIDENCE")
        self.assertEqual(validate(first), [])

    def test_rejects_missing_or_unknown_candidate_type(self):
        for candidate_type in (None, "production_head", "other_topology_study"):
            data = build_candidate()
            if candidate_type is None:
                data.pop("candidate_type")
            else:
                data["candidate_type"] = candidate_type
            self.assertTrue(any(
                "unsupported candidate type" in error
                for error in validate(data)
            ))

    def test_whole_candidate_reports_three_disconnected_regions(self):
        data = build_candidate()
        self.assertEqual(data["topology_metrics"]["connected_components"], 3)
        self.assertFalse(data["topology_metrics"]["connected_production_mesh"])
        self.assertEqual(validate(data), [])

    def test_rejects_stale_whole_candidate_connectivity_metadata(self):
        data = build_candidate()
        data["topology_metrics"]["connected_components"] = 1
        self.assertTrue(any(
            "whole-candidate connected component count" in error
            for error in validate(data)
        ))

    def test_rejects_false_connected_mesh_claim(self):
        data = build_candidate()
        data["topology_metrics"]["connected_production_mesh"] = True
        self.assertTrue(any(
            "connected-production-mesh flag" in error
            for error in validate(data)
        ))

    def test_eye_and_mouth_patches_are_quad_annuli(self):
        data = build_candidate()
        for patch in data["regions"].values():
            self.assertTrue(patch["quads"])
            self.assertTrue(all(len(face) == 4 for face in patch["quads"]))
            edge_use = {}
            for face in patch["quads"]:
                for index, vertex in enumerate(face):
                    edge = tuple(sorted((vertex, face[(index + 1) % 4])))
                    edge_use[edge] = edge_use.get(edge, 0) + 1
            self.assertEqual(sum(count == 1 for count in edge_use.values()),
                             2 * patch["segments"])
            self.assertTrue(all(count in (1, 2) for count in edge_use.values()))

    def test_rejects_missing_region(self):
        data = build_candidate()
        del data["regions"]["left_eye"]
        self.assertTrue(any("required eye and mouth" in error for error in validate(data)))

    def test_rejects_non_finite_vertex(self):
        data = build_candidate()
        data["regions"]["left_eye"]["vertices"][0][0] = float("nan")
        self.assertTrue(any("finite coordinates" in error for error in validate(data)))

    def test_rejects_degenerate_quad(self):
        data = build_candidate()
        data["regions"]["mouth"]["quads"][0][3] = data["regions"]["mouth"]["quads"][0][0]
        self.assertTrue(any("valid four-vertex quad" in error for error in validate(data)))

    def test_rejects_unused_isolated_vertices(self):
        data = build_candidate()
        patch = data["regions"]["left_eye"]
        patch["vertices"].extend(copy.deepcopy(patch["vertices"][-patch["segments"]:]))
        patch["levels"] += 1
        errors = validate(data)
        self.assertTrue(any(
            "unused vertices found" in error
            for error in errors
        ))

    def test_rejects_non_manifold_edge(self):
        data = build_candidate()
        patch = data["regions"]["left_eye"]
        patch["quads"].append(copy.deepcopy(patch["quads"][0]))
        self.assertTrue(any("non-manifold edges" in error for error in validate(data)))

    def test_rejects_inconsistent_face_winding(self):
        data = build_candidate()
        patch = data["regions"]["right_eye"]
        patch["quads"][0] = list(reversed(patch["quads"][0]))
        self.assertTrue(any("inconsistent quad winding" in error for error in validate(data)))

    def test_rejects_boolean_component_count(self):
        data = build_candidate()
        data["topology_metrics"]["connected_components"] = True
        self.assertTrue(any(
            "whole-candidate connected component count" in error
            for error in validate(data)
        ))

    def test_rejects_boolean_schema_version(self):
        data = build_candidate()
        data["schema_version"] = True
        self.assertTrue(any("unsupported schema" in error for error in validate(data)))

    def test_malformed_vertex_container_returns_validation_error(self):
        for malformed in (None, 7, "vertices"):
            data = build_candidate()
            data["regions"]["left_eye"]["vertices"] = malformed
            self.assertTrue(validate(data))

    def test_malformed_quad_container_returns_validation_error(self):
        for malformed in (None, 7, "quads"):
            data = build_candidate()
            data["regions"]["left_eye"]["quads"] = malformed
            self.assertTrue(validate(data))

    def test_malformed_vertex_records_return_errors_without_crashing(self):
        for malformed in (None, 7, "vertex", {"x": 0.0, "y": 0.0, "z": 0.0}):
            data = build_candidate()
            data["regions"]["left_eye"]["vertices"][0] = malformed
            errors = validate(data)
            self.assertTrue(any(
                "vertex 0 must contain three finite coordinates" in error
                for error in errors
            ))

    def test_boolean_vertex_coordinate_is_rejected_without_crashing(self):
        data = build_candidate()
        data["regions"]["left_eye"]["vertices"][0][0] = True
        errors = validate(data)
        self.assertTrue(any(
            "vertex 0 must contain three finite coordinates" in error
            for error in errors
        ))

    def test_rejects_finite_coordinates_that_overflow_projected_quad_area(self):
        data = build_candidate()
        vertices = data["regions"]["left_eye"]["vertices"]
        vertices[0] = [1e308, 1e308, 0.0]
        vertices[1] = [1e308, -1e308, 0.0]
        errors = validate(data)
        self.assertTrue(any(
            "non-finite projected area" in error
            for error in errors
        ))

    def test_unrepresentably_large_integer_coordinates_return_errors(self):
        data = build_candidate()
        data["regions"]["left_eye"]["vertices"][0][0] = 10 ** 10000
        errors = validate(data)
        self.assertTrue(any(
            "vertex 0 must contain three finite coordinates" in error
            for error in errors
        ))

    def test_ring_patch_rejects_unrepresentably_large_integer_parameters(self):
        with self.assertRaisesRegex(ValueError, "invalid loop patch parameters"):
            ring_patch(10 ** 10000, 0.0, 0.1, 0.1)

    def test_ring_patch_rejects_finite_parameters_that_overflow_output_coordinates(self):
        with self.assertRaisesRegex(ValueError, "coordinates overflowed finite geometry"):
            ring_patch(1e308, 0.0, 1e308, 0.1)

    def test_ring_patch_rejects_non_integer_topology_counts(self):
        for levels, segments in ((2.5, 24), (4, 8.5), (True, 24), (4, True)):
            with self.subTest(levels=levels, segments=segments):
                with self.assertRaisesRegex(ValueError, "invalid loop patch parameters"):
                    ring_patch(0.0, 0.0, 0.1, 0.1,
                               levels=levels, segments=segments)


if __name__ == "__main__":
    unittest.main()
