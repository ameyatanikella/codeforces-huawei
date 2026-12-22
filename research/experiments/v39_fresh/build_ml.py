#!/usr/bin/env python3
"""Build and falsification-test Hypothesis 2 (Multilevel Coarsened Search) on top of solver_v38_original.cpp."""
import os, subprocess, sys

BASE = open("research/sources/former_names/solver_v38_original.cpp").read()

ml_code = r"""
// ============================================================================
// Hypothesis 2: Exact Multilevel Coarsened Search (Chain Contraction + Coarse SA)
// ============================================================================
namespace multilevel {

struct Chain {
 vector<int> mem;
 int head=0, tail=0, len=0;
 ll Osum=0, Psum=0;
 int loOrig=0, hiOrig=0; // exact valid starting-position interval in 0..N-1
};

static vector<int> buildCoarseOrder(const State& initS, RNG& rng, double deadline,
                                    int maxLen, double taxW, double minSlackFrac,
                                    const vector<int>* guideOrder=nullptr) {
 if (N < 60 || elapsed() >= deadline) return {};

 // 1. Build chains via Hungarian assignment on reduced edge value (or guideOrder's strongest edges)
 vector<int> nxt(N, -1), prv(N, -1);
 const double slope = 1.0 / max(1.0, Qsum + max(initS.G, 0.7 * (U - Qsum)));

 // Precompute transitive precedence bitsets on current components (each component <= 505, 8 words)
 const int W = (N + 63) / 64;
 vector<vector<uint64_t>> anc(N, vector<uint64_t>(W, 0));
 vector<vector<uint64_t>> desc(N, vector<uint64_t>(W, 0));
 for (int u = 0; u < N; u++) {
  for (int w = 0; w < ANC_W; w++) {
   anc[u][w] = ANC_BS[(size_t)u * ANC_W + w];
   desc[u][w] = DESC_BS[(size_t)u * ANC_W + w];
  }
 }

 // Candidate edges to contract, sorted by desirability
 struct CandE { double sc; int u, v; };
 vector<CandE> edges;

 if (guideOrder && (int)guideOrder->size() == N) {
  // Re-contract along strongest edges of guideOrder!
  for (int i = 0; i + 1 < N; i++) {
   int u = (*guideOrder)[i], v = (*guideOrder)[i + 1];
   if (!canBeAdj(u, v)) continue;
   double sc = sv(u, v) * slope - 0.002 * rv(u, v) - taxW * tax[u][v] - 0.5 * (res[u] + bid[v]);
   edges.push_back({sc, u, v});
  }
  sort(edges.begin(), edges.end(), [](const CandE& a, const CandE& b){ return a.sc > b.sc; });
 } else {
  // Run Hungarian maximum-weight cycle cover on link value - taxW * tax
  vector<double> mat((size_t)N * N, -1e9);
  for (int u = 0; u < N; u++) {
   for (int v = 0; v < N; v++) {
    if (u == v || !canBeAdj(u, v)) continue;
    mat[(size_t)u * N + v] = sv(u, v) * slope - 0.002 * rv(u, v) - taxW * tax[u][v];
   }
  }
  vector<int> match = assignment(mat, N, 1.0);
  // Collect matched edges sorted by margin above res[u]+bid[v]
  for (int u = 0; u < N; u++) {
   int v = match[u];
   if (v >= 0 && v < N && canBeAdj(u, v)) {
    double sc = mat[(size_t)u * N + v] - 0.5 * (res[u] + bid[v]);
    edges.push_back({sc, u, v});
   }
  }
  // Also add top greedy reduced-cost edges as fallback if Hungarian had cycles/conflicts
  for (int u = 0; u < N; u++) {
   int lim = min(4, PREFN[u]);
   for (int t = 0; t < lim; t++) {
    int v = preferred[u][t];
    if (v == match[u] || !canBeAdj(u, v)) continue;
    double sc = sv(u, v) * slope - 0.002 * rv(u, v) - taxW * tax[u][v] - 0.5 * (res[u] + bid[v]) - 0.002;
    edges.push_back({sc, u, v});
   }
  }
  sort(edges.begin(), edges.end(), [](const CandE& a, const CandE& b){ return a.sc > b.sc; });
 }

 // Union-find / chain tracking
 vector<int> compOf(N), compHead(N), compTail(N), compLen(N, 1), compLo(N), compHi(N);
 vector<vector<int>> compMem(N);
 for (int i = 0; i < N; i++) {
  compOf[i] = compHead[i] = compTail[i] = i;
  compLo[i] = lo[i]; compHi[i] = hi[i];
  compMem[i] = {i};
 }

 auto canMerge = [&](int u, int v) -> bool {
  int ca = compOf[u], cb = compOf[v];
  if (ca == cb) return false;
  if (compTail[ca] != u || compHead[cb] != v) return false;
  int nLen = compLen[ca] + compLen[cb];
  if (nLen > maxLen) return false;
  // Exact merged starting-slot window: A at pos, B at pos + compLen[ca]
  int nLo = max(compLo[ca], compLo[cb] - compLen[ca]);
  int nHi = min(compHi[ca], compHi[cb] - compLen[ca]);
  if (nLo > nHi) return false;
  int minW = min(compHi[ca] - compLo[ca], compHi[cb] - compLo[cb]);
  int reqW = max(12, int(minSlackFrac * minW));
  if (nHi - nLo < reqW) return false;
  // Acyclicity: merging ca -> cb creates a cycle iff cb can already reach ca (i.e. cb is an ancestor of ca),
  // OR if there is a path ca -> ... -> x -> ... -> cb through an outside component x!
  // Check: (1) no x in cb is ancestor of any y in ca (cb -> ca), AND
  // (2) no outside vertex x has ca -> x -> cb (i.e. desc[ca] & anc[cb] has bit outside ca U cb).
  for (int w = 0; w < W; w++) {
   if (anc[ca][w] & desc[ca][w]) return false;
  }
  // Check if any member of cb is in anc[ca]
  for (int x : compMem[cb]) if ((anc[ca][x >> 6] >> (x & 63)) & 1ULL) return false;
  // Check if any outside vertex lies strictly between ca and cb (desc[ca] & anc[cb])
  for (int w = 0; w < W; w++) {
   uint64_t inter = desc[ca][w] & anc[cb][w];
   if (inter) {
    // Clear bits belonging to ca or cb
    for (int x : compMem[ca]) if ((x >> 6) == w) inter &= ~(1ULL << (x & 63));
    for (int x : compMem[cb]) if ((x >> 6) == w) inter &= ~(1ULL << (x & 63));
    if (inter) return false;
   }
  }
  return true;
 };

 int numComps = N;
 int targetK = max(40, N / max(2, maxLen));
 for (const auto& e : edges) {
  if (numComps <= targetK) break;
  if (!canMerge(e.u, e.v)) continue;
  int ca = compOf[e.u], cb = compOf[e.v];
  // Merge cb into ca
  int nLo = max(compLo[ca], compLo[cb] - compLen[ca]);
  int nHi = min(compHi[ca], compHi[cb] - compLen[ca]);
  compLo[ca] = nLo; compHi[ca] = nHi;
  compLen[ca] += compLen[cb];
  compTail[ca] = compTail[cb];
  for (int x : compMem[cb]) { compOf[x] = ca; compMem[ca].push_back(x); }
  compMem[cb].clear();
  // Update transitive closure: new anc = anc[ca] | anc[cb], new desc = desc[ca] | desc[cb]
  vector<uint64_t> nAnc(W), nDesc(W);
  for (int w = 0; w < W; w++) {
   nAnc[w] = anc[ca][w] | anc[cb][w];
   nDesc[w] = desc[ca][w] | desc[cb][w];
  }
  // Every ancestor of ca|cb now reaches every descendant of ca|cb (and ca|cb itself!)
  uint64_t selfMask[8] = {};
  for (int x : compMem[ca]) selfMask[x >> 6] |= 1ULL << (x & 63);
  anc[ca] = nAnc; desc[ca] = nDesc;
  // Propagate to all other live components
  for (int c = 0; c < N; c++) {
   if (compMem[c].empty() || c == ca) continue;
   bool cIsAnc = false, cIsDesc = false;
   for (int x : compMem[c]) {
    if ((nAnc[x >> 6] >> (x & 63)) & 1ULL) cIsAnc = true;
    if ((nDesc[x >> 6] >> (x & 63)) & 1ULL) cIsDesc = true;
   }
   if (cIsAnc) for (int w = 0; w < W; w++) desc[c][w] |= nDesc[w] | selfMask[w];
   if (cIsDesc) for (int w = 0; w < W; w++) anc[c][w] |= nAnc[w] | selfMask[w];
  }
  numComps--;
 }

 // If contraction didn't meaningfully shrink the problem (e.g., narrow-window instance p13), bail out cleanly!
 if (numComps > int(0.75 * N)) return {};

 // 2. Build compact super-agent problem of size K = numComps
 vector<Chain> ch;
 vector<int> cid(N, -1);
 for (int c = 0; c < N; c++) if (!compMem[c].empty()) {
  int id = (int)ch.size();
  Chain z;
  z.mem = compMem[c];
  z.head = z.mem.front(); z.tail = z.mem.back(); z.len = (int)z.mem.size();
  z.loOrig = compLo[c]; z.hiOrig = compHi[c];
  for (int x : z.mem) { z.Osum += O[x]; z.Psum += PIN[x]; cid[x] = id; }
  ch.push_back(std::move(z));
 }
 const int K = (int)ch.size();

 // Contracted precedence DAG
 vector<vector<int>> cSucc(K), cPred(K);
 {
  vector<vector<char>> seen(K, vector<char>(K, 0));
  for (int u = 0; u < N; u++) {
   int a = cid[u];
   for (int v : succ[u]) {
    int b = cid[v];
    if (a != b && !seen[a][b]) {
     seen[a][b] = 1;
     cSucc[a].push_back(b);
     cPred[b].push_back(a);
    }
   }
  }
 }

 // Internal constants of all chains
 ll intGi = 0, intEi = 0, fixedCost = 0;
 for (int a = 0; a < K; a++) {
  ll ctx = 0;
  for (int r = 0; r < ch[a].len; r++) {
   int v = ch[a].mem[r];
   fixedCost += (L0 + ctx) * PIN[v] + O[v] * POUT[v];
   ctx += O[v];
   if (r + 1 < ch[a].len) {
    uint32_t e = sr(v, ch[a].mem[r + 1]);
    intGi += (e & 0x1FFFFu);
    intEi += (e >> 17);
   }
  }
 }

 // Initial feasible topological ordering of K super-agents (EDF + Smith ratio tie-break)
 vector<int> indeg(K, 0);
 for (int a = 0; a < K; a++) indeg[a] = (int)cPred[a].size();
 vector<int> ord; ord.reserve(K);
 vector<char> used(K, 0);
 int curSlot = 0;
 for (int step = 0; step < K; step++) {
  int bestA = -1;
  double bestKey = 1e30;
  for (int a = 0; a < K; a++) if (!used[a] && indeg[a] == 0) {
   // Prioritize earliest deadline (hiOrig) when tight, else Smith ratio O/P
   double slack = ch[a].hiOrig - curSlot;
   double key = (slack < 30 ? -1e6 + slack : (double)ch[a].Osum / max(1.0, (double)ch[a].Psum));
   if (key < bestKey) { bestKey = key; bestA = a; }
  }
  if (bestA < 0) return {}; // shouldn't happen
  used[bestA] = 1;
  ord.push_back(bestA);
  curSlot += ch[bestA].len;
  for (int b : cSucc[bestA]) indeg[b]--;
 }

 // Precompute contracted junction table and top-16 outgoing candidates per super-agent
 vector<uint32_t> cJ((size_t)(K + 1) * (K + 1), 0);
 auto jAt = [&](int a, int b) -> uint32_t { return cJ[(size_t)a * (K + 1) + b]; };
 for (int a = 0; a < K; a++) for (int b = 0; b < K; b++) if (a != b) {
  cJ[(size_t)a * (K + 1) + b] = junction[ch[a].tail][ch[b].head];
 }

 vector<vector<int>> cPref(K);
 for (int a = 0; a < K; a++) {
  vector<pair<double, int>> cand;
  for (int b = 0; b < K; b++) if (b != a) {
   if (ch[a].loOrig + ch[a].len > ch[b].hiOrig) continue;
   uint32_t e = jAt(a, b);
   double val = (e & 524287) * 0.001 * slope - (e >> 19) * 2e-6;
   cand.push_back({val, b});
  }
  int cnt = min(20, (int)cand.size());
  partial_sort(cand.begin(), cand.begin() + cnt, cand.end(), greater<>());
  for (int i = 0; i < cnt; i++) cPref[a].push_back(cand[i].second);
 }

 // Coarse state arrays
 vector<int> p = ord, pos(K), PS(K + 1, 0);
 vector<ll> PO(K + 1, 0), PP(K + 1, 0);
 vector<int> winD(K, 0);
 ll curCost = fixedCost, curGi = intGi, curEi = intEi;
 int totalWin = 0;

 auto rebuildAll = [&]() {
  PS[0] = 0; PO[0] = 0; PP[0] = 0;
  totalWin = 0;
  curCost = fixedCost; curGi = intGi; curEi = intEi;
  for (int k = 0; k < K; k++) {
   int a = p[k];
   pos[a] = k;
   curCost += PO[k] * ch[a].Psum;
   int d = max({0, ch[a].loOrig - PS[k], PS[k] - ch[a].hiOrig});
   winD[k] = d; totalWin += d;
   PS[k + 1] = PS[k] + ch[a].len;
   PO[k + 1] = PO[k] + ch[a].Osum;
   PP[k + 1] = PP[k] + ch[a].Psum;
   if (k + 1 < K) {
    uint32_t e = jAt(a, p[k + 1]);
    curGi += (e & 524287); curEi += (e >> 19);
   }
  }
 };
 rebuildAll();

 auto evalF = [&](ll gi, ll ei, ll co) -> double {
  return logq((double)gi * 0.001) - (double)co * INV_B - 0.002 * ((double)ei * 0.001);
 };

 vector<int> bestP;
 double bestF = -1e100;
 auto tryOffer = [&]() {
  if (totalWin == 0 && curCost <= B) {
   double f = evalF(curGi, curEi, curCost);
   if (f > bestF) { bestF = f; bestP = p; }
  }
 };
 tryOffer();

 // 3. Fast Coarse SA over K super-agents (moves carry ENTIRE chains atomically!)
 // Supports: (a) candidate-guided block rotations (length 1..20 super-agents!),
 // (b) global O(K) Gibbs heatBath for 1..4 super-agents, (c) separated swaps!
 double tStart = elapsed(), invDur = 1.0 / max(1e-9, deadline - tStart);
 double invQG = 1.0 / max(1.0, Qsum + curGi * 0.001);
 double sc0 = 0.001 + 38.0 * min(0.01, invQG);
 double T0 = sc0 * 0.65, Tend = sc0 * 0.03;
 double price = 1.0, pressure = sc0 * 0.004;
 const double extraP = clamp(0.003 * N / (0.1 + 1.0), 0.3, 1.5);
 vector<int> tmpBuf(K);

 auto precBlockC = [&](int a, int b, int c) -> bool {
  if (b - a <= c - b + 1) {
   for (int k = a; k < b; k++) for (int y : cSucc[p[k]]) { int q = pos[y]; if (q >= b && q <= c) return false; }
  } else {
   for (int k = b; k <= c; k++) for (int x : cPred[p[k]]) { int q = pos[x]; if (q >= a && q < b) return false; }
  }
  return true;
 };

 auto winDeltaBlockC = [&](int a, int b, int c, int maxAllow) -> int {
  int shA = PS[c + 1] - PS[b]; // block [a,b) shifts right by +shA
  int shB = PS[a] - PS[b];     // block [b,c] shifts left by shB (<0)
  int diff = 0;
  for (int k = a; k < b; k++) {
   int u = p[k], np = PS[k] + shA;
   int d = max({0, ch[u].loOrig - np, np - ch[u].hiOrig});
   if (d > maxAllow) return 10000000;
   diff += d - winD[k];
  }
  for (int k = b; k <= c; k++) {
   int u = p[k], np = PS[k] + shB;
   int d = max({0, ch[u].loOrig - np, np - ch[u].hiOrig});
   if (d > maxAllow) return 10000000;
   diff += d - winD[k];
  }
  return diff;
 };

 auto applyBlockC = [&](int a, int b, int c, ll dC, int dGi, int dEi, int dWin) {
  int x = b - a, y = c + 1 - b;
  if (x < y) {
   memcpy(tmpBuf.data(), p.data() + a, x * sizeof(int));
   memmove(p.data() + a, p.data() + b, y * sizeof(int));
   memcpy(p.data() + a + y, tmpBuf.data(), x * sizeof(int));
  } else {
   memcpy(tmpBuf.data(), p.data() + b, y * sizeof(int));
   memmove(p.data() + a + y, p.data() + a, x * sizeof(int));
   memcpy(p.data() + a, tmpBuf.data(), y * sizeof(int));
  }
  curCost += dC; curGi += dGi; curEi += dEi; totalWin += dWin;
  invQG = 1.0 / max(1.0, Qsum + curGi * 0.001);
  for (int k = a; k <= c; k++) {
   int u = p[k]; pos[u] = k;
   PS[k + 1] = PS[k] + ch[u].len;
   PO[k + 1] = PO[k] + ch[u].Osum;
   PP[k + 1] = PP[k] + ch[u].Psum;
   winD[k] = max({0, ch[u].loOrig - PS[k], PS[k] - ch[u].hiOrig});
  }
 };

 double T = T0;
 int maxAllow = 48;
 for (long it = 0;; it++) {
  if ((it & 255) == 0) {
   double t = elapsed();
   if (t >= deadline) break;
   double frac = (t - tStart) * invDur;
   T = T0 * pow(Tend / T0, frac);
   price = 1.0 + 0.55 * extraP * max(0.0, 1.0 - frac / 0.65);
   // Ramp window pressure smoothly so totalWin -> 0 by frac = 0.85..1.0
   pressure = sc0 * 0.0025 * pow(180.0, frac * frac);
   maxAllow = frac < 0.70 ? 64 : (frac < 0.90 ? 24 : 8);
   if (frac > 0.96 && totalWin == 0) maxAllow = 0;
  }

  // Every 64 iters: Global O(K) Gibbs heatBath moving a block of 1..6 super-agents (= up to 24 agents!)
  if ((it & 63) == 0) {
   int a = rng.range(K);
   int bl = min(K - a, 1 + rng.range(min(6, K)));
   int b = a + bl;
   // Precedence bounds in super-agent index
   int loK = 0, hiK = K - bl;
   for (int i = a; i < b; i++) {
    int u = p[i];
    for (int v : cPred[u]) if (pos[v] < a) loK = max(loK, pos[v] + 1);
    for (int v : cSucc[u]) if (pos[v] >= b) hiK = min(hiK, pos[v] - bl);
   }
   if (loK <= hiK) {
    int x = p[a], y = p[b - 1];
    int l = a ? p[a - 1] : K, h = b < K ? p[b] : K;
    ll OX = PO[b] - PO[a], PX = PP[b] - PP[a];
    auto wv = [&](int u, int v) -> double {
     uint32_t e = jAt(u, v);
     return (e & 524287) * 0.001 * invQG - (e >> 19) * 2e-6;
    };
    double c0 = wv(l, x) + wv(y, h) - wv(l, h);
    int bestK = -1; double bestSc = -1e30;
    for (int k = loK; k <= hiK + bl; k++) {
     if (k >= a && k <= b) continue;
     int nk = k < a ? k : k - bl;
     if (nk < loK || nk > hiK) continue;
     ll dC = PX * (PO[k] - PO[a]) - OX * (PP[k] - PP[a]);
     if (curCost + dC > B && dC > 0) continue;
     int ma = min(a, k), mc = max(b, k) - 1, mb = k < a ? a : b;
     int dW = winDeltaBlockC(ma, mb, mc, maxAllow);
     if (dW >= 1000000) continue;
     int i = k ? p[k - 1] : K, j = k < K ? p[k] : K;
     double z = wv(i, x) + wv(y, j) - wv(i, j) - c0 - price * (double)dC * INV_B - pressure * dW;
     double gumb = -log((rng.range(65536) + 0.5) / 65536.0) * T;
     if (z + gumb > bestSc) { bestSc = z + gumb; bestK = k; }
    }
    if (bestK >= 0) {
     int ma = min(a, bestK), mc = max(b, bestK) - 1, mb = bestK < a ? a : b;
     int pa = ma ? p[ma - 1] : K, x1 = p[ma], xb = p[mb - 1], y1 = p[mb], yc = p[mc], nc = mc + 1 < K ? p[mc + 1] : K;
     uint32_t g1 = jAt(pa, y1) + jAt(yc, x1) + jAt(xb, nc);
     uint32_t h1 = jAt(pa, x1) + jAt(xb, y1) + jAt(yc, nc);
     int dGi = int(g1 & 524287) - int(h1 & 524287);
     int dEi = int(g1 >> 19) - int(h1 >> 19);
     ll dC = (PO[mc + 1] - PO[mb]) * (PP[mb] - PP[ma]) - (PP[mc + 1] - PP[mb]) * (PO[mb] - PO[ma]);
     int dW = winDeltaBlockC(ma, mb, mc, maxAllow);
     if (dW < 1000000 && (curCost + dC <= B || dC <= 0)) {
      double dF = dlogqFast(curGi * 0.001, invQG, dGi * 0.001) - price * (double)dC * INV_B - dEi * 2e-6 - pressure * dW;
      if (dF > 0 || dF + (-log((rng.range(65536) + 0.5) / 65536.0)) * T > 0) {
       applyBlockC(ma, mb, mc, dC, dGi, dEi, dW);
       tryOffer();
      }
     }
    }
   }
   continue;
  }

  // Regular candidate-guided or random block rotation on K super-agents
  int a, b, c;
  if (rng.range(4) != 0) {
   int u = rng.range(K);
   if (cPref[u].empty()) continue;
   int v = cPref[u][rng.range(min((int)cPref[u].size(), 1 + rng.range(12)))];
   int x = pos[u], y = pos[v];
   if (y == x || y == x + 1) continue;
   int gap = 1 + rng.range(min(12, K));
   bool lt = x < y, sd = (rng.next() & 1ULL) != 0;
   int a1 = sd ? x + 1 : max(0, x - gap + 1);
   int b1p = sd ? y : x + 1;
   int c1 = sd ? min(K - 1, y + gap - 1) : y - 1;
   int b2 = sd ? min(x, y + gap) : max(y + 1, x - gap + 1);
   a = lt ? a1 : y; b = lt ? b1p : b2; c = lt ? c1 : x;
  } else {
   int len = 1 + rng.range(min(16, K - 1));
   int d = 1 + rng.range(K - len);
   a = rng.range(K - len - d + 1);
   if (rng.next() & 1ULL) { b = a + len; c = a + len + d - 1; }
   else { b = a + d; c = a + len + d - 1; }
  }
  if (a < 0 || b <= a || c < b || c >= K) continue;
  int pa = a ? p[a - 1] : K, x1 = p[a], xb = p[b - 1], y1 = p[b], yc = p[c], nc = c + 1 < K ? p[c + 1] : K;
  uint32_t g1 = jAt(pa, y1) + jAt(yc, x1) + jAt(xb, nc);
  uint32_t h1 = jAt(pa, x1) + jAt(xb, y1) + jAt(yc, nc);
  int dGi = int(g1 & 524287) - int(h1 & 524287);
  int dEi = int(g1 >> 19) - int(h1 >> 19);
  ll dC = (PO[c + 1] - PO[b]) * (PP[b] - PP[a]) - (PP[c + 1] - PP[b]) * (PO[b] - PO[a]);
  if (curCost + dC > B && dC > 0) continue;
  double dF0 = dlogqFast(curGi * 0.001, invQG, dGi * 0.001) - price * (double)dC * INV_B - dEi * 2e-6;
  double coin = (-log((rng.range(65536) + 0.5) / 65536.0)) * T;
  if (dF0 + coin + pressure * totalWin <= 0) continue;
  int dW = winDeltaBlockC(a, b, c, maxAllow);
  if (dW >= 1000000 || dF0 - pressure * dW + coin <= 0) continue;
  if (!precBlockC(a, b, c)) continue;
  applyBlockC(a, b, c, dC, dGi, dEi, dW);
  tryOffer();
 }

 // Expand bestP (or p repaired) back to original N-agent permutation!
 const vector<int>& srcOrd = bestP.empty() ? p : bestP;
 vector<int> out; out.reserve(N);
 for (int a : srcOrd) for (int x : ch[a].mem) out.push_back(x);
 if (!validOrder(out)) out = repairToward(out);
 if (!validOrder(out)) return {};
 return out;
}

} // namespace multilevel
"""

