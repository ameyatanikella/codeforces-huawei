#!/usr/bin/env python3
"""Structure of dunlin's routes: score decomposition, elite-link recall, budget binding.
usage: routes.py CASEDIR RUNDIR [glob]"""
import sys, glob, os, math
import numpy as np

def load(path):
    tok = open(path).read().split()
    it = iter(tok)
    n = int(next(it)); L0 = int(next(it)); B = int(next(it))
    A = np.array([[float(next(it)) for _ in range(4)] for _ in range(n)])
    q, O, pin, pout = A[:, 0], A[:, 1].astype(np.int64), A[:, 2].astype(np.int64), A[:, 3].astype(np.int64)
    G = np.array([float(next(it)) for _ in range(n * n)]).reshape(n, n)
    R = np.array([float(next(it)) for _ in range(n * n)]).reshape(n, n)
    m = int(next(it))
    E = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(m)]
    W = np.array([[int(next(it)) for _ in range(2)] for _ in range(n)])
    return dict(n=n, L0=L0, B=B, q=q, O=O, pin=pin, pout=pout, G=G, R=R, E=E, W=W)

def cost(I, order):
    ctx = I['L0']; c = 0
    for a in order:
        c += int(I['pin'][a]) * ctx + int(I['pout'][a]) * int(I['O'][a]); ctx += int(I['O'][a])
    return c

def max_matching(adj, n):
    # Hopcroft-Karp-lite (augmenting DFS) on bipartite out->in
    match_r = [-1] * n
    def try_(u, seen):
        for v in adj[u]:
            if not seen[v]:
                seen[v] = True
                if match_r[v] < 0 or try_(match_r[v], seen):
                    match_r[v] = u; return True
        return False
    sys.setrecursionlimit(10000)
    return sum(try_(u, [False] * n) for u in range(n))

def analyse(inst, out):
    I = load(inst); n = I['n']
    order = [int(x) - 1 for x in open(out).read().split()]
    G, R = I['G'], I['R']
    g = sum(G[a, b] for a, b in zip(order, order[1:])); r = sum(R[a, b] for a, b in zip(order, order[1:]))
    c = cost(I, order); qs = I['q'].sum(); up = qs + 100 * (n - 1)
    lnq = math.log((qs + g) / up); cb = c / I['B']; rr = 0.002 * r
    pts = 100 * math.exp(lnq - cb - rr)
    elite = (G >= 90) & (R <= 0.02); np.fill_diagonal(elite, False)
    used = sum(elite[a, b] for a, b in zip(order, order[1:]))
    adj = [list(np.nonzero(elite[u])[0]) for u in range(n)]
    ub = max_matching(adj, n)
    # Smith (WSPT) order cost, unconstrained: sort by O/pin ascending
    smith = sorted(range(n), key=lambda a: I['O'][a] / I['pin'][a])
    cs = cost(I, smith)
    # link-value of the route vs per-node best outgoing (greedy upper bound on Σ link value)
    lam = 1.0 / (qs + g)
    V = lam * G - 0.002 * R; np.fill_diagonal(V, -1e9)
    vroute = sum(V[a, b] for a, b in zip(order, order[1:]))
    vbest = np.sort(V.max(1))[1:].sum()  # drop worst node (path has n-1 links)
    width = (I['W'][:, 1] - I['W'][:, 0] + 1).mean() / n
    return dict(n=n, pts=pts, lnq=lnq, cb=cb, rr=rr, used=used, el=int(elite.sum()), ub=ub,
                smith_cb=cs / I['B'], gap_v=vbest - vroute, width=width, m=len(I['E']))

if __name__ == '__main__':
    cases, runs = sys.argv[1], sys.argv[2]
    pat = sys.argv[3] if len(sys.argv) > 3 else '*'
    rows = []
    for inst in sorted(glob.glob(os.path.join(cases, pat + '.in'))):
        b = os.path.basename(inst)[:-3]; o = os.path.join(runs, b + '.out')
        if os.path.exists(o):
            rows.append((b, analyse(inst, o)))
    print('| case | pts | ln q | c/B | .002R | Smith c/B | elite used/matchUB/avail | link-value gap | win | m |')
    print('|---|---|---|---|---|---|---|---|---|---|')
    for b, x in rows:
        print(f"| {b[:7]} | {x['pts']:.3f} | {x['lnq']:.4f} | {x['cb']:.4f} | {x['rr']:.4f} | {x['smith_cb']:.3f} | "
              f"{x['used']}/{x['ub']}/{x['el']} | {x['gap_v']:.4f} | {x['width']:.2f} | {x['m']} |")
