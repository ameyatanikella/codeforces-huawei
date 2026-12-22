import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")
src = "#include <fstream>\n" + src

# Add CUR_T0S, CUR_IPS, CUR_FAC knobs to anneal so cold education DOES NOT MELT the hybrid basin!
src = src.replace("static void offerBest(", "static double CUR_T0S=1.0, CUR_IPS=1.0, CUR_FAC=1.0, CUR_TES=1.0;\nstatic void offerBest(", 1)
assert "double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);" in src
src = src.replace(
    "double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);",
    "double T0=adapt?scale*(mainPass?0.38*CUR_T0S:0.135):heat*estimateT0(s,rng,1);", 1
)
assert "double Tend=adapt?scale*0.055:T0*1e-4;" in src
src = src.replace(
    "double Tend=adapt?scale*0.055:T0*1e-4;",
    "double Tend=adapt?scale*0.055*CUR_TES:T0*1e-4;", 1
)
assert "if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);" in src
src = src.replace(
    "if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);",
    "if(mainPass)price=1.0+initprice*CUR_IPS*extra*max(0.0,1.0-frac/pEnd);", 1
)
assert "double target=factor*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,frac*(1+curve*(1-frac))*cooldown);" in src
src = src.replace(
    "double target=factor*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,frac*(1+curve*(1-frac))*cooldown);",
    "double target=factor*CUR_FAC*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,frac*(1+curve*(1-frac))*cooldown);", 1
)

