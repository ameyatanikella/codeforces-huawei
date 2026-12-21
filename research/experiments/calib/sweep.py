#!/usr/bin/env python3
"""Run v0, v2 and v3 on generated instances and record fingerprints.

usage: sweep.py CONFIG.txt OUT.csv WORKDIR BINDIR
CONFIG lines: label N reps key=value ...   (blank lines and # comments ignored)
Time budgets mimic the judge: v0 and v2 get ROUTE_TL=3.9 s wall (judge gave them ~3.5 s CPU),
v3 runs with its default timer.
"""
import concurrent.futures as cf, csv, math, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
cfg, out_csv, work, bindir = sys.argv[1:5]
os.makedirs(work, exist_ok=True)
SCORER = os.path.join(HERE, "..", "local_scorer")
SPEED = float(os.environ.get("SPEED", "1"))  # <1 emulates a slower judge CPU by shrinking every budget
SOLVERS = [("v0", "solver", {"ROUTE_TL": f"{3.9 * SPEED:.3f}"}), ("v2", "solver_v2", {"ROUTE_TL": f"{3.9 * SPEED:.3f}"}),
           ("v3", "solver_v3", {} if SPEED == 1 else {"ROUTE_TL": f"{4.55 * SPEED:.3f}"})]
jobs = []
for line in open(cfg):
    line = line.split("#")[0].split()
    if not line:
        continue
    label, N, reps, knobs = line[0], int(line[1]), int(line[2]), line[3:]
    for r in range(reps):
        jobs.append((label, N, r, knobs))

def gen(job):
    label, N, r, knobs = job
    path = os.path.join(work, f"{label}_N{N}_r{r}.in")
    if not os.path.exists(path):
        subprocess.run([sys.executable, "-I", os.path.join(HERE, "gen_param.py"), path, str(N), str(r)] + knobs, check=True)
    return path

def solve(args):
    path, (ver, exe, env) = args
    outp = f"{path}.{ver}.s{SPEED}.out"
    e = dict(os.environ); e.pop("ROUTE_TL", None); e.update(env)
    with open(path) as fi, open(outp, "w") as fo:
        subprocess.run([os.path.join(bindir, exe)], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=e, check=True)
    res = subprocess.run([SCORER, path, outp], capture_output=True, text=True).stdout
    pts = float([l for l in res.splitlines() if l.startswith("points")][0].split()[1])
    return path, ver, pts

with cf.ThreadPoolExecutor(6) as ex:
    paths = list(ex.map(gen, jobs))
with cf.ThreadPoolExecutor(6) as ex:
    results = list(ex.map(solve, [(p, s) for p in paths for s in SOLVERS]))
pts = {(p, v): x for p, v, x in results}
with open(out_csv, "a", newline="") as f:
    w = csv.writer(f)
    if f.tell() == 0:
        w.writerow(["speed", "label", "N", "rep", "knobs", "v0", "v2", "v3", "g02_pct", "g23_pct"])
    for (label, N, r, knobs), p in zip(jobs, paths):
        a, b, c = pts[p, "v0"], pts[p, "v2"], pts[p, "v3"]
        g1 = 100 * math.log(b / a) if a > 0 and b > 0 else float("nan")
        g2 = 100 * math.log(c / b) if b > 0 and c > 0 else float("nan")
        w.writerow([SPEED, label, N, r, " ".join(knobs), f"{a:.4f}", f"{b:.4f}", f"{c:.4f}", f"{g1:.3f}", f"{g2:.3f}"])
        print(f"s={SPEED} {label:14s} N={N} r={r}  v0 {a:7.3f}  v2 {b:7.3f}  v3 {c:7.3f}   v0->v2 {g1:+6.2f}%  v2->v3 {g2:+6.2f}%", flush=True)
