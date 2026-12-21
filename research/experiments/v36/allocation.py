"""Study disagreement, archive occupancy, and marginal value of scarce endgames."""

from contrasts import logs
from collections import defaultdict
import csv, statistics as st


def data():
    rows = []
    for r in csv.DictReader(open("cfstat/reachforecast.csv")):
        branch = "thermalpath" + (":ROUTE_RNG=93871" if r["seed"] == "True" else "")
        e = logs("drift1", r["code"], branch)
        n = int(r["code"].split("_N")[1])
        records, cells, links, steps, bad, ini, post, cpu = e["NET"]
        rounds, beam, _, h, final = e["SCAN"]
        assert abs(h - post) < 1e-7 and not bad
        n0 = float(r["prior"])
        t0 = float(r["lag0.48"])
        rows.append(
            dict(
                code=r["code"],
                profile=int(r["cluster"]),
                size=n,
                prior=n0,
                lag=t0,
                blended=-0.18 + 0.47 * n0 + 0.65 * t0,
                actual=float(r["target"]),
                capacity=records,
                used=cells / (records * n),
                degree=links / cells,
                cost=1e3 * cpu,
                actions=rounds,
                kept=beam / main_unit,
                net=25 * (post - ini),
                scan=25 * (final - post),
                tot=25 * (final - ini),
            )
        )
    return rows


main_unit = 1e6


def corr(rows, k, y):
    a = [r[k] for r in rows]
    b = [r[y] for r in rows]
    return st.correlation(a, b)


def check(rows):
    xs = ["size", "prior", "lag", "blended", "actual", "used"]
    out = "used degree cost actions kept net scan tot".split()
    g = defaultdict(list)
    for r in rows:
        g[r["profile"]].append(r)
    print("profiles", len(g), "rows", len(rows), "predictor / response", *out)
    for k in xs:
        print(k, *[round(corr(rows, k, y), 3) for y in out])
    for k in ["prior", "lag", "blended"]:
        print(k, "third mean", *out)
        sorted_rows = sorted(rows, key=lambda r: r[k])
        for j in range(3):
            q = sorted_rows[len(rows) * j // 3 : len(rows) * (j + 1) // 3]
            print(j + 1, *[round(st.fmean(r[y] for r in q), 4) for y in [k] + out])
    with open("cfstat/allocation.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader()
        w.writerows(rows)


if __name__ == "__main__":
    check(data())
