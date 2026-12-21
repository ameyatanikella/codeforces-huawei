#!/usr/bin/env python3
# Dose-response: run a solver at several ROUTE_TL budgets and seeds; one CSV row per run.
# usage: dose.py OUT.csv SOLVER TLS SEEDS WORKERS inst...      (TLS, SEEDS comma-separated)
import concurrent.futures as cf, csv, os, subprocess, sys, tempfile
from pathlib import Path

SCORE = Path(__file__).resolve().parent.parent / "research_v19" / "score"
out, solver, tls, seeds, workers = sys.argv[1:6]
insts = sys.argv[6:]
jobs = [(i, t, s) for t in tls.split(",") for s in seeds.split(",") for i in insts]


def run(job):
    inst, tl, seed = job
    env = dict(os.environ, ROUTE_TL=tl, ROUTE_RNG=seed)
    with open(inst) as fi, tempfile.NamedTemporaryFile("w+", delete=False) as fo:
        subprocess.run([solver], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env, check=True)
        route = fo.name
    sc = subprocess.check_output([str(SCORE), inst, route], text=True)
    os.unlink(route)
    pts = sc.split()[-1] if "valid: yes" in sc else "0"
    return [Path(inst).parent.name, Path(inst).name, tl, seed, pts]


with cf.ThreadPoolExecutor(int(workers)) as ex, open(out, "w") as f:
    w = csv.writer(f)
    w.writerow(["family", "file", "tl", "seed", "points"])
    for row in ex.map(run, jobs):
        w.writerow(row)
        f.flush()
