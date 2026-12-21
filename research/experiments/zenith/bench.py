import csv, os, sys, random, math, subprocess, time, resource, statistics as st
from pathlib import Path
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

BASE = Path('bin/zenith/runs')
SCORE = 'bin/zenith/scorer'

def score_decomp(p0, c0, b0, g0, r0, p1, c1, b1, g1, r1):
    # Exact log-mean component decomposition of p1 - p0
    if p0 <= 0 or p1 <= 0:
        return 0.0, 0.0, 0.0
    dF = math.log(p1 / p0)
    w = (p1 - p0) / dF if abs(dF) > 1e-12 else p0
    dC = -(c1 - c0) / b0
    dE = -0.002 * (r1 - r0)
    dG = dF - dC - dE
    return w * dG, w * dC, w * dE

def read_scores(tag):
    rows = defaultdict(dict)
    with (BASE / tag / 'scores.csv').open() as f:
        for r in csv.DictReader(f):
            rows[r['arm']][r['case']] = (
                float(r['points']), int(r['cost']), int(r['budget']),
                float(r['gain']), float(r['risk']), float(r['wall'])
            )
    return rows

def summarize(tag, ref='summit', detail=False):
    a = read_scores(tag)
    if ref not in a:
        ref = next(iter(a))
    print(f"\n=== {tag} (ref={ref}) ===")
    print(f"{'arm':14s} {'n':>3s} {'per25':>8s} {'d_ref':>8s} {'SE':>6s} {'W/L/T':>11s} {'dG':>6s} {'dC':>6s} {'dE':>6s} {'worstP':>12s} {'wall':>5s}")
    for k in sorted(a.keys()):
        m = a[k]
        common = sorted(set(m) & set(a[ref]))
        if not common: continue
        per25 = st.mean(m[c][0] for c in common) * 25
        avg_w = st.mean(m[c][5] for c in common)
        if k == ref:
            print(f"{k:14s} {len(common):3d} {per25:8.4f} {'+0.0000':>8s} {'':>6s} {'':>11s} {'':>6s} {'':>6s} {'':>6s} {'':>12s} {avg_w:5.2f}")
            continue
        ds = [m[c][0] - a[ref][c][0] for c in common]
        mu = st.mean(ds) * 25
        se = (st.stdev(ds) / len(ds)**0.5) * 25 if len(ds) > 1 else 0.0
        w = sum(v > 1e-7 for v in ds)
        l = sum(v < -1e-7 for v in ds)
        t = len(ds) - w - l
        dg = dc = de = 0.0
        by_p = defaultdict(list)
        for c in common:
            p0, c0, b0, g0, r0, _ = a[ref][c]
            p1, c1, b1, g1, r1, _ = m[c]
            x, y, z = score_decomp(p0, c0, b0, g0, r0, p1, c1, b1, g1, r1)
            dg += x; dc += y; de += z
            by_p[c[:3]].append(p1 - p0)
        scale = 25.0 / len(common)
        wp = min(((st.mean(vs), p) for p, vs in by_p.items()), key=lambda x: x[0])
        print(f"{k:14s} {len(common):3d} {per25:8.4f} {mu:+8.4f} {se:6.4f} {w:3d}/{l:3d}/{t:3d} {dg*scale:+6.3f} {dc*scale:+6.3f} {de*scale:+6.3f} {wp[1]}:{wp[0]:+6.3f} {avg_w:5.2f}")
        if detail:
            print("  prof:", ' '.join(f"{p}:{st.mean(by_p[p]):+.3f}" for p in sorted(by_p)))

def main():
    if sys.argv[1] == 'show':
        summarize(sys.argv[2], ref=sys.argv[3] if len(sys.argv) > 3 else 'summit', detail=True)
        return
    tag, folder, sibs, tl, *specs = sys.argv[1:]
    dest = BASE / tag
    dest.mkdir(parents=True, exist_ok=True)
    cpu_mode = os.getenv('CPU_MODE', '1') != '0'
    suf = '_cpu' if cpu_mode else '_w'
    arms = {
        'summit': f'bin/zenith/summit{suf}',
        'v38': f'bin/zenith/v38{suf}',
        'v36d': f'bin/zenith/v36d{suf}',
    }
    if os.getenv('NO_CONTROLS'):
        arms = {'summit': f'bin/zenith/summit{suf}'}
    for sp in specs:
        k, _, val = sp.partition(':')
        arms[k] = val or f'bin/zenith/{k}'
    cdir = Path(folder if '/' in folder else f'bin/cf_local/cases/{folder}')
    cases = sorted(cdir.glob('p*.in'))
    cases = [f for f in cases if int(f.name[5:7]) < int(sibs)]
    if os.getenv('ONLY'):
        allow = set(map(int, os.getenv('ONLY').split(',')))
        cases = [f for f in cases if int(f.name[1:3]) in allow]
    assert cases, "No cases matched"

    rng = random.Random(20261218)
    rng.shuffle(cases)
    jobs = []
    for f in cases:
        order = list(arms.keys())
        rng.shuffle(order)
        for k in order:
            jobs.append((f, k))

    workers = int(os.getenv('WORKERS', '4'))
    seed = os.getenv('SEED', '12345')

    def run_one(item):
        f, k = item
        exe, *cfg = arms[k].split(',')
        env = dict(os.environ, ROUTE_RNG=seed, ROUTE_TL=tl)
        for kv in cfg:
            ek, ev = kv.split('=', 1)
            env[ek] = ev
        if tl == 'release':
            env.pop('ROUTE_TL', None)
        outp = dest / f'{f.stem}_{k}.out'
        logp = dest / f'{f.stem}_{k}.log'
        t0 = time.monotonic()
        with f.open() as inp, outp.open('w') as out, logp.open('w') as log:
            subprocess.run([exe], stdin=inp, stdout=out, stderr=log, check=True, timeout=30, env=env)
        wall = time.monotonic() - t0
        sc = subprocess.check_output([SCORE, str(f), str(outp)], text=True).splitlines()
        assert sc[0] == 'valid: yes', f"INVALID {k} on {f.name}: {sc}"
        cost, bud = int(sc[1].split()[1]), int(sc[1].split()[-1])
        gain = float(sc[2].split()[1])
        risk = float(sc[3].split()[1])
        pts = float(sc[-1].split()[-1])
        return f.stem, k, pts, cost, bud, gain, risk, round(wall, 3)

    with (dest / 'scores.csv').open('w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['case', 'arm', 'points', 'cost', 'budget', 'gain', 'risk', 'wall'])
        with ThreadPoolExecutor(max_workers=workers) as ex:
            for i, r in enumerate(ex.map(run_one, jobs)):
                w.writerow(r)
                f.flush()
                if (i + 1) % (10 * len(arms)) == 0:
                    print(f"progress {i+1}/{len(jobs)}", flush=True)
    summarize(tag, ref='summit', detail=True)
    if 'v38' in arms:
        summarize(tag, ref='v38', detail=False)

if __name__ == '__main__':
    main()
