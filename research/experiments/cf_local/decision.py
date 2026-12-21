"""Decide between locked models on unused historical interventions."""

import collections as co
import csv
import json
import random
import statistics as st
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import CF, RESEARCH, sha, write_json
from cfbench.effects import read_panel

import catalog

ARMS = {"v10", "v14", "v20", "v21", "v22", "v23", "v24"}
VALIDATION = sorted(ARMS - {"v10", "v20"})
PAIRS = [("v14", "v10"), ("v21", "v20"), ("v22", "v21"), ("v23", "v22"), ("v24", "v23"), ("v24", "v21")]
SCENARIOS = range(1, 26)


def data():
    ref = co.defaultdict(dict)
    with catalog.HISTORY.open() as f:
        for r in csv.DictReader(f):
            if r["version"] in ARMS:
                ref[r["version"]][int(r["test"])] = float(r["points"])
    assert all(set(ref[k]) == set(SCENARIOS) for k in ARMS)
    models = {}
    failures = {}
    sequence = None
    for variant in ("lock", "prior", "legacy"):
        table = co.defaultdict(lambda: co.defaultdict(list))
        plan, rows = read_panel("review" + variant)
        this = [(v[0], v[1], v[2]) for v in plan["schedule"]]
        if sequence:
            assert this == sequence
        sequence = this
        tag = Path(plan["inputs"]).name
        mf = json.loads((catalog.OUT / "cases" / tag / "manifest.json").read_text())
        if variant != "legacy":
            assert mf["config"] == json.loads((CF / ("families_" + variant + ".json")).read_text())
        assert mf["seed"] == 222376919 and plan["shuffle"] == 552461 and mf["siblings"] == 4
        failures[variant] = 0
        for r in rows:
            if r["arm"] not in ARMS:
                continue
            k = int(r["profile"])
            table[r["arm"]][k].append(float(r["points"]))
            failures[variant] += r["status"] != "OK"
        assert all(len(table[v][k]) == 4 for v in ARMS for k in SCENARIOS)
        models[variant] = {v: {k: st.mean(table[v][k]) for k in SCENARIOS} for v in ARMS}
    return ref, models, failures


def contrast(x, pair, k):
    a, b = pair
    return x[a][k] - x[b][k]


def analyze(ref, models, fail):
    controls = {}
    gain = {}
    summary = []
    for method, x in models.items():
        errors = []
        level = []
        for a in VALIDATION:
            e = [x[a][i] - ref[a][i] for i in SCENARIOS]
            level.extend(map(abs, e))
            summary.append(
                dict(
                    method=method,
                    measure="level",
                    release=a,
                    actual=sum(ref[a].values()),
                    estimated=sum(x[a].values()),
                    mae=st.fmean(map(abs, e)),
                    naive="",
                    ratio="",
                )
            )
        for pair in PAIRS:
            y = [contrast(ref, pair, i) for i in SCENARIOS]
            expected = [contrast(x, pair, i) for i in SCENARIOS]
            naive = st.fmean(map(abs, y))
            diff = [abs(w - z) / naive for w, z in zip(expected, y)]
            errors.append(diff)
            summary.append(
                dict(
                    method=method,
                    measure="change",
                    release="-".join(pair),
                    actual=sum(y),
                    estimated=sum(expected),
                    mae=st.fmean(diff) * naive,
                    naive=naive,
                    ratio=st.fmean(diff),
                )
            )
        gain[method] = list(map(st.fmean, zip(*errors)))
        controls[method] = dict(
            level=st.fmean(level), error_ratio=st.fmean(gain[method]), fail=fail[method]
        )
    a = controls["lock"]
    b = controls["prior"]
    adoption = (
        b["level"] <= a["level"] + 0.09
        and b["error_ratio"] <= a["error_ratio"] * 0.97
        and b["fail"] <= a["fail"]
    )
    rng = random.Random(1500893)
    d = [x - y for x, y in zip(gain["lock"], gain["prior"])]
    boot = sorted(st.fmean(rng.choices(d, k=25)) for _ in range(10000))
    return dict(
        choose="prior" if adoption else "lock",
        scores=controls,
        advantage=st.fmean(d),
        interval=[boot[250], boot[9749]],
    ), summary


if __name__ == "__main__":
    choice, rows = analyze(*data())
    choice["sha"] = sha(CF / ("families_" + choice["choose"] + ".json"))
    dest = RESEARCH / "results/cf_local"
    write_json(dest / "selection.json", choice)
    with (dest / "selection.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, list(rows[0]))
        w.writeheader()
        w.writerows(rows)
    print(json.dumps(choice, indent=1))
