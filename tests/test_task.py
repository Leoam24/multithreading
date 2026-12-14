import unittest

import numpy as np

from tp_multithreading.task import Task


class TestTask(unittest.TestCase):
    def test_init(self):
        t = Task(identifier=1, size=50)
        self.assertEqual(t.identifier, 1)
        self.assertEqual(t.size, 50)
        self.assertEqual(t.a.shape, (50, 50))
        self.assertEqual(t.b.shape, (50,))

    def test_work(self):
        t = Task(size=50)
        t.work()
        np.testing.assert_allclose(t.a @ t.x, t.b)
        self.assertGreater(t.time, 0)

    def test_json(self):
        a = Task()
        txt = a.to_json()
        b = Task.from_json(txt)
        self.assertEqual(a, b)


if __name__ == "__main__":
    unittest.main()
