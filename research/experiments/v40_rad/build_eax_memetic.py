src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# Guard offerBest so invalid-window states from EAX can never corrupt BEST
assert "static void offerBest(const State&s){" in src
src = src.replace("static void offerBest(const State&s){",
                  "static void offerBest(const State&s){if(!validOrder(s.p))return;", 1)

eax_code = r"""
// Directed EAX (Edge Assembly Crossover) + Common-Set GPX between two valid routes A and B!
// Returns best offspring (valid or near-valid with pv==0, cost<=B, wv<=12) maximizing F - 0.00012*wv.
static vector<int> eaxCross(const vector<int>& ordA, const vector<int>& ordB, double sl, RNG& rng, double& outScore, int& outWv) {
 outScore = -1e18; outWv = 9999;
 int m = N + 1;
 vector<int> nxtA(m), prvA(m), nxtB(m), prvB(m);
 nxtA[N] = ordA[0]; prvA[ordA[0]] = N;
 for(int i = 0; i + 1 < N; i++) { nxtA[ordA[i]] = ordA[i+1]; prvA[ordA[i+1]] = ordA[i]; }
 nxtA[ordA[N-1]] = N; prvA[N] = ordA[N-1];
 nxtB[N] = ordB[0]; prvB[ordB[0]] = N;
 for(int i = 0; i + 1 < N; i++) { nxtB[ordB[i]] = ordB[i+1]; prvB[ordB[i+1]] = ordB[i]; }
 nxtB[ordB[N-1]] = N; prvB[N] = ordB[N-1];

 vector<char> vis(m, 0);
 vector<vector<int>> abCycs;
 for(int s = 0; s < m; s++) {
  if(vis[s] || nxtA[s] == nxtB[s]) continue;
  vector<int> cyc; int x = s;
  while(!vis[x]) { vis[x] = 1; cyc.push_back(x); x = prvA[nxtB[x]]; }
  abCycs.push_back(std::move(cyc));
 }
 int nCyc = (int)abCycs.size();
 if(nCyc < 2) return {};

 vector<int> bestP;
 vector<int> nxt(m), cid(m), pos_t(N);
 auto trySub = [&](const vector<int>& ids, bool baseB) {
  nxt = baseB ? nxtB : nxtA;
  const auto& oth = baseB ? nxtA : nxtB;
  for(int ci : ids) for(int u : abCycs[ci]) nxt[u] = oth[u];
  auto label = [&]() {
   fill(cid.begin(), cid.end(), -1); int nc = 0;
   for(int i = 0; i < m; i++) if(cid[i] < 0) { int y = i; while(cid[y] < 0) { cid[y] = nc; y = nxt[y]; } nc++; }
   return nc;
  };
  int nc = label();
  while(nc > 1) {
   vector<int> sz(nc, 0); for(int i = 0; i < m; i++) sz[cid[i]]++;
   int sc = -1; for(int c = 0; c < nc; c++) if(c != cid[N] && (sc < 0 || sz[c] < sz[sc])) sc = c;
   double bestG = -1e18; int ba = -1, bb = -1;
   for(int a = 0; a < m; a++) if(cid[a] == sc) {
    double wa = (a == N || nxt[a] == N) ? 0.0 : (sv(a, nxt[a])*sl - 0.002*rv(a, nxt[a]));
    for(int b = 0; b < m; b++) if(cid[b] != sc) {
     if(a != N && nxt[b] != N && !canBeAdj(a, nxt[b])) continue;
     if(b != N && nxt[a] != N && !canBeAdj(b, nxt[a])) continue;
     if(a == N && lo[nxt[b]] > 0) continue;
     if(b == N && lo[nxt[a]] > 0) continue;
     if(nxt[b] == N && hi[a] < N - 1) continue;
     if(nxt[a] == N && hi[b] < N - 1) continue;
     double wb = (b == N || nxt[b] == N) ? 0.0 : (sv(b, nxt[b])*sl - 0.002*rv(b, nxt[b]));
     double w1 = (a == N || nxt[b] == N) ? 0.0 : (sv(a, nxt[b])*sl - 0.002*rv(a, nxt[b]));
     double w2 = (b == N || nxt[a] == N) ? 0.0 : (sv(b, nxt[a])*sl - 0.002*rv(b, nxt[a]));
     double g = w1 + w2 - wa - wb;
     if(g > bestG) { bestG = g; ba = a; bb = b; }
    }
   }
   if(ba < 0) return;
   swap(nxt[ba], nxt[bb]); nc = label();
  }
  vector<int> p; p.reserve(N);
  for(int y = nxt[N]; y != N; y = nxt[y]) p.push_back(y);
  if((int)p.size() != N) return;
  int wv = 0;
  for(int i = 0; i < N; i++) {
   int u = p[i]; pos_t[u] = i;
   if(i < lo[u]) wv += lo[u] - i;
   if(i > hi[u]) wv += i - hi[u];
  }
  if(wv > 12) return;
  for(int u = 0; u < N; u++) for(int v : succ[u]) if(pos_t[u] >= pos_t[v]) return;
  ll c = fullCost(p);
  if(c > B) return;
  double F = scoreF(p);
  double sc = F - 0.00012 * wv;
  if(sc > outScore) { outScore = sc; outWv = wv; bestP = std::move(p); }
 };

 // All single AB-cycles + 24 random subsets
 for(int i = 0; i < nCyc; i++) { trySub({i}, false); trySub({i}, true); }
 for(int t = 0; t < 24; t++) {
  vector<int> sub;
  for(int i = 0; i < nCyc; i++) if(rng.range(100) < 40) sub.push_back(i);
  if(!sub.empty() && (int)sub.size() < nCyc) trySub(sub, (t & 1) != 0);
 }
 return bestP;
}

// Common-set Partition Crossover (GPX) between A and B: exact DP over all matching prefix sets!
static vector<int> gpxCross(const vector<int>& A, const vector<int>& B) {
 static uint64_t zh[505]; static bool zhInit = false;
 if(!zhInit) { RNG r(0x9e3779b97f4a7c15ULL); for(int i=0;i<505;i++) zh[i]=r.next(); zhInit=true; }
 vector<int> cuts = {0};
 uint64_t hA = 0, hB = 0;
 for(int k = 0; k < N; k++) {
  hA ^= zh[A[k]]; hB ^= zh[B[k]];
  if(hA == hB) cuts.push_back(k + 1);
 }
 int R = (int)cuts.size() - 1;
 if(R < 2) return {};
 // Exact 2-state DP over segments s = 0..R-1 choosing A or B for each segment!
 double dp[2] = {0.0, 0.0};
 vector<array<int,2>> par(R);
 ll ctx = L0;
 double sl = 1.0 / max(1.0, QG_EST);
 for(int s = 0; s < R; s++) {
  int l = cuts[s], r = cuts[s+1];
  double segVal[2] = {0.0, 0.0};
  for(int w = 0; w < 2; w++) {
   const auto& P = w ? B : A;
   ll c_ = 0, cx = ctx; double g_ = 0, e_ = 0;
   for(int k = l; k < r; k++) {
    int u = P[k]; c_ += cx * PIN[u] + O[u] * POUT[u]; cx += O[u];
    if(k + 1 < r) { g_ += sv(u, P[k+1]); e_ += rv(u, P[k+1]); }
   }
   segVal[w] = g_ * sl - double(c_) * INV_B - 0.002 * e_;
  }
  double ndp[2] = {-1e30, -1e30};
  for(int cur = 0; cur < 2; cur++) {
   int hd = (cur ? B : A)[l];
   for(int prv = 0; prv < 2; prv++) {
    double jn = 0.0;
    if(s > 0) {
     int tl = (prv ? B : A)[l - 1];
     jn = sv(tl, hd) * sl - 0.002 * rv(tl, hd);
    }
    double val = dp[prv] + jn + segVal[cur];
    if(val > ndp[cur]) { ndp[cur] = val; par[s][cur] = prv; }
   }
  }
  dp[0] = ndp[0]; dp[1] = ndp[1];
  for(int k = l; k < r; k++) ctx += O[A[k]];
 }
 int cur = dp[1] > dp[0] ? 1 : 0;
 vector<int> out(N);
 for(int s = R - 1; s >= 0; s--) {
  const auto& P = cur ? B : A;
  for(int k = cuts[s]; k < cuts[s+1]; k++) out[k] = P[k];
  cur = par[s][cur];
 }
 return out;
}
"""

