"""Exploratory leave-one-profile-out forecasts using only measurements at t=.56 or earlier."""

import math, csv, sys, statistics as st, os
from pathlib import Path
from contrasts import inverse, dot


def read(path):
    name = path.name.split("_thermalpath")[0]
    family = int(name.split("_")[1])
    n = int(name.split("_N")[1])
    if n < 50:
        return
    q = []
    for l in path.read_text().splitlines():
        what, *p = l.split()
        if what == "EPOCH" and float(p[1]) <= 0.56:
            q.append(list(map(float, p)))
        if what == "NET":
            g = float(p[-2]) - float(p[-3])
        if what == "SCAN":
            h = float(p[-1]) - float(p[-2])
    if len(q) < 20:
        return
    a = [r for r in q if 0.40 <= r[1]]
    b = [r for r in q if 0.24 <= r[1] < 0.40]

    def mean(t, col):
        return st.fmean(r[col] for r in t)

    def step(col):
        return (a[-1][col] - a[0][col]) / (a[-1][0] - a[0][0])

    temp = mean(a, 2)
    base = mean(a, 3)
    old = mean(b, 3)
    costs = mean(a, 5)
    pressure = st.fmean(r[7] * r[8] for r in a)
    return dict(
        profile=family,
        file=path.stem,
        n=n,
        count=len(q),
        temp=temp,
        act=step(12),
        entry=step(9),
        calls=step(10),
        depth=step(10) / max(0.001, step(9)),
        success=step(11) / max(0.001, step(10)),
        level=base,
        sigma=st.pstdev(r[3] for r in a),
        diff=base - old,
        cost=costs,
        risk=mean(a, 6),
        charge=pressure,
        drop=old + mean(b, 5) - base - costs,
        gap=base - a[-1][4],
        hit=st.fmean(r[8] == 0 for r in a),
        net=25 * g,
        beam=25 * h,
        both=25 * (g + h),
    )


def fit(rows, features, group, outcome, ridge=0.18):
    train = [r for r in rows if r["profile"] != group]
    y = [math.log(0.05 + r[outcome]) for r in train]
    mu = st.mean(y)
    stats = {
        k: (
            st.fmean(r[k] for r in train),
            max(1e-8, math.sqrt(st.fmean(r[k] ** 2 for r in train) - st.fmean(r[k] for r in train) ** 2)),
        )
        for k in features
    }

    def z(r):
        return [min(3.0, max(-3.0, (r[k] - m) / s)) for k, (m, s) in stats.items()]

    cols = list(zip(*(z(r) for r in train)))
    weights = inverse(
        [
            [dot(u, v) / len(train) + ridge * (i == j) for j, v in enumerate(cols)]
            for i, u in enumerate(cols)
        ]
    )
    v = [dot(c, [t - mu for t in y]) / len(train) for c in cols]
    beta = [dot(w, v) for w in weights]
    return (lambda r: mu + dot(z(r), beta)), dict(zip(features, beta)), stats, mu


def cv(rows, keys, q):
    preds = {k: fit(rows, keys, k, q)[0] for k in sorted({r["profile"] for r in rows})}
    x = [preds[r["profile"]](r) for r in rows]
    y = [r[q] for r in rows]
    ranked = sorted(zip(x, y))
    n = len(x) // 3
    return [
        st.correlation(x, y),
        st.correlation(x, [math.log(t + 0.05) for t in y]),
        st.fmean(t for _, t in ranked[:n]),
        st.fmean(t for _, t in ranked[-n:]),
    ]


def main():
    rows = [
        r for p in sorted((Path(os.environ["D"]) / "drift1").glob("*_thermalpath*.err")) if (r := read(p))
    ]
    print("runs", len(rows), "profiles", len(set(x["profile"] for x in rows)))
    with open("progress.csv", "w") as f:
        w = csv.DictWriter(f, list(rows[0]))
        w.writeheader()
        w.writerows(rows)
    features = list(rows[0])[2:-3]
    show = lambda values: print(*(round(x, 4) for x in values))
    print("feature | mean sd | correlations net beam both")
    for k in features:
        print(k, end=" ")
        x = [r[k] for r in rows]
        show(
            [
                st.mean(x),
                st.pstdev(x),
                *(st.correlation(x, [r[y] for r in rows]) for y in ("net", "beam", "both")),
            ]
        )
    if "--cv" in sys.argv:
        for label in [
            "n",
            "act",
            "success",
            "level",
            "level act",
            "n act",
            "act success",
            "level act success",
            "n cost risk",
            "n count success",
            "n temp calls success",
            "n temp charge",
            "n cost temp depth risk",
            "n temp charge depth risk",
            "n temp success act cost risk sigma",
            "all",
        ]:
            keys = label.split() if label != "all" else features
            print("cv", label, end=" ")
            show(cv(rows, keys, "beam"))


if __name__ == "__main__":
    main()
