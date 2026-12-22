src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

bqap_fn = r"""
// Fast continuous QAP over the Window-Restricted Birkhoff Polytope (Entropic Mirror Ascent + Sinkhorn GNC)
static inline float fastExpf(float x) {
 if(x < -40.0f) return 0.0f;
 if(x > 40.0f) x = 40.0f;
 // Schraudolph + 2nd-order refinement (~1e-3 rel error, 8x faster than libm expf!)
 float t = x * 1.4426950408889634f;
 float fi = floorf(t);
 float f = t - fi;
 int32_t e = ((int32_t)fi + 127) << 23;
 float p2; memcpy(&p2, &e, 4);
 return p2 * (1.0f + f * (0.69314718f + f * (0.24022651f + f * 0.05550411f)));
}

static vector<int> birkhoffQAPSeed(const vector<int>* warmOrd, double maxTime, double sigmaFrac, double& outMidF) {
 outMidF = -1e18;
 if(N < 30 || N > 505) return {};
 double tStop = elapsed() + maxTime;
 static float X[504][504], Gmat[504][504];
 double sl = 1.0 / max(1.0, QG_EST);
 double invB = INV_B;

 // Build sparse top-40 shifted edges per node (keeping full S*sl - 0.002*R!)
 struct BEdge { int v; float w; };
 vector<vector<BEdge>> topW(N);
 for(int u = 0; u < N; u++) {
  vector<pair<double, int>> cands; cands.reserve(N);
  double meanW = 0; int cnt = 0;
  for(int v = 0; v < N; v++) if(canBeAdj(u, v)) {
   double w = sv(u, v) * sl - 0.002 * rv(u, v);
   meanW += w; cnt++;
   cands.push_back({w, v});
  }
  if(!cnt) continue;
  meanW /= cnt;
  int K = min(40, cnt);
  partial_sort(cands.begin(), cands.begin() + K, cands.end(), greater<>());
  topW[u].reserve(K);
  for(int i = 0; i < K; i++) {
   float dw = (float)(cands[i].first - meanW);
   if(dw > 0) topW[u].push_back({cands[i].second, dw});
  }
 }

 // Initialize X: either gentle Smith Gaussian (cold) or blurred around warmOrd!
 vector<int> initPos(N);
 if(warmOrd && (int)warmOrd->size() == N) {
  for(int k = 0; k < N; k++) initPos[(*warmOrd)[k]] = k;
 } else {
  vector<int> sm(N); iota(sm.begin(), sm.end(), 0);
  sort(sm.begin(), sm.end(), [&](int a, int b){ return (__int128)O[a]*PIN[b] < (__int128)O[b]*PIN[a]; });
  for(int k = 0; k < N; k++) initPos[sm[k]] = k;
 }
 float invSig2 = 0.5f / max(1.0f, (float)(sigmaFrac * N) * (float)(sigmaFrac * N));
 for(int u = 0; u < N; u++) {
  memset(X[u], 0, sizeof(float) * N);
  for(int k = lo[u]; k <= hi[u]; k++) {
   float d = (float)(k - initPos[u]);
   X[u][k] = fastExpf(-d * d * invSig2) + 1e-12f;
  }
 }

 auto sinkhorn = [&](int steps) {
  static float colS[504];
  for(int st = 0; st < steps; st++) {
   for(int u = 0; u < N; u++) {
    float s = 1e-30f; float* xu = X[u];
    for(int k = lo[u]; k <= hi[u]; k++) s += xu[k];
    float inv = 1.0f / s;
    for(int k = lo[u]; k <= hi[u]; k++) xu[k] *= inv;
   }
   memset(colS, 0, sizeof(float) * N);
   for(int u = 0; u < N; u++) {
    const float* xu = X[u];
    for(int k = lo[u]; k <= hi[u]; k++) colS[k] += xu[k];
   }
   for(int k = 0; k < N; k++) colS[k] = colS[k] > 1e-30f ? 1.0f / colS[k] : 0.0f;
   for(int u = 0; u < N; u++) {
    float* xu = X[u];
    for(int k = lo[u]; k <= hi[u]; k++) xu[k] *= colS[k];
   }
  }
 };
 sinkhorn(6);

 vector<float> Of(N), Pf(N), colO(N), colP(N), prefO(N), suffP(N);
 for(int u = 0; u < N; u++) { Of[u] = (float)(double(O[u]) * invB); Pf[u] = (float)PIN[u]; }
 // Collect direct precedence edges
 vector<pair<int,int>> pEdges;
 for(int u = 0; u < N; u++) for(int v : succ[u]) pEdges.push_back({u, v});

 int iters = atoi(envs("V_BQ_IT", "90"));
 double tau0 = 0.004, tau1 = 0.00014;
 for(int it = 0; it < iters; it++) {
  if((it & 7) == 0 && elapsed() >= tStop) break;
  double frac = (double)it / max(1, iters - 1);
  double tau = tau0 * pow(tau1 / tau0, frac);
  float eta = (float)(0.40 / tau);
  float sharp = (float)(0.00045 * frac * frac);

  fill(colO.begin(), colO.end(), 0.0f);
  fill(colP.begin(), colP.end(), 0.0f);
  for(int u = 0; u < N; u++) {
   float ou = Of[u], pu = Pf[u]; const float* xu = X[u];
   for(int k = lo[u]; k <= hi[u]; k++) { colO[k] += ou * xu[k]; colP[k] += pu * xu[k]; }
  }
  float acc = 0.0f; for(int k = 0; k < N; k++) { prefO[k] = acc; acc += colO[k]; }
  acc = 0.0f; for(int k = N - 1; k >= 0; k--) { suffP[k] = acc; acc += colP[k]; }

  for(int u = 0; u < N; u++) {
   float ou = Of[u], pu = Pf[u]; float* gu = Gmat[u]; const float* xu = X[u];
   for(int k = lo[u]; k <= hi[u]; k++) gu[k] = -(prefO[k] * pu + ou * suffP[k]) + sharp * xu[k];
  }
  for(int u = 0; u < N; u++) {
   float* gu = Gmat[u]; const float* xu = X[u];
   int lu = lo[u], hu = hi[u];
   for(const auto& e : topW[u]) {
    int v = e.v; float w = e.w;
    int kL = max(lu, lo[v] - 1), kR = min(hu, hi[v] - 1);
    if(kL > kR) continue;
    const float* xv = X[v]; float* gv = Gmat[v];
    for(int k = kL; k <= kR; k++) { gu[k] += w * xv[k + 1]; gv[k + 1] += w * xu[k]; }
   }
  }
  if(!pEdges.empty()) {
   float mu = (float)(0.003 + 0.025 * frac);
   for(auto [a, b] : pEdges) {
    float sa = 0;
    for(int k = hi[a]; k >= lo[b]; k--) {
     if(k >= lo[a] && k <= hi[a]) sa += X[a][k];
     if(k <= hi[b]) Gmat[b][k] -= mu * sa;
    }
    float sb = 0;
    for(int h = lo[b]; h <= hi[a]; h++) {
     if(h >= lo[b] && h <= hi[b]) sb += X[b][h];
     if(h >= lo[a]) Gmat[a][h] -= mu * sb;
    }
   }
  }
  for(int u = 0; u < N; u++) {
   float* gu = Gmat[u]; float* xu = X[u];
   float mx = -1e30f;
   for(int k = lo[u]; k <= hi[u]; k++) { float v = eta * gu[k]; if(v > mx) mx = v; }
   for(int k = lo[u]; k <= hi[u]; k++) xu[k] = xu[k] * fastExpf(eta * gu[k] - mx) + 1e-25f;
  }
  sinkhorn(3);
 }

 // Exact Hungarian rounding on -log(X[u][k]) preserving ALL windows + chains, then repairToward for precedence!
 vector<double> w((size_t)N * N, 1e6);
 for(int u = 0; u < N; u++)
  for(int k = lo[u]; k <= hi[u]; k++) w[(size_t)u * N + k] = -log((double)X[u][k] + 1e-30);
 auto p = assignment(w, N, 1.0);
 vector<int> ord(N);
 for(int j = 1; j <= N; j++) ord[j - 1] = p[j] - 1;
 if(!validOrder(ord)) ord = repairToward(ord);
 if(validOrder(ord)) outMidF = scoreF(ord);
 return ord;
}
"""