m_tok = "int main(){"
assert m_tok in src
src = src.replace(m_tok, eax_code + "\n" + m_tok, 1)

old_main_ann = """   double cutoff=.82;

   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);"""
assert old_main_ann in src

new_main_ann = """   double cutoff=.82;
   int eaxMode = atoi(envs("V_EAX", "0"));
   if(eaxMode > 0 && N >= 50) {
    // Population size P = 3 (eaxMode==1) or P = 2 (eaxMode==2)
    int P = (eaxMode == 1) ? 3 : 2;
    State baseStart = cur;
    vector<State> pop;
    double pFrac = (eaxMode == 1) ? 0.22 : 0.34;
    for(int pi = 0; pi < P; pi++) {
     State st = baseStart;
     // Diversify seed slightly for pi > 0 using seeds[]!
     if(pi > 0 && !seeds.empty()) {
      for(int tries = 0; tries < 8; tries++) {
       const auto& sp = seeds[(pi * 3 + tries) % seeds.size()].second;
       if(validOrder(sp) && fullCost(sp) <= B) { st.init(sp); break; }
      }
     }
     RNG rpi(rng.next() ^ (0x9e3779b97f4a7c15ULL * (pi + 1)));
     double stopP = min(TL * 0.72, elapsed() + TL * pFrac);
     anneal(st, rpi, stopP, 0.7);
     // Keep best valid from this parent run? Note BEST is global; track local best via st if valid
     if(!validOrder(st.p) || st.cost > B) st = BEST;
     pop.push_back(st);
    }
    // Cross all pairs via EAX + GPX!
    double bestChildSc = -1e18; vector<int> bestChild;
    double sl = 1.0 / max(1.0, Qsum + BEST.G);
    for(int i = 0; i < (int)pop.size(); i++) for(int j = i + 1; j < (int)pop.size(); j++) {
     // 1. GPX common-set exact DP
     auto gp = gpxCross(pop[i].p, pop[j].p);
     if(!gp.empty() && validOrder(gp) && fullCost(gp) <= B) {
      State gs; gs.init(gp); offerBest(gs);
      double gf = gs.F();
      if(gf > bestChildSc) { bestChildSc = gf; bestChild = gp; }
     }
     // 2. Directed EAX AB-cycle crossover
     double sc; int wv;
     auto ep = eaxCross(pop[i].p, pop[j].p, sl, rng, sc, wv);
     if(!ep.empty()) {
      if(wv == 0 && validOrder(ep) && fullCost(ep) <= B) { State es; es.init(ep); offerBest(es); }
      if(sc > bestChildSc) { bestChildSc = sc; bestChild = std::move(ep); }
     }
    }
    // Final education on the winning recombined child (or BEST if no better child)!
    cur = (!bestChild.empty() && bestChildSc > BEST_F - 0.002) ? [&](){ State t; t.init(bestChild); return t; }() : BEST;
    anneal(cur, rng, TL * 0.88, 0.35);
   } else {
    anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   }"""
src = src.replace(old_main_ann, new_main_ann, 1)

open("research/experiments/v40_rad/test_eax_memetic.cpp", "w").write(src)
