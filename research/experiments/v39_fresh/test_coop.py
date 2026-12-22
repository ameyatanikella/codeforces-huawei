import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# Asymmetric Cooperative Memetic (HGS-Coop):
# Main Walker runs 0 -> COOP_END * TL (e.g. 0.90), while a lightweight Scout Walker runs in parallel slices
# taking only SCOUT_FRAC (e.g. 12% or 18%) of CPU from a DIFFERENT seed!
# They share:
#  - Consensus Edge Memory (recent / popFreq -> guides proposals & Band, NOT Trellis splicing!)
#  - Periodic Guided Path Relinking (at frac = 0.50, 0.70) to inject strictly better hybrid basins!
# Strictly NO 2-way annealing split & Trellis splicing, NO directed successor-cycle inheritance!

coop_code = r'''
static double COOP_CUT = 0.88;
static double COOP_SCOUT = 0.14; // fraction of anneal time given to Scout bursts (0 = off)
static int COOP_PR = 1;          // run Path Relinking between Main & Scout?
static int COOP_SHARE_REC = 1;   // share Scout's strong edges into recent?
static int COOP_NET_BAND = 1;    // v39 net.p-guided Band?
static uint16_t netEdgeFreq[505][505];
static int netEdgeTotal = 0;

static void buildNetEdges() {
 if (!net.n) { netEdgeTotal = 0; return; }
 for (int i = 0; i < N; ++i) memset(netEdgeFreq[i], 0, sizeof(uint16_t) * N);
 for (int r = 0; r < net.n; ++r) {
  const int16_t* row = net.p[r];
  for (int k = 0; k + 1 < N; ++k) netEdgeFreq[row[k]][row[k + 1]]++;
 }
 netEdgeTotal = net.n;
}

static inline double netStrength(int a, int b) {
 if (a < 0 || b < 0 || a >= N || b >= N || !netEdgeTotal) return 0.0;
 return min(1.0, double(netEdgeFreq[a][b]) / netEdgeTotal);
}

// Guided Path Relinking from A toward B, returning the best feasible intermediate/endpoint route
static vector<int> pathRelinkBest(const State& sA, const State& sB, RNG& rng, double stopTime) {
 State s = sA;
 vector<int> nxtB(N, -1), nxtA(N, -1);
 for (int i = 0; i + 1 < N; ++i) { nxtB[sB.p[i]] = sB.p[i + 1]; nxtA[sA.p[i]] = sA.p[i + 1]; }
 auto countOv = [&](const State& st, const vector<int>& nxtT) {
  int c = 0; for (int i = 0; i + 1 < N; ++i) if (nxtT[st.p[i]] == st.p[i + 1]) c++; return c;
 };
 int initOvB = countOv(s, nxtB);
 int diffTotal = (N - 1) - initOvB;
 if (diffTotal < 16) return {};
 int minDist = max(12, diffTotal / 6);

 double bestF = -1e99;
 vector<int> bestP;
 vector<pair<int,int>> miss; miss.reserve(N);

 for (int step = 0; step < 90 && elapsed() < stopTime; ++step) {
  miss.clear();
  for (int i = 0; i + 1 < N; ++i) {
   int u = sB.p[i], v = sB.p[i + 1], pu = s.pos[u];
   if (pu + 1 >= N || s.p[pu + 1] != v) miss.push_back({u, v});
  }
  if ((int)miss.size() <= 4) break;
  Move bestM; bool haveM = false; double bestSc = -1e99;
  int nMiss = (int)miss.size(), lim = min(nMiss, 40);
  for (int t = 0; t < lim; ++t) {
   auto [u, v] = miss[nMiss <= 40 ? t : rng.range(nMiss)];
   int x = s.pos[u], y = s.pos[v];
   if (x == y || x + 1 == y) continue;
   int fwdB = 1; while (y + fwdB < N && nxtB[s.p[y + fwdB - 1]] == s.p[y + fwdB] && fwdB < 18) fwdB++;
   int bwdB = 1; while (x - bwdB >= 0 && nxtB[s.p[x - bwdB]] == s.p[x - bwdB + 1] && bwdB < 18) bwdB++;
   for (int li = 0; li < (fwdB == 1 ? 1 : 2); ++li) {
    int len = li ? 1 : fwdB; if (y + len > N) continue;
    Move m; m.type = 0;
    if (x < y) { m.a = x + 1; m.b = y; m.c = y + len - 1; }
    else { if (y + len > x + 1) continue; m.a = y; m.b = y + len; m.c = x; }
    if (m.a >= m.b || m.b > m.c) continue;
    deltaBlock(s, m); double d = deltaF(s, m, 1, 1.0); if (!isfinite(d)) continue;
    int brk = (m.a > 0 && nxtB[s.p[m.a - 1]] == s.p[m.a]) + (nxtB[s.p[m.b - 1]] == s.p[m.b]) + (m.c + 1 < N && nxtB[s.p[m.c]] == s.p[m.c + 1]);
    double sc = d - 0.002 * brk;
    if (sc > bestSc && feasibleBlock(s, m)) { bestSc = sc; bestM = m; haveM = true; }
   }
   for (int li = 0; li < (bwdB == 1 ? 1 : 2); ++li) {
    int len = li ? 1 : bwdB; if (x - len + 1 < 0) continue;
    Move m; m.type = 0;
    if (x < y) { m.a = x - len + 1; m.b = x + 1; m.c = y - 1; }
    else { if (x - len + 1 < y) continue; m.a = y; m.b = x - len + 1; m.c = x; }
    if (m.a >= m.b || m.b > m.c) continue;
    deltaBlock(s, m); double d = deltaF(s, m, 1, 1.0); if (!isfinite(d)) continue;
    int brk = (m.a > 0 && nxtB[s.p[m.a - 1]] == s.p[m.a]) + (nxtB[s.p[m.b - 1]] == s.p[m.b]) + (m.c + 1 < N && nxtB[s.p[m.c]] == s.p[m.c + 1]);
    double sc = d - 0.002 * brk;
    if (sc > bestSc && feasibleBlock(s, m)) { bestSc = sc; bestM = m; haveM = true; }
   }
  }
  if (!haveM) break;
  applyMove(s, bestM);
  if (s.cost <= B) offerBest(s);
  int dA = (N - 1) - countOv(s, nxtA), dB = (N - 1) - countOv(s, nxtB);
  if (dA >= minDist && dB >= minDist && s.cost <= B && s.F() > bestF) {
   bestF = s.F(); bestP = s.p;
  }
 }
 return bestP;
}
'''

