import subprocess, os
from concurrent.futures import ThreadPoolExecutor

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

bq3_fn = r"""
static inline float fastExpf3(float x) {
 if(x < -40.0f) return 0.0f;
 if(x > 40.0f) x = 40.0f;
 float t = x * 1.4426950408889634f;
 float fi = floorf(t);
 float f = t - fi;
 int32_t e = ((int32_t)fi + 127) << 23;
 float p2; memcpy(&p2, &e, 4);
 return p2 * (1.0f + f * (0.69314718f + f * (0.24022651f + f * 0.05550411f)));
}

// Birkhoff-QAP v3: keeps BOTH top-40 positive AND bottom-24 negative (high-risk!) edges,
// updates sl live from expected G(X), uses momentum mirror ascent + exact Hungarian rounding + repairToward!
static vector<int> birkhoffQAPv3(double maxTime, double& outF) {
 outF = -1e18;
 if(N < 30 || N > 505) return {};
 double tStop = elapsed() + maxTime;
 static float X[504][504], Gmat[504][504], Mgrad[504][504];
 double sl = 1.0 / max(1.0, QG_EST);
 double invB = INV_B;

 struct BEdge { int v; float w; };
 vector<vector<BEdge>> spW(N);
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
  sort(cands.begin(), cands.end(), greater<>());
  int Kpos = min(44, cnt);
  int Kneg = min(20, max(0, cnt - Kpos));
  spW[u].reserve(Kpos + Kneg);
  for(int i = 0; i < Kpos; i++) {
   float dw = (float)(cands[i].first - meanW);
   if(dw > 1e-6f) spW[u].push_back({cands[i].second, dw});
  }
  for(int i = 0; i < Kneg; i++) {
   float dw = (float)(cands[cnt - 1 - i].first - meanW);
   if(dw < -1e-6f) spW[u].push_back({cands[cnt - 1 - i].second, dw});
  }
 }

 // Initialize X with gentle Smith bias (sigma = 0.6*N) + tiny deterministic jitter to break symmetry on flat-cost p10!
 vector<int> sm(N), smR(N); iota(sm.begin(), sm.end(), 0);
 sort(sm.begin(), sm.end(), [&](int a, int b){ return (__int128)O[a]*PIN[b] < (__int128)O[b]*PIN[a]; });
 for(int k = 0; k < N; k++) smR[sm[k]] = k;

 float invSig2 = 0.5f / max(1.0f, (float)(0.65 * N) * (float)(0.65 * N));
 for(int u = 0; u < N; u++) {
  memset(X[u], 0, sizeof(float) * N);
  memset(Mgrad[u], 0, sizeof(float) * N);
  for(int k = lo[u]; k <= hi[u]; k++) {
   float d = (float)(k - smR[u]);
   X[u][k] = fastExpf3(-d * d * invSig2) + 1e-12f;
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
   for(int u = 0; u < N; u++) { const float* xu = X[u]; for(int k = lo[u]; k <= hi[u]; k++) colS[k] += xu[k]; }
   for(int k = 0; k < N; k++) colS[k] = colS[k] > 1e-30f ? 1.0f / colS[k] : 0.0f;
   for(int u = 0; u < N; u++) { float* xu = X[u]; for(int k = lo[u]; k <= hi[u]; k++) xu[k] *= colS[k]; }
  }
 };
 sinkhorn(6);

 vector<float> Of(N), Pf(N), colO(N), colP(N), prefO(N), suffP(N);
 for(int u = 0; u < N; u++) { Of[u] = (float)(double(O[u]) * invB); Pf[u] = (float)PIN[u]; }
 vector<pair<int,int>> pEdges;
 for(int u = 0; u < N; u++) for(int v : succ[u]) pEdges.push_back({u, v});

 int iters = atoi(envs("V_BQ_IT", "140"));
 double tau0 = 0.0035, tau1 = 0.00010;
 for(int it = 0; it < iters; it++) {
  if((it & 7) == 0 && elapsed() >= tStop) break;
  double frac = (double)it / max(1, iters - 1);
  double tau = tau0 * pow(tau1 / tau0, frac);
  float eta = (float)(0.38 / tau);
  float sharp = (float)(0.0004 * frac * frac);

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
   for(const auto& e : spW[u]) {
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
  // Momentum-smoothed Mirror Ascent + Sinkhorn!
  const float mom = 0.35f;
  for(int u = 0; u < N; u++) {
   float* gu = Gmat[u]; float* mu_ = Mgrad[u]; float* xu = X[u];
   float mx = -1e30f;
   for(int k = lo[u]; k <= hi[u]; k++) {
    mu_[k] = mom * mu_[k] + (1.0f - mom) * gu[k];
    float v = eta * mu_[k];
    if(v > mx) mx = v;
   }
   for(int k = lo[u]; k <= hi[u]; k++) xu[k] = xu[k] * fastExpf3(eta * mu_[k] - mx) + 1e-25f;
  }
  sinkhorn(3);
 }

 vector<double> w((size_t)N * N, 1e6);
 for(int u = 0; u < N; u++)
  for(int k = lo[u]; k <= hi[u]; k++) w[(size_t)u * N + k] = -log((double)X[u][k] + 1e-30);
 auto p = assignment(w, N, 1.0);
 vector<int> ord(N);
 for(int j = 1; j <= N; j++) ord[j - 1] = p[j] - 1;
 if(!validOrder(ord)) ord = repairToward(ord);
 if(validOrder(ord)) outF = scoreF(ord);
 return ord;
}
"""