pr_code = """
// Greedy Guided Path Relinking from A toward B!
// Preserves common edges, introduces missing B-edges/B-chains one feasible 3-opt move at a time,
// and returns the highest-scoring genuinely intermediate state(s) along the path!
static vector<vector<int>> pathRelink(const vector<int>& A, const vector<int>& Bp, RNG& rng, int maxSteps = 140) {
 State s; s.init(A);
 vector<int> nxtB(N, -1), preB(N, -1);
 for (int i = 0; i + 1 < N; ++i) { nxtB[Bp[i]] = Bp[i + 1]; preB[Bp[i + 1]] = Bp[i]; }
 vector<int> nxtA(N, -1);
 for (int i = 0; i + 1 < N; ++i) nxtA[A[i]] = A[i + 1];

 // Count edge overlap with A and B
 auto countOv = [&](const State& st, const vector<int>& nxtT) {
  int c = 0;
  for (int i = 0; i + 1 < N; ++i) if (nxtT[st.p[i]] == st.p[i + 1]) c++;
  return c;
 };
 int initOvB = countOv(s, nxtB);
 int diffTotal = (N - 1) - initOvB;
 if (diffTotal < 10) return {};

 // Track best states in 3 distance buckets (25%, 50%, 75% of the way from A to B!)
 double bestBucketF[3] = {-1e99, -1e99, -1e99};
 vector<int> bestBucketP[3];
 double bestOverallF = -1e99;
 vector<int> bestOverallP;
 int lastBucket = -1;

 for (int step = 0; step < maxSteps; ++step) {
  // Collect all missing B-edges (u -> v) where u is NOT followed by v in s
  vector<pair<int,int>> miss;
  for (int i = 0; i + 1 < N; ++i) {
   int u = Bp[i], v = Bp[i + 1];
   int pu = s.pos[u];
   if (pu + 1 >= N || s.p[pu + 1] != v) miss.push_back({u, v});
  }
  if ((int)miss.size() <= 4) break;

  // Evaluate moves that create a missing B-edge (u -> v), moving either:
  //  - B-chain starting at v to right after u (lengths 1..chainLenB(v))
  //  - B-chain ending at u to right before v (lengths 1..chainLenB_back(u))
  // Prefer moves that do NOT break existing B-edges!
  Move bestM; bool haveM = false;
  double bestScore = -1e99;
  int sampleLim = min((int)miss.size(), 64);
  for (int t = 0; t < sampleLim; ++t) {
   auto [u, v] = miss[(int)miss.size() <= 64 ? t : rng.range((int)miss.size())];
   int x = s.pos[u], y = s.pos[v];
   if (x == y || x + 1 == y) continue;

   // Compute maximal contiguous B-chain in s starting at y (already matching B!)
   int fwdB = 1;
   while (y + fwdB < N && nxtB[s.p[y + fwdB - 1]] == s.p[y + fwdB] && fwdB < 20) fwdB++;
   int bwdB = 1;
   while (x - bwdB >= 0 && nxtB[s.p[x - bwdB]] == s.p[x - bwdB + 1] && bwdB < 20) bwdB++;

   // Try moving block starting at y (len in {1, fwdB}) to right after x:
   int lensY[3] = {fwdB, 1, min(fwdB + 1, N - y)};
   int nly = (fwdB == 1) ? 1 : 2;
   for (int li = 0; li < nly; ++li) {
    int len = lensY[li];
    if (y + len > N) continue;
    Move m; m.type = 0;
    if (x < y) { m.a = x + 1; m.b = y; m.c = y + len - 1; }
    else { if (y + len > x + 1) continue; m.a = y; m.b = y + len; m.c = x; }
    if (m.a >= m.b || m.b > m.c) continue;
    deltaBlock(s, m);
    double d = deltaF(s, m, 1, 1.0);
    if (!isfinite(d)) continue;
    // Penalize breaking an existing B-edge
    int brokenB = 0;
    if (m.a > 0 && nxtB[s.p[m.a - 1]] == s.p[m.a]) brokenB++;
    if (nxtB[s.p[m.b - 1]] == s.p[m.b]) brokenB++;
    if (m.c + 1 < N && nxtB[s.p[m.c]] == s.p[m.c + 1]) brokenB++;
    double sc = d - 0.002 * brokenB;
    if (sc > bestScore && feasibleBlock(s, m)) {
     bestScore = sc; bestM = m; haveM = true;
    }
   }
   // Try moving block ending at x (len in {1, bwdB}) to right before y:
   int lensX[2] = {bwdB, 1};
   int nlx = (bwdB == 1) ? 1 : 2;
   for (int li = 0; li < nlx; ++li) {
    int len = lensX[li];
    if (x - len + 1 < 0) continue;
    Move m; m.type = 0;
    if (x < y) { m.a = x - len + 1; m.b = x + 1; m.c = y - 1; }
    else { if (x - len + 1 < y) continue; m.a = y; m.b = x - len + 1; m.c = x; }
    if (m.a >= m.b || m.b > m.c) continue;
    deltaBlock(s, m);
    double d = deltaF(s, m, 1, 1.0);
    if (!isfinite(d)) continue;
    int brokenB = 0;
    if (m.a > 0 && nxtB[s.p[m.a - 1]] == s.p[m.a]) brokenB++;
    if (nxtB[s.p[m.b - 1]] == s.p[m.b]) brokenB++;
    if (m.c + 1 < N && nxtB[s.p[m.c]] == s.p[m.c + 1]) brokenB++;
    double sc = d - 0.002 * brokenB;
    if (sc > bestScore && feasibleBlock(s, m)) {
     bestScore = sc; bestM = m; haveM = true;
    }
   }
  }
  if (!haveM) break;
  applyMove(s, bestM);
  int ovA = countOv(s, nxtA), ovB = countOv(s, nxtB);
  int distA = (N - 1) - ovA, distB = (N - 1) - ovB;
  if (distA >= max(15, diffTotal / 6) && distB >= max(15, diffTotal / 6)) {
   double f = s.F();
   double prog = double(ovB - initOvB) / max(1, diffTotal);
   int bkt = prog < 0.38 ? 0 : (prog < 0.65 ? 1 : 2);
   if (f > bestBucketF[bkt]) { bestBucketF[bkt] = f; bestBucketP[bkt] = s.p; }
   if (f > bestOverallF) { bestOverallF = f; bestOverallP = s.p; }
  }
 }
 vector<vector<int>> out;
 for (int b = 0; b < 3; ++b) if (!bestBucketP[b].empty()) out.push_back(bestBucketP[b]);
 return out;
}
"""
assert "int main(){" in src
src = src.replace("int main(){", pr_code + "\nint main(){", 1)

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
  fprintf(stderr, "Parents: A=%.4f B=%.4f max=%.4f\\n", ptsA, ptsB, maxP);
  auto mids1 = pathRelink(A, Bp, rng);
  auto mids2 = pathRelink(Bp, A, rng);
  vector<vector<int>> mids;
  for (auto& x : mids1) mids.push_back(x);
  for (auto& x : mids2) mids.push_back(x);
  double eduSec = atof(envs("EDU_SEC", "0.30"));
  double bestChildPts = 0;
  for (int t = 0; t < (int)mids.size(); ++t) {
   State sc; sc.init(mids[t]);
   double rawPts = 100.0 * exp(sc.F()) / U;
   int ovA = 0, ovB = 0;
   for (int i = 0; i + 1 < N; ++i) {
    int u = sc.p[i], v = sc.p[i + 1];
    if (sA.pos[u] + 1 < N && A[sA.pos[u] + 1] == v) ovA++;
    if (sB.pos[u] + 1 < N && Bp[sB.pos[u] + 1] == v) ovB++;
   }
   BEST = sc; BEST_F = sc.F();
   flow = Flow{};
   net.n = 0; net.next = net.start;
   CUR_T0S = atof(envs("EDU_T0S", "0.28"));
   CUR_TES = atof(envs("EDU_TES", "0.50"));
   CUR_IPS = atof(envs("EDU_IPS", "0.00"));
   CUR_FAC = atof(envs("EDU_FAC", "0.35"));
   anneal(sc, rng, elapsed() + eduSec, 0.7);
   State fin = BEST;
   polish(fin, elapsed() + 0.015);
   double fPts = 100.0 * exp(fin.F()) / U;
   bestChildPts = max(bestChildPts, fPts);
   fprintf(stderr, "  PR mid %d: raw=%.4f (ovA=%d ovB=%d) -> edu=%.4f (dMax=%+.4f)\\n",
           t, rawPts, ovA, ovB, fPts, fPts - maxP);
  }
  fprintf(stderr, "BEST PR CHILD: %.4f (dMax=%+.4f)\\n", bestChildPts, bestChildPts - maxP);
  return 0;
 }
"""
assert "   double cutoff=.82;" in src
src = src.replace("   double cutoff=.82;", poc_hook + "\n   double cutoff=.82;", 1)

open("research/experiments/v39_fresh/solver_pr_poc.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_pr_poc.cpp", "-o", "research/experiments/v39_fresh/solver_pr_poc"])
print("Compiled solver_pr_poc OK!")