assert "static void anneal(" in src
src = src.replace("static void anneal(", coop_code + "\nstatic void anneal(", 1)

# Wire v39 net.p-guided Band inside Band::select and Band::prepare when COOP_NET_BAND == 1
assert "cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*memory0.strength(a,b);" in src
src = src.replace(
    "cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*memory0.strength(a,b);",
    "cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*(COOP_NET_BAND&&netEdgeTotal?netStrength(a,b):memory0.strength(a,b));", 1
)
assert "double delta=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];value[i][j]=delta/unit;" in src
src = src.replace(
    "double delta=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];value[i][j]=delta/unit;",
    "double delta=arc(d.last,job[j].from)-prior[j]+share[j?j-1:m]-share[i];value[i][j]=delta/unit;\n    if(COOP_NET_BAND&&netEdgeTotal&&j!=m&&j!=i&&j!=k){double ns=rev?netStrength(job[j].from,d.last):netStrength(d.last,job[j].from); if(ns>0.01) delta+=0.12*unit*ns;}", 1
)

# Add Scout walker inside anneal! (Only runs when COOP_SCOUT > 0 && mainPass && shortlist && N >= 120)
# How does Scout run cleanly with ZERO distortion of Main Walker?
# We store a second lightweight State `scout`, WindowPenalty `sWin`, and `scoutSeed` (initialized from a distinct feasible seed!),
# and every 16384 iters during frac in [0.05, 0.72], Scout runs a burst of `burstIters` fast moves (NO chainStep/Pivot overhead,
# just fast quick/fan/braid/heatBath at 1.25x Main's temperature!) taking COOP_SCOUT of wall time!
# At frac = 0.50 and 0.68, if scout is feasible (or repaired), we share scout's peak into `recent` AND run Path Relinking!

scout_decl = """
 State scout;
 WindowPenalty sWin;
 State scoutBest; double scoutBestF = -1e99;
 bool hasScout = false;
 double nextPr = 0.52;
 if (mainPass && shortlist && COOP_SCOUT > 0.0 && N >= 120 && s.cost <= B) {
  // Build a diverse starting state for Scout by perturbing s with a quick Smith/link variation
  hasScout = true;
  scout = s;
  // Perturb scout with ~40 random feasible local rotations so it starts in a different neighborhood!
  for (int t = 0; t < 60; ++t) {
   Move m;
   if (!propose(scout, rng, m, 0)) continue;
   if (feasibleMove(scout, m) && scout.cost + m.dC <= B) applyMove(scout, m);
  }
  fill_n(sWin.multiplier, N, 4);
  sWin.init(scout);
  sWin.freeAll = win.freeAll;
  scoutBest = scout; scoutBestF = scout.F();
 }
"""
assert " double nextMerge=.625;" in src
src = src.replace(" double nextMerge=.625;", " double nextMerge=.625;\n" + scout_decl, 1)

