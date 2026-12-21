"""Estimate physical families from historic responses. No end-of-benchmark score adjustment."""

import argparse
import collections as co
import csv
import math
import statistics as st
from pathlib import Path

from catalog import (
    DEFAULTS,
    HISTORY,
    OUT,
    anchor_params,
    features,
    limits,
    official,
    sha,
    training_run,
    write_json,
)

# Limits are in log percent. Score level is handled separately.
BANDS = dict(
    early=(0.62, 0.62),
    middle=(0.68, 0.84),
    later=(0.40, 0.38),
    time=(0.30, 1.15),
    dense=(0.31, 0.80),
    extension=(0.26, 1.16),
    modern=(0.19, 2.10),
    overall=(0.72, 0.85),
)


def loss(x):
    a = abs(x)
    return a * a if a < 1.8 else 3.6 * a - 3.24


def mean(rows):
    return {w: st.mean(x[w] for x in rows) for w in rows[0]}


def adjust(x, t, w, amount, shapes):
    a = anchor_params(x["params"], t["level"], w["level"], w["frac"], max_change=0.24, weight=amount)
    # Bound the changes in the mean of Q. Only change it when a feasible
    # reference budget leaves a substantial level discrepancy.
    if shapes:
        original = DEFAULTS | x["params"]
        prev = original["slack"]
        ratio = a["slack"] / prev
        need = math.log(t["level"] / w["level"]) * amount - w["frac"] * (1 - 1 / ratio)
        if abs(need) > 0.003:
            q, g = w["qsum"], w["g"]
            r = 100 * (x["n"] - 1)
            if q > 0 and g < r:
                d = limits(0.001, math.exp(need) * (q + g) / (q + r), 0.98)
                # Solve for the family mean ability at this level of raw collaboration.
                optimal = max(x["n"] * 10, (d * r - g) / (1 - d))
                relative = limits(0.55, optimal / q, 1.8)
                a["qshape"] = round(limits(0.28, (original["qshape"] + 1) / relative - 1, 4.8), 6)
    return a


def criterion(spec, rows, t, variability=None):
    w = mean(rows)
    bias = 0
    variance = 0
    for k, (s, r) in BANDS.items():
        bias += r * loss((w[k] - t[k]) / s)
        if len(rows) > 1:
            variance += r * loss(st.stdev(x[k] for x in rows) / (s * math.sqrt(len(rows))))
    shift = math.log(t["level"] / w["level"])
    assumed = w["frac"] * max(0.0, spec["params"].get("slack", 2.0) - 1.0)
    residue = max(0.0, -shift - assumed)
    bias += 0.30 * loss(shift / 0.11) + 0.41 * loss(residue / 0.048)
    if len(rows) > 1:
        # Support distributions that are stable to new underlying agents.
        bias += 0.16 * loss(st.stdev(x["level"] for x in rows) / max(0.67, 0.026 * w["level"]))
    if variability is not None:
        bias += 0.9 * loss(math.log((variability[0] + 0.025) / (variability[1] + 0.025)) / 0.70)
    return bias + 0.16 * variance


def targets_noise():
    d = co.defaultdict(dict)
    for r in csv.DictReader(HISTORY.open()):
        if r["version"] in ("v13", "v13_repeat", "v15", "v16", "v17", "v25_g20", "v25_g23"):
            d[int(r["test"])][r["version"]] = float(r["points"])
    # Paired absolute changes in log percent, averaged over several related runs.
    pairs = [("v13", "v13_repeat"), ("v15", "v16"), ("v16", "v17"), ("v25_g20", "v25_g23")]
    return {k: st.mean(100 * abs(math.log(o[a] / o[b])) for a, b in pairs) for k, o in d.items()}


def noise_pair(main, repeated):
    def extract(label):
        path = OUT / "runs" / label
        return {
            (x["input_sha"], x["arm"]): x
            for x in csv.DictReader((path / "scores.csv").open())
            if x["arm"] in ("v20", "v26b") and x["valid"] == "1"
        }

    base, new = map(extract, (main, repeated))
    pair = co.defaultdict(list)
    for j in sorted(base.keys() & new.keys()):
        a, b = base[j], new[j]
        assert a["profile"] == b["profile"] and a["seed"] != b["seed"]
        if min(float(a["points"]), float(b["points"])) <= 0:
            continue
        pair[int(a["profile"])].append(100 * abs(math.log(float(a["points"]) / float(b["points"]))))
    return {k: st.mean(v) for k, v in pair.items()}


def fit(runs, keep, adjustment, shapes, repeated, output):
    t = {k: features(o) for k, o in official().items()}
    data = {}
    old = targets_noise()
    for label in runs:
        q = training_run(label)
        for k, (u, rows) in q.items():
            if k not in data:
                data[k] = (u, [])
            assert data[k][0] == u
            data[k][1].extend(rows)
    noise = noise_pair(runs[0], repeated) if repeated else {}
    groups = co.defaultdict(list)
    quality = []
    for i, (spec, samples) in sorted(data.items()):
        f = spec["slot"]
        if len(runs) > 1 and len(samples) < len(runs):
            continue
        assert f in t
        dyn = (noise[i], old[f]) if i in noise else None
        w = mean(samples)
        z = criterion(spec, samples, t[f], dyn)
        quality.append(
            dict(
                profile=i,
                slot=f,
                n=spec["n"],
                family=spec["family"],
                count=len(samples),
                loss=z,
                diagnostic_repeat=noise.get(i),
                target_repeat=old[f],
                **w,
            )
        )
        groups[f].append((z, i, w))
    result = []
    measures = co.defaultdict(list)
    picked = []
    for f in sorted(t):
        if len(groups[f]) < keep:
            raise ValueError((f, "insufficient valid families", len(groups[f])))
        for z, i, w in sorted(groups[f])[:keep]:
            u, samples = data[i]
            v = u.copy()
            v["profile"] = len(result) + 1
            v["params"] = adjust(u, t[f], w, adjustment, shapes)
            result.append(v)
            picked.append(i)
            for k in BANDS.keys() | {"level"}:
                measures[k].append(abs(w[k] - t[f][k]))
    for q in quality:
        q["selected"] = int(q["profile"] in picked)
    with output.with_suffix(".metrics.csv").open("w") as f:
        w = csv.DictWriter(f, fieldnames=list(quality[0]))
        w.writeheader()
        w.writerows(quality)
    desc = dict(format=1, engine="physical", profiles=result)
    write_json(output, desc)
    print(
        "complete families",
        len(quality),
        "kept",
        len(result),
        "selected pre-update MAE",
        {k: round(st.mean(measures[k]), 4) for k in sorted(measures)},
    )
    print("families", co.Counter(r["family"] for r in result).most_common(6))
    print("wrote", output, sha(output))


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("out", type=Path)
    p.add_argument("runs", nargs="+")
    p.add_argument("--keep", type=int, default=1)
    p.add_argument("--update", type=float, default=0.85)
    p.add_argument("--shapes", action="store_true")
    p.add_argument("--repeated")
    a = p.parse_args()
    fit(a.runs, a.keep, a.update, a.shapes, a.repeated, a.out)
