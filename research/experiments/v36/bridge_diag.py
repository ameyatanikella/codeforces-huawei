"""Relative-rank placement of the interior of a requested forward or backward link.

Use a different-seed answer only for the choice of the desired link and for reporting.
"""

import bisect, csv, struct, math, statistics as stats
from collections import defaultdict
from support_length import D, inverse
from wallstats import windows


def data(z, n):
    path = D / z.split("_")[0] / (z + ".in")
    with path.open("rb") as stream:
        _, _, B = map(int, next(stream).split())
        job = [list(map(float, next(stream).split())) for _ in range(n)]
        q, o, p, _ = zip(*job)
        g = [list(map(float, next(stream).split())) for _ in range(n)]
        e = [list(map(float, next(stream).split())) for _ in range(n)]
        assert all(len(a) == n for a in g + e)
        prec = [tuple(v - 1 for v in map(int, next(stream).split())) for _ in range(int(next(stream)))]
    return q, o, p, B, g, e, prec


def table(seq, prec):
    pred = [set() for _ in seq]
    succ = [set() for _ in seq]
    for i, j in prec:
        pred[j].add(i)
        succ[i].add(j)
    for i in seq:
        for j in succ[i]:
            pred[j] |= pred[i]
    for j in reversed(seq):
        for i in pred[j]:
            succ[i].add(j)
    return pred, succ


def snapshot(path, seed):
    z = path.name.split("_thermalpath")[0]
    n = int(z.split("_N")[1])
    profile = int(z.split("_")[1])
    if n < 200:
        return
    other = path.with_name(path.stem + ":ROUTE_RNG=93871.bin")
    if (seed + profile) % 2:
        path, other = other, path
    answer = [int(v) - 1 for v in other.with_suffix(".out").read_text().split()]
    target = inverse(answer)
    limits = windows(z, n)
    q, o, p, B, g, e, prec = data(z, n)
    pred, succ = table(answer, prec)
    assert all(target[a] < target[b] for a, b in prec)

    def charge(t, a):
        x = 0
        cost = 0
        window = 0
        for k, j in enumerate(t, a + 1):
            cost += x * p[j]
            x += o[j]
            l, r = limits[j]
            window += max(0, l - k, k - r)
        return cost, window

    layout = struct.Struct("<" + str(n) + "h")
    ticks = [
        float(line.split()[2]) for line in path.with_suffix(".err").open() if line.startswith("EPOCH ")
    ]
    with path.open("rb") as f:
        for t in (0.21, 0.44, 0.63, 0.83):
            k = bisect.bisect_left(ticks, t)
            if k >= len(ticks) or k < 8:
                continue
            past = []
            for h in range(k, max(-1, k - 129), -8):
                f.seek(h * layout.size)
                seq = layout.unpack(f.read(layout.size))
                if h == k:
                    current = seq
                    now = inverse(seq)
                else:
                    past.append(inverse(seq))
            gain = sum(q) + sum(g[u][v] for u, v in zip(current, current[1:]))
            unit = 0.001 + 38 / gain
            for u, v in zip(answer, answer[1:]):
                x = now[u]
                y = now[v]
                if abs(x - y) < 2:
                    continue
                a = min(x, y)
                b = max(x, y) + 1
                inner = current[a + 1 : b - 1]
                hits = [w for w in past if w[u] + 1 == w[v]]
                left = pred[u] | pred[v]
                right = succ[u] | succ[v]
                assert not left.intersection(right)

                def score(seq):
                    adj = ((current[a - 1],) if a else ()) + seq + ((current[b],) if b != n else ())
                    gs = rs = agreement = 0
                    for i, j in zip(adj, adj[1:]):
                        gs += g[i][j]
                        rs += e[i][j]
                        agreement += target[i] + 1 == target[j]
                    cost, w = charge(seq, a)
                    return gs, rs, agreement, cost, w

                old = score(current[a:b])

                def result(z):
                    q = [j for j in inner if j in z] + [u, v] + [j for j in inner if j not in z]
                    slots = {v: i for i, v in enumerate(q)}
                    for j in q:
                        assert all(slots.get(i, -1) < slots[j] for i in pred[j] if i in slots)
                    gs, rs, agreement, cost, w = score(tuple(q))
                    exact = math.log1p((gs - old[0]) / gain) - 0.002 * (rs - old[1]) - (cost - old[3]) / B
                    return agreement - old[2], exact / unit, w - old[4]

                if not hits:
                    continue
                prior = hits[0]
                truth = {j for j in inner if target[j] < target[u]}
                z = {j for j in inner if prior[j] < prior[u]}
                closest = prior[u] - a

                def before(k):
                    return {j for j in inner if j in left or (j not in right and now[j] <= k + a)}

                near = before(max(0, min(len(inner), closest)))
                at = before(len(z))
                most = before(0 if 2 * len(z) < len(inner) else len(inner))
                votes = {j for j in inner if sum(w[j] < w[u] for w in hits) * 2 >= len(hits)}
                groups = dict(one=most, slot=near, card=at, order=z, vote=votes, ideal=truth)
                cache = {}
                for m, z0 in groups.items():
                    key = frozenset(z0)
                    if key not in cache:
                        cache[key] = result(z0)
                    net, amount, w = cache[key]
                    yield (
                        (profile, seed, t, x > y, m),
                        (
                            len(inner),
                            len(hits),
                            len(z0 ^ truth),
                            z0 == truth,
                            net,
                            amount,
                            amount > -1,
                            amount > 0,
                            w > 0,
                            amount > 0 and w <= 0,
                        ),
                    )


def main():
    rows = defaultdict(list)
    names = [
        "length",
        "hits",
        "error",
        "exact",
        "net",
        "units",
        "small",
        "better",
        "worse_window",
        "ready",
    ]
    for seed in range(2):
        for path in sorted((D / "drift1").glob("*_thermalpath.bin")):
            for group, r in snapshot(path, seed):
                rows[group].append(r)
    out = []
    for (g, seed, t, rev, m), x in sorted(rows.items()):
        out.append(
            dict(
                group=g,
                seed=seed,
                time=t,
                rev=int(rev),
                mode=m,
                n=len(x),
                **dict(zip(names, map(stats.fmean, zip(*x)))),
            )
        )
    with open("cfstat/bridge_diag.csv", "w", newline="") as f:
        w = csv.DictWriter(f, list(out[0]))
        w.writeheader()
        w.writerows(out)
    print("reverse mode cases", " ".join(names))
    for rev in (False, True):
        for m in ["one", "slot", "card", "order", "vote", "ideal"]:
            data = [r for key, values in rows.items() if key[-2:] == (rev, m) for r in values]
            print(int(rev), m, len(data), *[round(stats.fmean(col), 4) for col in zip(*data)])


if __name__ == "__main__":
    main()
