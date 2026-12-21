"""Assess historic-response interactions, with both compilers treated as paired repeats."""

from pathlib import Path
import sys
import csv
import statistics as st

sys.path.insert(0, str(Path("../cf_local").resolve()))
import catalog
from cfbench.report import historical


def points(v):
    series = [historical(v)] if v == "v27b" else [historical(v + "_g" + c) for c in ("20", "23")]
    return [st.fmean(float(row[i][0]) for row in series) for i in range(1, 26)]


def attributes():
    t = {i: catalog.features(x) for i, x in catalog.official().items()}
    attrs = {key: [t[k][key] for k in range(1, 26)] for key in t[1]}
    attrs["size"] = [p["n"] for p in catalog.legacy_config()["profiles"]]
    return attrs


def effects():
    out = {}
    for arm, ref in [
        ("v36", "v27b"),
        ("v36b", "v27b"),
        ("v36c", "v27b"),
        ("v36c", "v36"),
        ("v36c", "v36b"),
    ]:
        out[arm + "-" + ref] = [a - b for a, b in zip(points(arm), points(ref))]
    return out


def rank(z):
    return [sum((v < w) + 0.5 * (v == w) for v in z) for w in z]


def analysis(table, skills):
    for name, y in table.items():
        for attr, x in skills.items():

            def fit(ids):
                a, b = [x[i] for i in ids], [y[i] for i in ids]
                return st.correlation(a, b), 25 * st.covariance(a, b) / st.stdev(a)

            ix = list(range(len(x)))
            r, k = fit(ix)
            loo = [fit(ix[:i] + ix[i + 1 :])[0] for i in ix]
            order = sorted(ix, key=x.__getitem__)
            a, b = order[:7], order[-7:]
            yield dict(
                effect=name,
                attribute=attr,
                r=r,
                rank_r=st.correlation(rank(x), rank(y)),
                per_sd=k,
                loo_min=min(loo),
                loo_max=max(loo),
                bottom7=sum(y[i] for i in a),
                top7=sum(y[i] for i in b),
                lower_ids=" ".join(str(i + 1) for i in a),
                upper_ids=" ".join(str(i + 1) for i in b),
            )


def run():
    table = effects()
    features = attributes()
    stats = list(analysis(table, features))
    out = Path("cfstat/official_interactions.csv")
    with out.open("w", newline="") as f:
        w = csv.DictWriter(f, list(stats[0]))
        w.writeheader()
        w.writerows(stats)
    print("vs v27b: v36 v36b v36c | rank LOO low/high7 change vs36 change vs36b")
    index = {(r["effect"], r["attribute"]): r for r in stats}
    for key in features:
        t = index["v36c-v27b", key]
        print(
            key,
            *[
                round(v, 4)
                for v in [
                    *[index[arm, key]["r"] for arm in list(table)[:3]],
                    t["rank_r"],
                    t["loo_min"],
                    t["loo_max"],
                    t["bottom7"],
                    t["top7"],
                    *[index[arm, key]["r"] for arm in list(table)[3:]],
                ]
            ],
        )


if __name__ == "__main__":
    run()
