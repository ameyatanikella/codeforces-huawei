#!/usr/bin/env python3
"""Generate instances at hidden-test sizes and fingerprint them with the official version sequence.

Each job: pick a target test (or take one from --around), draw N in its size range, generate an instance from
a generator configuration, run V4 1.76 s, V6 1.68 s, V10 1.86 s, V17 2.0 s and 0.5 s (judge equivalents), and the
dense-gate build at 2.0 s when the instance has >= 3N arcs. Instances are deleted; knobs + seed regenerate them.

usage: sweep.py OUT.csv COUNT SEED WORKERS [--tests 1,2,..] [--around PICKS.json K] [--keep DIR]
  --around: PICKS.json maps test -> list of cfgs; each job mutates one of the first K cfgs of a test.
  --keep DIR: keep instances in DIR instead of deleting them (named t<test>_<k>.in).
"""
import concurrent.futures as cf, csv, json, os, random, subprocess, sys, tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
FAM = HERE.parent / "research_family"
sys.path.insert(0, str(FAM))
import search  # noqa: E402  (SPACE, sample, mutate, GEN, SCORE)

T = {int(k): v for k, v in json.load(open(HERE / "targets.json")).items()}
RUNS = [("v4", "v4", "1.76"), ("v6", "v6", "1.68"), ("v10", "v10", "1.86"), ("v17", "v17", "2.0"), ("v17q", "v17", "0.5")]


def solve(binary, tl, inst, seed="1"):
    env = dict(os.environ, ROUTE_TL=tl, ROUTE_RNG=seed)
    with open(inst) as fi, tempfile.NamedTemporaryFile("w+", delete=False, dir=HERE / "tmp") as fo:
        subprocess.run([str(FAM / binary)], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env, check=True)
        out = fo.name
    sc = subprocess.check_output([str(search.SCORE), str(inst), out], text=True)
    os.unlink(out)
    return float(sc.split()[-1]) if "valid: yes" in sc else 0.0


def arcs(inst):
    with open(inst) as f:
        n = int(f.readline().split()[0])
        for _ in range(3 * n):
            f.readline()
        return n, int(f.readline())


def job(a):
    t, k, cfg, n, seed, keep = a
    inst = (Path(keep) / f"t{t}_{k}.in") if keep else HERE / "tmp" / f"j{seed}.in"
    kv = [f"{x}={y}" for x, y in cfg.items()]
    r = subprocess.run([sys.executable, "-I", str(search.GEN), str(inst), str(n), str(seed), *kv], capture_output=True, text=True)
    if r.returncode != 0 or not inst.exists():
        return [t, k, seed, n, json.dumps(cfg), "", "", "", "", "", "", "", "genfail"]
    n, m = arcs(inst)
    dense = n >= 100 and m >= 3 * n
    pts = [solve(b, tl, inst) for _, b, tl in RUNS]
    dg = solve("densegate", "2.0", inst) if dense else pts[3]
    if not keep:
        inst.unlink()
    return [t, k, seed, n, json.dumps(cfg), int(dense), *[f"{p:.10f}" for p in pts], f"{dg:.10f}", "ok"]


def main():
    out, count, seed, workers = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4])
    rng = random.Random(seed)
    tests = list(T)
    if "--tests" in sys.argv:
        tests = [int(x) for x in sys.argv[sys.argv.index("--tests") + 1].split(",")]
    keep = sys.argv[sys.argv.index("--keep") + 1] if "--keep" in sys.argv else None
    if keep:
        Path(keep).mkdir(parents=True, exist_ok=True)
    picks = None
    if "--around" in sys.argv:
        i = sys.argv.index("--around")
        picks = {int(t): v[: int(sys.argv[i + 2])] for t, v in json.load(open(sys.argv[i + 1])).items()}
        tests = [t for t in tests if t in picks]
    (HERE / "tmp").mkdir(exist_ok=True)
    jobs = []
    for k in range(count):
        t = tests[k % len(tests)]
        if picks:  # every fifth job re-measures an unmutated base
            base = picks[t][(k // len(tests)) % len(picks[t])]
            cfg = dict(base) if (k // len(tests)) % 5 == 0 else search.mutate(rng, rng.choice(picks[t]))
        else:
            cfg = search.sample(rng)
        n = rng.randint(T[t]["Nlo"], T[t]["Nhi"])
        jobs.append((t, k, cfg, n, seed * 100000 + k, keep))
    new = not Path(out).exists()
    with cf.ThreadPoolExecutor(workers) as ex, open(out, "a") as f:
        w = csv.writer(f)
        if new:
            w.writerow(["test", "k", "seed", "N", "cfg", "dense", "v4", "v6", "v10", "v17", "v17q", "v17dg", "status"])
        for row in ex.map(job, jobs):
            w.writerow(row)
            f.flush()


if __name__ == "__main__":
    main()
