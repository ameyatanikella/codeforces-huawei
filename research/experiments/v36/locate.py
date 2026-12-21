"""Estimate which endpoint of a missing link is likely to move farther."""

import statistics as st, bisect, math, struct
from collections import defaultdict
from wallstats import D, windows
from contrasts import inverse, dot

cols = "bias timing old permission sizecost distance range delta mass stay past".split()


def bounded(x, a=3):
    return min(a, max(-a, x))


def records(path, seed=0, validate=False):
    code = path.name.split("_thermalpath")[0]
    n = int(code.split("_N")[1])
    group = int(code.split("_")[1])
    if n < 200:
        return
    other = path.with_name(path.stem + ":ROUTE_RNG=93871.bin")
    if seed:
        path, other = other, path
    answer = [int(x) - 1 for x in other.with_suffix(".out").read_text().split()]
    ticks = [float(s.split()[2]) for s in path.with_suffix(".err").open() if s.startswith("EPOCH ")]
    limits = [(u - 1, v - 1) for u, v in windows(code, n)]
    with (D / code.split("_")[0] / (code + ".in")).open() as f:
        _, _, B = map(int, next(f).split())
        q, O, P, U = zip(*[list(map(float, next(f).split())) for _ in range(n)])
    normal = 1.0 / (B * (0.002 + 100.0 / (sum(q) + 80 * n)))
    layout = struct.Struct("<" + str(n) + "h")

    def window(j, k):
        return max(0, limits[j][0] - k, k - limits[j][1])

    with path.open("rb") as f:
        for time in [0.21, 0.44, 0.63, 0.83]:
            k = bisect.bisect_left(ticks, time)
            if k >= len(ticks) or k < 8:
                continue
            history = []
            for i in range(k, max(-1, k - 49), -2):
                f.seek(i * layout.size)
                seq = layout.unpack(f.read(layout.size))
                ranks = [0] * n
                for t, u in enumerate(seq):
                    ranks[u] = t
                if i == k:
                    order = seq
                history.append(ranks)
            h = history[0]
            sums = [0] * n
            dev = [0] * n
            for r in history[1:]:
                for u, b in enumerate(r):
                    sums[u] += b - h[u]
                    dev[u] += abs(b - h[u])
            po = [0]
            pp = [0]
            for j in order:
                po.append(po[-1] + O[j])
                pp.append(pp[-1] + P[j])
            depth = len(history) - 1
            for idx, (u, v) in enumerate(zip(answer, answer[1:])):
                a = h[u]
                b = h[v]
                left = a < b
                z1 = a - int(not left)
                z0 = b - int(left)
                if not z1 - z0:
                    continue
                target = abs(idx - z0) - abs(idx - z1)
                if not target:
                    continue
                # sign=+1 favors putting v next to (roughly stationary) u.
                sign = 1 if z1 > z0 else -1
                du = window(u, z0)
                dv = window(v, z1 + 1)
                if left:
                    x = po[b] - po[a + 1]
                    y = pp[b] - pp[a + 1]
                    cv = (O[v] * y - P[v] * x) * normal
                    cu = (P[u] * x - O[u] * y) * normal
                else:
                    cv = ((po[a + 1] - po[b + 1]) * P[v] - (pp[a + 1] - pp[b + 1]) * O[v]) * normal
                    cu = (O[u] * (pp[a] - pp[b]) - P[u] * (po[a] - po[b])) * normal
                pen = (
                    min(0.5, 0.06 * du)
                    - min(0.5, 0.06 * dv)
                    + min(2.0, max(-0.5, 0.65 * cu))
                    - min(2.0, max(-0.5, 0.65 * cv))
                )
                # Which of the single-job shifts toward adjacency is supported by recent ranks?
                old = 1 if pen >= 0 else -1
                aligns = [r[u] for r in history[1:] if r[u] + 1 == r[v]]
                score = (
                    0
                    if not aligns
                    else bounded((2 * sum(aligns) / len(aligns) - z1 - z0) / (z1 - z0), 1.0)
                )
                amount = min(1.0, abs(target) / abs(z1 - z0))
                if validate:
                    # These quantities mimic the rounded online rule with RMS scale.
                    # Keep the position chosen for evaluation separate from all features.
                    def scale(j):
                        return 1 + math.sqrt(sum((p[j] - h[j]) ** 2 for p in history[1:]) / depth)

                    pu = scale(u)
                    pv = scale(v)
                    bias = 0.064 * old + 0.158 * bounded((du - dv) / 5) + 0.084 * bounded(3 * (cu - cv))
                    drift = (
                        0.18 * (pv - pu) / (pv + pu)
                        + 0.124 * sign * (sums[u] / pu + sums[v] / pv) / depth
                    )
                    y = 1 if target > 0 else -1
                    test = bias + drift + 0.51 * score
                    correct = (test >= 0) == (target > 0)
                    simple = []
                    for pos in aligns:
                        q = (2 * pos + 1 - a - b) * (a + 1 - b)
                        simple.append(0.5 if not q else float((q > 0) == (target > 0)))
                    yield dict(
                        group=group,
                        code=code,
                        time=time,
                        past=int(bool(aligns)),
                        direction=sign,
                        correct=int(correct),
                        old=int(old == y),
                        width=abs(z1 - z0),
                        static=int((bias >= 0) == (target > 0)),
                        movement=int((bias + drift >= 0) == (target > 0)),
                        quality=abs(test),
                        simple=st.fmean(simple) if simple else 0.50,
                    )
                    continue
                yield (
                    group,
                    time,
                    idx,
                    u,
                    v,
                    abs(z1 - z0),
                    len(aligns),
                    1 if target > 0 else -1,
                    amount,
                    (
                        1,
                        sign,
                        old,
                        bounded((du - dv) / 5),
                        bounded((cu - cv) * 3),
                        sign * min(abs(z1 - z0) / 20, 2),
                        bounded(
                            math.log(
                                (1 + limits[v][1] - limits[v][0]) / (1 + limits[u][1] - limits[u][0])
                            )
                        ),
                        bounded(sign * (sums[u] + sums[v]) / depth / 5),
                        bounded(math.log((depth + dev[v]) / (depth + dev[u]))),
                        bounded(sign * (sums[u] / (depth + dev[u]) + sums[v] / (depth + dev[v]))),
                        score,
                    ),
                )


