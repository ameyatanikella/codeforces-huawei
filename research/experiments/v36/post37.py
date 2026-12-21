"""Register only the user's returned v37 scores. Keep separate compiler observations."""

import csv
import json
from pathlib import Path
import sys
from statistics36 import historical, keys, paired, RESEARCH, sha, available
from cfbench.effects import interval
from pairedc import signflips, intervals

out = RESEARCH / "results/v37"
history = RESEARCH / "results/official_results.csv"
release = json.loads(Path("../v37/v37.lock.json").read_text())
assert sha(Path("../v37/release/v37.cpp")) == release["sha256"]


def add(compiler, path, name="v37"):
    if compiler not in ("20", "23"):
        raise ValueError("Expected 20 or 23")
    meta = json.loads(Path("../v37/"+name+".lock.json").read_text())
    from archive37 import source_pair
    status,_=source_pair(name)
    assert status in ("identical","space")
    assert sha(Path("../v37/release/"+name+".cpp")) == meta["sha256"]
    tag = name + "_g" + compiler
    facts = historical(str(Path(path).resolve()))
    assert set(facts) == set(keys)
    if any(r["version"] == tag for r in csv.DictReader(history.open())):
        if facts != historical(tag):
            raise ValueError("A different run is already present. Preserve both.")
    else:
        with history.open("a", newline="") as stream:
            w = csv.writer(stream)
            for k, (v, ms, mb) in sorted(facts.items()):
                w.writerow((tag, k, ms, mb, f"{v:.10f}"))
    assert historical(tag) == facts


def save(name, rows):
    out.mkdir(parents=True, exist_ok=True)
    with (out / (name + ".csv")).open("w", newline="") as f:
        w = csv.DictWriter(f, list(rows[0]))
        w.writeheader()
        w.writerows(rows)


def analyze():
    seen = set(r["version"] for r in csv.DictReader(history.open()))
    versions = [k for k in ("v37_g23", "v37_g20") if k in seen]
    if not versions:
        return
    data = {k: historical(k) for k in available + ["v36d_g20","v36d_g23"] + versions}
    rows = []
    individual = []
    for build in versions:
        compiler = build[-2:]
        for b in ["v36d_g" + compiler, "v27b", "v36c_g" + compiler, "v36_g" + compiler, "v36b_g" + compiler]:
            rows.append(paired(data, build, b))
            diff = []
            for i in keys:
                v, u = data[build][i], data[b][i]
                diff.append(v[0] - u[0])
                individual.append(
                    dict(
                        build=build,
                        reference=b,
                        test=i,
                        points=v[0],
                        base=u[0],
                        change=diff[-1],
                        ms=v[1],
                        memory=v[2],
                    )
                )
            w = rows[-1]
            print(
                build,
                w["points"],
                "gap",
                915 - w["points"],
                "vs",
                b,
                w["delta"],
                w["wins"],
                w["losses"],
                w["ties"],
                round(w["se"], 5),
                w["max_ms"],
                w["peak_mb"],
            )
            print(
                "worst",
                [(i + 1, round(float(diff[i]), 5)) for i in sorted(range(25), key=diff.__getitem__)[:4]],
            )
    if len(versions) == 2:
        rows.append(paired(data, *versions))
    save("judge_by_case", individual)
    save("judge_summary", rows)
    if len(versions) < 2:
        return
    stats = []
    for v in ["v36d", "v27b", "v36c", "v36", "v36b"]:

        def differences(j):
            key = v if v == "v27b" else v + "_g" + j[-2:]
            return [data[j][i][0] - data[key][i][0] for i in keys]

        x, y = map(differences, versions)
        avg = [(a + b) / 2 for a, b in zip(x, y)]
        vec = list(map(float, avg))
        up = [str(k) for k in keys if min(x[k - 1], y[k - 1]) > 0]
        down = [str(k) for k in keys if max(x[k - 1], y[k - 1]) < 0]
        a, b = interval(vec)
        stats.append(
            dict(
                baseline=v,
                delta=sum(avg),
                low=a,
                high=b,
                **intervals(vec),
                both_pos=" ".join(up),
                both_neg=" ".join(down),
                prior_four=sum(avg[i - 1] for i in (3, 4, 10, 23)),
                p=signflips([vec], 45170, 65535)[0][0],
            )
        )
        print(v, sum(avg), round(a, 5), round(b, 5), len(up), len(down), "losses", down)
    save("judge_averages", stats)
    print("mean", sum(sum(data[k][i][0] for i in keys) for k in versions) / 2)
    print("compiler change", rows[-1]["delta"], "paired SE", rows[-1]["se"])


if __name__ == "__main__":
    args = sys.argv[1:]
    if len(args) % 2:
        raise ValueError("Use pairs of compiler followed by raw score filename")
    for i in range(0, len(args), 2):
        add(*args[i : i + 2])
    analyze()
