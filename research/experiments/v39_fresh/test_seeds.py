import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# Add jointCycleCoverSeed + scarcity-guided forward & backward jointSeeds!
seed_code = """
static int SEED_MODE = 0; // 0=orig, 1=add jointCC+scarcity+bwd seeds, 2=ONLY force jointCC seed, 3=also run short Band on best seed

static vector<int> jointCycleCoverSeed(double taxW) {
 int n = N + 1;
 const double FORBID = -1e7;
 vector<double> w((size_t)n * n, FORBID);
 double invQG = 1.0 / QG_EST;
 for (int a = 0; a < N; ++a) for (int b = 0; b < N; ++b) {
  if (!canBeAdj(a, b)) continue;
  w[(size_t)a * n + b] = sv(a, b) * invQG - 0.002 * rv(a, b) - taxW * tax[a][b];
 }
 for (int v = 0; v < N; ++v) {
  if (lo[v] == 0) w[(size_t)N * n + v] = 0;
  if (hi[v] == N - 1) w[(size_t)v * n + N] = 0;
 }
 auto p = assignment(w, n, -1);
 vector<int> nxt(n);
 for (int j = 1; j <= n; ++j) nxt[p[j] - 1] = j - 1;
 // Decompose into path (from N to N) and cycles!
 vector<char> vis(n, 0);
 vector<vector<int>> chains;
 // Path starting at nxt[N]
 {
  vector<int> ch;
  int x = nxt[N];
  vis[N] = 1;
  while (x != N && !vis[x]) { vis[x] = 1; ch.push_back(x); x = nxt[x]; }
  if (!ch.empty()) chains.push_back(std::move(ch));
 }
 // Each remaining cycle: break at its weakest edge (or largest Smith step-up from last to first!)
 for (int s = 0; s < N; ++s) if (!vis[s]) {
  vector<int> cyc;
  int x = s;
  while (!vis[x]) { vis[x] = 1; cyc.push_back(x); x = nxt[x]; }
  int L = (int)cyc.size();
  int bestCut = 0; double bestCutVal = 1e99;
  for (int i = 0; i < L; ++i) {
   int u = cyc[i], v = cyc[(i + 1) % L];
   double val = w[(size_t)u * n + v];
   // Prefer cutting where u has low P/O (late) and v has high P/O (early)
   double smBonus = (double)(O[u] * PIN[v] - O[v] * PIN[u]) * INV_B * 2.0;
   if (val - smBonus < bestCutVal) { bestCutVal = val - smBonus; bestCut = (i + 1) % L; }
  }
  vector<int> ch; ch.reserve(L);
  for (int i = 0; i < L; ++i) ch.push_back(cyc[(bestCut + i) % L]);
  chains.push_back(std::move(ch));
 }
 // Order chains by chain Smith ratio (sum PIN / sum O descending), tie-break by avg (lo+hi)/2!
 struct ChKey { double ratio; double midWin; int idx; };
 vector<ChKey> keys;
 for (int i = 0; i < (int)chains.size(); ++i) {
  ll so = 0, sp = 0; double mw = 0;
  for (int v : chains[i]) { so += O[v]; sp += PIN[v]; mw += 0.5 * (lo[v] + hi[v]); }
  mw /= chains[i].size();
  double r = so > 0 ? (double)sp / (double)so : (sp > 0 ? 1e18 : 0.0);
  keys.push_back({r, mw, i});
 }
 sort(keys.begin(), keys.end(), [](const ChKey& a, const ChKey& b) {
  if (fabs(a.ratio - b.ratio) > 1e-12) return a.ratio > b.ratio;
  return a.midWin < b.midWin;
 });
 vector<int> raw; raw.reserve(N);
 for (auto& k : keys) for (int v : chains[k.idx]) raw.push_back(v);
 return repairToward(raw);
}

static void extraJointSeeds(vector<pair<string,vector<int>>>& seeds, RNG& rng, double deadline) {
 // 1. Joint link+cost Hungarian cycle-cover + chain-Smith ordering!
 for (double tw : {0.25, 0.60, 1.10, 1.80, 3.00}) {
  if (elapsed() > deadline) break;
  auto ord = jointCycleCoverSeed(tw);
  if (validOrder(ord)) seeds.push_back({"jcc", std::move(ord)});
 }
 // 2. Scarcity-adjusted jointSeeds (using weight[last][v] - alpha*bid[v] instead of raw wEdge!)
 vector<ll> extra(N * N), initial(N);
 for (int u = 0; u < N; ++u) for (int v = 0; v < N; ++v) {
  ll inv = max(0LL, O[v] * PIN[u] - O[u] * PIN[v]);
  extra[u * N + v] = inv;
  initial[v] += inv;
 }
 for (double price : {0.3, 0.7, 1.2, 2.0, 4.0}) {
  if (elapsed() > deadline) break;
  auto loss = initial;
  auto value = [&](int last, int v) {
   double link = last < 0 ? -alpha * bid[v] : (sv(last, v) / QG_EST - 0.002 * rv(last, v) - alpha * bid[v] - 0.15 * tax[last][v]);
   return link - price * double(loss[v]) / B + 0.04 * rng.uni() / N;
  };
  auto picked = [&](int u) { for (int v = 0; v < N; ++v) loss[v] -= extra[u * N + v]; };
  auto ord = listSchedule(value, picked);
  if (validOrder(ord)) seeds.push_back({"jscarce", std::move(ord)});
 }
}
"""
assert "struct LinkHistory{" in src
src = src.replace("struct LinkHistory{", seed_code + "\nstruct LinkHistory{", 1)