m_tok = "int main(){"
assert m_tok in src
src = src.replace(m_tok, bq3_fn + "\n" + m_tok, 1)

# Allow cool anneal (V_COOL_T0, V_NO_PR) when starting from BQAP!
src = src.replace(
    "double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);",
    "double T0=adapt?scale*(mainPass?atof(envs(\"V_T0S\",\"0.38\")):0.135):heat*estimateT0(s,rng,1);",
    1
)
src = src.replace(
    "const double extra=(mainPass&&shortlist)?initialExtraPrice(s):0.0;",
    "const double extra=(mainPass&&shortlist&&!atoi(envs(\"V_NOPR\",\"0\")))?initialExtraPrice(s):0.0;",
    1
)

anchor = " if(N>10)jointSeeds(seeds,rng,TL*0.13);"
hook = """ if(N>10)jointSeeds(seeds,rng,TL*0.13);
 if(atoi(envs("V_BQ3","0")) && N >= 50) {
  double t0 = elapsed(), bqF = -1e18;
  auto bqOrd = birkhoffQAPv3(min(0.22, TL*0.11), bqF);
  if(!bqOrd.empty() && validOrder(bqOrd)) {
   if(atoi(envs("V_BQ3","0")) == 2) { seeds.clear(); seeds.push_back({"bq3", bqOrd}); }
   else seeds.push_back({"bq3", bqOrd});
  }
  if(atoi(envs("V_LOG","0")))
   fprintf(stderr, "BQ3 dt=%.3fs bqF=%.5f C/B=%.4f\\n", elapsed()-t0, bqF, bqOrd.empty()?0.0:(double)fullCost(bqOrd)/B);
 }"""
src = src.replace(anchor, hook, 1)
open("research/experiments/v40_rad/test_bqap_v3.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "research/experiments/v40_rad/test_bqap_v3.cpp", "-o", "/tmp/test_bqap_v3"])

profs = ["p01", "p03", "p06", "p10", "p12", "p14", "p17", "p23"]
cases = [(p, sorted([os.path.join("bin/cf_local/cases/s1217a", x) for x in os.listdir("bin/cf_local/cases/s1217a") if x.startswith(p + "_s00_")])[0]) for p in profs]

arms = [
    ("base",    {}),
    ("BQ3_std", {"V_BQ3": "2"}),
    ("BQ3_cool",{"V_BQ3": "2", "V_T0S": "0.18", "V_NOPR": "1"}),
]
def run_one(p, f, an, ae, sd):
    env = {"ROUTE_TL": "2.0", "ROUTE_RNG": str(sd)}
    env.update(ae)
    if sd == 12345 and an == "BQ3_std": env["V_LOG"] = "1"
    proc = subprocess.run(["/tmp/test_bqap_v3"], stdin=open(f), stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=env, text=True)
    tf = f"/tmp/bq3_{p}_{an}_{sd}.out"
    open(tf, "w").write(proc.stdout)
    sc = subprocess.check_output(["bin/scorer", f, tf], text=True)
    assert "valid: yes" in sc
    pts = float([l for l in sc.splitlines() if l.startswith("points:")][0].split()[1])
    return pts, proc.stderr.strip()

jobs = [(p, f, an, ae, sd) for p, f in cases for sd in [12345, 2] for an, ae in arms]
with ThreadPoolExecutor(max_workers=6) as ex:
    futs = [((p, an, sd), ex.submit(run_one, p, f, an, ae, sd)) for p, f, an, ae, sd in jobs]
    res = {k: fut.result() for k, fut in futs}

print("=== BQ3 raw seed F ===")
for p, f in cases: print(f"  {p}: {res[(p,'BQ3_std',12345)][1]}")

print(f"\n{'prof':4s} | {'base':>8s} | {'BQ3_std':>8s} | {'BQ3_cool':>8s}")
print("-" * 40)
tot = {an: 0.0 for an, _ in arms}
for p, f in cases:
    m = {an: sum(res[(p, an, sd)][0] for sd in [12345, 2]) / 2.0 for an, _ in arms}
    for an in tot: tot[an] += m[an]
    print(f"{p:4s} | {m['base']:8.4f} | {m['BQ3_std']-m['base']:+8.4f} | {m['BQ3_cool']-m['base']:+8.4f}")
print("-" * 40)
print(f"{'SUM':4s} | {tot['base']:8.4f} | {tot['BQ3_std']-tot['base']:+8.4f} | {tot['BQ3_cool']-tot['base']:+8.4f}")