m_tok = "int main(){"
assert m_tok in src
src = src.replace(m_tok, bqap_fn + "\n" + m_tok, 1)

anchor = " if(N>10)jointSeeds(seeds,rng,TL*0.13);"
assert anchor in src
hook = """ if(N>10)jointSeeds(seeds,rng,TL*0.13);
 int bqMode = atoi(envs("V_BQ", "0"));
 if(bqMode > 0 && N >= 50) {
  // Find best current seed for warm-blur option
  int bestIdx = -1; double bestSF = -1e18;
  for(int i=0;i<(int)seeds.size();i++) if(validOrder(seeds[i].second)) {
   ll c = fullCost(seeds[i].second); double f = c<=B ? scoreF(seeds[i].second) : -1e15 - (double)c/B;
   if(f > bestSF) { bestSF = f; bestIdx = i; }
  }
  double t0 = elapsed(), bqF = -1e18;
  vector<int> bqOrd;
  if(bqMode == 1) bqOrd = birkhoffQAPSeed(nullptr, min(0.18, TL*0.09), 1.0, bqF); // cold Smith-bias
  else if(bqMode == 2 && bestIdx >= 0) bqOrd = birkhoffQAPSeed(&seeds[bestIdx].second, min(0.18, TL*0.09), 0.15, bqF); // warm blur 15%
  else if(bqMode == 3) bqOrd = birkhoffQAPSeed(nullptr, min(0.18, TL*0.09), 1.0, bqF); // cold FORCED start!
  if(!bqOrd.empty() && validOrder(bqOrd)) {
   if(bqMode == 3) { seeds.clear(); seeds.push_back({"bqap", bqOrd}); }
   else seeds.push_back({"bqap", bqOrd});
  }
  if(atoi(envs("V_BQ_LOG","0")))
   fprintf(stderr, "BQ mode=%d dt=%.3fs bestOldF=%.5f bqF=%.5f bqC/B=%.4f\\n",
           bqMode, elapsed()-t0, bestSF, bqF, bqOrd.empty()?0.0:(double)fullCost(bqOrd)/B);
 }"""
src = src.replace(anchor, hook, 1)
open("research/experiments/v40_rad/test_bqap_v2.cpp", "w").write(src)
