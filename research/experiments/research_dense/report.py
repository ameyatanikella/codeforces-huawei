#!/usr/bin/env python3
"""Summarize a screen: each arm vs the control arm, paired by (file, seed), averaged per file.

usage: report.py SCREEN.csv [CONTROL_ARM]
"""
import collections, csv, statistics as st, sys

rows = list(csv.DictReader(open(sys.argv[1])))
ctrl = sys.argv[2] if len(sys.argv) > 2 else "ctrl"
pts = {(r["arm"], r["family"], r["file"], r["seed"]): float(r["points"]) for r in rows}
arms = list(dict.fromkeys(r["arm"] for r in rows))
fams = sorted({r["family"] for r in rows})
bad = sum(v <= 0 for v in pts.values())
print(f"{len(rows)} runs, {bad} invalid. Mean change vs '{ctrl}' (%), per-file average over seeds; SE across files.")
print(f"{'arm':14s} " + " ".join(f"{f:>16s}" for f in fams) + f" {'all':>16s}  win/loss")
for a in arms:
    if a == ctrl:
        continue
    cells, allv = [], []
    for fam in fams + [None]:
        per = collections.defaultdict(list)
        for (arm, fa, fi, s), v in pts.items():
            if arm != a or (fam and fa != fam):
                continue
            c = pts.get((ctrl, fa, fi, s))
            if c and v > 0:
                per[(fa, fi)].append(100 * (v / c - 1))
        m = [st.mean(x) for x in per.values()]
        if fam is None:
            allv = m
        cells.append(f"{st.mean(m):+.3f} ±{st.stdev(m) / len(m) ** .5:.3f}" if len(m) > 1 else "-")
    print(f"{a:14s} " + " ".join(f"{c:>16s}" for c in cells) + f"  {sum(x > 0.005 for x in allv)}/{sum(x < -0.005 for x in allv)}")
