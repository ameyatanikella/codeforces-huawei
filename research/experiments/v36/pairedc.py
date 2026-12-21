"""Clustered, matched comparisons for the v36c experiments, working on the raw simulator CSVs.

Only group IDs define clusters. All output failures stay in with zero points.
Shared sign flips guard the development screen against choosing a lucky arm.
"""

import argparse
import csv
import math
from pathlib import Path
import random
import statistics as st
import sys

sys.path.insert(0, str(Path("../../tools").resolve()))
from cfbench.effects import measure, read_panel
from cfbench.reference import common_reference


def signflips(samples, seed, draws):
    dims = {len(x) for x in samples}
    assert len(dims) == 1
    n = dims.pop()
    scaled = []
    for series in samples:
        radius = math.sqrt(sum(x * x for x in series)) or 1
        scaled.append([x / radius for x in series])
    obs = [abs(sum(x)) for x in scaled]

    # Split each sign pattern into blocks. A shared sign preserves covariance
    # between arms which saw the same profile and the same control.
    def table(v):
        out = [0.0]
        for k in v:
            out = [x - k for x in out] + [x + k for x in out]
        return out

    block = (n + 2) // 3
    groups = [tuple(table(r[j : j + block]) for j in range(0, n, block)) for r in scaled]
    assert all(len(g) == 3 for g in groups)
    rng = random.Random(seed)
    mask = (1 << block) - 1
    count = [1] * len(scaled)
    upper = []
    for _ in range(draws):
        w = rng.getrandbits(n)
        a = w & mask
        b = (w >> block) & mask
        c = w >> (2 * block)
        limit = 0
        for j, (lo, mid, hi) in enumerate(groups):
            t = abs(lo[a] + mid[b] + hi[c])
            count[j] += t >= obs[j] - 1.0e-10
            if t > limit:
                limit = t
        upper.append(limit)
    return [
        (m / (draws + 1), (1 + sum(q >= x - 1.0e-10 for q in upper)) / (draws + 1))
        for x, m in zip(obs, count)
    ]


def intervals(values):
    n = len(values)
    mu = st.fmean(values)
    scale = st.stdev(values) * math.sqrt(n)
    loo = [n * (n * mu - v) / (n - 1) for v in values]
    return dict(
        se=scale,
        loo_min=min(loo),
        loo_max=max(loo),
        median25=n * st.median(values),
        profile_wins=sum(x > 1e-8 for x in values),
        profile_losses=sum(x < -1e-8 for x in values),
        worst_cluster=min(values),
        best_cluster=max(values),
    )


def report(tags, control, arms, dest, draws):
    panels = [(k, *read_panel(k)) for k in tags]
    if not arms:
        arms = sorted(
            set.intersection(*[{r["arm"] for r in rows} for _, _, rows in panels])
            - {"v20", "v20cf", control}
        )
    assert len(set(arms)) == len(arms) and control not in arms
    rows = []
    samples = []
    for name in arms:
        plan_ids = {
            tuple(
                sorted((r["name"], r["source_sha"]) for r in plan["arms"] if r["name"] in (name, control))
            )
            for _, plan, _ in panels
        }
        if len(plan_ids) != 1 or len(next(iter(plan_ids))) != 2:
            raise ValueError("Source identity changed during " + name)
        s, cases = measure(panels, name, control)
        v = [s["profile_deltas"][str(i)] for i in range(1, 26)]
        assert len(s["profile_deltas"]) == 25
        samples.append(v)
        a, b = s["profile_bootstrap95"]
        worst = min(cases, key=lambda r: r["delta"])
        rows.append(
            dict(
                arm=name,
                baseline=control,
                n=s["n"],
                **s["per25"],
                **intervals(v),
                lo=a,
                hi=b,
                wlt="/".join(map(str, s["WLT"])),
                panels_up=s["panels_up"],
                panels=len(s["panel_deltas"]),
                slowest_panel=min(s["panel_deltas"]),
                fails=s["status_failures"],
                control_fails=s["control_failures"],
                worst_file=worst["file"],
                worst_delta=worst["delta"],
            )
        )
    for row, (p, adj) in zip(rows, signflips(samples, 8371051, draws)):
        row.update(p=p, adjusted_p=adj)
    rows.sort(key=lambda r: -r["delta"])
    dest.parent.mkdir(parents=True, exist_ok=True)
    with dest.open("w", newline="") as f:
        w = csv.DictWriter(f, list(rows[0]))
        w.writeheader()
        w.writerows(rows)
    print("per 25 vs", control, ",".join(tags))
    print("arm | Δ [95%] | gain cost risk | W/L/T | worst LOO | p adjusted | panels up")
    for r in rows:
        print(
            r["arm"],
            *[round(r[k], 4) for k in ("delta", "lo", "hi", "gain", "cost", "risk")],
            r["wlt"],
            round(r["loo_min"], 4),
            round(r["adjusted_p"], 5),
            str(r["panels_up"]) + "/" + str(r["panels"]),
        )
    return rows


if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("tags", nargs="+")
    p.add_argument("--control", help="reference for score differences, normally v36d")
    p.add_argument("--arms", nargs="+")
    p.add_argument("--output", type=Path)
    p.add_argument("--draws", type=int, default=65535)
    a = p.parse_args()
    if a.control is None:
        a.control = common_reference([{r["arm"] for r in read_panel(t)[1]} for t in a.tags])
    output = a.output or Path("cfstat") / ("_".join(a.tags) + "_vs_" + a.control + ".csv")
    report(a.tags, a.control, a.arms, output, a.draws)
