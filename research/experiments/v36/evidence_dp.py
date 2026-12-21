"""Analyze trellis variants with the same cached states."""

import csv
import sys
import statistics as st
from collections import defaultdict
from pairedc import signflips, intervals


def audit(name, base):
    raw = defaultdict(dict)
    with open(name + ".csv") as f:
        for r in csv.DictReader(f):
            assert r["arm"] not in raw[r["file"]]
            raw[r["file"]][r["arm"]] = r
    labels = list(next(iter(raw.values())))
    assert len(raw) == 96 and all(len(x) == len(labels) for x in raw.values())
    samples = []
    result = []
    for k in labels:
        if k == base:
            continue
        groups = defaultdict(list)
        durations = []
        rel = []
        effect = []
        hits = []
        for file, table in raw.items():
            r, s = table[k], table[base]
            assert r["initial"] == s["initial"]
            v = float(r["points"]) - float(s["points"])
            groups[int(file.split("_")[1])].append(v)
            tr, ts = float(r["elapsed"]), float(s["elapsed"])
            durations.append(tr)
            rel.append(tr / ts if ts else 1.0)
            hits.append(v / max(0.000001, tr))
            effect.append(v)
        assert all(len(x) == 4 for x in groups.values())
        values = [st.fmean(groups[i]) if i in groups else 0.0 for i in range(1, 26)]
        samples.append(values)
        result.append(
            dict(
                name=k,
                compared=base,
                delta=sum(values),
                **intervals(values),
                w=sum(x > 1e-8 for x in effect),
                l=sum(x < -1e-8 for x in effect),
                duration=st.mean(durations),
                p90=sorted(durations)[86],
                median_relative=st.median(rel),
                efficiency=st.fmean(hits) * 24,
                matched=sum(raw[file][k]["sha"] == raw[file][base]["sha"] for file in raw),
                over=sum(float(raw[file][k]["overflow"]) for file in raw),
            )
        )
    for r, (p, m) in zip(result, signflips(samples, 758316, 32767)):
        r.update(p=p, adjusted=m)
    result.sort(key=lambda r: -r["delta"])
    with open(name + "_" + base + ".csv", "w", newline="") as f:
        w = csv.DictWriter(f, list(result[0]))
        w.writeheader()
        w.writerows(result)
    print("mode | gain SE LOO-low | W L | mean p90 median-ratio | adjusted P overflows same")
    for r in result:
        print(
            r["name"],
            *[
                round(r[k], 6)
                for k in "delta se loo_min w l duration p90 median_relative adjusted over matched".split()
            ],
        )


if __name__ == "__main__":
    audit(*sys.argv[1:])
