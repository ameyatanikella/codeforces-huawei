#!/usr/bin/env python3
"""Interleaved paired multi-arm screener + statistical reporter for V20 experiments.

Usage:
  screen.py run OUT.csv ARMS.txt SEEDS WORKERS TL inst1 inst2 ...
  screen.py report OUT.csv [CONTROL_NAME]
"""
import collections
import concurrent.futures as cf
import csv
import math
import os
import random
import statistics as st
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
SCORE = HERE / "score"


def run_screen(out_csv, arms_file, seeds_str, workers, tl, insts):
    arms = []
    for line in Path(arms_file).read_text().splitlines():
        line = line.split("#")[0].strip()
        if not line:
            continue
        toks = line.split()
        name, binary = toks[0], toks[1]
        env_extra = dict(kv.split("=", 1) for kv in toks[2:])
        arms.append((name, binary, env_extra))

    seeds = seeds_str.split(",")
    # Interleave arms per (inst, seed) so system load affects all arms equally
    jobs = [(a, inst, s) for inst in insts for s in seeds for a in arms]
    tmp_dir = HERE / "tmp"
    tmp_dir.mkdir(exist_ok=True)

    def exec_one(job):
        (name, binary, env_extra), inst, seed = job
        bpath = Path(binary)
        if not bpath.is_absolute():
            bpath = HERE / binary
        env = dict(os.environ, ROUTE_TL=tl, ROUTE_RNG=seed, **env_extra)
        with open(inst) as fi, tempfile.NamedTemporaryFile("w+", delete=False, dir=tmp_dir) as fo:
            subprocess.run([str(bpath)], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env, check=True)
            route = fo.name
        sc = subprocess.check_output([str(SCORE), inst, route], text=True)
        os.unlink(route)
        valid = "valid: yes" in sc
        pts = float(sc.split()[-1]) if valid else 0.0
        fam = Path(inst).parent.name
        return [name, fam, Path(inst).name, seed, f"{pts:.10f}", "1" if valid else "0"]

    total = len(jobs)
    done = 0
    with cf.ThreadPoolExecutor(max_workers=int(workers)) as ex, open(out_csv, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["arm", "family", "file", "seed", "points", "valid"])
        for row in ex.map(exec_one, jobs):
            w.writerow(row)
            f.flush()
            done += 1
            if done % max(1, total // 10) == 0 or done == total:
                sys.stderr.write(f"\r[{done}/{total}]")
                sys.stderr.flush()
    sys.stderr.write("\n")


def report_csv(csv_path, ctrl="ctrl"):
    rows = list(csv.DictReader(open(csv_path)))
    by_arm = collections.defaultdict(lambda: collections.defaultdict(list))
    invalids = collections.Counter()
    arms_order = []
    fams = set()
    for r in rows:
        a, fam, fn, pts, ok = r["arm"], r["family"], r["file"], float(r["points"]), int(r.get("valid", 1))
        if a not in arms_order:
            arms_order.append(a)
        fams.add(fam)
        if not ok or pts <= 0:
            invalids[a] += 1
        by_arm[a][(fam, fn)].append(pts)

    if ctrl not in by_arm:
        ctrl = arms_order[0]

    # Average across seeds per (fam, file)
    avg = {a: {k: st.mean(v) for k, v in d.items()} for a, d in by_arm.items()}
    fams = sorted(fams)
    ctrl_keys = sorted(avg[ctrl].keys())

    hdr = f"{'arm':18s} | {'ALL %':>15s} | {'W/L/T':>9s}"
    for fam in fams:
        hdr += f" | {fam:>14s}"
    print(hdr)
    print("-" * len(hdr))

    for a in arms_order:
        if invalids[a]:
            print(f"WARNING: arm {a} had {invalids[a]} INVALID runs!")
        if a == ctrl:
            line = f"{a:18s} | {'(control)':>15s} | {'':>9s}"
            for fam in fams:
                vals = [avg[a][k] for k in ctrl_keys if k[0] == fam]
                line += f" | {st.mean(vals):14.4f}"
            print(line)
            continue
        diffs_all = []
        w = l = t = 0
        fam_str = {}
        for fam in fams:
            ks = [k for k in ctrl_keys if k[0] == fam and k in avg[a]]
            ds = [100.0 * (avg[a][k] / avg[ctrl][k] - 1.0) for k in ks]
            diffs_all.extend(ds)
            m = st.mean(ds)
            se = st.stdev(ds) / math.sqrt(len(ds)) if len(ds) > 1 else 0.0
            fam_str[fam] = f"{m:+.3f}±{se:.3f}"
            for d in ds:
                if d > 1e-6:
                    w += 1
                elif d < -1e-6:
                    l += 1
                else:
                    t += 1
        m_all = st.mean(diffs_all)
        se_all = st.stdev(diffs_all) / math.sqrt(len(diffs_all)) if len(diffs_all) > 1 else 0.0
        line = f"{a:18s} | {m_all:+.4f}±{se_all:.4f}% | {w:3d}/{l:3d}/{t:1d}"
        for fam in fams:
            line += f" | {fam_str[fam]:>14s}"
        print(line)


if __name__ == "__main__":
    cmd = sys.argv[1]
    if cmd == "run":
        run_screen(sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5], sys.argv[6], sys.argv[7:])
    elif cmd == "report":
        report_csv(sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else "ctrl")
    else:
        sys.exit(f"unknown cmd: {cmd}")
