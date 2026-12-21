"""Fast invariants plus integration checks for a newly compiled engine."""

import math
import os
import random
import re
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from decimal import Decimal as D

from cfbench import (
    RESEARCH,
    SCORER,
    SCORER_HASH,
    build,
    calibration,
    checks,
    effects,
    families,
    runner,
    sha,
)

if (
    __name__ == "__main__"
    and len(sys.argv) > 1
    and sys.argv[1] in ("offline", "native", "gnu", "x64", "project")
):
    os.environ["CF_TEST_ENGINE"] = sys.argv.pop(1)
    if len(sys.argv) > 1 and sys.argv[1] in ("20", "23"):
        os.environ["CF_TEST_STD"] = sys.argv.pop(1)
engine = os.environ.get("CF_TEST_ENGINE", "offline")


class Contract(unittest.TestCase):
    def test_scorer(self):
        self.assertEqual(sha(SCORER), SCORER_HASH)

    def test_timer(self):
        for v in ("v4", "v6", "v10", "v17", "v17q", "v17d", "v20", "v26b", "v27b", "v36", "v36b"):
            s = build.source(v).read_text()
            t = build.clock_variant(s)
            self.assertNotIn("chrono::steady_clock::now() - T_START", t)
            self.assertIn("meter.wall(CPU_START)", t)
            self.assertEqual("meter.observed();" in t, "MOCK_WIN" in s)
            self.assertEqual(
                s[re.search(r"\bmain\s*\(", s).start() :], t[re.search(r"\bmain\s*\(", t).start() :]
            )
        with self.assertRaises(ValueError):
            build.clock_variant("int main(){}")

    def test_identity(self):
        standard = dict(plant=0.7, edges=1.2, chain=8, free=0.2, locked=0.1, win=0.34, zero=0.4)
        for n in (1, 2, 9, 32, 100):
            x, a, d = families.made(n, 46675, standard)
            y, b, f = families.made(n, 46675, standard | {"slack": 4.0})
            self.assertEqual(a, b)
            self.assertEqual(x.splitlines()[1:], y.splitlines()[1:])
            self.assertGreater(f["budget"], d["budget"])
            self.assertEqual((x, a, d), families.made(n, 46675, standard))
            self.assertNotEqual(x, families.made(n, 46676, standard)[0])

    def test_verdict(self):
        limits = [
            ("OK", 0, 0, 4.99, 4.91, 2048, 4.93, "release", True),
            ("INVALID", 0, 0, 0.02, 0.02, 10, 0.02, "sim", False),
            ("TLE", 0, 0, 5.01, 4.78, 100, 4.72, "release", True),
            ("TLE", 0, 0, 2.45, 2.4, 100, 5.08, "sim", True),
            ("OK", 0, 0, 5.11, 4.92, 100, 4.72, "sim", True),
            ("TLE", 9, 1, 5.05, 4.33, 100, 4.81, "release", False),
            ("MLE", 0, 0, 0.02, 0.02, 256 * 1048576 + 1, 0.02, "release", True),
            ("RE", 9, 0, 0.02, 0.02, 100, 0.02, "sim", True),
        ]
        for verdict, *args in limits:
            self.assertEqual(runner.verdict(*args), verdict)

    def test_clock_readings(self):
        with tempfile.TemporaryDirectory() as tmp:
            log = Path(tmp) / "example"

            def read(code=0):
                return runner.clock_data("sim", log, code, 1.2, 1.4, 2.5, 0.75)

            log.write_text("CF_METER 3.000 4.000 3.000\n")
            self.assertEqual(read(), (3.0, 4.0, 3.0))
            log.write_text(log.read_text() * 2)
            with self.assertRaises(ValueError):
                read()
            log.write_text("CF_METER 3.000 7.000 3.000\n")
            with self.assertRaises(ValueError):
                read()
            log.write_text("")
            with self.assertRaises(ValueError):
                read()
            self.assertEqual(read(-9), (3.0, 4.0, 3.0))

    def test_components(self):
        rng = random.Random(12349)
        for _ in range(100):
            g, h = rng.uniform(10, 99), rng.uniform(10, 99)
            cost, ref = rng.randrange(1000000), rng.randrange(1000000)
            risk, old = rng.uniform(0, 200), rng.uniform(0, 200)

            def row(s, c, e):
                return dict(
                    input_sha="a",
                    share="0.9",
                    status="OK",
                    B=1000000,
                    cost=c,
                    E=e,
                    points=s * math.exp(-c / 1000000 - 0.002 * e),
                )

            a, b = row(g, cost, risk), row(h, ref, old)
            vals = effects.components(a, b)
            self.assertAlmostEqual(sum(vals[1:]), vals[0])
            self.assertAlmostEqual(
                vals[1], math.log(g / h) * vals[0] / math.log(a["points"] / b["points"])
            )
            self.assertEqual(effects.components(a, a), (0,) * 5)
            fail = dict(a, status="RE", points=0)
            self.assertEqual(effects.components(fail, b), (-b["points"], 0, 0, 0, -b["points"]))
            with self.assertRaises(ValueError):
                effects.components(a, dict(b, share="0.7"))

    def test_rates(self):
        x = "main_iters=16430000 wall=2.0 process_cpu=1.641"
        y = "main_iters=32860000 wall=2.0 process_cpu=1.641"
        self.assertEqual(calibration.base_sample(x)[0], 1.0)
        self.assertEqual(runner.verdict(-9, 1, 30, 3, 1024, 3.9, "sim", False), "HOST_TIMEOUT")
        a = dict(raw=[x, y, x], cases=["a", "b"], workers=3, rate=1.0)
        b = dict(raw=[y, y], cases=["c"], workers=2, rate=2.0)
        plan = dict(
            sources=[dict(id=t) for t in "abc"],
            blocks=[a, b],
            speed=dict(by_probe=dict(base=1.0), rate=1.0),
        )
        self.assertEqual(calibration.checked_rates(plan), dict(a=1.0, b=1.0, c=2.0))
        b["rate"] = 1.8
        with self.assertRaises(ValueError):
            calibration.checked_rates(plan)

    def test_balance(self):
        share = calibration.load_profile("sample")
        arms = ["a", "b", "c", "d"]
        here = list(range(100))
        seed = 7123
        tasks = runner.plan(arms, here, share, 12345, seed, {})
        self.assertEqual(tasks, runner.plan(arms, here, share, 12345, seed, {}))
        self.assertEqual(len(tasks), 400)
        for i in here:
            ss = [(a, x) for a, k, x, *_ in tasks if k == i]
            self.assertEqual(set(a for a, x in ss), set(arms))
            self.assertEqual(len({x for a, x in ss}), 1)

    def test_token_rules(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "tiny.in"
            x = "1 1 1\n0 0 1 1\n0\n0\n0\n1 1\n"
            p.write_text(x)
            self.assertEqual(checks.check_input(p), 1)
            for row in (
                x + "1\n",
                x.replace("0 0 1 1", "0.0000 0 1 1"),
                x.replace("0 0 1 1", "101 0 1 1"),
            ):
                p.write_text(row)
                with self.assertRaises(ValueError):
                    checks.check_input(p)

    def test_probe_finite(self):
        s = "CF36timing build=1 hash=fdc4 work=6291456 walk=2.2 scans=128 beam=.18"
        self.assertEqual(calibration.timing_data(s)["hash"], "fdc4")
        with self.assertRaises(ValueError):
            calibration.timing_data(s.replace("work=6291456", "work=40"))


@unittest.skipIf(engine == "offline", "Needs local C++ build")
class Engine(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tc = build.Toolchain(engine, os.environ.get("CF_TEST_STD", "20"))
        cls.sc = cls.tc.scorer()
        cls.arms = [
            build.build_arm(cls.tc, v, mode)
            for v in ("v20", "v27b", "v36", "v36b")
            for mode in ("sim", "release")
        ]

    def test_control_scorer(self):
        with tempfile.TemporaryDirectory() as base:
            p = Path(base) / "x.in"
            out = p.with_suffix(".out")
            p.write_text("1 1 1\n0 0 1 1\n0\n0\n0\n1 1\n")
            out.write_text("0000000001\t\r\n")
            d, _ = runner.score(self.sc, p, out)
            self.assertEqual(d["points"], str((100 * (-D(1)).exp()).quantize(D("0.0000000001"))))
            for token in ("+1", "00", "2", "1.", "1 1", "00000000001", "", "-1"):
                out.write_text(token)
                d, _ = runner.score(self.sc, p, out)
                self.assertEqual(d["valid"], "no")
            p.write_text(
                "2 2 13\n3 1 2 3\n2 0 2 5\n0 10.5\n3 0\n0 .7\n0 0\n1\n1 2\n1 2\n1 2\n".replace(
                    ".7", "0.7"
                )
            )
            out.write_text("1 2\n")
            d, _ = runner.score(self.sc, p, out)
            self.assertEqual(d["cost"], "13 / 13")
            self.assertEqual(d["risk"], "0.700000")
            self.assertEqual(d["gain"], "10.500000")
            exact = 100 * D("15.5") / 105 * (-D("1.0014")).exp()
            self.assertLess(abs(D(d["points"]) - exact), D("0.00000000006"))
            for text, seq in [(p.read_text(), "2 1"), (p.read_text().replace("2 2 13", "2 2 12"), "1 2")]:
                p.write_text(text)
                out.write_text(seq)
                d, _ = runner.score(self.sc, p, out)
                self.assertEqual(d["valid"], "no")

    def test_outputs(self):
        for p in sorted((RESEARCH / "tests/ex").glob("*.in")):
            for item in self.arms:
                with tempfile.TemporaryDirectory() as tmp:
                    out = Path(tmp) / "x.out"
                    err = Path(tmp) / "x.err"
                    e = calibration.clean_env()
                    e.update(CF_RATE="2.3", CF_SHARE=".832")
                    t, cpu, rss, code, killed = runner.launch(item["path"], e, p, out, err, 6)
                    self.assertFalse(killed)
                    self.assertEqual(code, 0)
                    data, _ = runner.score(self.sc, p, out)
                    self.assertEqual(data["valid"], "yes")
                    self.assertEqual("CF_METER" in err.read_text(), item["mode"] == "sim")

    def test_launch_and_kill(self):
        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp)
            (base / "in").write_text("import time\ntime.sleep(3)\n")
            dt, cpu, rss, code, killed = runner.launch(
                sys.executable, calibration.clean_env(), base / "in", base / "out", base / "err", 0.09
            )
            self.assertTrue(killed)
            self.assertEqual(code, -9)
            self.assertLess(dt, 2)

    def test_witness(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "x.in"
            out = Path(tmp) / "x.out"
            for i, n in enumerate((1, 2, 21, 30, 49, 50, 99, 111, 241, 500)):
                p = dict(
                    plant=0.65,
                    free=0.2,
                    locked=0.15,
                    win=0.8,
                    chain=7,
                    osig=1.8,
                    omax=50000,
                    pin=10000,
                    edges=i + 1,
                    span=14 if i % 2 else 0,
                    bmode=i % 2,
                    zero=0.12,
                    slack=1.0,
                    shared=0.5,
                    hubs=0.22,
                )
                raw, a, d = families.made(n, 3459261 + i, p)
                path.write_text(raw)
                out.write_text(" ".join(str(x + 1) for x in a))
                self.assertEqual(checks.check_input(path), n)
                report, _ = runner.score(self.sc, path, out)
                self.assertEqual(report["valid"], "yes")
                self.assertEqual(report["cost"], f"{d['anchors']} / {d['budget']}")


if __name__ == "__main__":
    unittest.main(verbosity=2)
