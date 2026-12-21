#!/usr/bin/env python3
"""Paired arm screen on fixed instance sets. Jobs are interleaved by instance so drift hits every arm alike.

usage: screen.py OUT.csv ARMS_FILE SEEDS WORKERS TL inst...
ARMS_FILE lines: name binary [KEY=VAL ...]     (# comments allowed)
"""
import concurrent.futures as cf, csv, os, subprocess, sys, tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
SCORE = HERE.parent / "research_v19" / "score"
out, armsf, seeds, workers, tl = sys.argv[1:6]
insts = sys.argv[6:]
arms = []
for line in Path(armsf).read_text().splitlines():
    line = line.split("#")[0].split()
    if line:
        arms.append((line[0], line[1], dict(kv.split("=", 1) for kv in line[2:])))
jobs = [(a, i, s) for i in insts for s in seeds.split(",") for a in arms]
(HERE / "tmp").mkdir(exist_ok=True)


def run(job):
    (name, binary, env_extra), inst, seed = job
    env = dict(os.environ, ROUTE_TL=tl, ROUTE_RNG=seed, **env_extra)
    with open(inst) as fi, tempfile.NamedTemporaryFile("w+", delete=False, dir=HERE / "tmp") as fo:
        subprocess.run([str(HERE / binary)], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env, check=True)
        route = fo.name
    sc = subprocess.check_output([str(SCORE), inst, route], text=True)
    os.unlink(route)
    pts = sc.split()[-1] if "valid: yes" in sc else "0"
    return [name, Path(inst).parent.name, Path(inst).name, seed, pts]


with cf.ThreadPoolExecutor(int(workers)) as ex, open(out, "w") as f:
    w = csv.writer(f)
    w.writerow(["arm", "family", "file", "seed", "points"])
    for row in ex.map(run, jobs):
        w.writerow(row)
        f.flush()
