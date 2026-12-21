#!/usr/bin/env python3
"""Rank searched configurations by distance to the target signature (official tests 5/12/18/25).

usage: rank.py SEARCH.csv [TOP] [--write-top FILE K]
Target: progress (V17/V4 - 1) 0.7% +- 0.45, quarter drop 0.85% +- 0.25, level 28.5 +- 1.5 points.
"""
import collections, csv, json, statistics as st, sys

TARGET = dict(P=(0.7, 0.45), D=(0.85, 0.25), L=(28.5, 1.5))
rows = collections.defaultdict(list)
for r in csv.DictReader(open(sys.argv[1])):
    if r["status"] != "ok":
        continue
    v4, full, q = float(r["v4_18"]), float(r["v17_20"]), float(r["v17_05"])
    if v4 <= 0 or full <= 0:
        continue
    rows[(r["cid"], r["cfg"])].append((100 * (full / v4 - 1), 100 * (1 - q / full), full))
scored = []
for (cid, cfg), v in rows.items():
    P, D, L = (st.mean(x[i] for x in v) for i in range(3))
    dist = sum(((val - TARGET[k][0]) / TARGET[k][1]) ** 2 for k, val in zip("PDL", (P, D, L))) ** 0.5
    scored.append((dist, cid, P, D, L, len(v), cfg))
scored.sort()
top = int(sys.argv[2]) if len(sys.argv) > 2 and not sys.argv[2].startswith("--") else 12
print(f"{len(scored)} configs. dist = normalized distance to target (P 0.7, D 0.85, level 28.5)")
for dist, cid, P, D, L, n, cfg in scored[:top]:
    c = json.loads(cfg)
    short = " ".join(f"{k}={c[k]}" for k in ("edges", "span", "win", "hnoise", "rcorr", "gexp", "gscale", "clus", "plant",
                                             "chain", "slack", "bmode", "qmax", "L0", "pin", "otail", "smooth"))
    print(f"{dist:5.2f} {cid:>8s} P {P:+5.2f}% D {D:5.2f}% L {L:5.1f} n={n} | {short}")
if "--write-top" in sys.argv:
    i = sys.argv.index("--write-top")
    with open(sys.argv[i + 1], "w") as f:
        for s in scored[: int(sys.argv[i + 2])]:
            f.write(s[6] + "\n")
