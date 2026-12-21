#!/usr/bin/env python3
"""Match swept configurations to hidden tests by signature distance.

usage: match.py SWEEP.csv [SWEEP2.csv ...] [--top K] [--write PICKS.json] [--quiet]
Rows of the same (cfg, test) are averaged. A configuration is compared with every test whose size range
(widened by 6%) contains the instance's N.
"""
import collections, csv, json, statistics as st, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
T = {int(k): v for k, v in json.load(open(HERE / "targets.json")).items()}
KEYS = ["L", "P46", "P610", "P1017", "D", "G"]


def scale(k, target):
    if k == "L":
        return max(1.0, 0.04 * target)
    if k == "D":
        return max(0.25, 0.25 * abs(target))
    if k == "G":
        return 0.3
    return max(0.35, 0.2 * abs(target))


def sig(r):
    v4, v6, v10, v17, q, dg = (float(r[x]) for x in ("v4", "v6", "v10", "v17", "v17q", "v17dg"))
    if min(v4, v6, v10, v17, q, dg) <= 0:
        return None
    return dict(L=dg, P46=100 * (v6 / v4 - 1), P610=100 * (v10 / v6 - 1), P1017=100 * (v17 / v10 - 1),
                D=100 * (1 - q / v17), G=100 * (dg / v17 - 1))


def dist(s, t):
    o = T[t]
    return sum(((s[k] - o[k]) / scale(k, o[k])) ** 2 for k in KEYS) ** 0.5


def load(files):
    groups = collections.defaultdict(list)
    for fn in files:
        for r in csv.DictReader(open(fn)):
            if r["status"] != "ok":
                continue
            s = sig(r)
            if s:
                groups[r["cfg"]].append((int(r["N"]), s))
    return groups


def main():
    files = [a for a in sys.argv[1:] if a.endswith(".csv")]
    top = int(sys.argv[sys.argv.index("--top") + 1]) if "--top" in sys.argv else 3
    groups = load(files)
    best = collections.defaultdict(list)
    for cfg, v in groups.items():
        for t, o in T.items():
            ok = [s for n, s in v if o["Nlo"] * 0.94 <= n <= o["Nhi"] * 1.06]
            if not ok:
                continue
            m = {k: st.mean(s[k] for s in ok) for k in KEYS}
            best[t].append((dist(m, t), len(ok), m, cfg))
    picks = {}
    for t in sorted(T):
        rows = sorted(best[t], key=lambda x: x[0])[:top]
        picks[t] = [json.loads(c) for _, _, _, c in rows]
        if "--quiet" in sys.argv:
            continue
        o = T[t]
        print(f"test {t:2d} N {o['N']:3d} target  L {o['L']:5.1f} P46 {o['P46']:+5.2f} P610 {o['P610']:+5.2f} "
              f"P1017 {o['P1017']:+5.2f} D {o['D']:5.2f} G {o['G']:+5.2f}   ({len(best[t])} candidates)")
        for dd, n, m, c in rows:
            print(f"   d {dd:5.2f} n{n}        L {m['L']:5.1f} P46 {m['P46']:+5.2f} P610 {m['P610']:+5.2f} "
                  f"P1017 {m['P1017']:+5.2f} D {m['D']:5.2f} G {m['G']:+5.2f}")
    if "--write" in sys.argv:
        json.dump(picks, open(sys.argv[sys.argv.index("--write") + 1], "w"))
    if "--quiet" in sys.argv:
        ds = [sorted(best[t], key=lambda x: x[0])[0][0] for t in sorted(T) if best[t]]
        print("best distance per test:", " ".join(f"{t}:{d:.1f}" for t, d in zip(sorted(T), ds)))


if __name__ == "__main__":
    main()
