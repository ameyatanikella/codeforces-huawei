#!/usr/bin/env python3
"""Parametric instance generator for calibrating against official results.

Every instance hides a feasible order h; precedence edges and windows are built around h and
the budget is slack * cost(h), so a valid answer always exists.

Knobs (key=value on the command line, defaults in DEFAULTS):
  L0            initial context
  omu, osig     output lengths ~ lognormal(omu, osig), capped at omax
  pin, pout     input / output prices ~ uniform integers 1..pin, 1..pout
  qmax          capability ~ uniform(0, qmax)
  hnoise        h = Smith order perturbed by log-normal noise of this sigma (large = random h)
  slack         budget = slack * cost(h)
  gscale, gexp  gain = 100 * gscale * u**gexp, u ~ U(0,1)   (gexp > 1 makes gains sparse)
  plant         fraction of a planted high-gain path along a perturbed h (0 = none)
  clus, ncl     clustered gains: weight clus on 'same group' among ncl random groups
  smooth        weight on a smooth 1-D similarity 1-|x_i-x_j| (latent x ~ U(0,1))
  rmax, rcorr   risk = rmax * ((1-rcorr) v + rcorr * gain/100), v ~ U(0,1)
  edges         precedence edges per agent (capped at 5000 total)
  span          edges only join agents at most span apart in h (0 = any distance)
  win           window half-width up to win * N on each side of h's position
  bmode         0: budget = slack * cost(h); 1: slack * cost of a greedy constrained Smith order
                (near the cheapest cost achievable under the constraints; falls back to h if greedy fails)
  chain         plant high-gain chains of this length (0 = none) covering chainfrac of the agents
  anti          chain internal order: 1 against Smith order, 0 along it, -1 random
  otail         output lengths ~ Pareto(otail) * 2^omu-ish scale, capped at omax (0 = lognormal)
  pinlog        1: input/output prices log-uniform in 1..pin / 1..pout (heavy spread)

usage: gen_param.py OUT.in N SEED [key=value ...]
"""
import math, random, sys

DEFAULTS = dict(L0=2000, omu=6.5, osig=1.0, omax=3000, pin=200, pout=200, qmax=100,
                hnoise=99.0, slack=2.0, gscale=1.0, gexp=1.0, plant=0.0, rmax=1.0, rcorr=0.0, clus=0.0, ncl=8, smooth=0.0,
                edges=0.5, span=0, win=0.5, bmode=0, chain=0, chainfrac=1.0, anti=1, otail=0, pinlog=0)


def fmt(x, hi):
    x = min(max(x, 0.0), hi)
    s = f"{x:.3f}".rstrip("0").rstrip(".")
    return s or "0"