assert "int main(){" in BASE
code = BASE.replace("int main(){", ml_code + "\nint main(){", 1)

# Hook multilevel right before anneal in main()!
old_anneal_call = """  {
   double cutoff=.82;

   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);"""

new_anneal_call = """  {
   double mlFrac = atof(envs("ML_FRAC", "0.22"));
   int mlMaxL = atoi(envs("ML_MAXL", "4"));
   double mlTax = atof(envs("ML_TAX", "0.20"));
   double mlSlack = atof(envs("ML_SLACK", "0.35"));
   double mlHeat = atof(envs("ML_HEAT", "0.70"));
   int mlTwoLvl = atoi(envs("ML_2LVL", "0"));
   int mlForce = atoi(envs("ML_FORCE", "1"));
   if (N >= 120 && mlFrac > 0.0 && cur.cost <= B) {
    double tML = elapsed() + TL * mlFrac;
    vector<int> mo;
    if (mlTwoLvl) {
     double tMid = elapsed() + TL * mlFrac * 0.55;
     auto mo1 = multilevel::buildCoarseOrder(cur, rng, tMid, mlMaxL + 2, mlTax, mlSlack, nullptr);
     if (!mo1.empty()) mo = multilevel::buildCoarseOrder(cur, rng, tML, max(2, mlMaxL - 1), mlTax, mlSlack, &mo1);
     if (mo.empty()) mo = mo1;
    } else {
     mo = multilevel::buildCoarseOrder(cur, rng, tML, mlMaxL, mlTax, mlSlack, nullptr);
    }
    if (!mo.empty() && validOrder(mo) && fullCost(mo) <= B) {
     double mf = scoreF(mo);
     if (getenv("ML_DBG")) fprintf(stderr, "ML_RESULT seedF=%.6f mlF=%.6f dF=%+.6f dt=%.3fs\\n", cur.F(), mf, mf - cur.F(), elapsed());
     if (mlForce || mf > cur.F()) {
      cur.init(mo);
      offerBest(cur);
     }
    }
   }
   double cutoff=atof(envs("ML_CUT", "0.85"));

   anneal(cur,rng,TL*(N<50?.962:cutoff),mlHeat);"""

