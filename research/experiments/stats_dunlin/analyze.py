#!/usr/bin/env python3
"""Statistical analysis of the official ledger. Prints compact markdown tables."""
import csv, collections, math, statistics as st, sys
import numpy as np

L = sys.argv[1] if len(sys.argv) > 1 else 'research/results/official_results.csv'
d = collections.defaultdict(dict); order = []
for r in csv.DictReader(open(L)):
    v = r['version']
    if v not in d: order.append(v)
    d[v][int(r['test'])] = (float(r['points']), int(r['time_ms']), int(r['mem_mb']))
full = [v for v in order if len(d[v]) == 25]
P = lambda v: np.array([d[v][t][0] for t in range(1, 26)])
T = lambda v: np.array([d[v][t][1] for t in range(1, 26)])

# ---------- 1. pure noise from identical-code repeats ----------
groups = {
 'v38_original': ['v38_original_g23', 'v38_original_g23_r2', 'v38_original_g23_r3'],
 'v65': ['v65_g23', 'v65_g23_r2'],
 'kagu': ['kagu_g23', 'kagu_repeat402987961_g23'],
 'grosbeak': ['grosbeak_g23', 'grosbeak_repeat402982333_g23'],
 'v13': ['v13', 'v13_repeat'],
}
groups = {k: [x for x in g if x in d and len(d[x]) == 25] for k, g in groups.items()}
groups = {k: g for k, g in groups.items() if len(g) >= 2}
# pooled within-group variance per test and of totals
ss_t = np.zeros(25); dof = 0; ss_tot = 0.0
for k, g in groups.items():
    M = np.array([P(x) for x in g]); m = M.mean(0)
    ss_t += ((M - m) ** 2).sum(0); dof += len(g) - 1
    tot = M.sum(1); ss_tot += ((tot - tot.mean()) ** 2).sum()
var_t = ss_t / dof
print('## 1. Pure judge noise (identical code resubmitted)')
print(f'groups: {", ".join(f"{k}×{len(g)}" for k,g in groups.items())}; dof={dof}')
print(f'| quantity | value |\n|---|---|')
print(f'| SD of 25-test total, from totals | {math.sqrt(ss_tot/dof):.3f} |')
print(f'| SD of total if tests independent (sqrt Σ var_t) | {math.sqrt(var_t.sum()):.3f} |')
print(f'| top-5 noisiest tests (SD) | {", ".join(f"t{t+1}:{math.sqrt(var_t[t]):.3f}" for t in np.argsort(-var_t)[:5])} |')

# ---------- 2. between-version signal in the post-dunlin family ----------
g23 = [v for v in full if v.endswith('g23')]
post = g23[g23.index('dunlin_g23'):]
post_u = [v for v in post if 'repeat' not in v]
tots = np.array([P(v).sum() for v in post_u])
noise_var = ss_tot / dof
between = tots.var(ddof=1)
print('\n## 2. Do post-dunlin versions differ at all? (random-effects)')
print('| quantity | value |\n|---|---|')
print(f'| versions | {len(post_u)} |')
print(f'| observed SD of totals | {math.sqrt(between):.3f} |')
print(f'| noise SD (from repeats) | {math.sqrt(noise_var):.3f} |')
true_var = max(0.0, between - noise_var)
print(f'| implied SD of TRUE version effects | {math.sqrt(true_var):.3f} |')
# per-test F-test: across-version variance vs pure noise variance, per test
Mp = np.array([P(v) for v in post_u])
F = Mp.var(0, ddof=1) / var_t
print(f'| per-test F = var_across_versions/var_noise, median | {np.median(F):.2f} (1.0 = no signal) |')
shr = true_var / between if between > 0 else 0
print(f'| empirical-Bayes shrinkage factor on a single run | {shr:.2f} |')
mu = tots.mean()
best = sorted(zip(tots, post_u), reverse=True)[:5]
print('\n| version | observed | shrunk estimate of true mean |\n|---|---|---|')
for s, v in best:
    print(f'| {v} | {s:.3f} | {mu + shr*(s-mu):.3f} |')
# expected max of k iid normal draws
k = len(post_u); em = st.NormalDist().inv_cdf(1 - 0.5615/(k+0.12))  # Blom approx
print(f'\nexpected max of {k} pure-noise draws: mean + {em:.2f}·σ = {mu + em*math.sqrt(noise_var):.3f} (observed max {tots.max():.3f})')

# ---------- 3. run-level shared factor (judge machine) ----------
R = Mp - Mp.mean(0)
Z = R / np.sqrt(var_t)  # standardise by pure-noise SD
rowmean = Z.mean(1)
print('\n## 3. Is there a shared per-submission factor?')
print(f'var of row-mean of standardised residuals = {rowmean.var(ddof=1):.4f}; independent-tests expectation ≈ {np.mean(F)/25:.4f}')
c = np.corrcoef(Z.T); off = c[~np.eye(25, dtype=bool)]
print(f'mean pairwise test correlation across runs = {off.mean():+.3f}  (n_runs={len(post_u)})')
# time vs points within test
Tm = np.array([T(v) for v in post_u]).astype(float)
rs = []
for t in range(25):
    x = Tm[:, t]; y = Mp[:, t]
    if x.std() > 0: rs.append(np.corrcoef(x, y)[0, 1])
print(f'within-test corr(reported ms, points): mean {np.mean(rs):+.3f}, tests with r>0.3: {sum(r>0.3 for r in rs)}')
rt = np.corrcoef(Tm.mean(1), Mp.sum(1))[0, 1]
print(f'corr(mean ms of a run, run total) = {rt:+.3f}')
short = Tm < 4500
if short.any():
    dz = [Z[i, t] for i, t in zip(*np.where(short))]
    print(f'cells with reported time < 4500 ms: {short.sum()}, mean standardised residual {np.mean(dz):+.2f}')

# ---------- 4. long-run trend ----------
allg = [v for v in g23 if 'repeat' not in v and '_r' not in v[-3:]]
y = np.array([P(v).sum() for v in allg]); x = np.arange(len(y))
i0 = allg.index('dunlin_g23')
print('\n## 4. Trend in the series')
for a, b, lab in [(0, i0, 'before dunlin'), (i0, len(y), 'dunlin onward')]:
    if b - a > 3:
        sl = np.polyfit(x[a:b], y[a:b], 1)[0]
        print(f'{lab}: n={b-a}, mean {y[a:b].mean():.3f}, slope {sl*10:+.3f} per 10 versions')

# ---------- 5. where the variance lives ----------
print('\n## 5. Noise share per test (pure noise variance / total)')
share = var_t / var_t.sum()
idx = np.argsort(-share)
print('| test | noise SD | share of total noise var |\n|---|---|---|')
for t in idx[:8]:
    print(f'| {t+1} | {math.sqrt(var_t[t]):.3f} | {share[t]*100:.1f}% |')
