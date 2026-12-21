"""Estimate official test sizes N from judge memory readings.

Model: judge_mem_v = R(k_v * (rss_v(N) - base)), where rss_v(N) is this machine's peak RSS
for version v (least-squares fit a + b*N + c*N^2), base is the process baseline, k_v is an
unknown per-version accounting factor and R is floor or round to whole MB.
k_v and N are confounded by a common scale, so the fit is anchored by an assumed largest N.
"""
import csv, sys, itertools
loc = list(csv.reader(open(sys.argv[1])))
off = list(csv.DictReader(open(sys.argv[2])))
NMAX = int(sys.argv[3]) if len(sys.argv) > 3 else 500
name = {'solver': 'v0', 'solver_v2': 'v2', 'solver_v3': 'v3'}
pts = {}
for v, fam, n, b in loc:
    pts.setdefault(name[v], []).append((int(n), int(b) / 1048576))
base = min(m for v in pts for n, m in pts[v])

def lsq(xs, ys):  # quadratic least squares a + b n + c n^2
    import math
    X = [[1, x, x * x] for x in xs]
    A = [[sum(r[i] * r[j] for r in X) for j in range(3)] for i in range(3)]
    y = [sum(r[i] * t for r, t in zip(X, ys)) for i in range(3)]
    M = [A[i] + [y[i]] for i in range(3)]
    for c in range(3):
        p = max(range(c, 3), key=lambda r: abs(M[r][c])); M[c], M[p] = M[p], M[c]
        for r in range(3):
            if r != c:
                f = M[r][c] / M[c][c]; M[r] = [a - f * b for a, b in zip(M[r], M[c])]
    return [M[i][3] / M[i][i] for i in range(3)]

coef = {v: lsq([n for n, _ in pts[v]], [m for _, m in pts[v]]) for v in pts}
rss = lambda v, n: coef[v][0] + coef[v][1] * n + coef[v][2] * n * n - base
for v in sorted(coef):
    a, b, c = coef[v]
    res = max(abs(m - base - rss(v, n)) for n, m in pts[v])
    print(f'{v}: rss-base = {a-base:.3f} + {b:.2e} N + {c:.3e} N^2 MiB   (max residual {res:.2f})')
J = {}
for r in off: J.setdefault(int(r['test']), {})[r['version']] = int(r['mem_mb'])
Ns = range(11, NMAX + 1)
V = ('v0', 'v2', 'v3')
KS = [x / 100 for x in range(30, 151)]

def fit(mode, start):
    R = (lambda x: int(x // 1)) if mode == 'floor' else (lambda x: int(x + 0.5))
    pred = lambda v, kk, n: R(max(0.0, kk * rss(v, n)))
    k = dict(start)
    for _ in range(30):
        # best N per test given k (ties: middle of the tied range)
        Nbest = {}
        for t, m in J.items():
            sc = {n: sum(abs(m[v] - pred(v, k[v], n)) for v in V) for n in Ns}
            d = min(sc.values()); ok = [n for n in Ns if sc[n] == d]
            Nbest[t] = (ok[len(ok) // 2], ok[0], ok[-1], d)
        # best k per version given N (independent 1-D searches)
        newk = {v: min(KS, key=lambda kk: (sum(abs(J[t][v] - pred(v, kk, Nbest[t][0])) for t in J), abs(kk - 1)))
                for v in V}
        if newk == k: break
        k = newk
    return sum(x[3] for x in Nbest.values()), mode, k, Nbest

best = min((fit(mode, dict(zip(V, s0))) for mode in ('floor', 'round')
            for s0 in [(1, 1, 1), (0.9, 0.6, 0.7), (0.7, 0.5, 0.6), (1.2, 0.8, 0.9)]), key=lambda r: r[0])
miss, mode, k, Nb = best
print(f'\nbest accounting: {mode}; k = ' + ', '.join(f'{v} {k[v]:.2f}' for v in V)
      + f'; total mismatch {miss} MB over 75 readings (anchor: N <= {NMAX})')
for t in sorted(J, key=lambda t: -Nb[t][0]):
    obs = tuple(J[t][v] for v in V)
    print(f'  test {t:2d}  mem v0/v2/v3 = {obs}  N ~ {Nb[t][0]:3d}  (consistent range {Nb[t][1]}-{Nb[t][2]}, mismatch {Nb[t][3]})')
