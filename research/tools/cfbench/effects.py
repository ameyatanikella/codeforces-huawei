"""Paired changes, exact log-mean attribution and profile-aware uncertainty."""

import collections
import csv
import json
import math
import random
import statistics as st
from pathlib import Path

from . import OUT, sha, write_json


def components(a, b):
    """Return the signed point difference and its additive terms.

    log(A/B) = log[(Q+Ga)/(Q+Gb)] + (Cb-Ca)/budget + .002(Eb-Ea).
    Multiplication by the logarithmic mean of A and B turns this into points.
    The quality residual includes ~1e-10 of scorer rounding. Keep all failures.
    """
    if a["input_sha"] != b["input_sha"] or a["share"] != b["share"]:
        raise ValueError("Different instances or loads in a pair")
    x, y = float(a["points"]), float(b["points"])
    delta = x - y
    if a["status"] != "OK" or b["status"] != "OK":
        return (delta, 0.0, 0.0, 0.0, delta)
    if a["B"] != b["B"]:
        raise ValueError("Different budgets on the same input")
    if min(x, y) <= 0:
        # A valid zero can only result from zero quality or final rounding.
        return (delta, delta, 0.0, 0.0, 0.0)
    weight = (
        delta / (math.log(x) - math.log(y))
        if abs(delta) > 0.05 * y
        else (delta / math.log1p(delta / y) if delta else y)
    )
    cost = (int(b["cost"]) - int(a["cost"])) / int(b["B"]) * weight
    risk = 0.002 * (float(b["E"]) - float(a["E"])) * weight
    return (delta, delta - cost - risk, cost, risk, 0.0)


def interval(values, n=8000, seed=39201):
    if len(values) < 2:
        return None
    rng = random.Random(seed)
    out = sorted(25 * st.fmean(rng.choices(values, k=len(values))) for _ in range(n))
    return [out[int(n * 0.025)], out[int(n * 0.975)]]


def read_panel(tag):
    path = OUT / "runs" / tag
    proof = json.loads((path / "checksums.json").read_text())
    if any(sha(path / k) != proof[k] for k in ("plan.json", "scores.csv")):
        raise ValueError(f"Changed evidence in {path}")
    plan = json.loads((path / "plan.json").read_text())
    with (path / "scores.csv").open() as f:
        rows = list(csv.DictReader(f))
    if [[q["file"], q["arm"], float(q["share"])] for q in rows] != plan["schedule"]:
        raise ValueError("Incomplete or changed schedule")
    return plan, rows


def measure(panels, arm, baseline):
    trials = []
    group = collections.defaultdict(list)
    panel_scores = collections.defaultdict(list)
    seen = set()
    for tag, plan, rows in panels:
        pairs = collections.defaultdict(dict)
        for r in rows:
            if r["arm"] not in (baseline, arm):
                continue
            if r["arm"] in pairs[r["file"]]:
                raise ValueError("Repeated arm")
            pairs[r["file"]][r["arm"]] = r
        if len(pairs) != len(plan["sources"]):
            raise ValueError("Unpaired arms")
        for k, p in pairs.items():
            if set(p) != {baseline, arm}:
                raise ValueError(f"Missing {baseline} or {arm} on {k}")
            a, b = p[arm], p[baseline]
            if a["input_sha"] in seen:
                raise ValueError(
                    "Duplicate input across runs. Use independent suites for pooled estimates."
                )
            seen.add(a["input_sha"])
            vals = components(a, b)
            group[a["profile"]].append(vals[0])
            panel_scores[tag, a["sibling"]].append(vals[0])
            trials.append(
                dict(
                    tag=tag,
                    file=k,
                    arm=arm,
                    baseline=baseline,
                    profile=a["profile"],
                    sibling=a["sibling"],
                    points=float(a["points"]),
                    control=float(b["points"]),
                    status=a["status"],
                    baseline_status=b["status"],
                    input_sha=a["input_sha"],
                    **dict(zip(["delta", "gain", "cost", "risk", "failure"], vals)),
                )
            )
    n = len(trials)
    if not n or len({len(g) for g in group.values()}) != 1:
        raise ValueError("Use balanced profile counts")
    x = [st.fmean(v) for v in group.values()]
    panels = [25 * st.fmean(v) for v in panel_scores.values()]
    totals = {
        k: 25 * st.fmean(t[k] for t in trials)
        for k in ("points", "control", "delta", "gain", "cost", "risk", "failure")
    }
    se = 25 * st.stdev(x) / math.sqrt(len(x)) if len(x) > 1 else None
    wins = sum(t["delta"] > 1e-8 for t in trials)
    losses = sum(t["delta"] < -1e-8 for t in trials)
    report = dict(
        arm=arm,
        baseline=baseline,
        n=n,
        profiles=len(x),
        per25=totals,
        cluster_se=se,
        profile_bootstrap95=interval(x),
        panel_deltas=panels,
        panels_up=sum(q > 0 for q in panels),
        WLT=[wins, losses, n - wins - losses],
        status_failures=sum(t["status"] != "OK" for t in trials),
        control_failures=sum(t["baseline_status"] != "OK" for t in trials),
        profile_deltas={k: st.fmean(v) for k, v in group.items()},
    )
    return report, trials


def detail(tags, baseline="v27b", names=None, output=None):
    panels = [(tag, *read_panel(tag)) for tag in tags]
    if not names:
        names = sorted({r["arm"] for r in panels[0][2]} - {baseline})
    evidence = []
    cases = []
    print(f"Paired against {baseline}. Differences per 25. 95% interval resamples profiles.")
    print(
        "arm      n     delta          interval     gain     cost     risk   failed     W/L/T   panels+"
    )
    for arm in names:
        if arm == baseline:
            raise ValueError("Baseline requested as candidate")
        d, records = measure(panels, arm, baseline)
        ci = d["profile_bootstrap95"]
        stat = f"[{ci[0]:+.3f},{ci[1]:+.3f}]" if ci else "unavailable"
        t = d["per25"]
        wlt = "/".join(map(str, d["WLT"]))
        print(
            f"{arm:8} {d['n']:3} {t['delta']:+9.4f} {stat:>18} "
            f"{t['gain']:+8.4f} {t['cost']:+8.4f} {t['risk']:+8.4f} "
            f"{t['failure']:+8.4f} {wlt:>10} {d['panels_up']}/{len(d['panel_deltas'])}"
        )
        evidence.append(d)
        cases.extend(records)
    if output and cases:
        path = Path(output)
        write_json(path.with_suffix(".json"), dict(tags=tags, estimates=evidence))
        with path.with_suffix(".csv").open("w", newline="") as f:
            w = csv.DictWriter(f, fieldnames=list(cases[0]))
            w.writeheader()
            w.writerows(cases)
    return evidence
