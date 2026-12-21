"""Construct physical priors using *only* historical releases through v26b.
Held-out arm rows are never converted to training observations.
"""

import collections as co
import csv
import json
import math
import statistics as st
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import CF, OUT, RESEARCH, sha, write_json
from cfbench.families import DEFAULTS, legacy_config

TRAIN = ("v4", "v6", "v10", "v17", "v17q", "v17d", "v20", "v26b")
RESEARCH_DIR = RESEARCH / "experiments"
BASE = RESEARCH_DIR / "research_shadow"
HISTORY = RESEARCH / "results/official_results.csv"
ALIASES = {"v17_quarter": "v17q", "v17_densegate": "v17d"}


def official():
    required = set(TRAIN) | {"v15", "v16", "v25_g20", "v25_g23"}
    data = co.defaultdict(dict)
    for r in csv.DictReader(HISTORY.open()):
        a = ALIASES.get(r["version"], r["version"])
        if a not in required:
            continue
        k = int(r["test"])
        if a in data[k]:
            raise ValueError((a, k))
        data[k][a] = float(r["points"])
    for k, x in data.items():
        if set(x) != required:
            raise ValueError((k, set(x)))
        x["v17"] = st.mean(x[a] for a in ("v15", "v16", "v17"))
        x["v26b"] = st.mean(x[a] for a in ("v25_g20", "v25_g23", "v26b"))
    return data


def limits(lo, x, hi):
    return min(hi, max(x, lo))


def features(s):
    def gain(a, b):
        return 100 * math.log(s[b] / s[a])

    return dict(
        early=gain("v4", "v6"),
        middle=gain("v6", "v10"),
        later=gain("v10", "v17"),
        time=gain("v17q", "v17"),
        dense=gain("v17", "v17d"),
        extension=gain("v17d", "v20"),
        modern=gain("v20", "v26b"),
        overall=gain("v4", "v20"),
        level=s["v20"],
    )


def old_anchors():
    # Independent control-only signals from the old modeled distribution.
    groups = co.defaultdict(list)
    for label in ("graphcheck1", "graphcheck2", "guardfresh", "vault1"):
        with (RESEARCH_DIR / "v36" / (label + ".csv")).open() as f:
            for r in csv.DictReader(f):
                if r["arm"] != "v20" or r["valid"] != "1":
                    continue
                k = int(r["file"].split("_")[1])
                groups[k].append((float(r["points"]), float(r["cost"]) / float(r["B"])))
    return {k: tuple(map(st.mean, zip(*xs))) for k, xs in groups.items()}


def raw_pool():
    result = []
    for f in ["p1", "p2"]:
        for r in csv.DictReader((BASE / (f + ".csv")).open()):
            if r["status"] != "ok":
                continue
            sc = {a: float(r["v17dg" if a == "v17d" else a]) for a in TRAIN[:6]}
            if min(sc.values()) <= 0:
                continue
            sc["v20"] = sc["v26b"] = sc["v17d"] * 1.003
            result.append((int(r["N"]), features(sc), json.loads(r["cfg"]), f + "-" + r["k"]))
    return result


def band_cost(pred, t, n, target, params):
    if abs(n - target) > max(58, 0.22 * target):
        return 1e6
    costs = []
    for label, s in [
        ("early", 0.72),
        ("middle", 0.85),
        ("later", 0.58),
        ("time", 0.36),
        ("dense", 0.32),
        ("overall", 0.82),
    ]:
        costs.append((limits(-3.5, (pred[label] - t[label]) / s, 3.5)) ** 2)
    debt = math.log(t["level"] / pred["level"])
    return (
        sum(costs)
        + (0.8 * debt / 0.11) ** 2
        + (max(0.0, -debt - 0.75 * (1 - 1 / params.get("slack", 2))) / 0.06) ** 2
        + (1.2 * (n - target) / max(23.0, target * 0.13)) ** 2
    )


def anchor_params(params, ref, now, frac, max_change=0.21, weight=1.0):
    """Set one slack across the whole family using C/B as d log(P) / d log(B).
    Evaluate the resulting model anew. No score or solver enters the case generator.
    """
    p = dict(params)
    ask = limits(-max_change, math.log(ref / now) * weight, max_change)
    old = p.get("slack", 2.0)
    want = old * frac / max(0.15, frac - ask)
    cap = limits(1.003, want, 3.4)
    p["slack"] = round(cap, 7)
    return p


