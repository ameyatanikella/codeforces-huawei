"""One-to-one matching of historical intervention responses with known gate behavior."""

import csv
import math
import statistics as st
import sys
from pathlib import Path

import catalog
import fit


def rectangular(matrix):
    # Hungarian algorithm on a rectangular cost matrix, one distinct column per row.
    n, m = len(matrix), len(matrix[0])
    if n > m or any(len(row) != m for row in matrix):
        raise ValueError("Invalid assignment matrix")
    u, v, p, via = [0.0] * (n + 1), [0.0] * (m + 1), [0] * (m + 1), [0] * (m + 1)
    for i in range(1, n + 1):
        p[0] = i
        j0 = 0
        dist = [math.inf] * (m + 1)
        used = [False] * (m + 1)
        while True:
            used[j0] = True
            i0 = p[j0]
            delta = math.inf
            for j in range(1, m + 1):
                if used[j]:
                    continue
                c = matrix[i0 - 1][j - 1] - u[i0] - v[j]
                if c < dist[j]:
                    dist[j] = c
                    via[j] = j0
                if dist[j] < delta:
                    delta, j1 = dist[j], j
            if not math.isfinite(delta):
                raise ValueError("No complete physical assignment")
            for j in range(m + 1):
                if used[j]:
                    u[p[j]] += delta
                    v[j] -= delta
                else:
                    dist[j] -= delta
            j0 = j1
            if not p[j0]:
                break
        while j0:
            b = via[j0]
            p[j0] = p[b]
            j0 = b
    ans = [-1] * n
    for j in range(1, m + 1):
        if p[j]:
            ans[p[j] - 1] = j - 1
    assert -1 not in ans and len(set(ans)) == n
    assert abs(sum(r[j] for r, j in zip(matrix, ans)) + v[0]) < 1e-6
    return ans


def dense(spec):
    n = spec["n"]
    return n >= 100 and spec["params"].get("edges", catalog.DEFAULTS["edges"]) >= 3


def score(spec, points, reference, oldnoise, noise, n, avg):
    k = spec["n"]
    if (n >= 50) != (k >= 50) or (n >= 100) != (k >= 100) or abs(math.log(n / k)) > 0.17:
        return math.inf
    loss = fit.loss
    base = fit.criterion(spec, points, reference, (noise, oldnoise) if noise is not None else None)
    values = [r["dense"] for r in points]
    mean = st.mean(values)
    se = st.stdev(values) / math.sqrt(len(values))
    width, weight = fit.BANDS["dense"]
    base -= weight * (loss((mean - reference["dense"]) / width) + 0.16 * loss(se / width))
    sd = catalog.limits(0.09, 0.045 + 1.04 * oldnoise, 0.38)
    if dense(spec):
        pred = 0.75 * mean + 0.25 * avg
        scale = math.sqrt(sd * sd + 0.13**2 + se**2)
    else:
        pred = 0.0
        scale = sd
    gate = loss((pred - reference["dense"]) / scale) + 2 * math.log(scale / sd)
    return base + 0.93 * gate + (0.95 * math.log(n / k) / 0.10) ** 2


def choose():
    data = catalog.training_run("mix03")
    order = sorted(data)
    noise = fit.noise_pair("mix03", "repeat03")
    old = fit.targets_noise()
    levels = {k: catalog.features(v) for k, v in catalog.official().items()}
    original = catalog.legacy_config()["profiles"]
    avg = st.mean(w["dense"] for spec, rows in data.values() if dense(spec) for w in rows)
    matrix = []
    for target in original:
        k, n = target["profile"], target["n"]
        matrix.append([score(*data[j], levels[k], old[k], noise.get(j), n, avg) for j in order])
    selected = rectangular(matrix)
    out = []
    metrics = []
    for i, j in enumerate(selected):
        idx = order[j]
        spec, rows = data[idx]
        w = fit.mean(rows)
        k = original[i]["profile"]
        opt = fit.adjust(spec, levels[k], w, 0.85, True)
        out.append(dict(profile=k, slot=k, n=original[i]["n"], family=spec["family"], params=opt))
        metrics.append(
            dict(
                profile=k,
                choice=idx,
                previous=spec["slot"],
                n=original[i]["n"],
                from_n=spec["n"],
                enables=int(dense(spec)),
                target=levels[k]["dense"],
                expected=w["dense"] if dense(spec) else 0,
                loss=matrix[i][j],
                before=w["level"],
            )
        )
    print(
        "dense mean",
        round(avg, 5),
        "dense",
        sum(dense(r) for r in out),
        "borrowed",
        sum(x["previous"] != x["profile"] for x in metrics),
    )
    return dict(format=1, engine="physical", profiles=out), metrics


def test():
    import itertools
    import random

    rng = random.Random(8720)
    for n in range(1, 6):
        for m in (n, n + 1, n + 2):
            for _ in range(12):
                c = [[rng.randrange(-8, 9) for _ in range(m)] for _ in range(n)]
                x = rectangular(c)

                def f(a):
                    return sum(c[i][j] for i, j in enumerate(a))

                assert f(x) == min(map(f, itertools.permutations(range(m), n)))
    print("180 exhaustive rectangular comparisons passed")


if __name__ == "__main__":
    if "--test" in sys.argv:
        test()
    else:
        spec, metrics = choose()
        path = Path("families_assigned.json")
        catalog.write_json(path, spec)
        print(path, catalog.sha(path))
        with path.with_suffix(".metrics.csv").open("w") as f:
            w = csv.DictWriter(f, list(metrics[0]))
            w.writeheader()
            w.writerows(metrics)
