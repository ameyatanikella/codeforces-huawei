import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# Add HGS Crossover + Focused Warm Education right before main()
hgs_code = """
static int HGS_MODE = 0; // 0=off, 1=POC (load 2 parents from env P1,P2 and cross+educate), 2=full 2.0s HGS!
static vector<char> DISPUTED; // disputed nodes (different successor in A vs B)

// Precedence- & Window-Preserving Hybrid Crossover (PPX-Hybrid):
// Combines macro-structure & edges of parents A and B with zero deadlocks!
static vector<int> crossHybrid(const vector<int>& A, const vector<int>& Bp, RNG& rng, int cmode) {
 vector<int> posA(N), posB(N), nxtA(N, -1), nxtB(N, -1);
 for (int i = 0; i < N; ++i) {
  posA[A[i]] = i; posB[Bp[i]] = i;
  if (i + 1 < N) { nxtA[A[i]] = A[i + 1]; nxtB[Bp[i]] = Bp[i + 1]; }
 }
 double invQG = 1.0 / QG_EST;
 // Choose crossover style:
 // cmode 0: 1-point spatial blend (left from A, right from B, cut in [0.25N, 0.75N])
 // cmode 1: 2-point band (middle interval [l,r] from A, outside from B)
 // cmode 2: uniform edge-consensus + random position interpolation
 int cut = N / 4 + rng.range(max(1, N / 2));
 int bL = rng.range(max(1, N / 2)), bR = min(N, bL + N / 4 + rng.range(max(1, N / 3)));
 double wMix = 0.3 + 0.4 * rng.uni();
 bool flip = rng.range(2);
 vector<double> targetPos(N);
 for (int v = 0; v < N; ++v) {
  int pa = flip ? posB[v] : posA[v], pb = flip ? posA[v] : posB[v];
  if (cmode == 0) targetPos[v] = (pa < cut) ? pa : (0.15 * pa + 0.85 * pb);
  else if (cmode == 1) targetPos[v] = (pa >= bL && pa < bR) ? pa : (0.15 * pa + 0.85 * pb);
  else targetPos[v] = wMix * pa + (1.0 - wMix) * pb;
 }
 // Use listSchedule (guaranteed 100% valid wrt windows & precedence!)
 int step = 0;
 double unit = 0.001 + 38.0 * min(0.01, invQG);
 auto value = [&](int last, int v) {
  double s = (last < 0 ? 0.0 : (sv(last, v) * invQG - 0.002 * rv(last, v)));
  // Strong bonus for edges present in BOTH parents, medium bonus for preferred parent edge!
  bool inA = (last >= 0 && nxtA[last] == v);
  bool inB = (last >= 0 && nxtB[last] == v);
  double prefA = 0.5, prefB = 0.5;
  if (cmode == 0) { prefA = (step < cut) ? 0.9 : 0.1; prefB = 1.0 - prefA; }
  else if (cmode == 1) { prefA = (step >= bL && step < bR) ? 0.9 : 0.1; prefB = 1.0 - prefA; }
  else { prefA = wMix; prefB = 1.0 - wMix; }
  if (flip) swap(prefA, prefB);
  if (inA && inB) s += 4.5 * unit;
  else if (inA) s += (1.2 + 2.5 * prefA) * unit;
  else if (inB) s += (1.2 + 2.5 * prefB) * unit;
  // Pull toward hybrid target position
  double dpos = fabs(targetPos[v] - step) / (double)N;
  s -= 6.0 * unit * dpos;
  // Slight preference for lower Smith cost regret
  s += 0.02 * unit * rng.uni();
  return s;
 };
 auto picked = [&](int) { step++; };
 auto ord = listSchedule(value, picked);
 if (!validOrder(ord)) ord = repairToward(ord);
 return ord;
}
"""
src = src.replace("static void offerBest(", "static double CUR_T0S = 1.0, CUR_IPS = 1.0;\nstatic void offerBest(", 1)
src = src.replace("int main(){", hgs_code + "\nint main(){", 1)

