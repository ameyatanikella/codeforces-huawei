"""How much can we learn about useful sample time from displacement?"""

import csv, math, statistics as st
from collections import defaultdict
from mechanisms import coef, features, predict, CORE, D
from pairedc import signflips


def run():
    records = defaultdict(dict)
    for r in csv.DictReader(open("eratrial.csv")):
        key = r["arm"]
        if int(r["file"].split("_N")[1]) < 200:
            continue
        records[r["file"]][key] = r
    assert len(records) == 84
    keys = sorted(next(iter(records.values())))
    ref = "era:ERA=0"
    main = [k for k in keys if k != ref and k.startswith("era")]
    tab = defaultdict(list)
    for code, R in records.items():
        x = predict(features(D / code.split("_")[0] / (code + ".in")), coef, CORE)
        pop = int(code.split("_")[1])
        baseline = float(R[ref]["points"])
        for k in main:
            tab[k, pop].append(
                (
                    x,
                    25 * (float(R[k]["points"]) - baseline),
                    1000 * (float(R[k]["elapsed"]) - float(R[ref]["elapsed"])),
                )
            )
    samples = []
    summaries = []
    for k in main:
        means = [[st.fmean(t) for t in zip(*q)] for (_, g), q in sorted(tab.items()) if _ == k]
        xx, y, ms = map(list, zip(*means))
        x = [(i - st.mean(xx)) / st.pstdev(xx) for i in xx]
        slope = st.linear_regression(x, y).slope
        remove = [
            st.linear_regression(x[:i] + x[i + 1 :], y[:i] + y[i + 1 :]).slope for i in range(len(y))
        ]
        samples.append([u * (v - st.mean(y)) for u, v in zip(x, y)])
        summaries.append(
            dict(
                name=k,
                mean=st.fmean(y),
                slope=slope,
                se=st.stdev(remove) * (len(y) - 1) / math.sqrt(len(y)),
                loo_low=min(remove),
                loo_high=max(remove),
                occupancy=st.fmean(ms),
                slope_ms=st.linear_regression(x, ms).slope,
                low=st.fmean(v for u, v in zip(x, y) if u < 0),
                high=st.fmean(v for u, v in zip(x, y) if u >= 0),
            )
        )
    for row, (p, padj) in zip(summaries, signflips(samples, 430517, 65535)):
        row.update(p=p, adjusted=padj)
    with open("cfstat/erainteract.csv", "w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=list(summaries[0]))
        writer.writeheader()
        writer.writerows(summaries)
    print("21 profile slopes for score per 25 large jobs vs displacement")
    print(*summaries[0])
    for row in sorted(summaries, key=lambda r: r["adjusted"])[:10]:
        print(*[round(v, 5) if isinstance(v, float) else v for v in row.values()])


if __name__ == "__main__":
    run()
