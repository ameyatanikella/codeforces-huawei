#!/usr/bin/env python3
"""Random search over gen_param.py knobs for a family that behaves like official tests 5/12/18/25.

Per instance: V4 at 1.8 s, V17 at 2.0 s and V17 at 0.5 s (local judge equivalents of V4, V17 and the
quarter-time probe). Progress = V17/V4 - 1, drop = 1 - V17(0.5)/V17(2.0), level = V17(2.0) points.
Instances are deleted after scoring; the knobs and seed regenerate them.

usage: search.py OUT.csv COUNT SEED WORKERS [N] [--around CONFIG_CSV TOPK]   (one row per instance)
"""
import concurrent.futures as cf, csv, json, os, random, subprocess, sys, tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
GEN = HERE.parent / "calib" / "gen_param.py"
SCORE = HERE.parent / "research_v19" / "score"
SPACE = dict(
    edges=[0, 0, 0.5, 1, 2, 4, 8], span=[0, 25, 100], win=[0.02, 0.05, 0.1, 0.2, 0.5, 1.0],
    hnoise=[0.5, 2, 99], rcorr=[0, 0.5, 0.9], rmax=[1], gexp=[1, 3, 8], gscale=[0.3, 0.6, 1.0],
    clus=[0, 0.5, 0.9], ncl=[8, 20], smooth=[0, 0.5], plant=[0, 0, 0.5, 0.9], chain=[0, 0, 8],
    anti=[-1, 0, 1], slack=[1.02, 1.05, 1.1, 1.2, 1.35, 1.6, 2.0], bmode=[0, 1], otail=[0, 1.2],
    pinlog=[0, 1], omu=[5, 6.5], omax=[3000, 50000], pin=[200, 10000], L0=[2000, 200000], qmax=[0, 50, 100],
)
RUNS = [("v4", "1.8"), ("v17", "2.0"), ("v17", "0.5")]


def sample(rng):
    return {k: rng.choice(v) for k, v in SPACE.items()}


def mutate(rng, cfg):
    c = dict(cfg)
    for k in rng.sample(sorted(SPACE), 2):
        c[k] = rng.choice(SPACE[k])
    return c


def solve(binary, tl, inst):
    env = dict(os.environ, ROUTE_TL=tl, ROUTE_RNG="1")
    with open(inst) as fi, tempfile.NamedTemporaryFile("w+", delete=False, dir=HERE / "tmp") as fo:
        subprocess.run([str(HERE / binary)], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env, check=True)
        out = fo.name
    sc = subprocess.check_output([str(SCORE), inst, out], text=True)
    os.unlink(out)
    return float(sc.split()[-1]) if "valid: yes" in sc else 0.0


def job(args):
    cid, cfg, n, seed = args
    inst = HERE / "tmp" / f"c{cid}_{seed}.in"
    kv = [f"{k}={v}" for k, v in cfg.items()]
    r = subprocess.run([sys.executable, "-I", str(GEN), str(inst), str(n), str(seed), *kv], capture_output=True, text=True)
    if r.returncode != 0 or not inst.exists():
        return [cid, seed, n, json.dumps(cfg), "", "", "", "genfail"]
    pts = [solve(b, tl, str(inst)) for b, tl in RUNS]
    inst.unlink()
    return [cid, seed, n, json.dumps(cfg), *[f"{p:.10f}" for p in pts], "ok"]


def main():
    out, count, seed, workers = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4])
    n = int(sys.argv[5]) if len(sys.argv) > 5 and not sys.argv[5].startswith("--") else 450
    rng = random.Random(seed)
    (HERE / "tmp").mkdir(exist_ok=True)
    if "--around" in sys.argv:
        i = sys.argv.index("--around")
        base = [json.loads(x) for x in Path(sys.argv[i + 1]).read_text().splitlines() if x.strip()][: int(sys.argv[i + 2])]
        cfgs = [mutate(rng, rng.choice(base)) for _ in range(count)]
    else:
        cfgs = [sample(rng) for _ in range(count)]
    jobs = [(f"{seed}_{k}", c, n, s) for k, c in enumerate(cfgs) for s in (seed * 1000 + 2 * k, seed * 1000 + 2 * k + 1)]
    new = not Path(out).exists()
    with cf.ThreadPoolExecutor(workers) as ex, open(out, "a") as f:
        w = csv.writer(f)
        if new:
            w.writerow(["cid", "seed", "N", "cfg", "v4_18", "v17_20", "v17_05", "status"])
        for row in ex.map(job, jobs):
            w.writerow(row)
            f.flush()


if __name__ == "__main__":
    main()
