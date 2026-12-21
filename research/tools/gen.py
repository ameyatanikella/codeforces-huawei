#!/usr/bin/env python3
"""Generate test instances for the routing problem.

Every instance hides a permutation h that satisfies all precedence edges and windows,
and the budget is set from h's cost, so a valid answer always exists.

Families (each stresses one order-dependent term):
  rand   random S and R, loose budget, few edges, wide windows
  cost   heavy token lengths and prices, budget only 1-5% above h's cost
  risk   small gains, bimodal risks, so E carries the weight
  prec   dense precedence DAG and narrow windows
  plant  a planted high-gain, low-risk path hidden in noise

usage: gen.py OUTDIR [--sizes 10,60,150,300,500] [--seed 1]
"""
import argparse
import math
import os
import random


def cost_of(order, L0, O, pin, pout):
    ctx, c = L0, 0
    for a in order:
        c += pin[a] * ctx + pout[a] * O[a]
        ctx += O[a]
    return c


def real(x, hi):
    x = min(max(x, 0.0), hi)
    s = f"{x:.3f}".rstrip("0").rstrip(".")
    return s if s else "0"


def make(fam, N, rng):
    h = list(range(N))
    rng.shuffle(h)
    pos = {a: k for k, a in enumerate(h)}

    if fam == "cost":
        L0 = rng.randint(1000, 200000)
        O = [int(min(50000, rng.lognormvariate(7.5, 1.6))) for _ in range(N)]
        pin = [rng.randint(1, 10000) for _ in range(N)]
        pout = [rng.randint(1, 10000) for _ in range(N)]
    else:
        L0 = rng.randint(1, 5000)
        O = [rng.randint(0, 3000) for _ in range(N)]
        pin = [rng.randint(1, 200) for _ in range(N)]
        pout = [rng.randint(1, 200) for _ in range(N)]
    Q = [rng.uniform(0, 100) for _ in range(N)]
    if fam == "cost":
        key = {a: (pin[a] / O[a] if O[a] else 1e18) * rng.uniform(0.7, 1.3) for a in range(N)}
        h = sorted(range(N), key=lambda a: -key[a])
        pos = {a: k for k, a in enumerate(h)}

    S = [[0.0] * N for _ in range(N)]
    Rm = [[0.0] * N for _ in range(N)]
    for i in range(N):
        for j in range(N):
            if i == j:
                continue
            if fam == "risk":
                S[i][j] = rng.uniform(0, 15)
                Rm[i][j] = rng.uniform(0.85, 1.0) if rng.random() < 0.7 else rng.uniform(0, 0.05)
            elif fam == "plant":
                S[i][j] = rng.uniform(0, 40)
                Rm[i][j] = rng.uniform(0.3, 1.0)
            else:
                S[i][j] = rng.uniform(0, 100)
                Rm[i][j] = rng.random()
    if fam == "plant":
        # planted path: h with local shuffles, so it is close to (but not exactly) feasible
        g = h[:]
        for _ in range(N // 4):
            k = rng.randrange(max(1, N - 1))
            if k + 1 < N:
                g[k], g[k + 1] = g[k + 1], g[k]
        for k in range(N - 1):
            S[g[k]][g[k + 1]] = rng.uniform(95, 100)
            Rm[g[k]][g[k + 1]] = rng.uniform(0, 0.02)

    # precedence edges consistent with h
    if fam == "prec":
        M = min(5000, N * 8)
    else:
        M = min(5000, N // 2)
    edges = set()
    tries = 0
    while len(edges) < M and tries < 50 * M + 100 and N >= 2:
        tries += 1
        i, j = sorted(rng.sample(range(N), 2))
        if fam == "prec" and j - i > 25 and rng.random() < 0.8:
            continue
        edges.add((h[i], h[j]))

    # windows containing h's positions
    win = []
    for a in range(N):
        k = pos[a]
        if fam == "prec":
            w = rng.randint(0, 6)
        elif fam == "cost":
            w = rng.randint(N // 8, N)
        else:
            w = rng.randint(N // 4, N)
        lo = max(0, k - rng.randint(0, w))
        hi = min(N - 1, k + rng.randint(0, w))
        win.append((lo + 1, hi + 1))

    c = cost_of(h, L0, O, pin, pout)
    factor = {"cost": rng.uniform(1.01, 1.05), "prec": 1.2, "risk": 2.0, "rand": rng.uniform(1.5, 3.0), "plant": 2.0}[fam]
    B = min(10**15, max(c, int(c * factor)))
    lines = [f"{N} {L0} {B}"]
    for i in range(N):
        lines.append(f"{real(Q[i], 100)} {O[i]} {pin[i]} {pout[i]}")
    for i in range(N):
        lines.append(" ".join(real(S[i][j], 100) if i != j else "0" for j in range(N)))
    for i in range(N):
        lines.append(" ".join(real(Rm[i][j], 1) if i != j else "0" for j in range(N)))
    lines.append(str(len(edges)))
    for u, v in sorted(edges):
        lines.append(f"{u + 1} {v + 1}")
    for lo, hi in win:
        lines.append(f"{lo} {hi}")
    return "\n".join(lines) + "\n", " ".join(str(a + 1) for a in h) + "\n"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("outdir")
    ap.add_argument("--sizes", default="10,60,150,300,500")
    ap.add_argument("--seed", type=int, default=1)
    args = ap.parse_args()
    os.makedirs(args.outdir, exist_ok=True)
    sizes = [int(x) for x in args.sizes.split(",")]
    for fam in ["rand", "cost", "risk", "prec", "plant"]:
        for N in sizes:
            rng = random.Random(f"{args.seed}-{fam}-{N}")
            inst, hidden = make(fam, N, rng)
            name = f"{fam}_{N:03d}"
            with open(os.path.join(args.outdir, name + ".in"), "w") as f:
                f.write(inst)
            with open(os.path.join(args.outdir, name + ".hidden"), "w") as f:
                f.write(hidden)


if __name__ == "__main__":
    main()