init_s = """const double TL=atof(envs("ROUTE_TL","4.75"));
 SEED_MODE = atoi(envs("SEED_MODE", "0"));
"""
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_s, 1)

old_js = " if(N>10)jointSeeds(seeds,rng,TL*0.13);"
new_js = """ if(N>10)jointSeeds(seeds,rng,TL*0.13);
 if(N>10 && SEED_MODE >= 1) extraJointSeeds(seeds, rng, TL*0.18);"""
assert old_js in src
src = src.replace(old_js, new_js, 1)

# Optional diagnostic print of seed scores when SEED_DIAG=1
old_best_seed = """ for(auto&[name,p]:seeds){
  if(!validOrder(p))continue;
  ll c=fullCost(p);
  double f=scoreF(p);
  bool better=!have||(c<=B&&(bestSeedCost>B||f>bestSeedF))||(c>B&&bestSeedCost>B&&c<bestSeedCost);
  if(better){
   cur.init(p);
   have=true;
   bestSeedF=f;
   bestSeedCost=c;
  }
 }"""
new_best_seed = """ string bestName = "";
 for(auto&[name,p]:seeds){
  if(!validOrder(p))continue;
  ll c=fullCost(p);
  double f=scoreF(p);
  if(getenv("SEED_DIAG")) fprintf(stderr, "  seed %-8s valid=1 C/B=%.4f pts=%7.4f\\n", name.c_str(), (double)c/B, 100.0*exp(f)/U);
  if(SEED_MODE == 2 && name != "jcc") continue;
  bool better=!have||(c<=B&&(bestSeedCost>B||f>bestSeedF))||(c>B&&bestSeedCost>B&&c<bestSeedCost);
  if(better){
   cur.init(p);
   have=true;
   bestSeedF=f;
   bestSeedCost=c;
   bestName=name;
  }
 }
 if(getenv("SEED_DIAG")) fprintf(stderr, "  --> PICKED %-8s pts=%7.4f t=%.3fs\\n", bestName.c_str(), 100.0*exp(bestSeedF)/U, elapsed());"""
assert old_best_seed in src
src = src.replace(old_best_seed, new_best_seed, 1)

open("research/experiments/v39_fresh/solver_seeds.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_seeds.cpp", "-o", "research/experiments/v39_fresh/solver_seeds"])
print("Compiled solver_seeds OK!")
