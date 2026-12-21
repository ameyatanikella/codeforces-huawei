#!/usr/bin/env python3
# Run a solver on instances and keep the routes, to serve as reference (best known) solutions.
# usage: run_refs.py OUT.csv SOLVER TL SEED WORKERS inst...    (TL "default" = release timer)
import concurrent.futures as cf, csv, os, subprocess, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
SCORE = HERE.parent / "research_v19" / "score"
out, solver, tl, seed, workers = sys.argv[1:6]
insts = sys.argv[6:]


def run(inst):
    inst = Path(inst)
    tag = f"{inst.parent.name}_{inst.stem}.{Path(solver).name}.{tl}.{seed}"
    route = HERE / "out" / tag
    env = dict(os.environ, ROUTE_RNG=seed)
    env.pop("ROUTE_TL", None)
    if tl != "default":
        env["ROUTE_TL"] = tl
    with open(inst) as fi, open(route, "w") as fo:
        subprocess.run([solver], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env, check=True)
    sc = subprocess.check_output([str(SCORE), str(inst), str(route)], text=True)
    pts = sc.split()[-1] if "valid: yes" in sc else "0"
    return [inst.parent.name, inst.name, str(inst), Path(solver).name, tl, seed, pts, str(route)]


with cf.ThreadPoolExecutor(int(workers)) as ex, open(out, "a") as f:
    w = csv.writer(f)
    for row in ex.map(run, insts):
        w.writerow(row)
        f.flush()
        print(*row[:7], flush=True)
