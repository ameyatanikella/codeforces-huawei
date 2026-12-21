#!/usr/bin/env python3
"""Use --versions v37 for paired Codeforces timing and scoring against v36d.
Use cf_local.py for generated suites, timing probes and replay.

Legacy mode (no --versions argument) still runs solver variants on every instance in a folder and score them with local_scorer.

usage: bench.py INSTDIR [--workers 6] [--tl 4.3] [--reps 1] [--variants base,full,temper]
Each variant is a set of ROUTE_* environment variables for ./solver.
The hidden order from gen.py is also scored, as a reference.
"""
import argparse
import concurrent.futures as cf
import glob
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SOLVER = os.path.join(HERE, "solver")
SCORER = os.path.join(HERE, "local_scorer")

VARIANTS = {
    # the plain version: Smith/EDF seed, single-element moves, one cooling run
    "base": {"ROUTE_SEED": "edf", "ROUTE_BLOCK": "0", "ROUTE_MODE": "anneal"},
    # all tools: best of four seeds, block exchanges + swaps, one cooling run
    "full": {"ROUTE_SEED": "all", "ROUTE_BLOCK": "1", "ROUTE_MODE": "anneal"},
    # same, but replica exchange instead of one cooling run
    "temper": {"ROUTE_SEED": "all", "ROUTE_BLOCK": "1", "ROUTE_MODE": "temper"},
    # seeds alone (no search), to see what each construction is worth
    "seed_edf": {"ROUTE_SEED": "edf", "ROUTE_MODE": "none"},
    "seed_sidney": {"ROUTE_SEED": "sidney", "ROUTE_MODE": "none"},
    "seed_nn": {"ROUTE_SEED": "nn", "ROUTE_MODE": "none"},
    "seed_cc": {"ROUTE_SEED": "cc", "ROUTE_MODE": "none"},
}


def score(inst, outfile):
    r = subprocess.run([SCORER, inst, outfile], capture_output=True, text=True)
    m = re.search(r"points: ([0-9.]+)", r.stdout)
    valid = "valid: yes" in r.stdout
    return (float(m.group(1)) if m else 0.0), valid, r.stdout


def run_one(inst, variant, rep, tl, outdir):
    env = dict(os.environ, **VARIANTS[variant], ROUTE_TL=str(tl), ROUTE_RNG=str(1000 + rep))
    if variant.startswith("seed_"):
        env["ROUTE_TL"] = "0"   # skip search; polish also gets no time
    name = os.path.basename(inst)[:-3]
    out = os.path.join(outdir, f"{name}.{variant}.{rep}.out")
    with open(inst) as fi, open(out, "w") as fo:
        r = subprocess.run([SOLVER], stdin=fi, stdout=fo, stderr=subprocess.PIPE, env=env, text=True)
    pts, valid, txt = score(inst, out)
    if not valid:
        sys.stderr.write(f"INVALID {name} {variant} rep{rep}:\n{txt}\n{r.stderr[-500:]}\n")
    return name, variant, rep, pts, valid


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("instdir")
    ap.add_argument("--workers", type=int, default=6)
    ap.add_argument("--tl", type=float, default=4.3)
    ap.add_argument("--reps", type=int, default=1)
    ap.add_argument("--variants", default="base,full,temper,seed_edf,seed_sidney,seed_nn,seed_cc")
    ap.add_argument("--versions", help="comma-separated C++ versions, compared to v36d by default")
    ap.add_argument("--baseline", help="reference for paired scores with --versions")
    ap.add_argument("--tag", help="name for a new comparison under bin/cf_local/runs")
    ap.add_argument("--engine", choices=["native", "project", "x64", "gnu"], default="native")
    ap.add_argument("--std", choices=["20","23"], default="20")
    args = ap.parse_args()
    global SOLVER, SCORER
    from cfbench import worker_count
    from cfbench.build import source, Toolchain
    worker_count(args.workers)
    tc = Toolchain(args.engine, args.std)
    if args.versions:
        from cfbench.runner import run
        from cfbench.reference import with_reference
        versions, reference = with_reference(args.versions.split(","), args.baseline)
        print("Reference", reference)
        import time
        tag = args.tag or f"bench-{time.time_ns()}"
        screen = any(x == '--tl' or x.startswith('--tl=') for x in sys.argv[1:])
        bad = False
        for rep in range(args.reps):
            rows = run(tc, versions, args.instdir, tag if args.reps == 1 else tag + '-' + str(rep),
                       'screen' if screen else 'sim', args.workers, seed='default' if rep == 0 else 1000 + rep,
                       shuffle=87331 + rep, seconds=args.tl if screen else None, baseline=reference)
            bad |= any(x['status'] != 'OK' for x in rows)
        if bad:
            raise SystemExit(1)
        return
    # Older experiments use v1's flags. Rebuild these tools when the original
    # beside-script binaries are absent in this project layout.
    if not os.path.isfile(SOLVER):
        SOLVER = str(tc.compile(source("v1"), "legacy-v1"))
    if not os.path.isfile(SCORER):
        SCORER = str(tc.scorer())
    insts = sorted(glob.glob(os.path.join(args.instdir, "*.in")))
    variants = args.variants.split(",")
    outdir = os.path.join(args.instdir, "out")
    os.makedirs(outdir, exist_ok=True)

    jobs = [(i, v, r) for i in insts for v in variants for r in range(args.reps if not v.startswith("seed_") else 1)]
    res = {}
    with cf.ThreadPoolExecutor(args.workers) as ex:
        futs = [ex.submit(run_one, i, v, r, args.tl, outdir) for i, v, r in jobs]
        for f in cf.as_completed(futs):
            name, v, r, pts, valid = f.result()
            res.setdefault((name, v), []).append(pts if valid else 0.0)

    names = [os.path.basename(i)[:-3] for i in insts]
    hidden = {}
    for i in insts:
        h = i[:-3] + ".hidden"
        if os.path.exists(h):
            hidden[os.path.basename(i)[:-3]] = score(i, h)[0]

    cols = variants + (["hidden"] if hidden else [])
    print(f"{'instance':<12}" + "".join(f"{c:>13}" for c in cols))
    tot = {c: 0.0 for c in cols}
    for n in names:
        row = f"{n:<12}"
        for c in variants:
            v = sum(res[(n, c)]) / len(res[(n, c)])
            tot[c] += v
            row += f"{v:>13.5f}"
        if hidden:
            tot["hidden"] += hidden[n]
            row += f"{hidden[n]:>13.5f}"
        print(row)
    print(f"{'TOTAL':<12}" + "".join(f"{tot[c]:>13.4f}" for c in cols))


if __name__ == "__main__":
    main()
