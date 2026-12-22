import os, subprocess, concurrent.futures, statistics, math

# Instrument v38_original to print BEST_F (and current repaired F) at t = 0.15, 0.30, 0.50, 0.80, 1.20, 2.00!
src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")
hook = """
 static double HB_T[6] = {0.15, 0.30, 0.50, 0.80, 1.20, 1.60};
 static double HB_V[6] = {};
 static int HB_I = 0;
"""
src = src.replace("static void offerBest(", hook + "\nstatic void offerBest(", 1)
old_f = "   double frac=(t-start)*invDur;fraction=frac;"
new_f = """   double frac=(t-start)*invDur;fraction=frac;
   while(mainPass && HB_I < 6 && t >= HB_T[HB_I]) {
    double curPts = (!BEST.p.empty()) ? (100.0 * exp(BEST_F) / U) : 0.0;
    // Also estimate s's penalized F
    double sPts = (s.cost <= B) ? (100.0 * exp(s.F() - pressure * win.total) / U) : 0.0;
    HB_V[HB_I] = max(curPts, sPts);
    HB_I++;
   }"""
assert old_f in src
src = src.replace(old_f, new_f, 1)
src = src.replace(" return 0;\n}", ' fprintf(stderr, "HB:"); for(int i=0;i<6;i++) fprintf(stderr, " %.4f", HB_V[i]); fprintf(stderr, " | END: %.4f\\n", 100.0*exp(BEST_F)/U);\n return 0;\n}', 1)
open("research/experiments/v39_fresh/hb_corr.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "research/experiments/v39_fresh/hb_corr.cpp", "-o", "research/experiments/v39_fresh/hb_corr"])

def run_one(args):
    f, seed = args
    inp = f"bin/cf_local/cases/s1217a/{f}.in"
    p = subprocess.run(["research/experiments/v39_fresh/hb_corr"], stdin=open(inp),
                       env={"ROUTE_TL": "2.0", "ROUTE_RNG": str(seed)}, capture_output=True, text=True)
    line = [l for l in p.stderr.splitlines() if l.startswith("HB:")][0]
    parts = line.replace("HB:", "").replace("| END:", "").split()
    vals = [float(x) for x in parts]
    return (f, seed, vals)

cases = ["p03_s00_N497", "p10_s00_N497", "p23_s00_N497"]
seeds = [1001 + i*777 for i in range(12)]
jobs = [(f, s) for f in cases for s in seeds]
res = {f: [] for f in cases}
with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:
    for f, s, vals in ex.map(run_one, jobs):
        res[f].append(vals)

def corr(xs, ys):
    mx, my = statistics.mean(xs), statistics.mean(ys)
    num = sum((x-mx)*(y-my) for x,y in zip(xs, ys))
    den = math.sqrt(sum((x-mx)**2 for x in xs) * sum((y-my)**2 for y in ys))
    return num / den if den > 1e-12 else 0.0

ts = [0.15, 0.30, 0.50, 0.80, 1.20, 1.60]
for f in cases:
    rows = res[f]
    ends = [r[6] for r in rows]
    print(f"=== {f} (12 seeds: mean={statistics.mean(ends):.4f}, max={max(ends):.4f}, sd={statistics.stdev(ends):.4f}) ===")
    for i, t in enumerate(ts):
        xs = [r[i] for r in rows]
        r = corr(xs, ends)
        # Check average final score if we picked the top-1 seed at time t!
        best_i = max(range(len(rows)), key=lambda k: xs[k])
        print(f"  t={t:4.2f}s: corr={r:+.3f} | pick_top1_end={ends[best_i]:.4f} (vs mean {ends[best_i]-statistics.mean(ends):+.4f})")
