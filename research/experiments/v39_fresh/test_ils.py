import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

ils_code = """
static int ILS_MODE = 0;      // 0=off, 1=reheat only, 2=double-bridge kick, 3=chain-swap kick, 4=ruin-block kick
static double ILS_LEG1 = 0.56;
static double ILS_CUT  = 0.88;
static double ILS_HEAT = 0.55; // heat/T0 scale for leg 2 (use mainPass=true with custom T0 scale!)
static double ILS_T0S  = 0.70;
static double ILS_IPS  = 0.25; // initprice scale for leg 2
static int ILS_STR     = 8;    // kick strength

static double CUR_T0S = 1.0;
static double CUR_IPS = 1.0;

static vector<int> kickDoubleBridge(const State& s, RNG& rng) {
 // Cut at 4 weakest/randomized edges into A | B | C | D -> reconnect as A | C | B | D or A | D | C | B
 vector<pair<double, int>> cuts;
 for (int i = 1; i < N; ++i) {
  int u = s.p[i - 1], v = s.p[i];
  double ev = sv(u, v) * s.invQG - 0.002 * rv(u, v) - 0.5 * (res[u] + bid[v]);
  cuts.push_back({ev + 0.003 * rng.uni(), i});
 }
 sort(cuts.begin(), cuts.end());
 int pool = min((int)cuts.size(), max(24, N / 6));
 vector<int> chosen;
 for (int t = 0; t < 200 && (int)chosen.size() < 3; ++t) {
  int c = cuts[rng.range(pool)].second;
  bool ok = true;
  for (int x : chosen) if (abs(x - c) < max(8, N / 20)) ok = false;
  if (ok) chosen.push_back(c);
 }
 if ((int)chosen.size() < 3) return s.p;
 sort(chosen.begin(), chosen.end());
 int c1 = chosen[0], c2 = chosen[1], c3 = chosen[2];
 // Segments: [0,c1), [c1,c2), [c2,c3), [c3,N) -> swap middle two [c1,c2) and [c2,c3) or rotate
 vector<int> out; out.reserve(N);
 auto addSeg = [&](int l, int r) { for (int i = l; i < r; ++i) out.push_back(s.p[i]); };
 if (rng.range(2) == 0) {
  addSeg(0, c1); addSeg(c2, c3); addSeg(c1, c2); addSeg(c3, N);
 } else {
  // 4-way double bridge: swap [0,c1) with [c2,c3) if windows wide, else swap 2 nearby pairs
  int m1 = c1 / 2, m2 = (c2 + c3) / 2;
  addSeg(0, m1); addSeg(c2, m2); addSeg(c1, c2); addSeg(m1, c1); addSeg(m2, c3); addSeg(c3, N);
 }
 auto rep = repairToward(out);
 return (validOrder(rep) && fullCost(rep) <= B) ? rep : s.p;
}

static vector<int> kickChainSwap(const State& s, RNG& rng, int nSwaps) {
 // Break tour at weakest ~N/10 edges into strong chains, then swap nSwaps window-compatible pairs of chains!
 vector<pair<double, int>> edges;
 for (int i = 1; i < N; ++i) {
  int u = s.p[i - 1], v = s.p[i];
  double ev = sv(u, v) * s.invQG - 0.002 * rv(u, v) - 0.5 * (res[u] + bid[v]);
  edges.push_back({ev + 0.001 * rng.uni(), i});
 }
 sort(edges.begin(), edges.end());
 int nCuts = min((int)edges.size(), max(16, N / 10));
 vector<int> cutPos;
 cutPos.push_back(0);
 for (int i = 0; i < nCuts; ++i) cutPos.push_back(edges[i].second);
 cutPos.push_back(N);
 sort(cutPos.begin(), cutPos.end());
 cutPos.erase(unique(cutPos.begin(), cutPos.end()), cutPos.end());
 int C = (int)cutPos.size() - 1;
 vector<vector<int>> chains(C);
 vector<int> cLo(C), cHi(C);
 for (int c = 0; c < C; ++c) {
  int l = cutPos[c], r = cutPos[c + 1];
  chains[c].assign(s.p.begin() + l, s.p.begin() + r);
  cLo[c] = 0; cHi[c] = N;
  for (int v : chains[c]) { cLo[c] = max(cLo[c], lo[v]); cHi[c] = min(cHi[c], hi[v]); }
 }
 // Perform nSwaps random swaps of chains within distance <= max(6, C/4)
 int maxD = max(4, C / 5);
 for (int sw = 0; sw < nSwaps; ++sw) {
  int i = rng.range(C);
  int j = clamp(i + (rng.range(2) ? 1 : -1) * (1 + rng.range(maxD)), 0, C - 1);
  if (i == j) continue;
  swap(chains[i], chains[j]);
 }
 vector<int> out; out.reserve(N);
 for (auto& ch : chains) for (int v : ch) out.push_back(v);
 auto rep = repairToward(out);
 return (validOrder(rep) && fullCost(rep) <= B) ? rep : s.p;
}
"""
assert "static void offerBest(" in src
src = src.replace("static void offerBest(", ils_code + "\nstatic void offerBest(", 1)

init_ils = """const double TL=atof(envs("ROUTE_TL","4.75"));
 ILS_MODE = atoi(envs("ILS_MODE", "0"));
 ILS_LEG1 = atof(envs("ILS_LEG1", "0.56"));
 ILS_CUT  = atof(envs("ILS_CUT", "0.88"));
 ILS_T0S  = atof(envs("ILS_T0S", "0.70"));
 ILS_IPS  = atof(envs("ILS_IPS", "0.25"));
 ILS_STR  = atoi(envs("ILS_STR", "8"));
"""
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_ils, 1)

# Wire CUR_T0S and CUR_IPS into anneal (reset to 1.0 on leg 1, custom on leg 2)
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
# Also reset flow and net.next cleanly on leg 2? Actually keep net.p accumulating! Reset net.next = 0.283 on leg 2 so leg 2 ALSO saves snapshots into net!
old_main_an = """   double cutoff=.82;

   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   cur=BEST.p.empty()?cur:BEST;"""

new_main_an = """   double cutoff=.82;
   if (ILS_MODE > 0 && N >= 50) {
    CUR_T0S = 1.0; CUR_IPS = 1.0;
    anneal(cur, rng, TL * ILS_LEG1, .7);
    cur = BEST.p.empty() ? cur : BEST;
    // Apply targeted macro-kick to BEST!
    if (ILS_MODE == 2) {
     auto kicked = kickDoubleBridge(cur, rng);
     cur.init(kicked);
    } else if (ILS_MODE == 3) {
     auto kicked = kickChainSwap(cur, rng, ILS_STR);
     cur.init(kicked);
    }
    // Reset flow & trellis spacing so leg 2 explores and populates Trellis with Basin 2!
    flow = Flow{};
    net.next = net.start;
    CUR_T0S = ILS_T0S; CUR_IPS = ILS_IPS;
    anneal(cur, rng, TL * ILS_CUT, .7);
    CUR_T0S = 1.0; CUR_IPS = 1.0;
    cur = BEST.p.empty() ? cur : BEST;
   } else {
    anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
    cur=BEST.p.empty()?cur:BEST;
   }"""
assert old_main_an in src
src = src.replace(old_main_an, new_main_an, 1)

open("research/experiments/v39_fresh/solver_ils.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_ils.cpp", "-o", "research/experiments/v39_fresh/solver_ils"])
print("Compiled solver_ils OK!")
