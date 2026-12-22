import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# 1. Add anneal temperature/factor/initprice hooks (default 1.0 = exact v38)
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

# 2. Add HGS-PR (Diverse Elite Pool + Guided Path Relinking + Cold Education) before main()
hgs_code = """
static int HGS_POP = 3;         // number of initial diverse parents
static double HGS_P1_END = 0.56;// end of Phase 1 (initial population)
static double HGS_END = 0.90;   // end of Phase 2 (PR + education), rest is Trellis+Band+polish
static int HGS_GEN = 3;         // number of PR+education generations
static double HGS_ET0 = 0.30;   // education T0 scale
static double HGS_ETES = 0.55;  // education Tend scale
static double HGS_EFAC = 0.40;  // education target acceptance scale
static double HGS_EIPS = 0.05;  // education initprice scale
static double HGS_P1T0 = 1.0;   // phase-1 T0 scale

struct Elite {
 State s;
 double f;
 vector<int> nxt;
 void buildNxt() {
  nxt.assign(N, -1);
  for (int i = 0; i + 1 < N; ++i) nxt[s.p[i]] = s.p[i + 1];
 }
};

static int edgeOverlap(const vector<int>& p, const vector<int>& nxtT) {
 int c = 0;
 for (int i = 0; i + 1 < N; ++i) if (nxtT[p[i]] == p[i + 1]) c++;
 return c;
}

// Guided Path Relinking from A toward B, collecting best intermediate states!
static void pathRelinkCollect(const Elite& A, const Elite& Bp, RNG& rng,
                              const vector<Elite>& pool,
                              vector<pair<double, vector<int>>>& cands, double stopTime) {
 State s = A.s;
 const auto& nxtB = Bp.nxt;
 int initOvB = edgeOverlap(s.p, nxtB);
 int diffTotal = (N - 1) - initOvB;
 if (diffTotal < 16) return;

 double bestBktF[3] = {-1e99, -1e99, -1e99};
 vector<int> bestBktP[3];
 int minDist = max(14, diffTotal / 6);

 vector<pair<int,int>> miss;
 miss.reserve(N);

 for (int step = 0; step < 120 && elapsed() < stopTime; ++step) {
  miss.clear();
  for (int i = 0; i + 1 < N; ++i) {
   int u = Bp.s.p[i], v = Bp.s.p[i + 1];
   int pu = s.pos[u];
   if (pu + 1 >= N || s.p[pu + 1] != v) miss.push_back({u, v});
  }
  if ((int)miss.size() <= 4) break;

  Move bestM; bool haveM = false;
  double bestScore = -1e99;
  int nMiss = (int)miss.size();
  int sampleLim = min(nMiss, 48);
  for (int t = 0; t < sampleLim; ++t) {
   auto [u, v] = miss[nMiss <= 48 ? t : rng.range(nMiss)];
   int x = s.pos[u], y = s.pos[v];
   if (x == y || x + 1 == y) continue;

   int fwdB = 1;
   while (y + fwdB < N && nxtB[s.p[y + fwdB - 1]] == s.p[y + fwdB] && fwdB < 20) fwdB++;
   int bwdB = 1;
   while (x - bwdB >= 0 && nxtB[s.p[x - bwdB]] == s.p[x - bwdB + 1] && bwdB < 20) bwdB++;

   int lensY[2] = {fwdB, 1};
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
    int brkB = 0;
    if (m.a > 0 && nxtB[s.p[m.a - 1]] == s.p[m.a]) brkB++;
    if (nxtB[s.p[m.b - 1]] == s.p[m.b]) brkB++;
    if (m.c + 1 < N && nxtB[s.p[m.c]] == s.p[m.c + 1]) brkB++;
    double sc = d - 0.002 * brkB;
    if (sc > bestScore && feasibleBlock(s, m)) { bestScore = sc; bestM = m; haveM = true; }
   }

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
    int brkB = 0;
    if (m.a > 0 && nxtB[s.p[m.a - 1]] == s.p[m.a]) brkB++;
    if (nxtB[s.p[m.b - 1]] == s.p[m.b]) brkB++;
    if (m.c + 1 < N && nxtB[s.p[m.c]] == s.p[m.c + 1]) brkB++;
    double sc = d - 0.002 * brkB;
    if (sc > bestScore && feasibleBlock(s, m)) { bestScore = sc; bestM = m; haveM = true; }
   }
  }
  if (!haveM) break;
  applyMove(s, bestM);
  int ovA = edgeOverlap(s.p, A.nxt), ovB = edgeOverlap(s.p, nxtB);
  if ((N - 1 - ovA) >= minDist && (N - 1 - ovB) >= minDist) {
   double f = s.F();
   double prog = double(ovB - initOvB) / max(1, diffTotal);
   int bkt = prog < 0.36 ? 0 : (prog < 0.66 ? 1 : 2);
   if (f > bestBktF[bkt]) { bestBktF[bkt] = f; bestBktP[bkt] = s.p; }
  }
 }
 for (int b = 0; b < 3; ++b) if (!bestBktP[b].empty()) {
  // Check minimum distance to ALL existing elites in pool!
  int md = N;
  for (const auto& e : pool) md = min(md, (N - 1) - edgeOverlap(bestBktP[b], e.nxt));
  if (md >= 12) cands.push_back({bestBktF[b], std::move(bestBktP[b])});
 }
}
"""
assert "int main(){" in src
src = src.replace("int main(){", hgs_code + "\nint main(){", 1)