def make(N, seed, P):
    rng = random.Random(f"{seed}-{N}-" + ",".join(f"{k}={P[k]}" for k in sorted(P)))
    if P["otail"] > 0:
        O = [int(min(P["omax"], math.exp(P["omu"] - 1.5) * rng.paretovariate(P["otail"]))) for _ in range(N)]
    else:
        O = [int(min(P["omax"], rng.lognormvariate(P["omu"], P["osig"]))) for _ in range(N)]
    if P["pinlog"]:
        lu = lambda hi: max(1, min(int(hi), int(math.exp(rng.uniform(0, math.log(hi))))))
        pin = [lu(P["pin"]) for _ in range(N)]
        pout = [lu(P["pout"]) for _ in range(N)]
    else:
        pin = [rng.randint(1, int(P["pin"])) for _ in range(N)]
        pout = [rng.randint(1, int(P["pout"])) for _ in range(N)]
    Q = [rng.uniform(0, P["qmax"]) for _ in range(N)]
    key = [math.log((O[a] + 1) / pin[a]) + rng.gauss(0, P["hnoise"]) for a in range(N)]
    h = sorted(range(N), key=lambda a: key[a])
    pos = [0] * N
    for k, a in enumerate(h):
        pos[a] = k
    S = [[0.0] * N for _ in range(N)]
    R = [[0.0] * N for _ in range(N)]
    gs, ge, rm, rc = P["gscale"], P["gexp"], P["rmax"], P["rcorr"]
    cl, sm = P["clus"], P["smooth"]
    grp = [rng.randrange(max(1, int(P["ncl"]))) for _ in range(N)]
    xs = [rng.random() for _ in range(N)]
    for i in range(N):
        Si, Ri = S[i], R[i]
        for j in range(N):
            if i != j:
                u = rng.random() ** ge
                if cl:
                    u = (1 - cl) * u + cl * (grp[i] == grp[j]) * rng.uniform(0.8, 1.0)
                if sm:
                    u = (1 - sm) * u + sm * (1 - abs(xs[i] - xs[j]))
                g = 100.0 * gs * u
                Si[j] = g
                Ri[j] = rm * ((1 - rc) * rng.random() + rc * min(1.0, g / 100.0))
    g = h[:]
    if P["plant"] > 0:
        for _ in range(N // 4):
            k = rng.randrange(max(1, N - 1))
            if k + 1 < N:
                g[k], g[k + 1] = g[k + 1], g[k]
        for k in range(N - 1):
            if rng.random() < P["plant"]:
                S[g[k]][g[k + 1]] = rng.uniform(95, 100)
                R[g[k]][g[k + 1]] = rng.uniform(0, 0.02)
    L = int(P["chain"])
    if L >= 2:
        pool = list(range(N))
        rng.shuffle(pool)
        pool = pool[: int(P["chainfrac"] * N)]
        ratio = lambda a: (O[a] + 1) / pin[a]
        for c0 in range(0, len(pool) - 1, L):
            ch = pool[c0:c0 + L]
            if P["anti"] == 1:
                ch.sort(key=ratio, reverse=True)
            elif P["anti"] == 0:
                ch.sort(key=ratio)
            for a, b in zip(ch, ch[1:]):
                S[a][b] = rng.uniform(90, 100)
                R[a][b] = rng.uniform(0, 0.02)
    M = min(5000, int(P["edges"] * N))
    span = int(P["span"])
    edges, tries = set(), 0
    while len(edges) < M and tries < 50 * M + 100 and N >= 2:
        tries += 1
        i, j = sorted(rng.sample(range(N), 2))
        if span and j - i > span:
            continue
        edges.add((h[i], h[j]))
    win = []
    wmax = int(P["win"] * N)
    for a in range(N):
        k = pos[a]
        w = rng.randint(0, wmax)
        win.append((max(0, k - rng.randint(0, w)) + 1, min(N - 1, k + rng.randint(0, w)) + 1))
    def cost(order):
        ctx, c = int(P["L0"]), 0
        for a in order:
            c += pin[a] * ctx + pout[a] * O[a]
            ctx += O[a]
        return c
    c = cost(h)
    if P["bmode"] == 1:
        g = greedy_smith(N, O, pin, edges, win)
        if g is None:
            print("bmode=1: greedy failed, using h", file=sys.stderr)
        else:
            c = min(c, cost(g))
    B = min(10**15, max(c, int(c * P["slack"])))
    out = [f"{N} {int(P['L0'])} {B}"]
    out += [f"{fmt(Q[i], 100)} {O[i]} {pin[i]} {pout[i]}" for i in range(N)]
    out += [" ".join(fmt(S[i][j], 100) if i != j else "0" for j in range(N)) for i in range(N)]
    out += [" ".join(fmt(R[i][j], 1) if i != j else "0" for j in range(N)) for i in range(N)]
    out.append(str(len(edges)))
    out += [f"{u + 1} {v + 1}" for u, v in sorted(edges)]
    out += [f"{lo} {hi}" for lo, hi in win]
    global LAST
    LAST = (h, g)
    return "\n".join(out) + "\n"


def greedy_smith(N, O, pin, edges, win):
    """List-schedule by Smith ratio, forced by deadlines; returns a valid order or None."""
    succ = [[] for _ in range(N)]
    indeg = [0] * N
    for u, v in edges:
        succ[u].append(v)
        indeg[v] += 1
    # propagate deadlines backwards: a must precede v, so hi[a] <= hi[v] - 1
    lo = [w[0] for w in win]
    hi = [w[1] for w in win]
    order_topo, d, st = [], indeg[:], [a for a in range(N) if indeg[a] == 0]
    while st:
        a = st.pop(); order_topo.append(a)
        for v in succ[a]:
            d[v] -= 1
            if d[v] == 0:
                st.append(v)
    for a in reversed(order_topo):
        for v in succ[a]:
            hi[a] = min(hi[a], hi[v] - 1)
    ratio = [(O[a] + 1) / pin[a] for a in range(N)]
    placed, out, deg = [False] * N, [], indeg[:]
    for k in range(1, N + 1):
        av = [a for a in range(N) if not placed[a] and deg[a] == 0 and lo[a] <= k]
        if not av:
            return None
        urgent = min(av, key=lambda a: hi[a])
        # EDF safety: if the number of unplaced agents due by some position t exceeds the slots left, force urgent
        due = sorted(hi[a] for a in range(N) if not placed[a])
        tight = any(due[i] <= k + i for i in range(len(due)))
        a = urgent if tight else min(av, key=lambda a: ratio[a])
        if hi[a] < k:
            return None
        placed[a] = True
        out.append(a)
        for v in succ[a]:
            deg[v] -= 1
    return out


def parse(args):
    P = dict(DEFAULTS)
    for a in args:
        k, v = a.split("=")
        if k not in P:
            raise SystemExit(f"unknown knob {k}")
        P[k] = float(v)
    return P


if __name__ == "__main__":
    out, N, seed = sys.argv[1], int(sys.argv[2]), sys.argv[3]
    with open(out, "w") as f:
        f.write(make(N, seed, parse(sys.argv[4:])))
