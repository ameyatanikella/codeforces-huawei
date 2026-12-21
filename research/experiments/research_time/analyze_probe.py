#!/usr/bin/env python3
"""Analyze the quarter-time V17 judge probe.

Append the probe's 25 rows to routing/official_results.csv as version `v17_quarter`
(same columns: version,test,time_ms,mem_mb,points), then run:
    python3 analyze_probe.py [--version v17_quarter] [--dose dose.csv]

Per test it reports the drop from full time, its z-score against judge run-to-run noise, and a
projection of what 4x more search time would add on the hidden tests, using the local ratio
gain(4x more) / drop(quarter) measured in dose.csv.
"""
import argparse, collections, csv, math, statistics as st
from pathlib import Path

HERE = Path(__file__).resolve().parent
ap = argparse.ArgumentParser()
ap.add_argument("--version", default="v17_quarter")
ap.add_argument("--results", default=str(HERE.parent / "official_results.csv"))
ap.add_argument("--dose", default=str(HERE / "dose.csv"))
ap.add_argument("--target", type=float, default=914.0)
args = ap.parse_args()

d = collections.defaultdict(dict)
for r in csv.DictReader(open(args.results)):
    d[r["version"]][int(r["test"])] = float(r["points"])
if args.version not in d or len(d[args.version]) < 25:
    raise SystemExit(f"{args.version}: need 25 rows in {args.results} (found {len(d.get(args.version, {}))})")
q = d[args.version]
tests = range(1, 26)

# Judge run-to-run noise, relative to the score, from pairs that are the same search:
# v13 vs v13_repeat (identical code) and v15 vs v16 (v16 = v15 + an exact speedup).
rel = []
for a, b in [("v13", "v13_repeat"), ("v15", "v16")]:
    for t in tests:
        rel.append((d[a][t] - d[b][t]) / ((d[a][t] + d[b][t]) / 2))
sigma = st.pstdev(rel) / math.sqrt(2)  # one run, relative
refs = ["v15", "v16", "v17"]           # full-time runs of (nearly) the same search
ref = {t: st.mean(d[v][t] for v in refs) for t in tests}
se = sigma * math.sqrt(1 + 1 / len(refs))  # relative SE of ref - probe
progress = {t: d["v17"][t] / d["v4"][t] - 1 for t in tests}  # what algorithm changes moved since v4

# Local dose ratio: gain from 4x more time per unit of loss from 4x less, per family and pooled.
ratio = {}
if Path(args.dose).exists():
    m = collections.defaultdict(list)
    for r in csv.DictReader(open(args.dose)):
        m[(r["family"], r["file"], r["tl"])].append(float(r["points"]))
    fam_sum = collections.defaultdict(lambda: [0.0, 0.0])
    for (fam, f, tl), v in list(m.items()):
        if tl != "2.0":
            continue
        lo, mid, hi = st.mean(m[(fam, f, "0.5")]), st.mean(v), st.mean(m[(fam, f, "8.0")])
        for k in (fam, "all"):
            fam_sum[k][0] += mid - lo
            fam_sum[k][1] += hi - mid
    ratio = {k: g / l for k, (l, g) in fam_sum.items() if l > 0}

print(f"Probe {args.version} vs mean of {', '.join(refs)} (full time). Run noise sigma = {100 * sigma:.3f}% of a test's score;")
print(f"a single test's drop is significant at |z| > 2, i.e. beyond {200 * se:.2f}%.\n")
print(" test   full   quarter    drop   drop%      z   v4->v17 progress")
rows = []
for t in tests:
    drop = ref[t] - q[t]
    z = drop / ref[t] / se
    rows.append((t, drop, z))
    print(f"  {t:3d} {ref[t]:7.3f} {q[t]:8.3f} {drop:+7.3f} {100 * drop / ref[t]:+6.2f}% {z:+6.2f}   {100 * progress[t]:+6.2f}%")
tot = sum(r[1] for r in rows)
resp = [r for r in rows if r[2] > 2]
flat = [r for r in rows if r[2] < 1]
print(f"\nTotal: full {sum(ref.values()):.3f}, quarter {sum(q.values()):.3f}, drop {tot:+.3f} points "
      f"(SE {math.sqrt(sum((ref[t] * se) ** 2 for t in tests)):.2f})")
print(f"Responsive tests (z > 2): {[r[0] for r in resp]}  carrying {sum(r[1] for r in resp):+.3f} points")
print(f"Flat tests (z < 1): {[r[0] for r in flat]}")
xs = [progress[t] for t in tests]
ys = [r[1] / ref[r[0]] for r in rows]
mx, my = st.mean(xs), st.mean(ys)
cov = sum((x - mx) * (y - my) for x, y in zip(xs, ys))
corr = cov / math.sqrt(sum((x - mx) ** 2 for x in xs) * sum((y - my) ** 2 for y in ys))
print(f"Correlation of time sensitivity with v4->v17 progress: {corr:+.2f}")

if ratio:
    print("\nProjection of 4x more search time on the hidden tests (local gain/loss ratio x judge drop):")
    for k in ("all", "hard", "fp"):
        if k in ratio:
            print(f"  ratio from {k:4s} {ratio[k]:.3f} -> {tot * ratio[k]:+.2f} points")
    need = args.target - sum(d["v17"].values())
    print(f"  {args.target:.0f} needs {need:+.2f} points over V17's official {sum(d['v17'].values()):.4f}")
    print(f"  For 4x more search alone to reach it, the quarter-time drop would have to be about "
          f"{need / ratio['all']:.1f} points (local ratio {ratio['all']:.2f}).")
    print("  Caveat: locally, an instance's quarter-time drop barely predicts its own gain from more time\n"
          "  (correlation -0.03 hard, +0.14 planted), so read the per-test table as a screen, not a forecast.")
