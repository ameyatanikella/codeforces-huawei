#!/usr/bin/env python3
"""Per-test target signatures from ../official_results.csv, written to targets.json.

N: from calib/fit_sizes.py (judge memory). L: points of the current best (v17_densegate).
P46, P610, P1017: progress % between versions (official runs, each one noisy run).
D: quarter-time drop % vs mean(v15,v16,v17), normalized to exactly two halvings of CPU time.
G: dense-gate response % (v17_densegate vs mean(v15,v16,v17)); about 0 for sparse tests.
"""
import collections, csv, json, math, statistics as st
from pathlib import Path

NEST = {3: (497, 494, 500), 6: (497, 494, 500), 10: (497, 494, 500), 13: (497, 494, 500), 23: (497, 494, 500),
        15: (493, 492, 493), 18: (478, 465, 491), 25: (478, 465, 491), 12: (450, 438, 462), 5: (434, 430, 437),
        22: (424, 418, 429), 2: (406, 395, 417), 17: (406, 395, 417), 9: (387, 380, 394), 14: (387, 380, 394),
        1: (335, 315, 355), 4: (335, 315, 355), 21: (335, 315, 355), 8: (332, 308, 355), 19: (311, 308, 314),
        11: (240, 239, 240), 16: (181, 151, 211), 7: (87, 31, 142), 24: (87, 31, 142), 20: (30, 30, 30)}
d = collections.defaultdict(dict); tm = collections.defaultdict(dict)
for r in csv.DictReader(open(Path(__file__).resolve().parent.parent / "official_results.csv")):
    d[r["version"]][int(r["test"])] = float(r["points"]); tm[r["version"]][int(r["test"])] = int(r["time_ms"])
out = {}
for t in range(1, 26):
    ref = st.mean(d[v][t] for v in ("v15", "v16", "v17"))
    reft = st.mean(tm[v][t] for v in ("v15", "v16", "v17"))
    dbl = math.log2(reft / tm["v17_quarter"][t])
    drop = 100 * (1 - d["v17_quarter"][t] / ref)
    pc = lambda a, b: 100 * (d[b][t] / d[a][t] - 1)
    out[t] = dict(N=NEST[t][0], Nlo=NEST[t][1], Nhi=NEST[t][2], L=d["v17_densegate"][t],
                  P46=pc("v4", "v6"), P610=pc("v6", "v10"), P1017=100 * (ref / d["v10"][t] - 1),
                  D=drop * 2 / dbl if dbl > 0.5 else drop, G=100 * (d["v17_densegate"][t] / ref - 1),
                  # held out for validation
                  P45=pc("v4", "v5"), P67=pc("v6", "v7"), P78=pc("v7", "v8"), P810=pc("v8", "v10"), P1013=pc("v10", "v13"))
json.dump(out, open(Path(__file__).resolve().parent / "targets.json", "w"), indent=1)
print(" t    N      L    P46   P610  P1017      D      G")
for t, o in out.items():
    print(f"{t:2d} {o['N']:4d} {o['L']:6.2f} {o['P46']:+6.2f} {o['P610']:+6.2f} {o['P1017']:+6.2f} {o['D']:6.2f} {o['G']:+6.2f}")