scout_step = """
   if (hasScout && frac >= 0.04 && frac < 0.74 && (iters & 16383) == 8192) {
    // Run a short Scout burst using ~COOP_SCOUT of wall time!
    double burstT = min(deadline - t, COOP_SCOUT * 0.025 * (deadline - start));
    double bStop = t + burstT;
    double sInvT = invT * 0.80; // slightly hotter explorer!
    double sPress = pressure * 0.90;
    for (int sit = 0; sit < 40000; ++sit) {
     if ((sit & 511) == 0 && elapsed() >= bStop) break;
     Move sm; double sc = -1;
     if ((rng.s >> 60) < 1u) { if (!four(scout, rng, sm, width, bias)) continue; }
     else if ((int)(rng.s >> 48 & 15) < chance) { if (!fan(scout, rng, sm, sInvT, price, sPress * min(10, sWin.total), sc)) continue; }
     else if (!quick(scout, rng, sm)) continue;
     double sd = deltaF(scout, sm, 1, price);
     int sold = sWin.before(sm);
     double scoin = sc >= 0 ? sc : coins[rng.next() & 4095] / sInvT;
     if (sd + scoin + sPress * sold <= 0) continue;
     auto srej = [&](int x) { return sd + scoin <= sPress * x; };
     int sdiff = sWin.delta(scout, sm, sold, srej);
     if (sdiff == WindowPenalty::forbidden || srej(sdiff)) continue;
     if (!(sm.type == 2 ? fourPrec(scout, sm) : sm.type ? precedenceSwap(scout, sm) : precedenceBlock(scout, sm))) continue;
     if (!sm.type) turn(scout, sWin, sm, sdiff); else { applyMove(scout, sm); sWin.update(scout, sm, sdiff); }
     if (!sWin.total && scout.cost <= B) {
      offerBest(scout);
      double sf = scout.F();
      if (sf > scoutBestF) { scoutBestF = sf; scoutBest = scout; }
     }
    }
    if (COOP_SHARE_REC && !scoutBest.p.empty() && scoutBestF > -1e90) {
     // Share Scout's best edges into recent LinkHistory so Main Walker can exploit Scout's discoveries!
     recent.save(scoutBest);
    }
    if (COOP_PR && frac >= nextPr && !BEST.p.empty() && !scoutBest.p.empty()) {
     nextPr += 0.16;
     auto mid = pathRelinkBest(BEST, scoutBest, rng, elapsed() + 0.015);
     if (!mid.empty()) {
      State ms; ms.init(mid);
      if (ms.cost <= B) {
       offerBest(ms);
       // Put the hybrid midpoint into Scout so Scout explores the hybrid basin!
       scout = ms; sWin.total = 0; sWin.init(scout);
       scoutBest = ms; scoutBestF = ms.F();
      }
     }
    }
   }
"""
assert "   if(mainPass&&shortlist)net.save(s,frac);" in src
src = src.replace("   if(mainPass&&shortlist)net.save(s,frac);", "   if(mainPass&&shortlist)net.save(s,frac);\n" + scout_step, 1)

# Init env knobs & buildNetEdges before Band
init_c = """const double TL=atof(envs("ROUTE_TL","4.75"));
 COOP_CUT       = atof(envs("COOP_CUT", "0.88"));
 COOP_SCOUT     = atof(envs("COOP_SCOUT", "0.14"));
 COOP_PR        = atoi(envs("COOP_PR", "1"));
 COOP_SHARE_REC = atoi(envs("COOP_SHARE_REC", "1"));
 COOP_NET_BAND  = atoi(envs("COOP_NET_BAND", "1"));
"""
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_c, 1)
assert "   double cutoff=.82;" in src
src = src.replace("   double cutoff=.82;", "   double cutoff=COOP_CUT;", 1)
assert "    static Band w;\n    w.apply(cur,rng,TL*.98);" in src
src = src.replace(
    "    static Band w;\n    w.apply(cur,rng,TL*.98);",
    "    if(COOP_NET_BAND)buildNetEdges();\n    static Band w;\n    w.apply(cur,rng,TL*.98);", 1
)

open("research/experiments/v39_fresh/solver_coop.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_coop.cpp", "-o", "research/experiments/v39_fresh/solver_coop"])
print("Compiled solver_coop OK!")
