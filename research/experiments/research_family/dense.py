#!/usr/bin/env python3
"""Paired screen of V17 vs a variant on random dense-precedence families (>= 3N arcs, V17's legacy path).

usage: dense.py OUT.csv COUNT SEED WORKERS VARIANT_BINARY [TL]
One row per (instance, solver seed): cfg, N, v17 points, variant points.
"""
import concurrent.futures as cf, csv, json, random, subprocess, sys
from pathlib import Path
import search

HERE = Path(__file__).resolve().parent
out, count, seed, workers, variant = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), sys.argv[5]
tl = sys.argv[6] if len(sys.argv) > 6 else "2.0"
rng = random.Random(seed)
(HERE / "tmp").mkdir(exist_ok=True)


def job(args):
    k, cfg, n = args
    inst = HERE / "tmp" / f"d{seed}_{k}.in"
    kv = [f"{a}={b}" for a, b in cfg.items()]
    r = subprocess.run([sys.executable, "-I", str(search.GEN), str(inst), str(n), str(seed * 1000 + k), *kv],
                       capture_output=True, text=True)
    if r.returncode != 0:
        return []
    rows = []
    for s in ("1", "2"):
        a = solve("v17", tl, inst, s)
        b = solve(variant, tl, inst, s)
        rows.append([k, n, json.dumps(cfg), s, f"{a:.10f}", f"{b:.10f}"])
    inst.unlink()
    return rows


def solve(binary, tl, inst, s):
    import os, tempfile
    env = dict(os.environ, ROUTE_TL=tl, ROUTE_RNG=s)
    with open(inst) as fi, tempfile.NamedTemporaryFile("w+", delete=False, dir=HERE / "tmp") as fo:
        subprocess.run([str(HERE / binary)], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env, check=True)
        route = fo.name
    sc = subprocess.check_output([str(search.SCORE), str(inst), route], text=True)
    os.unlink(route)
    return float(sc.split()[-1]) if "valid: yes" in sc else 0.0


jobs = []
for k in range(count):
    cfg = search.sample(rng)
    cfg["edges"] = rng.choice([3, 4, 6, 8, 16])
    jobs.append((k, cfg, rng.choice([150, 300, 450, 500])))
with cf.ThreadPoolExecutor(workers) as ex, open(out, "w") as f:
    w = csv.writer(f)
    w.writerow(["k", "N", "cfg", "seed", "v17", "variant"])
    for rows in ex.map(job, jobs):
        w.writerows(rows)
        f.flush()