# Init env knobs in main
init_hgs = """const double TL=atof(envs("ROUTE_TL","4.75"));
 HGS_POP    = atoi(envs("HGS_POP", "3"));
 HGS_P1_END = atof(envs("HGS_P1_END", "0.56"));
 HGS_END    = atof(envs("HGS_END", "0.90"));
 HGS_GEN    = atoi(envs("HGS_GEN", "3"));
 HGS_ET0    = atof(envs("HGS_ET0", "0.30"));
 HGS_ETES   = atof(envs("HGS_ETES", "0.55"));
 HGS_EFAC   = atof(envs("HGS_EFAC", "0.40"));
 HGS_EIPS   = atof(envs("HGS_EIPS", "0.05"));
 HGS_P1T0   = atof(envs("HGS_P1T0", "1.00"));
"""
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_hgs, 1)

# Replace main's single anneal block when N >= 120 && HGS_POP >= 2 && cur.cost <= B!
old_main_block = """   double cutoff=.82;

   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   cur=BEST.p.empty()?cur:BEST;

   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    static Band w;
    w.apply(cur,rng,TL*.98);
   }"""

new_main_block = """   double cutoff=.82;
   if (N >= 120 && HGS_POP >= 2 && cur.cost <= B) {
    // Collect diverse feasible seeds (sorted by F descending, keeping distinct ones)
    vector<pair<double, vector<int>>> feasSeeds;
    for (auto& [name, p] : seeds) {
     if (!validOrder(p)) continue;
     if (fullCost(p) <= B) feasSeeds.push_back({scoreF(p), p});
    }
    sort(feasSeeds.begin(), feasSeeds.end(), [](auto& a, auto& b){ return a.first > b.first; });
    vector<vector<int>> startPool;
    startPool.push_back(cur.p);
    for (auto& [sf, sp] : feasSeeds) {
     if ((int)startPool.size() >= HGS_POP) break;
     // Prefer seeds that differ from already selected starts
     bool dup = false;
     for (auto& ex : startPool) {
      int same = 0; for (int i = 0; i < N; ++i) same += (ex[i] == sp[i]);
      if (same > N * 85 / 100) { dup = true; break; }
     }
     if (!dup) startPool.push_back(sp);
    }
    while ((int)startPool.size() < HGS_POP) startPool.push_back(cur.p);

    State globalBest = cur;
    double globalBestF = cur.F();
    vector<Elite> pool;

    // Phase 1: Build HGS_POP diverse fast-educated elites!
    double tStartP1 = elapsed();
    double p1Slice = max(0.05, (TL * HGS_P1_END - tStartP1) / HGS_POP);
    for (int pi = 0; pi < HGS_POP && elapsed() < TL * HGS_P1_END; ++pi) {
     State st; st.init(startPool[pi]);
     BEST = st; BEST_F = st.F();
     flow = Flow{};
     // Keep Trellis saving across all elites? Reset net.next so every elite contributes!
     net.next = net.start;
     CUR_T0S = HGS_P1T0; CUR_TES = 1.0; CUR_IPS = 1.0; CUR_FAC = 1.0;
     double dl = min(TL * HGS_P1_END, tStartP1 + (pi + 1) * p1Slice);
     anneal(st, rng, dl, .7);
     State res = BEST.p.empty() ? st : BEST;
     if (res.cost <= B) {
      if (res.F() > globalBestF) { globalBest = res; globalBestF = res.F(); }
      Elite el{res, res.F(), {}};
      el.buildNxt();
      pool.push_back(std::move(el));
     }
    }

    // Phase 2: Generational Path Relinking + Cold-Descent Education!
    double tStartP2 = elapsed();
    double p2Slice = max(0.03, (TL * HGS_END - tStartP2) / max(1, HGS_GEN));
    for (int g = 0; g < HGS_GEN && (int)pool.size() >= 2 && elapsed() < TL * HGS_END; ++g) {
     double genEnd = min(TL * HGS_END, tStartP2 + (g + 1) * p2Slice);
     // Sort pool by score descending
     sort(pool.begin(), pool.end(), [](const Elite& a, const Elite& b){ return a.f > b.f; });
     // Run Path Relinking on best pairs (budget <= 15% of slice, max 0.04s)
     double prStop = min(genEnd - 0.02, elapsed() + min(0.04, 0.15 * p2Slice));
     vector<pair<double, vector<int>>> cands;
     int P = min((int)pool.size(), 4);
     for (int i = 0; i < P && elapsed() < prStop; ++i) {
      for (int j = i + 1; j < P && elapsed() < prStop; ++j) {
       pathRelinkCollect(pool[i], pool[j], rng, pool, cands, prStop);
       pathRelinkCollect(pool[j], pool[i], rng, pool, cands, prStop);
      }
     }
     State child;
     if (!cands.empty()) {
      // Pick highest-scoring diverse intermediate midpoint!
      auto bestIt = max_element(cands.begin(), cands.end(), [](auto& a, auto& b){ return a.first < b.first; });
      child.init(bestIt->second);
     } else {
      // Fallback: warm intensify from best elite
      child = pool[0].s;
     }
     BEST = child; BEST_F = child.F();
     flow = Flow{};
     net.next = net.start;
     CUR_T0S = HGS_ET0; CUR_TES = HGS_ETES; CUR_IPS = HGS_EIPS; CUR_FAC = HGS_EFAC;
     anneal(child, rng, genEnd, .7);
     State res = BEST.p.empty() ? child : BEST;
     if (res.cost <= B) {
      if (res.F() > globalBestF) { globalBest = res; globalBestF = res.F(); }
      Elite el{res, res.F(), {}};
      el.buildNxt();
      // Insert into pool if distinct enough or beats best, keeping max 5 elites
      int minD = N;
      for (const auto& e : pool) minD = min(minD, (N - 1) - edgeOverlap(el.s.p, e.nxt));
      if (minD >= 15 || el.f > pool[0].f + 1e-12) {
       pool.push_back(std::move(el));
       sort(pool.begin(), pool.end(), [](const Elite& a, const Elite& b){ return a.f > b.f; });
       if ((int)pool.size() > 5) pool.pop_back();
      }
     }
    }

    CUR_T0S = 1.0; CUR_TES = 1.0; CUR_IPS = 1.0; CUR_FAC = 1.0;
    BEST = globalBest; BEST_F = globalBestF;
    cur = globalBest;
    if (!BEST.p.empty()) {
     double tm = elapsed();
     if (net.n) net.solve(cur, min(TL * .945, tm + TL * 0.04));
     static Band w;
     w.apply(cur, rng, TL * .985);
    }
   } else {
    anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
    cur=BEST.p.empty()?cur:BEST;

    if(N>=50&&!BEST.p.empty()){
     double tm=elapsed();
     if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
     static Band w;
     w.apply(cur,rng,TL*.98);
    }
   }"""
assert old_main_block in src
src = src.replace(old_main_block, new_main_block, 1)

open("research/experiments/v39_fresh/solver_hgs.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_hgs.cpp", "-o", "research/experiments/v39_fresh/solver_hgs"])
print("Compiled solver_hgs OK!")
