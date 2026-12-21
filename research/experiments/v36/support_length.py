"""Predict which size of a rotated block keeps other valuable links in place.

This is a conditional diagnostic. A new connection is considered only when it was
also used by a separately seeded reference. No offline data goes into the solver.
"""

from locate import D
from collections import defaultdict
import csv, bisect, struct, statistics as st
import random


def inverse(seq):
    r = [0] * len(seq)
    for j, v in enumerate(seq):
        r[v] = j
    return r


def overlap(p, q, n, i, j, k):
    """Net # target links, including correct end positions. i,j,k need not be sorted."""

    def value(x, y):
        if x == 0:
            return q[p[y]] == 0
        if y == n:
            return q[p[x - 1]] == n - 1
        return q[p[x - 1]] + 1 == q[p[y]]

    a, b, c = sorted((i, j, k))
    return (value(a, b) + value(b, c) + value(c, a)) - (value(a, a) + value(b, b) + value(c, c))


def observations(path, rng):
    z = path.name.split("_thermalpath")[0]
    n = int(z.split("_N")[1])
    profile = int(z.split("_")[1])
    if n < 200:
        return
    other = path.with_name(path.stem + ":ROUTE_RNG=93871.bin")
    if profile % 2:
        path, other = other, path
    answer = [int(v) - 1 for v in other.with_suffix(".out").read_text().split()]
    target = inverse(answer)
    layout = struct.Struct("<" + str(n) + "h")
    ticks = [float(s.split()[2]) for s in path.with_suffix(".err").open() if s.startswith("EPOCH ")]
    with path.open("rb") as f:
        for t in [0.21, 0.44, 0.63, 0.83]:
            k = bisect.bisect_left(ticks, t)
            if k >= len(ticks) or k < 8:
                continue
            past = []
            for h in range(k, max(-1, k - 129), -8):
                f.seek(h * layout.size)
                seq = layout.unpack(f.read(layout.size))
                if h == k:
                    p = seq
                    now = inverse(p)
                else:
                    past.append(inverse(seq))
            for u, v in zip(answer, answer[1:]):
                i = now[u] + 1
                j = now[v]
                if i == j or i == j + 2:
                    continue
                hit = [q for q in past if q[u] + 1 == q[v]]
                if not hit:
                    continue
                row = hit[rng.randrange(len(hit))]
                d = (2 * row[u] + 2 - i - j) * (i - j)
                way = (d > 0) if d else (rng.random() < 0.5)
                cap = min(16, (n - j if way else i) if i < j else i - j - 1)
                if cap < 1:
                    continue

                def at(q):
                    a = j if way else i - 1
                    step = 1 if way else -1
                    for g in range(1, cap):
                        if q[p[a + step * g]] - q[p[a]] != step * g:
                            return g
                    return cap

                y = at(target)
                ranks = sorted(at(q) for q in past)
                old = at(row)
                shift = max(1, min(cap, i - 1 - row[u] if way else row[u] - j + 1))
                cm = lambda gap: j + gap if way else i - gap
                vals = [overlap(p, target, n, i, j, cm(length)) for length in range(1, cap + 1)]
                assert all(-2 <= v <= 3 for v in vals)
                groups = dict(
                    one=1,
                    random=rng.randint(1, min(6, cap)),
                    shared=old,
                    short=ranks[len(ranks) // 4],
                    typical=ranks[len(ranks) // 2],
                    long=ranks[min(len(ranks) - 1, 3 * len(ranks) // 4)],
                    rank=shift if i > j else old,
                    oracle=y,
                    ceiling=vals.index(max(vals)) + 1,
                )
                for key, g in groups.items():
                    yield (
                        (profile, t, i > j, key),
                        [1.0 * (g == y), g, vals[g - 1], vals[g - 1] >= 2, vals[g - 1] < 1, cap],
                    )


def run():
    rows = defaultdict(list)
    rng = random.Random(782361)
    for path in sorted((D / "drift1").glob("*_thermalpath.bin")):
        for group, sample in observations(path, rng):
            rows[group].append(sample)
    out = []
    names = ["agree", "gap", "net", "additional", "lose", "cap"]
    for (g, t, i, k), samples in sorted(rows.items()):
        out.append(
            dict(
                profile=g,
                time=t,
                inverted=i,
                mode=k,
                count=len(samples),
                **dict(zip(names, map(st.fmean, zip(*samples)))),
            )
        )
    with open("cfstat/support_length.csv", "w", newline="") as f:
        w = csv.DictWriter(f, list(out[0]))
        w.writeheader()
        w.writerows(out)
    print("inverted mode n", *names)
    for inverted in [False, True]:
        for key in sorted({group[3] for group in rows}):
            a = [r for (g, t, i, k), vals in rows.items() if i == inverted and k == key for r in vals]
            print(int(inverted), key, len(a), *[round(st.fmean(v), 5) for v in zip(*a)])


if __name__ == "__main__":
    run()