def initial(k_per=12):
    refs = official()
    pool = raw_pool()
    level = old_anchors()
    previous = legacy_config()["profiles"]
    sweeps = []
    for old in previous:
        k, n = old["profile"], old["n"]
        t = features(refs[k])
        sel = []

        def add(label, params):
            if not any(a == params for b, a in sel):
                sel.append((label, params))

        before = old["params"]
        add("incumbent-law", anchor_params(before, t["level"], *level[k]))
        lib = sorted(pool, key=lambda z: band_cost(z[1], t, z[0], n, z[2]))
        phys = set()
        for N, y, p, label in lib:
            if abs(N - n) > max(58, n * 0.22):
                break
            # Avoid selecting repeated measurements as different physical scenarios.
            sig = tuple(
                p.get(key_, DEFAULTS[key_])
                for key_ in (
                    "edges",
                    "win",
                    "hnoise",
                    "plant",
                    "chain",
                    "clus",
                    "gscale",
                    "gexp",
                    "rcorr",
                )
            )
            if sig in phys:
                continue
            phys.add(sig)
            guess = 0.79 / p.get("slack", 2) if not p.get("bmode", 0) else 0.98 / p["slack"]
            a = anchor_params(p, t["level"], y["level"], guess, max_change=0.18)
            add(label, a)
            if len(sel) >= max(4, k_per - 5):
                break
        for noise, kind in enumerate(
            ("open", "roles", "compact", "price", "two", "switch", "mixed", "slope")
        ):
            if len(sel) >= k_per:
                break
            z = sel[noise % min(4, len(sel))][1].copy()
            if kind == "open":
                z.update(free=0.7, locked=0.015, win=0.8)
            elif kind == "roles":
                z.update(clus=0.61, shared=0.36, ncl=10, hubs=0.09, chain=0)
            elif kind == "compact":
                z.update(bands=max(8, n // 5), free=0.19, win=0.45, locality=0.09, chainfrac=0.55)
            elif kind == "price":
                z.update(omax=45000, osig=1.56, otail=1.18, zero=0.032, pinlog=1, free=0.28)
            elif kind == "two":
                z.update(plant=0.44, jitter=0.76, shared=0.45, chain=5, chainfrac=0.75, anti=0, free=0.43)
            elif kind == "switch":
                z.update(rcorr=0.56, riskanti=0.78, free=0.2)
            elif kind == "mixed":
                z.update(edges=4, win=0.28, free=0.25, hnoise=1.45)
            elif kind == "slope":
                z.update(gscale=0.83, plant=0.18, chain=0, rcorr=0.21, locked=0.025, hnoise=1.1)
            add(kind, z)
        if len(sel) < k_per:
            raise ValueError((k, len(sel)))
        for label, p in sel[:k_per]:
            sweeps.append(dict(profile=len(sweeps) + 1, slot=k, n=n, family=label, params=p))
    return dict(format=1, engine="physical", profiles=sweeps)


def training(rows, manifest):
    index = {x["id"]: x for x in manifest["cases"]}
    params = {x["profile"]: x for x in manifest["config"]["profiles"]}
    active = co.defaultdict(dict)
    for r in rows:
        a = r["arm"]
        if a not in TRAIN:
            continue
        assert r["file"] in index and r["input_sha"] == index[r["file"]]["sha"]
        active[r["file"]][a] = r
    data = co.defaultdict(list)
    for k, r in active.items():
        i = index[k]["profile"]
        if len(r) != len(TRAIN) or any(x["valid"] != "1" or float(x["points"]) <= 0 for x in r.values()):
            continue
        y = features({a: float(x["points"]) for a, x in r.items()})
        y["frac"] = float(r["v20"]["cost"]) / float(r["v20"]["B"])
        y["qsum"] = index[k]["qsum"]
        y["g"] = float(r["v20"]["G"])
        data[i].append(y)
    return {k: (params[k], v) for k, v in data.items() if len(v) == manifest["siblings"]}


def training_run(tag):
    d = OUT / "runs" / tag
    m = json.loads(
        (Path(json.loads((d / "plan.json").read_text())["inputs"]) / "manifest.json").read_text()
    )
    with (d / "scores.csv").open() as f:
        return training(csv.DictReader(f), m)


if __name__ == "__main__":
    cfg = initial()
    write_json(CF / "families_first.json", cfg)
    print(len(cfg["profiles"]), len(raw_pool()), sha(CF / "families_first.json"))
    write_json(CF / "targets_train.json", {k: features(v) for k, v in official().items()})
