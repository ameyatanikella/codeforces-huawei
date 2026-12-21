#!/usr/bin/env python3
"""Fast paired screening harness for v39 development."""
import argparse, collections, concurrent.futures, glob, math, os, random, subprocess, sys, time

SCORER = 'bin/scorer'

def parse_qsum(inst):
    with open(inst) as f:
        toks = f.read().split()
    n = int(toks[0])
    return sum(float(toks[3 + 4*i]) for i in range(n))

def score_output(inst, outp):
    r = subprocess.run([SCORER, inst, outp], capture_output=True, text=True)
    d = {'valid': False, 'C': 0, 'B': 1, 'G': 0.0, 'E': 0.0, 'P': 0.0}
    for l in r.stdout.splitlines():
        if l.startswith('valid:'): d['valid'] = (l.split()[1] == 'yes')
        elif l.startswith('cost:'):
            parts = l.split(); d['C'], d['B'] = int(parts[1]), int(parts[3])
        elif l.startswith('gain:'): d['G'] = float(l.split()[1])
        elif l.startswith('risk:'): d['E'] = float(l.split()[1])
        elif l.startswith('points:'): d['P'] = float(l.split()[1])
    return d

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--tl', type=float, default=2.0)
    ap.add_argument('--workers', type=int, default=6)
    ap.add_argument('--seed', type=int, default=12345)
    ap.add_argument('--std', default='23')
    ap.add_argument('--dirs', nargs='+', default=['bin/cf_local/cases/v39_dev1', 'bin/cf_local/cases/v39_dev2'])
    ap.add_argument('--baseline', default='v38_original')
    ap.add_argument('arms', nargs='+', help='name=path_to_cpp pairs')
    args = ap.parse_args()

    outdir = 'research/experiments/v39_fresh/screen_tmp'
    os.makedirs(outdir, exist_ok=True)

    # Compile all arms first
    bins = {}
    for spec in args.arms:
        name, src = spec.split('=', 1)
        bp = os.path.join(outdir, f'bin_{name}')
        cmd = ['g++', '-O3', '-march=native', f'-std=c++{args.std}', '-Wall', src, '-o', bp]
        t0 = time.time()
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode != 0:
            print(f'COMPILE FAILED for {name} ({src}):\n{r.stderr}', file=sys.stderr)
            sys.exit(1)
        if r.stderr.strip():
            print(f'WARN {name}: {r.stderr.strip()[:200]}', file=sys.stderr)
        bins[name] = bp

    cases = []
    for d in args.dirs:
        cases.extend(sorted(glob.glob(os.path.join(d, '*.in'))))
    qsums = {c: parse_qsum(c) for c in cases}

    # Build jobs with randomized arm order per case
    rng = random.Random(42)
    jobs = []
    arm_names = list(bins.keys())
    for c in cases:
        order = arm_names[:]
        rng.shuffle(order)
        for name in order:
            jobs.append((c, name))

    def run_job(job):
        c, name = job
        cid = os.path.basename(os.path.dirname(c)) + '_' + os.path.basename(c)[:-3]
        outp = os.path.join(outdir, f'{cid}_{name}.out')
        env = dict(os.environ, ROUTE_TL=str(args.tl), ROUTE_RNG=str(args.seed))
        t0 = time.time()
        with open(c, 'rb') as fin, open(outp, 'wb') as fout:
            p = subprocess.run([bins[name]], stdin=fin, stdout=fout, stderr=subprocess.DEVNULL, env=env)
        wall = time.time() - t0
        sc = score_output(c, outp) if p.returncode == 0 else {'valid': False, 'C':0, 'B':1, 'G':0.0, 'E':0.0, 'P':0.0}
        sc['wall'] = wall
        return cid, c, name, sc

    res = collections.defaultdict(dict)
    case_path = {}
    t_start = time.time()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
        for cid, c, name, sc in ex.map(run_job, jobs):
            res[cid][name] = sc
            case_path[cid] = c
    elapsed = time.time() - t_start

    n = len(res)
    base = args.baseline
    print(f'Screen: n={n} cases, TL={args.tl}s, std=c++{args.std}, seed={args.seed}, wall={elapsed:.1f}s, base={base}')
    print(f'{"Arm":18s} | {"per25":9s} | {"d25":8s} | {"SE25":7s} | {"W/L/T":9s} | {"dQual":7s} | {"dCost":7s} | {"dRisk":7s} | {"fail":4s} | {"worst":8s} | {"best":8s}')
    print('-'*122)
    for name in arm_names:
        diffs, dqs, dcs, drs = [], [], [], []
        w_cnt = l_cnt = t_cnt = fails = 0
        tot = 0.0
        for cid in sorted(res):
            a = res[cid][base]
            b = res[cid][name]
            if not b['valid']: fails += 1
            tot += b['P']
            d = b['P'] - a['P']
            diffs.append(d)
            if d > 1e-9: w_cnt += 1
            elif d < -1e-9: l_cnt += 1
            else: t_cnt += 1
            if a['P'] > 0 and b['P'] > 0:
                Q = qsums[case_path[cid]]
                s0, s1 = a['P'], b['P']
                wt = (s1 - s0) / math.log(s1 / s0) if abs(s1 - s0) > 1e-12 else s0
                dqs.append(wt * math.log((Q + b['G']) / (Q + a['G'])))
                dcs.append(wt * (-(b['C'] - a['C']) / a['B']))
                drs.append(wt * (-0.002 * (b['E'] - a['E'])))
            else:
                dqs.append(0.0); dcs.append(0.0); drs.append(0.0)
        scale = 25.0 / n
        per25 = tot * scale
        mean_d = sum(diffs) / n
        var_d = sum((x - mean_d)**2 for x in diffs) / max(1, n - 1)
        se25 = 25.0 * math.sqrt(var_d / n)
        print(f'{name:18s} | {per25:9.5f} | {mean_d*25:+8.5f} | {se25:7.5f} | {w_cnt:2d}/{l_cnt:2d}/{t_cnt:2d}  | {sum(dqs)*scale:+7.4f} | {sum(dcs)*scale:+7.4f} | {sum(drs)*scale:+7.4f} | {fails:4d} | {min(diffs):+8.4f} | {max(diffs):+8.4f}')

if __name__ == '__main__':
    main()