def predict(rows, idx):
    n = len(rows)
    A = [0] * len(idx)
    d = [[0.0] * len(idx) for _ in idx]
    for g, t, i, u, v, m, a, s, h, x in rows:
        for j, l in enumerate(idx):
            b = x[l]
            A[j] += s * b
            for k in range(j + 1):
                d[j][k] += b * x[idx[k]]
    for j in range(len(idx)):
        for k in range(j):
            d[k][j] = d[j][k]
        d[j][j] += 0.015 * n
    return [dot(z, A) for z in inverse(d)]


def check(seed=0, flip=False):
    train = []
    test = []
    for path in sorted((D / "drift1").glob("*_thermalpath.bin")):
        g = int(path.name.split("_")[1])
        target = train if bool(g % 2) != flip else test
        target.extend(records(path, seed))
    cand = {
        "old": [2],
        "base": list(range(7)),
        "motion": [0, 1, 2, 3, 4, 7, 8, 9],
        "past": [0, 1, 2, 3, 4, 10],
        "lean": [1, 2, 4, 8, 9],
        "all": list(range(11)),
    }
    print("n train", len(train), "test", len(test))
    print("case known correct strong recall present long missing")
    results = []
    for k, idx in cand.items():
        B = predict(train, idx)
        score = defaultdict(list)
        bins = defaultdict(list)
        for g, t, i, u, v, m, a, s, h, x in test:
            p = sum(b * x[j] for b, j in zip(B, idx))
            win = float((p >= 0) == (s > 0))
            for h0 in [
                "all",
                t,
                ("seen" if a else "missing"),
                ("long" if m >= 8 else "short"),
                ("full" if h > 0.98 else "partial"),
            ]:
                score[h0].append(win)
            bins[g].append(win)
        results.append((k, bins))
        print(
            k,
            *[
                round(st.fmean(score[v]), 4)
                for v in ("all", "full", "partial", "seen", "long", "missing")
            ],
            *[round(y, 3) for y in B],
        )
    for k, bins in results[1:]:
        improvements = [st.fmean(bins[g]) - st.fmean(results[0][1][g]) for g in bins]
        print(
            k,
            "equal-profile delta SE min max",
            *[
                round(v, 5)
                for v in (
                    st.fmean(improvements),
                    st.stdev(improvements) / math.sqrt(len(improvements)),
                    min(improvements),
                    max(improvements),
                )
            ],
        )


if __name__ == "__main__":
    import sys

    check(int(sys.argv[1]) if len(sys.argv) > 1 else 0, "--flip" in sys.argv)
