import csv, math, os, resource, statistics as st, subprocess, time
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

SCORE = 'bin/zenith/scorer'
PROFS = ['p06', 'p10', 'p05', 'p14', 'p03', 'p23']
ARMS = ['w7_summit', 'w7_v38', 'w7_saw3', 'w7_kick3', 'w7_tcrit', 'w7_hung', 'w7_sym2opt', 'w7_deepch']

def score_decomp(p0, c0, b0, g0, r0, p1, c1, b1, g1, r1):
    if p0 <= 0 or p1 <= 0: return 0.0, 0.0, 0.0
    dF = math.log(p1 / p0)
    w = (p1 - p0) / dF if abs(dF) > 1e-12 else p0
    dC = -(c1 - c0) / b0
    dE = -0.002 * (r1 - r0)
    dG = dF - dC - dE
    return w * dG, w * dC, w * dE

# Step 1: Speed-calibrate each arm on 4 cases using pure user CPU time via /usr/bin/time -p
cal_cases = [next(Path('bin/cf_local/cases/s1217a').glob(f'{p}_s00_*.in')) for p in ['p06', 'p10', 'p03', 'p23']]
print("=== Speed calibration at FAKE_STEP=1.5e-4 (TL=1.8) ===")
arm_cpu = {}
for a in ARMS:
    tot_u = 0.0
    for f in cal_cases:
        r = subprocess.run(
            ['/usr/bin/time', '-p', f'bin/zenith/{a}'],
            stdin=f.open(), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE,
            env=dict(os.environ, ROUTE_TL='1.8', FAKE_STEP='1.5e-4', ROUTE_RNG='12345'),
            text=True, check=True
        )
        for ln in r.stderr.splitlines():
            if ln.startswith('user '):
                tot_u += float(ln.split()[1])
    arm_cpu[a] = tot_u
ref_u = arm_cpu['w7_summit']
# Target BASE_STEP = 6e-5 (~1.5-1.8s P-core equivalent); scale each arm's FAKE_STEP by (arm_cpu / ref_u)
# so slower arms do proportionally fewer steps and faster arms do proportionally more steps!
BASE_STEP = 6.0e-5
arm_step = {a: BASE_STEP * (arm_cpu[a] / ref_u) for a in ARMS}
for a in ARMS:
    print(f"  {a:12s}: cal_user={arm_cpu[a]:.3f}s  rel={arm_cpu[a]/ref_u:.3f}x  FAKE_STEP={arm_step[a]:.3e}")

# Step 2: Run 6 high-headroom profiles x 4 siblings x 2 seeds = 48 paired runs per arm
cases = []
for p in PROFS:
    for s in range(4):
        cases.append(next(Path('bin/cf_local/cases/s1217a').glob(f'{p}_s{s:02d}_*.in')))
seeds = ['12345', '54321']

dest = Path('bin/zenith/runs/wave7_hi6')
dest.mkdir(parents=True, exist_ok=True)
jobs = [(f, sd, a) for f in cases for sd in seeds for a in ARMS]

def run1(item):
    f, sd, a = item
    outp = dest / f'{f.stem}_r{sd}_{a}.out'
    env = dict(os.environ, ROUTE_TL='1.8', FAKE_STEP=f'{arm_step[a]:.6e}', ROUTE_RNG=sd)
    t0 = time.monotonic()
    with f.open() as inp, outp.open('w') as out:
        subprocess.run([f'bin/zenith/{a}'], stdin=inp, stdout=out, stderr=subprocess.DEVNULL, check=True, timeout=45, env=env)
    wall = time.monotonic() - t0
    sc = subprocess.check_output([SCORE, str(f), str(outp)], text=True).splitlines()
    assert sc[0] == 'valid: yes', f"INVALID {a} on {f.name}: {sc}"
    cost, bud = int(sc[1].split()[1]), int(sc[1].split()[-1])
    gain = float(sc[2].split()[1]); risk = float(sc[3].split()[1]); pts = float(sc[-1].split()[-1])
    return f'{f.stem}_r{sd}', a, pts, cost, bud, gain, risk, round(wall, 3)

rows = defaultdict(dict)
with (dest / 'scores.csv').open('w', newline='') as f:
    w = csv.writer(f)
    w.writerow(['case', 'arm', 'points', 'cost', 'budget', 'gain', 'risk', 'wall'])
    with ThreadPoolExecutor(max_workers=4) as ex:
        for i, r in enumerate(ex.map(run1, jobs)):
            w.writerow(r); f.flush()
            rows[r[1]][r[0]] = r[2:]
            if (i + 1) % (8 * len(ARMS)) == 0:
                print(f"progress {i+1}/{len(jobs)}", flush=True)

ref = 'w7_summit'
print(f"\n=== WAVE 7 HIGH-HEADROOM 6-PROFILE SCREEN (n=48, speed-calibrated FAKE_STEP, ref={ref}) ===")
print(f"{'arm':12s} {'sum6':>8s} {'d_sum6':>8s} {'SE6':>6s} {'t':>5s} {'W/L/T':>10s} {'dG6':>6s} {'dC6':>6s} {'dE6':>6s} | " + ' '.join(f'{p:>7s}' for p in PROFS))
for a in ARMS:
    common = sorted(rows[a].keys())
    per6 = st.mean(rows[a][c][0] for c in common) * 6.0
    if a == ref:
        print(f"{a:12s} {per6:8.4f} {'+0.0000':>8s} {'':>6s} {'':>5s} {'':>10s} {'':>6s} {'':>6s} {'':>6s} |")
        continue
    ds = [rows[a][c][0] - rows[ref][c][0] for c in common]
    mu6 = st.mean(ds) * 6.0
    se6 = (st.stdev(ds) / len(ds)**0.5) * 6.0
    tval = mu6 / se6 if se6 > 1e-12 else 0.0
    w_ = sum(v > 1e-7 for v in ds); l_ = sum(v < -1e-7 for v in ds); t_ = len(ds) - w_ - l_
    dg = dc = de = 0.0
    by_p = defaultdict(list)
    for c in common:
        p0, c0, b0, g0, r0, _ = rows[ref][c]
        p1, c1, b1, g1, r1, _ = rows[a][c]
        x, y, z = score_decomp(p0, c0, b0, g0, r0, p1, c1, b1, g1, r1)
        dg += x; dc += y; de += z
        by_p[c[:3]].append(p1 - p0)
    sc6 = 6.0 / len(common)
    pstr = ' '.join(f"{st.mean(by_p[p]):+7.4f}" for p in PROFS)
    print(f"{a:12s} {per6:8.4f} {mu6:+8.4f} {se6:6.4f} {tval:+5.2f} {w_:3d}/{l_:2d}/{t_:2d} {dg*sc6:+6.3f} {dc*sc6:+6.3f} {de*sc6:+6.3f} | {pstr}")