# Wire CUR_T0S, CUR_IPS, CUR_FADE into anneal
assert "double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);" in src
src = src.replace(
    "double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);",
    "double T0=adapt?scale*(mainPass?0.38*CUR_T0S:0.135):heat*estimateT0(s,rng,1);", 1
)
assert "if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);" in src
src = src.replace(
    "if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);",
    "if(mainPass)price=1.0+initprice*CUR_IPS*extra*max(0.0,1.0-frac/pEnd);", 1
)

# Add POC mode right after `offerBest(cur);` before `anneal` in main
poc_hook = """
 if (getenv("HGS_P1") && getenv("HGS_P2")) {
  auto loadP = [&](const char* path) {
   ifstream fin(path); vector<int> p(N);
   for (int i = 0; i < N; ++i) { fin >> p[i]; p[i]--; }
   return p;
  };
  auto A = loadP(getenv("HGS_P1"));
  auto Bp = loadP(getenv("HGS_P2"));
  State sA, sB; sA.init(A); sB.init(Bp);
  double ptsA = 100.0 * exp(sA.F()) / U, ptsB = 100.0 * exp(sB.F()) / U;
  double maxP = max(ptsA, ptsB);
  // Also count edge overlap
  int ov = 0;
  for (int i = 0; i + 1 < N; ++i) {
   int u = A[i], v = A[i + 1];
   if (sB.pos[u] + 1 < N && Bp[sB.pos[u] + 1] == v) ov++;
  }
  fprintf(stderr, "Parents: A=%.4f B=%.4f max=%.4f ov=%d/%d (%.1f%%)\\n", ptsA, ptsB, maxP, ov, N-1, 100.0*ov/(N-1));
  double eduSec = atof(envs("EDU_SEC", "0.35"));
  int trials = atoi(envs("EDU_TRIALS", "6"));
  double bestChildPts = 0;
  for (int t = 0; t < trials; ++t) {
   auto ch = crossHybrid(A, Bp, rng, t % 3);
   if (!validOrder(ch)) continue;
   State sc; sc.init(ch);
   double rawPts = sc.cost <= B ? 100.0 * exp(sc.F()) / U : -1.0;
   // Check overlap of raw child with A and B
   int ovA = 0, ovB = 0;
   for (int i = 0; i + 1 < N; ++i) {
    int u = ch[i], v = ch[i + 1];
    if (sA.pos[u] + 1 < N && A[sA.pos[u] + 1] == v) ovA++;
    if (sB.pos[u] + 1 < N && Bp[sB.pos[u] + 1] == v) ovB++;
   }
   // Warm educate for eduSec!
   BEST = State{}; BEST_F = -1e99;
   if (sc.cost > B) budgetPhase(sc, rng, elapsed() + 0.08);
   offerBest(sc);
   flow = Flow{};
   net.n = 0; net.next = net.start;
   CUR_T0S = atof(envs("EDU_T0S", "0.50"));
   CUR_IPS = atof(envs("EDU_IPS", "0.20"));
   anneal(sc, rng, elapsed() + eduSec, 0.7);
   State fin = BEST.p.empty() ? sc : BEST;
   polish(fin, elapsed() + 0.015);
   double fPts = fin.cost <= B ? 100.0 * exp(fin.F()) / U : 0.0;
   bestChildPts = max(bestChildPts, fPts);
   fprintf(stderr, "  child %d (m=%d): raw=%.4f (ovA=%d ovB=%d) -> edu=%.4f (dMax=%+.4f)\\n",
           t, t % 3, rawPts, ovA, ovB, fPts, fPts - maxP);
  }
  fprintf(stderr, "BEST CHILD: %.4f (dMax=%+.4f)\\n", bestChildPts, bestChildPts - maxP);
  return 0;
 }
"""
src = "#include <fstream>\n" + src
assert "   double cutoff=.82;" in src
src = src.replace("   double cutoff=.82;", poc_hook + "\n   double cutoff=.82;", 1)

open("research/experiments/v39_fresh/solver_hgs_poc.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_hgs_poc.cpp", "-o", "research/experiments/v39_fresh/solver_hgs_poc"])
print("Compiled solver_hgs_poc OK!")
