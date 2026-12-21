#!/usr/bin/env python3
import concurrent.futures, glob, math, os, random, re, subprocess, sys, time

SCORER = 'bin/scorer'

def get_suite(name):
    if name == 'dev':
        a = sorted(glob.glob('/tmp/v29_dev_gen/*.in'))[:20]
        b = sorted(glob.glob('research/tests/tests_fp/*.in'))[0::2]   # 12
        c = sorted(glob.glob('research/tests/tests_hard/*.in'))[0::2] # 12
        return a + b + c  # 44 cases
    elif name == 'dev_fast':
        a = sorted(glob.glob('/tmp/v29_dev_gen/*.in'))[0::2][:12]
        b = sorted(glob.glob('research/tests/tests_fp/*.in'))[0::4]   # 6
        c = sorted(glob.glob('research/tests/tests_hard/*.in'))[0::4] # 6
        return a + b + c  # 24 cases
    elif name == 'conf':
        a = sorted(glob.glob('/tmp/v29_conf_gen/*.in'))               # 40
        b = sorted(glob.glob('research/tests/tests_fp/*.in'))[1::2]   # 12
        c = sorted(glob.glob('research/tests/tests_hard/*.in'))[1::2] # 12
        return a + b + c  # 64 cases
    elif name == 'shh':
        return sorted(glob.glob('research/experiments/research_v20/bench_shadow_holdout/shh_*.in'))
    else:
        return sorted(glob.glob(name))

def fam_of(fn):
    bn = os.path.basename(fn)
    if bn.startswith('shh_'): return 'shh'
    if bn.startswith('f') and '_' in bn and bn[1] in 'abcd': return 'fp_' + bn[:2]
    if bn.startswith('h') and '_' in bn: return 'hard'
    return bn.split('_')[0]

def run_case(args):
    idx, fn, arms, tl, seed = args
    rng = random.Random((seed or 12345) * 10007 + idx)
    order = list(arms)
    rng.shuffle(order)
    out = {}
    for name, binpath in order:
        env = os.environ.copy()
        if tl is not None:
            env['ROUTE_TL'] = str(tl)
        else:
            env.pop('ROUTE_TL', None)
        if seed is not None:
            env['ROUTE_RNG'] = str(seed)
        else:
            env.pop('ROUTE_RNG', None)
        tmpf = f'/tmp/b29_{os.getpid()}_{idx}_{name}.out'
        t0 = time.perf_counter()
        with open(fn) as fin, open(tmpf, 'w') as fout:
            r = subprocess.run([binpath], stdin=fin, stdout=fout, stderr=subprocess.DEVNULL, env=env)
        wt = time.perf_counter() - t0
        if r.returncode != 0:
            out[name] = (0.0, 0, 1, 0.0, 0.0, False, wt)
        else:
            p = subprocess.run([SCORER, fn, tmpf], capture_output=True, text=True)
            s = p.stdout
            valid = 'valid: yes' in s
            pts = float(re.search(r'points:\s*([\d.]+)', s).group(1)) if valid else 0.0
            mc = re.search(r'cost:\s*(\d+)\s*/\s*(\d+)', s)
            mg = re.search(r'gain:\s*([\d.]+)', s)
            mr = re.search(r'risk:\s*([\d.]+)', s)
            c = int(mc.group(1)) if mc else 0
            b = int(mc.group(2)) if mc else 1
            g = float(mg.group(1)) if mg else 0.0
            rk = float(mr.group(1)) if mr else 0.0
            out[name] = (pts, c, b, g, rk, valid, wt)
        if os.path.exists(tmpf):
            os.remove(tmpf)
    return fn, out

def log_mean(s0, s1):
    if s0 <= 0 or s1 <= 0: return 0.0
    if abs(s1 - s0) < 1e-12: return s0
    return (s1 - s0) / math.log(s1 / s0)

def main():
    suite = sys.argv[1]
    tl_arg = sys.argv[2]
    tl = None if tl_arg == 'default' else float(tl_arg)
    seed_arg = sys.argv[3]
    seed = None if seed_arg == 'default' else int(seed_arg)
    workers = int(sys.argv[4])
    arms = [tuple(x.split('=')) for x in sys.argv[5:]]
    files = get_suite(suite)
    print(f'Suite={suite} (n={len(files)}), TL={tl_arg}, seed={seed_arg}, workers={workers}, arms={[a[0] for a in arms]}')
    tasks = [(i, fn, arms, tl, seed) for i, fn in enumerate(files)]
    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as ex:
        rows = list(ex.map(run_case, tasks))

    names = [a[0] for a in arms]
    base = names[0]
    for nm in names:
        valids = sum(1 for _, o in rows if o[nm][5])
        tot = sum(o[nm][0] for _, o in rows)
        maxw = max(o[nm][6] for _, o in rows)
        print(f'  {nm:<14}: valid={valids}/{len(rows)} mean={tot/len(rows):.6f} scaled25={25*tot/len(rows):.4f} max_wall={maxw:.3f}s')

    for cand in names[1:]:
        ds = []
        dg_pts = dc_pts = dr_pts = 0.0
        by_fam = {}
        w = l = t = 0
        worst = (1e9, '')
        best = (-1e9, '')
        for fn, o in rows:
            s0, c0, b0, g0, r0, v0, _ = o[base]
            s1, c1, b1, g1, r1, v1, _ = o[cand]
            d = s1 - s0
            ds.append(d)
            by_fam.setdefault(fam_of(fn), []).append(d)
            if d > 1e-9: w += 1
            elif d < -1e-9: l += 1
            else: t += 1
            if d < worst[0]: worst = (d, os.path.basename(fn))
            if d > best[0]: best = (d, os.path.basename(fn))
            if s0 > 0 and s1 > 0:
                wm = log_mean(s0, s1)
                dc = wm * (-(c1 - c0) / float(b0))
                dr = wm * (-0.002 * (r1 - r0))
                dg = d - dc - dr
                dc_pts += dc; dr_pts += dr; dg_pts += dg
        n = len(ds)
        mn = sum(ds) / n
        sd = math.sqrt(sum((x - mn)**2 for x in ds) / max(1, n - 1))
        d25 = 25 * mn
        se25 = 25 * sd / math.sqrt(n)
        tstat = d25 / se25 if se25 > 0 else 0.0
        sc = 25.0 / n
        print(f'\n=== {cand} vs {base} (n={n}) ===')
        print(f'  Delta/25 = {d25:+.4f} +/- {se25:.4f} (t={tstat:+.2f}) | W/L/T = {w}/{l}/{t}')
        print(f'  Components/25: Gain={dg_pts*sc:+.4f}, Cost={dc_pts*sc:+.4f}, Risk={dr_pts*sc:+.4f}')
        print(f'  Best={best[0]:+.4f} ({best[1]}), Worst={worst[0]:+.4f} ({worst[1]})')
        fam_str = '  By fam (d/25): ' + ', '.join(f'{k}:{25*sum(v)/len(v):+.3f}({len(v)})' for k, v in sorted(by_fam.items()))
        print(fam_str)

if __name__ == '__main__':
    main()
