import unittest
from generate_base_head_blockout import (
    HEAD_RINGS, RING_SEGMENTS, build_head_mesh,
    build_integrated_face_surface_mesh,
)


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


    def test_integrated_face_surface_is_one_closed_connected_mesh(self):
        vertices, faces = build_integrated_face_surface_mesh()
        repeated_vertices, repeated_faces = build_integrated_face_surface_mesh()
        self.assertEqual(vertices, repeated_vertices)
        self.assertEqual(faces, repeated_faces)
        self.assertEqual(len(faces), ((37 - 1) + 2) * 64)
        self.assertTrue(all(
            all(__import__("math").isfinite(value) for value in vertex)
            for vertex in vertices
        ))

        edge_use = {}
        adjacency = [set() for _ in vertices]
        for face in faces:
            for index, vertex in enumerate(face):
                following = face[(index + 1) % len(face)]
                edge = tuple(sorted((vertex, following)))
                edge_use[edge] = edge_use.get(edge, 0) + 1
                adjacency[vertex].add(following)
                adjacency[following].add(vertex)
        self.assertEqual(set(edge_use.values()), {2})
        visited = set()
        stack = [0]
        while stack:
            current = stack.pop()
            if current in visited:
                continue
            visited.add(current)
            stack.extend(adjacency[current] - visited)
        self.assertEqual(len(visited), len(vertices))

    def test_integrated_face_relief_has_symmetric_nose_eye_and_mouth_forms(self):
        base, _ = build_head_mesh(
            tuple(
                tuple(
                    HEAD_RINGS[index][axis] +
                    (HEAD_RINGS[index + 1][axis] - HEAD_RINGS[index][axis]) * step / 4.0
                    for axis in range(4)
                )
                for index in range(len(HEAD_RINGS) - 1)
                for step in range(4)
            ) + (HEAD_RINGS[-1],),
            64,
        )
        sculpted, _ = build_integrated_face_surface_mesh()

        def nearest_front(target_x, target_z):
            return min(
                (index for index, vertex in enumerate(base) if vertex[1] < 0.0),
                key=lambda index: (base[index][0] - target_x) ** 2 +
                                  (base[index][2] - target_z) ** 2,
            )

        nose = nearest_front(0.0, 0.20)
        eye = nearest_front(0.30, 0.73)
        mouth = nearest_front(0.0, 0.035)
        self.assertLess(sculpted[nose][1], base[nose][1] - 0.07)
        self.assertGreater(sculpted[eye][1], base[eye][1] + 0.025)
        self.assertGreater(sculpted[mouth][1], base[mouth][1] + 0.02)
        nostril = nearest_front(0.085, 0.115)
        self.assertGreater(sculpted[nostril][1], base[nostril][1] + 0.005)
        upper_lip = nearest_front(0.0, 0.095)
        self.assertLess(sculpted[upper_lip][1], base[upper_lip][1] - 0.005)

        segments = 64
        for ring_index in range(37):
            for index in range(segments):
                mirror_index = (segments // 2 - index) % segments
                left = sculpted[ring_index * segments + index]
                right = sculpted[ring_index * segments + mirror_index]
                self.assertAlmostEqual(left[0], -right[0], places=10)
                self.assertAlmostEqual(left[1], right[1], places=10)
                self.assertAlmostEqual(left[2], right[2], places=10)


    @staticmethod
    def signed_volume(vertices, faces):
        volume = 0.0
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
                volume += (
                    origin[0] * cross[0] +
                    origin[1] * cross[1] +
                    origin[2] * cross[2]
                ) / 6.0
        return volume

    def test_base_and_integrated_head_meshes_have_outward_winding(self):
        base_vertices, base_faces = build_head_mesh()
        face_vertices, face_faces = build_integrated_face_surface_mesh()
        self.assertGreater(self.signed_volume(base_vertices, base_faces), 0.0)
        self.assertGreater(self.signed_volume(face_vertices, face_faces), 0.0)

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
