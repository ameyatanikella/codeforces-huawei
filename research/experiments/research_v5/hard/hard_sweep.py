#!/usr/bin/env python3
"""Search calib/gen_param.py settings for judge-like hard instances.

usage: hard_sweep.py OUT.csv WORKDIR BINDIR (--random K --seed S | --configs FILE) [--n 500] [--reps 1] [--workers 5]
BINDIR holds v0 and v4 binaries. Per instance: v0 at TL 0.65 (its judge-equivalent), v4 at TL 0.72
with seeds 1 and 2, v4 at TL 2.88 (4x). Columns: score level, v0->v4 gain, 4x gain, seed spread,
identical routes. A FILE has one config per line: 'label key=value ...'.
"""
import argparse, concurrent.futures as cf, os, random, re, subprocess, csv, filecmp
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GEN, SC = os.path.join(R, 'calib', 'gen_param.py'), os.path.join(R, 'local_scorer')
SPACE = dict(slack=None, edges=[0, 0.5, 2, 5, 10], span=[0, 25, 100], win=[0.02, 0.05, 0.15, 0.5, 1.0],
             hnoise=[0.1, 0.5, 2, 99], bmode=[0, 1], chain=[0, 0, 3, 8], anti=[1, -1], chainfrac=[0.3, 1],
             otail=[0, 0, 1.2, 2], pinlog=[0, 1], omu=[5, 6.5, 8], omax=[3000, 50000], pin=[200, 10000],
             pout=[200, 10000], L0=[2000, 200000], rcorr=[0, 0.5, 0.9], gexp=[1, 3, 8], clus=[0, 0, 0.5],
             smooth=[0, 0, 0.5], plant=[0, 0, 0.5])
def sample(rng):
    c = {k: rng.choice(v) for k, v in SPACE.items() if v}
    c['slack'] = round(1.02 * (1.5 / 1.02) ** rng.random(), 3)
    return ' '.join(f'{k}={v}' for k, v in c.items())
def run(binp, inst, out, tl, seed):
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
    v0 = run(os.path.join(a.bin, 'v0'), inst, o('v0'), 0.65, 1)
    s1 = run(os.path.join(a.bin, 'v4'), inst, o('s1'), 0.72, 1)
    s2 = run(os.path.join(a.bin, 'v4'), inst, o('s2'), 0.72, 2)
    x4 = run(os.path.join(a.bin, 'v4'), inst, o('x4'), 2.88, 1)
    m = (s1 + s2) / 2
    return [label, rep, a.n, knobs, f'{v0:.4f}', f'{s1:.4f}', f'{s2:.4f}', f'{x4:.4f}',
            f'{(m / v0 - 1) * 100 if v0 else 0:.3f}', f'{(x4 / m - 1) * 100 if m else 0:.3f}',
            f'{abs(s1 - s2) / m * 100 if m else 0:.3f}', int(filecmp.cmp(o('s1'), o('s2'), shallow=False))]
if __name__ == '__main__':
    ap = argparse.ArgumentParser(); ap.add_argument('out'); ap.add_argument('work'); ap.add_argument('bin')
    ap.add_argument('--random', type=int, default=0); ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--configs'); ap.add_argument('--n', type=int, default=500); ap.add_argument('--reps', type=int, default=1)
    ap.add_argument('--workers', type=int, default=5); a = ap.parse_args()
    os.makedirs(a.work, exist_ok=True)
    if a.configs:
        cfgs = [l.split(None, 1) for l in open(a.configs) if l.strip() and not l.startswith('#')]
        cfgs = [(c[0], c[1] if len(c) > 1 else '') for c in cfgs]
    else:
        rng = random.Random(a.seed); cfgs = [(f'r{a.seed}_{i:03d}', sample(rng)) for i in range(a.random)]
    with cf.ThreadPoolExecutor(a.workers) as ex, open(a.out, 'w', newline='') as f:
        w = csv.writer(f); w.writerow(['label', 'rep', 'N', 'knobs', 'v0', 'v4_s1', 'v4_s2', 'v4_x4', 'gain_v0_v4_pct', 'gain_4x_pct', 'seed_spread_pct', 'same_route'])
        for row in ex.map(lambda c: job(a, c[0], c[1], c[2]), [(l, k, r) for l, k in cfgs for r in range(a.reps)]):
            w.writerow(row); f.flush()
    print('done', len(cfgs) * a.reps)
