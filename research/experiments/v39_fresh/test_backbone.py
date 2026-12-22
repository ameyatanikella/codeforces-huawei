import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")
src = "#include <fstream>\n" + src

# Add exact Backbone-Contraction (Cook-Seymour Tour Merging) oracle right before main()
bb_code = """
static double CUR_T0S = 1.0, CUR_IPS = 1.0, CUR_FAC = 1.0;

// Contract unanimous edges across a set of valid routes into exact super-agents!
// Every input route is an EXACT valid permutation of the contracted super-agents!
static vector<int> solveBackboneContracted(const vector<vector<int>>& routes, RNG& rng, double solveSec, double bandSec) {
 int R = (int)routes.size();
 // Count directed edge frequency across all R routes
 vector<int> nxt0(N, -1), pre0(N, -1);
 vector<char> lockAfter(N, 0); // lockAfter[u] == 1 iff edge (u -> nxt0[u]) appears in ALL R routes!
 for (int i = 0; i + 1 < N; ++i) { nxt0[routes[0][i]] = routes[0][i + 1]; pre0[routes[0][i + 1]] = routes[0][i]; }
 for (int u = 0; u < N; ++u) if (nxt0[u] >= 0) lockAfter[u] = 1;
 for (int r = 1; r < R; ++r) {
  vector<int> nxtr(N, -1);
  for (int i = 0; i + 1 < N; ++i) nxtr[routes[r][i]] = routes[r][i + 1];
  for (int u = 0; u < N; ++u) if (lockAfter[u] && nxtr[u] != nxt0[u]) lockAfter[u] = 0;
 }
 // Also check: do NOT lock edge (u -> v) if contracting breaks DAG acyclicity!
 // Wait: since routes[0] is a valid topological order, ANY subset of edges along routes[0] contracted into contiguous chains
 // CANNOT create a cycle in the DAG (because every DAG edge goes forward in routes[0], so every inter-chain DAG edge goes forward in routes[0]!!).
 // Verify: yes! Any partition of a valid topological order into contiguous intervals is GUARANTEED acyclic!
 // Build chains from routes[0]!
 vector<vector<int>> chains;
 vector<int> owner(N, -1), offInChain(N, 0);
 for (int i = 0; i < N; ) {
  vector<int> ch;
  int j = i;
  while (true) {
   int u = routes[0][j];
   owner[u] = (int)chains.size();
   offInChain[u] = (int)ch.size();
   ch.push_back(u);
   if (j + 1 < N && lockAfter[u]) j++;
   else break;
  }
  chains.push_back(std::move(ch));
  i = j + 1;
 }
 int K = (int)chains.size();
 if (K <= 1 || K >= N - 5) return routes[0];

 // Wait: variable-length chains CANNOT be represented as an exact unit-position instance if windows differ,
 // UNLESS we note how window constraints work on variable-length chains!
 // Wait: in v38's State, position k is 0..K-1 (unit step per super-agent), NOT sum of lengths!
 // ONLY when chain lengths are variable, true slot index of chain c is sum_{prev} len[prev], NOT index c!
 // HOWEVER: on ANY instance, we CAN check exact feasibility & exact cost in Band (which ALREADY supports variable-length Job{len, early, late, o, p}!!),
 // AND for v38's anneal on contracted chains, if all lo==0 && hi==N-1 (no windows) OR if we compute conservative/relaxed windows in chain-index space...
 // WAIT: Let's check exact variable-length windows! For each chain c, its true slot is in [cLo, cHi].
 // In chain-index space, avg chain length = N / K, which is approximate -> might violate true windows when expanded!
 // SO INSTEAD:
 // 1. Keep exact O_c, PIN_c, POUT_c (EXACT quadratic cost!! Because sum_{i<j} O_i*P_j on chains is IDENTICAL to nodes + constant internal cost!!):
 //    Proof: internal cost of chain c = sum_{a<b in c} O[a]*PIN[b] + sum_{a in c} O[a]*POUT[a].
 //    Inter-chain cost between chain c1 before c2 = (sum O_{c1}) * (sum PIN_{c2})! 100% EXACT regardless of chain lengths!!
 // 2. Exact S_c[c1][c2] = S[chains[c1].back()][chains[c2].front()]! Internal S of each chain is constant -> fold into Q_c! 100% EXACT!!
 // 3. Exact R_c[c1][c2] = R[chains[c1].back()][chains[c2].front()]! Internal R is constant -> offset! 100% EXACT!!
 // 4. Precedence DAG between chains: 100% EXACT!!
 // 5. Windows: map each chain's true [lo_true, hi_true] to chain-index bounds using exact min/max prefix lengths of other chains (or soft window + exact true-window check on expand!).
 //    Let's compute EXACT valid chain-index window [cLo[c], cHi[c]]:
 //    Chain c has true start-slot bounds [tLo, tHi] = [max_{t} (lo[c[t]] - t), min_{t} (hi[c[t]] - t)].
 //    Let lenSorted = sorted lengths of all chains != c.
 //    Smallest index idx where sum of idx largest other chains >= tLo -> exact lower bound on chain index!
 //    Largest index idx where sum of idx smallest other chains <= tHi -> exact upper bound on chain index!
 //    This is a 100% SOUND relaxation (never cuts off any valid route!), AND we verify true validity on expand!

 // Save original global instance!
 int oN = N; ll oL0 = L0, oB = B; double oQsum = Qsum, oU = U, oINV_B = INV_B;
 auto oQv = Qv; auto oO = O; auto oPIN = PIN; auto oPOUT = POUT;
 auto oSR = SR; auto oSucc = succ; auto oPred = pred; auto oLo = lo; auto oHi = hi;

 // Build contracted instance of size K!
 vector<ll> cO(K, 0), cPIN(K, 0), cPOUT(K, 0);
 vector<double> cQ(K, 0);
 vector<int> cLen(K, 0), tLo(K, 0), tHi(K, oN - 1);
 ll internalCost = 0; double internalG = 0, internalR = 0;
 for (int c = 0; c < K; ++c) {
  cLen[c] = (int)chains[c].size();
  ll locCtx = 0;
  for (int t = 0; t < cLen[c]; ++t) {
   int v = chains[c][t];
   cQ[c] += oQv[v];
   internalCost += oPIN[v] * locCtx + oPOUT[v] * oO[v];
   locCtx += oO[v];
   cO[c] += oO[v]; cPIN[c] += oPIN[v];
   if (t + 1 < cLen[c]) {
    int u2 = chains[c][t + 1];
    uint32_t e = oSR[(size_t)v * oN + u2];
    internalG += (e & 131071u) * 0.001;
    internalR += (e >> 17) * 0.001;
   }
   tLo[c] = max(tLo[c], oLo[v] - t);
   tHi[c] = min(tHi[c], oHi[v] - t);
  }
 }
 // Fold internalG into cQ[0] so Qsum + G_contracted == oQsum + G_orig!
 // Wait: internalCost is fixed, so effective budget for inter-chain cost is oB - internalCost!
 // Careful: exp(-cost/B) uses denominator oB! Keep B = oB, and fold internalCost into cPOUT[0]*cO[0]? No, just check true cost on expand,
 // or set cPOUT[c] = 0 and subtract internalCost from budget check? Wait: deltaF ONLY depends on dC (which is independent of POUT!) and cost <= B!
 // So set B = oB - internalCost? NO! That changes INV_B = 1/B! Keep INV_B = oINV_B, set cPOUT[0] so cO[0]*cPOUT[0] ≈ internalCost? Even simpler:
 // Since B is only used as (cost <= B) and INV_B in deltaF, we can set B = oB and add internalCost to L0? No, L0 multiplies sum(PIN)!
 // Just set a dummy POUT on chains so sum(cO[c]*cPOUT[c]) == internalCost (split across chains with cO[c]>0), or keep oB and check!
 // Actually, look: cost = L0*sum(PIN) + sum(O*POUT) + sum_{i<j} O_i*P_j.
 // Since sum(O*POUT) is a pure constant, setting cPOUT[c] = 0 just shifts s.cost down by internalCost, which NEVER changes deltaF,
 // ONLY changes `s.cost + m.dC > B`! So we simply shift `B`? No, keep `INV_B = 1.0 / oB` AND set `B = oB - internalCost`!
 // Wait: inside anneal, `B` is ONLY used in `s.cost + m.dC > B` and `fullCost(p) <= B`, while `INV_B` is used in `deltaF`, `Band`, `Trellis`!
 // Let's check `State::F()`: uses `cost * INV_B`! So keeping `B = oB - internalCost` and `INV_B = oINV_B` is **100% EXACT**!

 // Build contracted DAG
 vector<vector<int>> cSucc(K), cPred(K);
 vector<vector<char>> hasE(K, vector<char>(K, 0));
 for (int u = 0; u < oN; ++u) for (int v : oSucc[u]) {
  int cu = owner[u], cv = owner[v];
  if (cu != cv && !hasE[cu][cv]) { hasE[cu][cv] = 1; cSucc[cu].push_back(cv); cPred[cv].push_back(cu); }
 }

 // Exact sound chain-index windows [cLo, cHi]
 vector<int> allLens = cLen;
 sort(allLens.begin(), allLens.end());
 vector<int> prefMin(K + 1, 0), prefMax(K + 1, 0);
 for (int i = 0; i < K; ++i) { prefMin[i + 1] = prefMin[i] + allLens[i]; prefMax[i + 1] = prefMax[i] + allLens[K - 1 - i]; }
 vector<int> cLo(K, 0), cHi(K, K - 1);
 for (int c = 0; c < K; ++c) {
  int loI = 0; while (loI < K && prefMax[loI] < tLo[c]) loI++;
  int hiI = K - 1; while (hiI >= 0 && prefMin[hiI] > tHi[c]) hiI--;
  cLo[c] = min(loI, K - 1); cHi[c] = max(cLo[c], hiI);
 }

 // Map best input route to contracted route
 vector<int> bestOrig = routes[0];
 double bestOrigF = -1e99;
 {
  for (auto& rt : routes) {
   State st; st.init(rt);
   if (st.cost <= oB && st.F() > bestOrigF) { bestOrigF = st.F(); bestOrig = rt; }
  }
 }
 vector<int> initC; initC.reserve(K);
 for (int i = 0; i < oN; ) {
  int c = owner[bestOrig[i]];
  initC.push_back(c);
  i += cLen[c];
 }

 // Swap in contracted instance!
 N = K; L0 = oL0; B = max(1LL, oB - internalCost); INV_B = oINV_B;
 Qv = cQ; Qv[0] += internalG; O = cO; PIN = cPIN; POUT = cPOUT;
 Qsum = oQsum + internalG; U = oU;
 SR.assign((size_t)K * K, 0);
 for (int a = 0; a < K; ++a) for (int b = 0; b < K; ++b) {
  if (a == b) continue;
  SR[(size_t)a * K + b] = oSR[(size_t)chains[a].back() * oN + chains[b].front()];
 }
 succ = cSucc; pred = cPred; lo = cLo; hi = cHi;
 propagateWindows();
 // Ensure initC is valid under contracted windows (widen if propagateWindows tightened past sound bound)
 for (int i = 0; i < K; ++i) { lo[initC[i]] = min(lo[initC[i]], i); hi[initC[i]] = max(hi[initC[i]], i); }
 for (int i = 0; i < K; ++i) data0[i] = {int(O[i]), int(PIN[i]), int16_t(lo[i]), int16_t(hi[i])};

 double maxRowS = 0;
 for (int a = 0; a < K; ++a) { double m = 0; for (int b = 0; b < K; ++b) m = max(m, sv(a, b)); maxRowS += m; }
 QG_EST = max(1.0, Qsum + 0.7 * maxRowS);
 toll = .15; slotPrices(); edgePrices(1.0 / QG_EST); makeCandidates();

 State sc; sc.init(initC);
 BEST = sc; BEST_F = sc.F();
 flow = Flow{}; net.n = 0; net.next = net.start;
 CUR_T0S = atof(envs("BB_T0S", "0.40"));
 CUR_IPS = atof(envs("BB_IPS", "0.10"));
 CUR_FAC = atof(envs("BB_FAC", "0.55"));
 anneal(sc, rng, elapsed() + solveSec, 0.7);
 State cRes = BEST.p.empty() ? sc : BEST;
 if (bandSec > 0.005) {
  if (net.n) net.solve(cRes, elapsed() + 0.02);
  static Band bw;
  bw.apply(cRes, rng, elapsed() + bandSec);
  cRes = BEST.p.empty() ? cRes : BEST;
 }
 // Collect top snapshots from net + cRes!
 vector<vector<int>> expandedCands;
 auto expand = [&](const vector<int>& cp) {
  vector<int> out; out.reserve(oN);
  for (int c : cp) for (int v : chains[c]) out.push_back(v);
  return out;
 };
 expandedCands.push_back(expand(cRes.p));
 // Also expand the last 200 snapshots from Trellis in case cRes slightly violated true windows!
 for (int i = max(0, net.n - 200); i < net.n; i += 4) {
  vector<int> cp(K); for (int j = 0; j < K; ++j) cp[j] = net.p[i][j];
  expandedCands.push_back(expand(cp));
 }

 // Restore original instance!
 N = oN; L0 = oL0; B = oB; Qsum = oQsum; U = oU; INV_B = oINV_B;
 Qv = oQv; O = oO; PIN = oPIN; POUT = oPOUT;
 SR = oSR; succ = oSucc; pred = oPred; lo = oLo; hi = oHi;
 propagateWindows();
 for (int i = 0; i < N; ++i) data0[i] = {int(O[i]), int(PIN[i]), int16_t(lo[i]), int16_t(hi[i])};
 toll = .15; slotPrices(); edgePrices(1.0 / max(1.0, Qsum + 0.7 * maxRowS)); makeCandidates();
 CUR_T0S = 1.0; CUR_IPS = 1.0; CUR_FAC = 1.0;

 // Pick best true-valid expanded route (repairing if needed!)
 vector<int> bestOut = bestOrig;
 double bestOutF = bestOrigF;
 int nTrueValid = 0;
 for (auto& ep : expandedCands) {
  vector<int> cand = validOrder(ep) ? ep : repairToward(ep);
  if (validOrder(cand)) {
   if (ep == cand) nTrueValid++;
   if (fullCost(cand) <= B) {
    double f = scoreF(cand);
    if (f > bestOutF) { bestOutF = f; bestOut = cand; }
   }
  }
 }
 fprintf(stderr, "  Backbone K=%d/%d (%.1f%%) | trueValid=%d/%d | orig=%.4f -> bb=%.4f (d=%+.4f)\\n",
         K, oN, 100.0 * K / oN, nTrueValid, (int)expandedCands.size(),
         100.0 * exp(bestOrigF) / U, 100.0 * exp(bestOutF) / U,
         100.0 * (exp(bestOutF) - exp(bestOrigF)) / U);
 return bestOut;
}
"""
assert "static void offerBest(" in src
src = src.replace("static void offerBest(", "static double CUR_T0S=1.0, CUR_IPS=1.0, CUR_FAC=1.0;\nstatic void offerBest(", 1)
assert "double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);" in src
src = src.replace("double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);",
                  "double T0=adapt?scale*(mainPass?0.38*CUR_T0S:0.135):heat*estimateT0(s,rng,1);", 1)
