"""Interim status, paired on complete stored cases only. Does not choose arms."""

import collections, csv, statistics as st
import os, sys, json
from pathlib import Path

tag = sys.argv[1]
d = Path(os.getenv("CF_LOCAL_DIR", "../../../bin/cf_local")) / "runs" / tag
plan = json.loads((d / "plan.json").read_text())
group = collections.defaultdict(dict)
with (d / "scores.csv").open() as f:
    for r in csv.DictReader(f):
        group[r["file"]][r["arm"]] = r
sets = [r for r in group.values() if len(r) == len(plan["arms"])]
print(
    "complete",
    len(sets),
    "of",
    len(plan["sources"]),
    "failures",
    sum(x["status"] != "OK" for v in sets for x in v.values()),
)
if sets:
    print("arm  vs27  vs36  W/L/T vs27  peakSimCPU peakRSS")
    for a in [r["name"] for r in plan["arms"]]:

        def differences(ref):
            return [float(v[a]["points"]) - float(v[ref]["points"]) for v in sets]

        h = differences("v27b")
        w = sum(x > 1e-8 for x in h)
        l = sum(x < -1e-8 for x in h)
        print(
            a,
            round(25 * st.fmean(h), 4),
            round(25 * st.fmean(differences("v36")), 4),
            f"{w}/{l}/{len(h) - w - l}",
            *[round(max(float(r[a][k]) for r in sets), 4) for k in ["virtual_cpu", "rss"]],
        )
