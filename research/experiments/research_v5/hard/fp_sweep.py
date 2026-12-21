#!/usr/bin/env python3
"""Find generator settings that reproduce an official version fingerprint (e.g. tests #10 and #23).

usage: fp_sweep.py OUT.csv WORKDIR BINDIR (--random K --seed S | --configs FILE) [--n 500] [--reps 1]
       [--x4] [--workers 5]
BINDIR holds v0, v2, v3, v5s. Judge-equivalent local budgets (corrected 2026-12-10): v0, v2 0.65 s and
v3 0.72 s (exp-heavy code, ~5.4x judge slowdown); v5 1.2 s (v3.1-style math, ~3.2x). --x4 also runs
v5 at 4.8 s. Target for #10/#23: v0->v2 ~ +5.6%, v2->v3 ~ +7%, v3->v5 ~ +1.3..2.5%, v5 level ~34-35.
"""
import argparse, concurrent.futures as cf, os, random, re, subprocess, csv
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GEN, SC = os.path.join(R, 'calib', 'gen_param.py'), os.path.join(R, 'local_scorer')
SPACE = dict(edges=[0, 0, 0.5, 2, 5], span=[0, 25, 100], win=[0.05, 0.15, 0.5, 1.0, 1.0],
             hnoise=[0.1, 0.5, 2, 99], bmode=[0, 1], chain=[0, 0, 8, 20, 50], anti=[1, -1, 0], chainfrac=[0.3, 1],
             otail=[0, 1.2, 2], pinlog=[0, 1], omu=[5, 6.5, 8], omax=[3000, 50000], pin=[200, 10000],
             pout=[200, 10000], L0=[2000, 200000], rcorr=[0, 0, 0.5, 0.9], rmax=[0.2, 1, 1], gexp=[1, 3, 8, 16, 30],
             gscale=[0.3, 1, 1], clus=[0, 0.5, 0.9], ncl=[4, 8, 20, 50], smooth=[0, 0.5, 0.9], plant=[0, 0.5, 0.9])
def sample(rng):
    c = {k: rng.choice(v) for k, v in SPACE.items()}
    c['slack'] = round(1.03 * (2.5 / 1.03) ** rng.random(), 3)
    return ' '.join(f'{k}={v}' for k, v in c.items())
def run(binp, inst, out, tl, seed=1):
    e = dict(os.environ, ROUTE_TL=str(tl), ROUTE_RNG=str(seed))
    with open(inst) as fi, open(out, 'w') as fo: subprocess.run([binp], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=e)
    t = subprocess.run([SC, inst, out], capture_output=True, text=True).stdout
    m = re.search(r'points: ([0-9.]+)', t)
    return float(m.group(1)) if m and 'valid: yes' in t else 0.0
def job(a, label, knobs, rep):
    inst = os.path.join(a.work, f'{label}_r{rep}.in')
    if not os.path.exists(inst):
        subprocess.run(['python3', '-I', GEN, inst, str(a.n), str(1000 + rep)] + knobs.split(), check=True, stderr=subprocess.DEVNULL)
    o = lambda t: os.path.join(a.work, f'{label}_r{rep}.{t}.out')
    b = lambda v: os.path.join(a.bin, v)
    v0, v2 = run(b('v0'), inst, o('v0'), 0.65), run(b('v2'), inst, o('v2'), 0.65)
    v3, v5 = run(b('v3'), inst, o('v3'), 0.72), run(b('v5s'), inst, o('v5'), 1.2)
    x4 = run(b('v5s'), inst, o('x4'), 4.8) if a.x4 else 0.0
    g = lambda x, y: (y / x - 1) * 100 if x else 0.0
    return [label, rep, a.n, ' '.join(knobs.split()), *(f'{x:.4f}' for x in (v0, v2, v3, v5, x4)),
            f'{g(v0, v2):.3f}', f'{g(v2, v3):.3f}', f'{g(v3, v5):.3f}', f'{g(v0, v5):.3f}', f'{g(v5, x4) if a.x4 else 0:.3f}']
if __name__ == '__main__':
    ap = argparse.ArgumentParser(); ap.add_argument('out'); ap.add_argument('work'); ap.add_argument('bin')
    ap.add_argument('--random', type=int, default=0); ap.add_argument('--seed', type=int, default=1); ap.add_argument('--configs')
    ap.add_argument('--n', type=int, default=500); ap.add_argument('--reps', type=int, default=1); ap.add_argument('--x4', action='store_true')
    ap.add_argument('--workers', type=int, default=5); a = ap.parse_args(); os.makedirs(a.work, exist_ok=True)
    if a.configs:
        cfgs = [(l.split(None, 1) + [''])[:2] for l in open(a.configs) if l.strip() and not l.startswith('#')]
    else:
        rng = random.Random(a.seed); cfgs = [(f'fp{a.seed}_{i:03d}', sample(rng)) for i in range(a.random)]
    with cf.ThreadPoolExecutor(a.workers) as ex, open(a.out, 'w', newline='') as f:
        w = csv.writer(f); w.writerow(['label', 'rep', 'N', 'knobs', 'v0', 'v2', 'v3', 'v5', 'v5_x4', 'g_v0_v2', 'g_v2_v3', 'g_v3_v5', 'g_v0_v5', 'g_x4'])
        for row in ex.map(lambda c: job(a, c[0], c[1].strip(), c[2]), [(l, k, r) for l, k in cfgs for r in range(a.reps)]):
            w.writerow(row); f.flush()
    print('done')
