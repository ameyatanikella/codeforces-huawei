"""Which ex ante observations change the value of a longer walk?
Only before-treatment variables are in this diagnostic. For each input,
the logs and scores used for classification are from a separate control.
"""

from pathlib import Path
import csv, sys, collections as co, statistics as st, math
from contrasts import logs, diff, vec, reverse, root, middle

sys.path.insert(0, str(Path("../cf_local").resolve()))
import catalog


def features(file, rows, history):
    q = rows["counter"]
    a = rows["v20"]
    u = logs("dynamics1", file, "counter")
    if not all(n in u for n in ("LOOP", "NET", "SCAN")):
        return {}
    x, c, b, l, m, s = u["LOOP"]
    v = u["NET"]
    e = u["SCAN"]
    n = int(file.split("_N")[1])
    return dict(
        size=n,
        moves=x / s / 1.0e6,
        activity=c / x,
        chains=l / x,
        success=m / max(1, l),
        relative=c / max(1, m),
        work=x / s / n / 1e4,
        cells=v[1] / n,
        degree=v[2] / max(1, v[1]),
        beam=e[0],
        reachable=e[2],
        expected_beam=e[4] - e[3],
        expected_dp=v[6] - v[5],
        change=float(q["points"]) - float(a["points"]),
        score=float(q["points"]),
        cost=int(q["cost"]) / int(q["B"]),
        risk=float(q["E"]) / n,
        gain=float(q["G"]) / n,
        time=history["time"],
        middle=history["middle"],
        overall=history["overall"],
    )


def gather(tag):
    hist = {k: catalog.features(v) for k, v in catalog.official().items()}
    data = co.defaultdict(dict)
    for r in csv.DictReader(open(tag + ".csv")):
        if "_N" in r["file"]:
            data[r["file"]][r["arm"]] = r
    output = []
    for k, rs in data.items():
        slot = int(k.split("_")[1])
        feat = features(k, rs, hist[slot])
        if not feat:
            continue
        for a in rs:
            if not a.startswith(root) or a == root + middle or vec(a)[29] != 1:
                continue
            b = reverse(a)
            y = 0.5 * diff(rs[a], rs[b])[0]
            output.append((k, slot, feat, vec(a), y))
    return output


def summary(rows, feature):
    x = {k: f[feature] for k, b, f, h, y in rows}
    avg = st.mean(x.values())
    cut = st.median(x.values())
    sd = st.pstdev(x.values())
    groups = co.defaultdict(list)
    for k, b, f, h, y in rows:
        groups[b].append((x[k], y))

    def reg(cap):
        z = [
            (b, max(-2.0, min(2.0, (x[k] - avg) / sd)), max(-cap, min(cap, y))) for k, b, f, h, y in rows
        ]
        a, t = map(st.fmean, zip(*((u, v) for b, u, v in z)))
        scale = sum((u - a) ** 2 for b, u, v in z)
        beta = sum((u - a) * (v - t) for b, u, v in z) / scale
        sums = co.Counter()
        for b, u, v in z:
            sums[b] += (u - a) * (v - t - beta * (u - a)) / scale
        se = math.sqrt(sum(val * val for val in sums.values()) * len(groups) / (len(groups) - 1))
        return beta, se

    def group(lo):
        a = [y for k, b, f, h, y in rows if (x[k] <= cut) == lo]
        return st.mean(a) if a else math.nan

    return [cut, group(True), group(False), *reg(1.0e9), *reg(0.9)]


if __name__ == "__main__":
    rows = gather("dynamics1")
    print(
        "walk +/-.052, pairs / cases / slots",
        len(rows),
        len({r[0] for r in rows}),
        len({r[1] for r in rows}),
    )
    print("feature | median | lower upper half response | per SD raw SE | capped response SE")
    for feature in rows[0][2]:
        print(feature, *[round(x, 5) for x in summary(rows, feature)])
