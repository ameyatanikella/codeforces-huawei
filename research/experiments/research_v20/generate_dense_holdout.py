#!/usr/bin/env python3
"""Generate fixed fresh instances from the two existing dense families."""

import argparse
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import sys


ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parent / "calib"))
from gen_param import make, parse


def generate(job):
    path, size, seed, params = job
    path.write_text(make(size, str(seed), parse(params)))
    with path.open() as result:
        assert int(result.readline().split()[0]) == size
        for _ in range(3 * size):
            next(result)
        assert int(next(result)) >= 3 * size, path


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("output", type=Path)
    parser.add_argument("offset", type=int)
    parser.add_argument("per_family", type=int, choices=(12, 24))
    args = parser.parse_args()
    manifests = {
        "tf": ROOT.parent / "research_family" / "bench" / "tf.manifest",
        "dr": ROOT.parent / "research_dense" / "bench" / "dr.manifest",
    }
    jobs = []
    for family, manifest in manifests.items():
        target = args.output / family
        target.mkdir(parents=True, exist_ok=True)
        rows = [line.split() for line in manifest.read_text().splitlines()
                if line.strip() and not line.startswith("#")]
        assert len(rows) == 24
        for name, size, seed, *params in rows[::24 // args.per_family]:
            jobs.append((target / f"{name}.in", int(size), int(seed) + args.offset, params))
    with ProcessPoolExecutor(3) as pool:
        list(pool.map(generate, jobs))


if __name__ == "__main__":
    main()
