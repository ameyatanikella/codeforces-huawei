#!/usr/bin/env python3
"""Compare local version-by-version progress per family with the official history of test groups.

Reads traj/<version>_<tl>.csv (dose.py output) and ../official_results.csv. Progress is the mean over
instances (or tests) of points / V4 points - 1, in percent.
"""
import collections, csv, glob, statistics as st
from pathlib import Path

HERE = Path(__file__).resolve().parent
VERS = ["v5", "v6", "v7", "v8", "v10", "v13", "v17"]
GROUPS = {"targets 5/12/18/25": [5, 12, 18, 25], "leaders 10/14/17/23": [10, 14, 17, 23],
          "all 25": list(range(1, 26))}

local = collections.defaultdict(dict)  # (version, tl) -> {(family, file): points}
for f in glob.glob(str(HERE / "traj" / "*.csv")):
    ver, tl = Path(f).stem.split("_")
    for r in csv.DictReader(open(f)):
        local[(ver, tl)][(r["family"], r["file"])] = float(r["points"])
main = {v: next(local[k] for k in local if k[0] == v and k[1] not in ("0.5", "8.0")) for v in ["v4"] + VERS}
fams = sorted({fam for fam, _ in main["v4"]})
bad = sum(p <= 0 for runs in local.values() for p in runs.values())

off = collections.defaultdict(dict)
for r in csv.DictReader(open(HERE.parent / "official_results.csv")):
    off[r["version"]][int(r["test"])] = float(r["points"])


def prog_local(ver, fam):
    return st.mean(100 * (main[ver][k] / main["v4"][k] - 1) for k in main["v4"] if k[0] == fam)


def prog_off(ver, tests):
    return st.mean(100 * (off[ver][t] / off["v4"][t] - 1) for t in tests)


def corr(a, b):
    ma, mb = st.mean(a), st.mean(b)
    num = sum((x - ma) * (y - mb) for x, y in zip(a, b))
    return num / (sum((x - ma) ** 2 for x in a) * sum((y - mb) ** 2 for y in b)) ** 0.5


print(f"invalid local runs: {bad}")
print("progress over V4 (%)   " + " ".join(f"{v:>6s}" for v in VERS))
rowsL = {fam: [prog_local(v, fam) for v in VERS] for fam in fams}
rowsO = {g: [prog_off(v, t) for v in VERS] for g, t in GROUPS.items()}
for fam, row in rowsL.items():
    print(f"local {fam:16s} " + " ".join(f"{x:+6.2f}" for x in row))
for g, row in rowsO.items():
    print(f"official {g:21s}"[:23] + " " + " ".join(f"{x:+6.2f}" for x in row))
print("\nshape correlation (local family vs official group, over the 7 versions):")
for fam, a in rowsL.items():
    print(f"  {fam:5s} " + "  ".join(f"{g}: {corr(a, b):+.2f}" for g, b in rowsO.items()))
print("\nV17 time response per family (mean over instances):")
for fam in fams:
    ks = [k for k in main["v4"] if k[0] == fam]
    full = local[("v17", "2.0")]
    drop = st.mean(100 * (1 - local[("v17", "0.5")][k] / full[k]) for k in ks)
    gain = st.mean(100 * (local[("v17", "8.0")][k] / full[k] - 1) for k in ks)
    lvl = st.mean(full[k] for k in ks)
    print(f"  {fam:5s} level {lvl:5.1f}  quarter drop {drop:.2f}%  4x gain {gain:.2f}%  ratio {gain / drop:.2f}")