assert old_anneal_call in code
code = code.replace(old_anneal_call, new_anneal_call, 1)

# Allow ML_T0_SCALE env var to test warm-starting anneal from the coarse basin without scrambling it!
old_T0 = "double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);"
new_T0 = "double t0s=atof(envs(\"ML_T0S\",\"1.0\")); double T0=adapt?scale*(mainPass?0.38*t0s:0.135):heat*estimateT0(s,rng,1);"
assert old_T0 in code
code = code.replace(old_T0, new_T0, 1)

old_ip = "const double factor=2.09,initprice=0.71,pEnd=0.747;"
new_ip = "const double factor=2.09; const double initprice=atof(envs(\"ML_IP\",\"0.71\")),pEnd=atof(envs(\"ML_PEND\",\"0.747\"));"
assert old_ip in code
code = code.replace(old_ip, new_ip, 1)

fn = "research/experiments/v39_fresh/solver_ml.cpp"
bn = "research/experiments/v39_fresh/solver_ml"
open(fn, "w").write(code)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", fn, "-o", bn])
print("Compiled solver_ml OK!")

# Quick diagnostic on p03_s00, p10_s00, p23_s00:
# Check coarse route F, final F, and edge overlap with v38_original!
for tc in ["p03_s00_N497.in", "p10_s00_N497.in", "p23_s00_N497.in"]:
    p = "bin/cf_local/cases/s1217a/" + tc
    env = os.environ.copy(); env["ROUTE_TL"] = "2.0"; env["ROUTE_RNG"] = "1"; env["ML_DBG"] = "1"
    r_ml = subprocess.run([bn], stdin=open(p), stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=env, text=True)
    open("/tmp/ml.out", "w").write(r_ml.stdout)
    sc_ml = subprocess.check_output(["bin/scorer", p, "/tmp/ml.out"], text=True)
    pts_ml = float([l for l in sc_ml.splitlines() if l.startswith("points:")][0].split()[1])

    env2 = os.environ.copy(); env2["ROUTE_TL"] = "2.0"; env2["ROUTE_RNG"] = "1"
    r_v38 = subprocess.run(["research/experiments/v39_fresh/screen_tmp/bin_v38_original"], stdin=open(p), stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=env2, text=True)
    open("/tmp/v38.out", "w").write(r_v38.stdout)
    sc_v38 = subprocess.check_output(["bin/scorer", p, "/tmp/v38.out"], text=True)
    pts_v38 = float([l for l in sc_v38.splitlines() if l.startswith("points:")][0].split()[1])

    e_ml = set(zip(r_ml.stdout.split(), r_ml.stdout.split()[1:]))
    e_38 = set(zip(r_v38.stdout.split(), r_v38.stdout.split()[1:]))
    ov = len(e_ml & e_38) / max(1, len(e_38)) * 100
    print(f"{tc:16s} {r_ml.stderr.strip():58s} | v38={pts_v38:.4f} ml={pts_ml:.4f} (d={pts_ml-pts_v38:+.4f}) overlap={ov:.1f}%")
