import unittest
from generate_base_head_blockout import HEAD_RINGS, RING_SEGMENTS, build_head_mesh


class BaseHeadBlockoutMeshTests(unittest.TestCase):
    def test_mesh_is_deterministic_quad_dominant_and_closed(self):
        vertices_a, faces_a = build_head_mesh()
        vertices_b, faces_b = build_head_mesh()
        self.assertEqual(vertices_a, vertices_b)
        self.assertEqual(faces_a, faces_b)
        self.assertEqual(len(vertices_a), len(HEAD_RINGS) * RING_SEGMENTS + 2)
        self.assertEqual((len(HEAD_RINGS) - 1) * RING_SEGMENTS, sum(
            len(face) == 4 for face in faces_a
        ))

        edge_use = {}
        for face in faces_a:
            for index, vertex in enumerate(face):
                edge = tuple(sorted((vertex, face[(index + 1) % len(face)])))
                edge_use[edge] = edge_use.get(edge, 0) + 1
        self.assertTrue(edge_use)
        self.assertEqual(set(edge_use.values()), {2})

    def test_rejects_non_monotonic_or_degenerate_profile(self):
        with self.assertRaises(ValueError):
            build_head_mesh(((0.0, 1.0, 1.0, 0.0), (0.0, 1.0, 1.0, 0.0),
                             (1.0, 1.0, 1.0, 0.0), (2.0, 1.0, 1.0, 0.0)))
        with self.assertRaises(ValueError):
            build_head_mesh(((0.0, 1.0, 1.0, 0.0), (1.0, 0.0, 1.0, 0.0),
                             (2.0, 1.0, 1.0, 0.0), (3.0, 1.0, 1.0, 0.0)))

    def test_profile_covers_neck_jaw_midface_and_cranium(self):
        z_values = [ring[0] for ring in HEAD_RINGS]
        self.assertLess(min(z_values), -0.5)
        self.assertGreater(max(z_values), 1.5)
        self.assertGreater(max(ring[1] for ring in HEAD_RINGS), 0.6)


if __name__ == "__main__":
    unittest.main()
