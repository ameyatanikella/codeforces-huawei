import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# Test TWO genuine non-Metropolis search dynamics on top of v38's exact calibrated move set & adaptive WindowPenalty:
#  TABU_MODE=1: Deterministic Threshold Accepting (TA: replace random exponential draw `coin` with deterministic threshold `TA_M / invT`, ZERO random uphill acceptance spikes!)
#  TABU_MODE=2: Edge-Tabu Search + Aspiration (forbid re-creating an edge broken within the last TABU_TEN iters unless it improves BEST_F or beats aspiration!)
#  TABU_MODE=3: Both TA + Edge-Tabu!

tabu_decls = """
static int TABU_MODE = 0;
static double TA_M = 0.85;
static int TABU_TEN = 32;
static int tabuEdge[505][505];
static int tabuStep = 0;

static inline bool isTabuMove(const State& s, const Move& m) {
 if (m.type == 0) {
  int a = m.a, b = m.b, c = m.c;
  int pA = s.at(a - 1), atA = s.p[a], preB = s.p[b - 1], atB = s.p[b], atC = s.p[c], nxtC = s.at(c + 1);
  if (pA >= 0 && tabuEdge[pA][atB] > tabuStep) return true;
  if (tabuEdge[atC][atA] > tabuStep) return true;
  if (nxtC >= 0 && tabuEdge[preB][nxtC] > tabuStep) return true;
  return false;
 }
 return false;
}
static inline void markTabuBroken(const State& s, const Move& m) {
 if (m.type == 0) {
  int a = m.a, b = m.b, c = m.c;
  int pA = s.at(a - 1), atA = s.p[a], preB = s.p[b - 1], atB = s.p[b], atC = s.p[c], nxtC = s.at(c + 1);
  int expT = tabuStep + TABU_TEN;
  if (pA >= 0) tabuEdge[pA][atA] = expT;
  tabuEdge[preB][atB] = expT;
  if (nxtC >= 0) tabuEdge[atC][nxtC] = expT;
 }
}
"""
assert "static void offerBest(" in src
src = src.replace("static void offerBest(", tabu_decls + "\nstatic void offerBest(", 1)

init_t = """const double TL=atof(envs("ROUTE_TL","4.75"));
 TABU_MODE = atoi(envs("TABU_MODE", "0"));
 TA_M      = atof(envs("TA_M", "0.85"));
 TABU_TEN  = atoi(envs("TABU_TEN", "32"));
"""
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_t, 1)

# Reset tabu table at anneal start
src = src.replace(" double nextMerge=.625;", " double nextMerge=.625;\n memset(tabuEdge, 0, sizeof(tabuEdge)); tabuStep = 0;", 1)

# Replace coin computation + add tabu check/mark inside anneal's soft branch!
old_coin = "   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;"
new_coin = "   double coin=(TABU_MODE&1)?(TA_M/invT):(carry>=0?carry:coins[rng.next()&4095]/invT);"
assert old_coin in src
src = src.replace(old_coin, new_coin, 1)

old_turn = "   if(!m.type)turn(s,win,m,diff);else{applyMove(s,m);win.update(s,m,diff);}"
new_turn = """   if((TABU_MODE&2) && d <= 0 && isTabuMove(s, m)) continue;
   if(TABU_MODE&2){ ++tabuStep; markTabuBroken(s, m); }
   if(!m.type)turn(s,win,m,diff);else{applyMove(s,m);win.update(s,m,diff);}"""
assert old_turn in src
src = src.replace(old_turn, new_turn, 1)

open("research/experiments/v39_fresh/solver_tabu.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_tabu.cpp", "-o", "research/experiments/v39_fresh/solver_tabu"])
print("Compiled solver_tabu OK!")

# Paired interleaved test on p03/p10/p23 (36 runs each at TL=2.0)!
import concurrent.futures, statistics, glob
cases = sorted([os.path.basename(p)[:-3] for p in glob.glob("bin/cf_local/cases/s1217a/p*.in")
                if os.path.basename(p).startswith(("p03_", "p10_", "p23_"))])
seeds = [1, 2, 3]
arms = [
    ("v38_orig", "bin/v38_original", {}),
    ("ta_085",   "research/experiments/v39_fresh/solver_tabu", {"TABU_MODE":"1", "TA_M":"0.85"}),
    ("tabu_16",  "research/experiments/v39_fresh/solver_tabu", {"TABU_MODE":"2", "TABU_TEN":"16"}),
    ("tabu_64",  "research/experiments/v39_fresh/solver_tabu", {"TABU_MODE":"2", "TABU_TEN":"64"}),
]
jobs = [(c, sd, name, binp, env_e) for c in cases for sd in seeds for (name, binp, env_e) in arms]
def run_one(args):
    c, sd, name, binp, env_e = args
    inp = f"bin/cf_local/cases/s1217a/{c}.in"
    env = os.environ.copy(); env["ROUTE_TL"] = "2.0"; env["ROUTE_RNG"] = str(sd); env.update(env_e)
    out = subprocess.check_output([binp], stdin=open(inp), env=env, text=True)
    tmp = f"/tmp/tb_{name}_{c}_{sd}.out"
    open(tmp, "w").write(out)
    sc = subprocess.check_output(["bin/scorer", inp, tmp], text=True)
    ok = "valid: yes" in sc
    pts = float([l for l in sc.splitlines() if l.startswith("points:")][0].split()[1])
    return (name, c, sd, ok, pts)

res = {}
with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:
    for r in ex.map(run_one, jobs): res[(r[0], r[1], r[2])] = (r[3], r[4])

print(f"{'arm':10s} | {'mean/case':>9s} {'d_vs_v38':>9s} {'SE':>7s} | {'p03':>7s} {'p10':>7s} {'p23':>7s}")
base_vals = {(c, sd): res[("v38_orig", c, sd)][1] for c in cases for sd in seeds}
for name, _, _ in arms:
    diffs = []; byp = {"p03":[], "p10":[], "p23":[]}; vals = 0
    for c in cases:
        for sd in seeds:
            ok, pts = res[(name, c, sd)]
            vals += pts; d = pts - base_vals[(c, sd)]
            diffs.append(d); byp[c[:3]].append(d)
    se = (statistics.pstdev(diffs)/len(diffs)**0.5) if name != "v38_orig" else 0.0
    print(f"{name:10s} | {vals/len(diffs):9.4f} {statistics.mean(diffs):+9.4f} {se:7.4f} | "
          f"{statistics.mean(byp['p03']):+7.3f} {statistics.mean(byp['p10']):+7.3f} {statistics.mean(byp['p23']):+7.3f}")
