#!/usr/bin/env python3
"""Build exact in-process Multilevel L=2/L=3 V-Cycle solver (solver_ml2.cpp) from solver_v38_original.cpp."""
import os, subprocess, sys

BASE = open("research/sources/former_names/solver_v38_original.cpp").read()

# 1. Make Flow, Survival, Trellis, and dead[][] cleanly resettable between coarse and fine levels!
code = BASE
assert "struct Survival{" in code
code = code.replace(
    "struct Survival{\n int seen=0,n[505],last[505];",
    "struct Survival{\n int seen=0,n[505],last[505];\n void reset(){seen=0;memset(n,0,sizeof(n));memset(last,0,sizeof(last));}",
    1
)
assert "struct Trellis{" in code
code = code.replace(
    " int n=0;\n int size=3840;\n double start=0.283,next=start;",
    " int n=0;\n int size=3840;\n double start=0.283,next=start;\n void reset(){n=0;next=start;}",
    1
)
assert "struct Flow{" in code
code = code.replace(
    " double turn=1.,nov=1.,response=1.,switched=-1.;",
    " double turn=1.,nov=1.,response=1.,switched=-1.;\n void reset(){memset(known,0,sizeof(known));memset(prev,0,sizeof(prev));memset(place,0,sizeof(place));periods=0;turn=1.;nov=1.;response=1.;switched=-1.;}",
    1
)

# 2. Add env knobs to anneal for warm-start refinement after coarse solve (passed via parameters!)
old_ann_sig = "static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){"
new_ann_sig = "static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0,double t0Scale=1.0,double ipScale=1.0){"
assert old_ann_sig in code
code = code.replace(old_ann_sig, new_ann_sig, 1)
code = code.replace(
    "const double factor=2.09,initprice=0.71,pEnd=0.747;",
    "const double factor=2.09; const double initprice=0.71*ipScale,pEnd=0.747;",
    1
)
code = code.replace(
    "double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);",
    "double T0=adapt?scale*(mainPass?0.38*t0Scale:0.135):heat*estimateT0(s,rng,1);",
    1
)
# Also reset dead[][] and Band static state isn't needed (Band resets in prepare/scan)
code = code.replace(
    " if(mainPass){\n  recent.count=recent.slot=0;",
    " if(mainPass){\n  memset(dead,0,sizeof(dead));\n  recent.count=recent.slot=0;",
    1
)
code = code.replace(
    "int x=lowP[u]=max(l,lo[u]),y=highP[u]=min(l+n,hi[u]);\n  ll base=*min_element(p+x,p+y+1);",
    "int x=lowP[u]=max(l,lo[u]),y=highP[u]=min(l+n,hi[u]);\n  if(x>y){lowP[u]=1;highP[u]=0;continue;}\n  ll base=*min_element(p+x,p+y+1);",
    1
)
# Note: static Pivot dual inside anneal has only config fields, no mutable state!

