import unittest
from shapely import box
from tools.support import runs


class TerrainCoverage(unittest.TestCase):
    def test_parent_halo_and_seam(self):
        points = set()
        for z, y, a, b in runs(box(179.99, 0.1, 180, 0.2), 10):
            for x in range(a, b+1):
                if z:
                    self.assertIn((z-1, y//2, x//2), points)
                self.assertNotIn((z, y, x), points)
                points.add((z, y, x))
        self.assertIn((10, 511, 1023), points)
        self.assertIn((10, 511, 0), points)

    def test_full_world(self):
        self.assertEqual(sum(b-a+1 for z, y, a, b in runs(box(-180, -90, 180, 90), 5)),
                         sum(4**z for z in range(6)))