assert "if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);" in src
src = src.replace("if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);",
                  "if(mainPass)price=1.0+initprice*CUR_IPS*extra*max(0.0,1.0-frac/pEnd);", 1)
assert "double target=factor*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,frac*(1+curve*(1-frac))*cooldown);" in src
src = src.replace("double target=factor*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,frac*(1+curve*(1-frac))*cooldown);",
                  "double target=factor*CUR_FAC*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,frac*(1+curve*(1-frac))*cooldown);", 1)

bb_code = bb_code.replace("static double CUR_T0S = 1.0, CUR_IPS = 1.0, CUR_FAC = 1.0;\n", "")
assert "int main(){" in src
src = src.replace("int main(){", bb_code + "\nint main(){", 1)

hook = """
 if (getenv("BB_ROUTES")) {
  string list = getenv("BB_ROUTES");
  vector<vector<int>> rts;
  size_t pos = 0;
  while (pos < list.size()) {
   size_t comma = list.find(',', pos);
   string fn = list.substr(pos, comma == string::npos ? string::npos : comma - pos);
   ifstream fin(fn); vector<int> p(N);
   for (int i = 0; i < N; ++i) { fin >> p[i]; p[i]--; }
   rts.push_back(p);
   if (comma == string::npos) break;
   pos = comma + 1;
  }
  auto res = solveBackboneContracted(rts, rng, 0.45, 0.10);
  // Short fine polish + Band on expanded result!
  State st; st.init(res); BEST = st; BEST_F = st.F();
  CUR_T0S = 0.20; CUR_IPS = 0.0; CUR_FAC = 0.25;
  anneal(st, rng, elapsed() + 0.15, 0.7);
  st = BEST; polish(st, elapsed() + 0.02);
  fprintf(stderr, "  After 0.15s fine refine: %.4f\\n", 100.0 * exp(st.F()) / U);
  return 0;
 }
"""
assert "   double cutoff=.82;" in src
src = src.replace("   double cutoff=.82;", hook + "\n   double cutoff=.82;", 1)

open("research/experiments/v39_fresh/solver_bb.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_bb.cpp", "-o", "research/experiments/v39_fresh/solver_bb"])
print("Compiled solver_bb OK!")