# 3. Add Multilevel exact contraction + coarse v38 solve right before main()
ml_block = r"""
struct SavedInstance {
 int N; ll L0, B;
 vector<double> Qv;
 vector<ll> O, PIN, POUT;
 vector<uint32_t> SR;
 vector<vector<int>> succ, pred;
 vector<int> lo, hi;
 double Qsum, U, INV_B;
 void save() {
  N=::N; L0=::L0; B=::B; Qv=::Qv; O=::O; PIN=::PIN; POUT=::POUT;
  SR=::SR; succ=::succ; pred=::pred; lo=::lo; hi=::hi;
  Qsum=::Qsum; U=::U; INV_B=::INV_B;
 }
 void restore() const {
  ::N=N; ::L0=L0; ::B=B; ::Qv=Qv; ::O=O; ::PIN=PIN; ::POUT=POUT;
  ::SR=SR; ::succ=succ; ::pred=pred; ::lo=lo; ::hi=hi;
  ::Qsum=Qsum; ::U=U; ::INV_B=INV_B;
 }
};

static void initDerivedInstance() {
 U = Qsum + 100.0 * (N - 1);
 INV_B = 1.0 / (double)B;
 propagateWindows();
 for (int i = 0; i < N; i++) data0[i] = {int(O[i]), int(PIN[i]), int16_t(lo[i]), int16_t(hi[i])};
 double maxRowS = 0;
 for (int a = 0; a < N; a++) {
  double m = 0;
  for (int b = 0; b < N; b++) m = max(m, sv(a, b));
  maxRowS += m;
 }
 QG_EST = max(1.0, Qsum + 0.7 * maxRowS);
 memset(res, 0, sizeof(res));
 memset(bid, 0, sizeof(bid));
 toll = .15;
 slotPrices();
 edgePrices(1.0 / QG_EST);
 makeCandidates();
}

// Build exact equal-length L=2 (or L=3) super-agent chains using tax, duals, Smith inversion cost,
// and exact contracted DAG acyclicity, then solve with v38's own full engine!
static vector<int> runMultilevelCoarse(RNG& rng, double coarseDeadline, int targetL, double taxW, double invW, int useBandC) {
 if (N < 120 || elapsed() >= coarseDeadline) return {};

 // Check average window width; skip narrow-window instances (e.g. p13, p22, p15)
 double avgW = 0;
 for (int i = 0; i < N; i++) avgW += (hi[i] - lo[i]);
 avgW /= N;
 if (avgW < 60.0) return {};

 const int origN = N;
 const double slope = 1.0 / QG_EST;

 // If N % targetL != 0, pick rem = N % targetL pinned tail vertices with hi==N-1 and no successors
 int rem = origN % targetL;
 vector<int> pinnedTail;
 vector<char> isPinned(origN, 0);
 if (rem > 0) {
  // Repeatedly peel sinks with hi[v] >= origN - 1 - (int)pinnedTail.size()
  for (int r = 0; r < rem; r++) {
   int slot = origN - 1 - r;
   int bestV = -1; double bestKey = -1e30;
   for (int v = 0; v < origN; v++) if (!isPinned[v] && hi[v] >= slot) {
    bool sink = true;
    for (int y : succ[v]) if (!isPinned[y]) { sink = false; break; }
    if (!sink) continue;
    // Prefer high O/P (wants to be at the end!)
    double key = (double)O[v] / max(1.0, (double)PIN[v]);
    if (key > bestKey) { bestKey = key; bestV = v; }
   }
   if (bestV < 0) return {}; // cannot cleanly pin tail
   isPinned[bestV] = 1;
   pinnedTail.push_back(bestV);
  }
  reverse(pinnedTail.begin(), pinnedTail.end());
 }

 // Transitive closure bitsets for contracted components (up to 8 x uint64_t)
 const int W = ANC_W;
 vector<vector<uint64_t>> cAnc(origN, vector<uint64_t>(W, 0));
 vector<vector<uint64_t>> cDesc(origN, vector<uint64_t>(W, 0));
 for (int u = 0; u < origN; u++) {
  for (int w = 0; w < W; w++) {
   cAnc[u][w] = ANC_BS[(size_t)u * W + w];
   cDesc[u][w] = DESC_BS[(size_t)u * W + w];
  }
 }

 // Collect candidate directed edges (u -> v) among non-pinned vertices
 struct CE { double sc; int u, v; };
 vector<CE> cands;
 cands.reserve(origN * 14);
 for (int u = 0; u < origN; u++) if (!isPinned[u]) {
  int lim = min(14, PREFN[u]);
  for (int t = 0; t < lim; t++) {
   int v = preferred[u][t];
   if (isPinned[v] || !canBeAdj(u, v)) continue;
   int loO = max(lo[u], lo[v] - 1), hiO = min(hi[u], hi[v] - 1);
   if (loO > hiO) continue;
   ll invC = max(0LL, O[u] * PIN[v] - O[v] * PIN[u]);
   double sc = sv(u, v) * slope - 0.002 * rv(u, v) - taxW * tax[u][v] - invW * (double)invC * INV_B - 0.45 * (res[u] + bid[v]);
   cands.push_back({sc, u, v});
  }
 }
 sort(cands.begin(), cands.end(), [](const CE& a, const CE& b) { return a.sc > b.sc; });

 vector<int> compOf(origN), compHead(origN), compTail(origN), compLen(origN, 1), compLo(origN), compHi(origN);
 vector<vector<int>> compMem(origN);
 for (int i = 0; i < origN; i++) {
  compOf[i] = compHead[i] = compTail[i] = i;
  compLo[i] = lo[i]; compHi[i] = hi[i];
  compMem[i] = {i};
 }

 auto tryMerge = [&](int u, int v, int maxL, bool strictWin) -> bool {
  int ca = compOf[u], cb = compOf[v];
  if (ca == cb || isPinned[u] || isPinned[v]) return false;
  if (compTail[ca] != u || compHead[cb] != v) return false;
  int nLen = compLen[ca] + compLen[cb];
  if (nLen > maxL) return false;
  int nLo = max(compLo[ca], compLo[cb] - compLen[ca]);
  int nHi = min(compHi[ca], compHi[cb] - compLen[ca]);
  // Check exact coarse slot feasibility: ceil(nLo/targetL) <= floor(nHi/targetL)
  int lc = (nLo + targetL - 1) / targetL;
  int hc = nHi / targetL;
  if (lc > hc) return false;
  if (strictWin && (hc - lc) < 8) return false;
  // Acyclicity: no x in cb is ancestor of ca, and no outside x lies in desc[ca] & anc[cb]
  for (int x : compMem[cb]) if ((cAnc[ca][x >> 6] >> (x & 63)) & 1ULL) return false;
  for (int w = 0; w < W; w++) {
   uint64_t inter = cDesc[ca][w] & cAnc[cb][w];
   if (inter) {
    for (int x : compMem[ca]) if ((x >> 6) == w) inter &= ~(1ULL << (x & 63));
    for (int x : compMem[cb]) if ((x >> 6) == w) inter &= ~(1ULL << (x & 63));
    if (inter) return false;
   }
  }
  // Commit merge
  compLo[ca] = nLo; compHi[ca] = nHi;
  compLen[ca] = nLen; compTail[ca] = compTail[cb];
  for (int x : compMem[cb]) { compOf[x] = ca; compMem[ca].push_back(x); }
  compMem[cb].clear();
  uint64_t nAnc[8] = {}, nDesc[8] = {}, selfM[8] = {};
  for (int w = 0; w < W; w++) {
   nAnc[w] = cAnc[ca][w] | cAnc[cb][w];
   nDesc[w] = cDesc[ca][w] | cDesc[cb][w];
  }
  for (int x : compMem[ca]) selfM[x >> 6] |= 1ULL << (x & 63);
  for (int w = 0; w < W; w++) { cAnc[ca][w] = nAnc[w]; cDesc[ca][w] = nDesc[w]; }
  for (int c = 0; c < origN; c++) {
   if (compMem[c].empty() || c == ca) continue;
   bool isA = false, isD = false;
   for (int x : compMem[c]) {
    if ((nAnc[x >> 6] >> (x & 63)) & 1ULL) isA = true;
    if ((nDesc[x >> 6] >> (x & 63)) & 1ULL) isD = true;
   }
   if (isA) for (int w = 0; w < W; w++) cDesc[c][w] |= nDesc[w] | selfM[w];
   if (isD) for (int w = 0; w < W; w++) cAnc[c][w] |= nAnc[w] | selfM[w];
  }
  return true;
 };

 // Pass 1: high-value candidate merges (build up to targetL)
 for (const auto& e : cands) tryMerge(e.u, e.v, targetL, true);

 // Pass 2: greedily pair any remaining shorter chains (respecting exact acyclicity & windows)
 // Sort short chains by window center + Smith ratio
 for (int pass = 0; pass < 2; pass++) {
  vector<int> shorts;
  for (int c = 0; c < origN; c++)
   if (!compMem[c].empty() && !isPinned[compHead[c]] && compLen[c] < targetL) shorts.push_back(c);
  sort(shorts.begin(), shorts.end(), [&](int a, int b) {
   int ma = compLo[a] + compHi[a], mb = compLo[b] + compHi[b];
   if (ma != mb) return ma < mb;
   return (double)O[compHead[a]] / max(1.0, (double)PIN[compHead[a]]) <
          (double)O[compHead[b]] / max(1.0, (double)PIN[compHead[b]]);
  });
  for (size_t i = 0; i < shorts.size(); i++) {
   int ca = shorts[i];
   if (compMem[ca].empty() || compLen[ca] >= targetL) continue;
   // Find best compatible partner cb among nearby shorts
   int bestB = -1; double bestSc = -1e30;
   int limJ = min((int)shorts.size(), (int)i + 32);
   for (int j = max(0, (int)i - 16); j < limJ; j++) {
    int cb = shorts[j];
    if (cb == ca || compMem[cb].empty() || compLen[ca] + compLen[cb] > targetL) continue;
    int u = compTail[ca], v = compHead[cb];
    int nLo = max(compLo[ca], compLo[cb] - compLen[ca]);
    int nHi = min(compHi[ca], compHi[cb] - compLen[ca]);
    if ((nLo + targetL - 1) / targetL > nHi / targetL) continue;
    ll invC = max(0LL, O[u] * PIN[v] - O[v] * PIN[u]);
    double sc = sv(u, v) * slope - 0.002 * rv(u, v) - taxW * tax[u][v] - invW * (double)invC * INV_B;
    if (sc > bestSc) { bestSc = sc; bestB = cb; }
   }
   if (bestB >= 0) tryMerge(compTail[ca], compHead[bestB], targetL, false);
  }
 }

 // Collect chains; check how many achieved exact targetL
 vector<vector<int>> chains;
 int exactCnt = 0;
 for (int c = 0; c < origN; c++) if (!compMem[c].empty() && !isPinned[compHead[c]]) {
  if ((int)compMem[c].size() == targetL) exactCnt++;
  chains.push_back(compMem[c]);
 }
 if (!pinnedTail.empty()) chains.push_back(pinnedTail);

 const int K = (int)chains.size();
 // Require most chains to have contracted cleanly
 if (K > int(0.65 * origN) || exactCnt < int(0.80 * (K - (pinnedTail.empty() ? 0 : 1)))) return {};

 vector<int> cid(origN, -1);
 for (int a = 0; a < K; a++) for (int x : chains[a]) cid[x] = a;

 // Build contracted DAG and verify 100% acyclic via Kahn topo sort!
 vector<vector<int>> cSucc(K), cPred(K);
 {
  vector<vector<char>> seen(K, vector<char>(K, 0));
  for (int u = 0; u < origN; u++) {
   int a = cid[u];
   for (int v : succ[u]) {
    int b = cid[v];
    if (a != b && !seen[a][b]) { seen[a][b] = 1; cSucc[a].push_back(b); cPred[b].push_back(a); }
   }
  }
  vector<int> ind(K, 0); int vis = 0;
  for (int a = 0; a < K; a++) ind[a] = (int)cPred[a].size();
  queue<int> qq;
  for (int a = 0; a < K; a++) if (!ind[a]) qq.push(a);
  while (!qq.empty()) {
   int u = qq.front(); qq.pop(); vis++;
   for (int v : cSucc[u]) if (--ind[v] == 0) qq.push(v);
  }
  if (vis != K) return {}; // cycle safety guard
 }

 // Compute exact contracted attributes
 double G_int = 0.0; ll C_int = 0;
 vector<double> Q_c(K, 0.0);
 vector<ll> O_c(K, 0), P_c(K, 0), PO_c(K, 0);
 vector<int> lo_c(K, 0), hi_c(K, K - 1);
 const double avgL = (double)(origN - (int)pinnedTail.size()) / max(1, K - (pinnedTail.empty() ? 0 : 1));
 const int maxFreeSlot = K - 1 - (pinnedTail.empty() ? 0 : 1);

 for (int a = 0; a < K; a++) {
  const auto& ch = chains[a];
  ll ctx = 0;
  int loOrig = 0, hiOrig = origN - 1;
  for (int r = 0; r < (int)ch.size(); r++) {
   int v = ch[r];
   Q_c[a] += Qv[v]; O_c[a] += O[v]; P_c[a] += PIN[v];
   C_int += ctx * PIN[v] + O[v] * POUT[v];
   ctx += O[v];
   if (r + 1 < (int)ch.size()) G_int += sv(v, ch[r + 1]);
   loOrig = max(loOrig, lo[v] - r);
   hiOrig = min(hiOrig, hi[v] - r);
  }
  if (!pinnedTail.empty() && a == K - 1) {
   lo_c[a] = hi_c[a] = K - 1;
  } else {
   int lc = max(0, min(maxFreeSlot, (int)floor(loOrig / avgL)));
   int hc = max(lc, min(maxFreeSlot, (int)ceil(hiOrig / avgL)));
   lo_c[a] = lc; hi_c[a] = hc;
  }
 }
 Q_c[0] += G_int;
 // Distribute C_int into PO_c (keeping exact B!)
 vector<int> byO(K); iota(byO.begin(), byO.end(), 0);
 sort(byO.begin(), byO.end(), [&](int a, int b) { return O_c[a] > O_c[b]; });
 ll remC = C_int;
 for (int a : byO) if (O_c[a] > 0 && remC > 0) {
  ll q = remC / O_c[a];
  PO_c[a] = q;
  remC -= q * O_c[a];
 }

 vector<uint32_t> SR_c((size_t)K * K, 0);
 for (int a = 0; a < K; a++) {
  int ta = chains[a].back();
  for (int b = 0; b < K; b++) {
   int hb = chains[b].front();
   SR_c[(size_t)a * K + b] = SR[(size_t)ta * origN + hb];
  }
 }

 // Save original instance, swap in coarse instance, run v38's full engine!
 SavedInstance saved; saved.save();

 ::N = K; ::L0 = saved.L0; ::B = saved.B;
 ::Qv = std::move(Q_c); ::O = std::move(O_c); ::PIN = std::move(P_c); ::POUT = std::move(PO_c);
 ::SR = std::move(SR_c); ::succ = std::move(cSucc); ::pred = std::move(cPred);
 ::lo = std::move(lo_c); ::hi = std::move(hi_c);
 ::Qsum = 0; for (double q : ::Qv) ::Qsum += q;

 U = Qsum + 100.0 * (N - 1);
 INV_B = 1.0 / (double)B;
 propagateWindows();
 bool coarseFeas = true;
 for (int i = 0; i < N; i++) if (lo[i] > hi[i]) { coarseFeas = false; break; }
 if (!coarseFeas) {
  saved.restore();
  initDerivedInstance();
  return {};
 }
 initDerivedInstance();
 net.reset(); memory0.reset(); flow.reset();
 BEST = State(); BEST_F = -numeric_limits<double>::infinity();

 // Build quick feasible seed for coarse instance
 vector<int> cSeed = scheduleBy([](int, int v) { return smithRatio(v); });
 if (cSeed.empty() || !validOrder(cSeed)) {
  vector<char> none(K, 0); cSeed.clear(); edfFrom(none, 0, &cSeed);
 }
 vector<int> expanded;
 if (validOrder(cSeed)) {
  State cs; cs.init(cSeed);
  // Also try nn seed on coarse instance
  vector<int> cNN = scheduleBy([](int last, int v) { return last < 0 ? 1e-9 * smithRatio(v) : wEdge(last, v); });
  if (validOrder(cNN)) {
   ll c1 = fullCost(cNN); double f1 = scoreF(cNN);
   if (c1 <= B && (cs.cost > B || f1 > cs.F())) cs.init(cNN);
  }
  offerBest(cs);
  if (cs.cost > B) {
   double repEnd = min(coarseDeadline, elapsed() + (coarseDeadline - elapsed()) * 0.25);
   for (int pass = 0; pass < 4 && cs.cost > B && elapsed() < repEnd; ++pass) mergeChains(cs, rng, 0, K, 1e6);
   if (cs.cost > B) budgetPhase(cs, rng, repEnd);
   offerBest(cs);
  }
  if (cs.cost <= B && elapsed() < coarseDeadline) {
   double annEnd = useBandC ? (elapsed() + (coarseDeadline - elapsed()) * 0.85) : (coarseDeadline - 0.015);
   anneal(cs, rng, annEnd, .7);
   cs = BEST.p.empty() ? cs : BEST;
   if (net.n && elapsed() < coarseDeadline) net.solve(cs, coarseDeadline);
   if (useBandC && elapsed() < coarseDeadline) {
    static Band cw;
    cw.apply(cs, rng, coarseDeadline);
   }
  }
  const vector<int>& cBest = BEST.p.empty() ? cs.p : BEST.p;
  if ((int)cBest.size() == K) {
   expanded.reserve(origN);
   for (int a : cBest) for (int v : chains[a]) expanded.push_back(v);
  }
 }

 // Restore original instance & re-derive all tables cleanly!
 saved.restore();
 initDerivedInstance();
 net.reset(); memory0.reset(); flow.reset();
 BEST = State(); BEST_F = -numeric_limits<double>::infinity();

 if ((int)expanded.size() != origN) return {};
 if (!validOrder(expanded)) expanded = repairToward(expanded);
 if (!validOrder(expanded)) return {};
 return expanded;
}
"""

