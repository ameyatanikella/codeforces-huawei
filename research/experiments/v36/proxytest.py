"""Quantify historical gaps to reproduce without using any modern release score.
Only for additional diagnostic comparisons. Does not affect final suite selection.
"""

import csv, statistics as st, math, collections as co, os, json
from pathlib import Path

D = Path(os.environ["D"]).parent / "cf_local"
targets = json.load(open("../cf_local/targets_train.json"))
measures = [("overall", "v4", "v20cf"), ("time", "v17q", "v17"), ("modern", "v20cf", "v26b")]


def compare(tag, law):
    arms = co.defaultdict(dict)
    for r in csv.DictReader(open(D / "runs" / tag / "scores.csv")):
        assert r["status"] == "OK"
        arms[int(r["profile"]), r["file"]][r["arm"]] = float(r["points"])
    idmap = {r["profile"]: r["slot"] for r in json.load(open("../cf_local/" + law + ".json"))["profiles"]}
    assert set(idmap) == {i for i, z in arms}
    vals = {}
    for k, b, a in measures:
        p = {key: 100 * math.log(q[a] / q[b]) for key, q in arms.items()}
        grouped = co.defaultdict(list)
        for (j, f), v in p.items():
            grouped[j].append(v)
        for j in idmap:
            v = vals.setdefault(j, dict(slot=idmap[j], profile=j, suite=law))
            v[k] = st.fmean(grouped[j])
    print(tag, "configuration count", len(vals), "mean judge local corr peak")
    for k, b, a in measures:
        m = {i: st.fmean(v[k] for v in vals.values() if v["slot"] == i) for i in range(1, 26)}
        peak = {i: max(v[k] for v in vals.values() if v["slot"] == i) for i in range(1, 26)}
        y = [targets[str(i)][k] for i in m]
        print(
            k,
            *[
                round(v, 3)
                for v in (
                    st.mean(y),
                    st.mean(m.values()),
                    st.correlation(y, m.values()),
                    max(peak.values()),
                )
            ],
        )
        for i in [10, 23, 3, 6]:
            print(i, round(targets[str(i)][k], 3), round(m[i], 3), round(peak[i], 3))
    return list(vals.values())


if __name__ == "__main__":
    rows = compare("mix03", "families_second")
    for t, s in [("tune04", "families_finalist"), ("refine", "families_assigned")]:
        if (D / "runs" / t / "scores.csv").is_file():
            q = list(csv.DictReader(open(D / "runs" / t / "scores.csv")))
            if all({a, b} <= {r["arm"] for r in q} for k, b, a in measures):
                rows.extend(compare(t, s))
    with open("cfstat/proxytest.csv", "w", newline="") as f:
        w = csv.DictWriter(f, list(rows[0]))
        w.writeheader()
        w.writerows(rows)
