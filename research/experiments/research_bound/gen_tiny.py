#!/usr/bin/env python3
# Tiny random instances (N 3-8) for exhaustive checks of the bound.
# usage: gen_tiny.py OUTDIR COUNT SEED
import os, random, sys

out, count, seed = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
os.makedirs(out, exist_ok=True)
rng = random.Random(seed)
for t in range(count):
    n = rng.randint(3, 8)
    L0 = rng.choice([0, 1, 10, 1000, 200000])
    small = rng.random() < 0.3
    agents = []
    for _ in range(n):
        q = round(rng.uniform(0, 100), 3) if rng.random() < 0.8 else 0.0
        ln = rng.choice([0, rng.randint(1, 50), rng.randint(1, 50000)]) if not small else rng.randint(0, 5)
        pin = rng.choice([0, rng.randint(1, 10), rng.randint(1, 10000)]) if not small else rng.randint(0, 3)
        pout = rng.randint(0, 10000)
        agents.append((q, ln, pin, pout))
    S = [[0 if i == j else round(rng.uniform(0, 100) ** rng.choice([1, 1, 0.5]), 3) for j in range(n)] for i in range(n)]
    Rm = [[0 if i == j else round(rng.random(), 3) for j in range(n)] for i in range(n)]
    order = list(range(n))
    rng.shuffle(order)
    edges = set()
    for _ in range(rng.choice([0, 0, 1, 2, 4, 8])):
        i, j = sorted(rng.sample(range(n), 2))
        edges.add((order[i], order[j]))
    wins = []
    width = rng.choice([1.0, 0.6, 0.3])
    for a in range(n):
        p = order.index(a) + 1
        w = max(0, int(round(width * n * rng.random())))
        l, r = max(1, p - rng.randint(0, w)), min(n, p + rng.randint(0, w))
        if rng.random() < 0.15:
            l, r = 1, n
        wins.append((l, r))
    # budget relative to the cost of a random order
    perm = list(range(n))
    rng.shuffle(perm)
    ctx, c = L0, 0
    for a in perm:
        c += agents[a][2] * ctx + agents[a][3] * agents[a][1]
        ctx += agents[a][1]
    budget = max(1, int(c * rng.choice([0.6, 0.9, 1.0, 1.3, 3.0])))
    with open(os.path.join(out, f"t{t:04d}.in"), "w") as f:
        f.write(f"{n} {L0} {budget}\n")
        for q, ln, pin, pout in agents:
            f.write(f"{q:.3f} {ln} {pin} {pout}\n")
        for row in S:
            f.write(" ".join(f"{x:.3f}" for x in row) + "\n")
        for row in Rm:
            f.write(" ".join(f"{x:.3f}" for x in row) + "\n")
        f.write(f"{len(edges)}\n")
        for u, v in sorted(edges):
            f.write(f"{u + 1} {v + 1}\n")
        for l, r in wins:
            f.write(f"{l} {r}\n")