assert "int main(){" in code
code = code.replace("int main(){", ml_block + "\nint main(){", 1)

# Hook runMultilevelCoarse right before fine anneal in main()!
old_main_ann = """  {
   double cutoff=.82;

   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);"""
new_main_ann = """  {
   double mlFrac = atof(envs("ML_FRAC", "0.24"));
   int mlL = atoi(envs("ML_L", "2"));
   double mlTax = atof(envs("ML_TAX", "0.25"));
   double mlInv = atof(envs("ML_INV", "1.0"));
   double mlT0S = atof(envs("ML_T0S", "0.45"));
   double mlIPS = atof(envs("ML_IPS", "0.35"));
   int mlBandC = atoi(envs("ML_BANDC", "0"));
   double t0s = 1.0, ips = 1.0;
   if (N >= 120 && mlFrac > 0.0 && cur.cost <= B) {
    double seedF = cur.F();
    State savedCur = cur;
    double cDead = elapsed() + TL * mlFrac;
    vector<int> mlOrd = runMultilevelCoarse(rng, cDead, mlL, mlTax, mlInv, mlBandC);
    // Restore BEST from savedCur first
    offerBest(savedCur);
    if (!mlOrd.empty() && validOrder(mlOrd) && fullCost(mlOrd) <= B) {
     double mf = scoreF(mlOrd);
     if (getenv("ML_DBG")) fprintf(stderr, "ML2 L=%d seedF=%.5f mlF=%.5f dF=%+.5f t=%.3fs\\n", mlL, seedF, mf, mf - seedF, elapsed());
     if (mf > seedF) {
      cur.init(mlOrd);
      offerBest(cur);
      t0s = mlT0S; ips = mlIPS;
     }
    }
   }
   double cutoff = atof(envs("ML_CUT", "0.85"));

   anneal(cur,rng,TL*(N<50?.962:cutoff),.7,0.0,t0s,ips);"""
assert old_main_ann in code
code = code.replace(old_main_ann, new_main_ann, 1)

fn = "research/experiments/v39_fresh/solver_ml2.cpp"
bn = "research/experiments/v39_fresh/solver_ml2"
open(fn, "w").write(code)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", fn, "-o", bn])
print("Compiled solver_ml2 OK!")

# Quick sanity on ex1, ex2, p03, p10, p23
for tc in ["research/tests/ex/ex1.in", "research/tests/ex/ex2.in",
           "bin/cf_local/cases/s1217a/p03_s00_N497.in",
           "bin/cf_local/cases/s1217a/p10_s00_N497.in",
           "bin/cf_local/cases/s1217a/p23_s00_N497.in"]:
    env = os.environ.copy(); env["ROUTE_TL"] = "2.0"; env["ROUTE_RNG"] = "1"; env["ML_DBG"] = "1"
    r = subprocess.run([bn], stdin=open(tc), stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=env, text=True)
    assert r.returncode == 0, f"FAIL {tc}: {r.stderr}"
    open("/tmp/ml2.out", "w").write(r.stdout)
    sc = subprocess.check_output(["bin/scorer", tc, "/tmp/ml2.out"], text=True)
    assert "valid: yes" in sc, sc
    pts = [l for l in sc.splitlines() if l.startswith("points:")][0]
    print(f"  {os.path.basename(tc):16s} {r.stderr.strip():55s} | {pts}")
