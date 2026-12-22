import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

# Build a deterministic T=0 VND + LK-Ejection-Chain (chainStep) + Pivot educator!
edu_code = """
static void fastEducate(State& s, RNG& rng, double deadline) {
 if (s.cost > B) return;
 // Initialize auxiliary tables needed by chainStep, Pivot, rerank
 edgePrices(1.0 / max(1.0, Qsum + s.G));
 prepareIncoming();
 initQ(13);
 scal = 0.001 + 38.0 * min(0.01, s.invQG);
 weightR = 0.9; limitR = 0.5; pruneR = 0.7;
 layers = 7; nextK = 30; stepK = 5; invK = 5;
 caution = 0.6; timeoutR = 17;
 extension = 0.0015 * scal; // tiny continuation allowance for deterministic LK search!

 WindowPenalty win;
 fill_n(win.multiplier, N, 4);
 win.init(s);
 win.freeAll = true;
 for (int u = 0; u < N; ++u) if (lo[u] || hi[u] != N - 1) win.freeAll = false;
 // Note: for strict feasibility during T=0 VND, we keep win.total == 0 (or check feasibleBlock)!
 // Wait: chainStep uses w.delta() with pressure! Set huge pressure so chainStep only accepts win.total==0 closures!
 double pressure = 1e3; // forbids any nonzero final window penalty, while allowing intermediate <=8 if closed!

 auto bestRelocatePass = [&](int maxLen) -> bool {
  bool imp = false;
  for (int len = 1; len <= maxLen && elapsed() < deadline; ++len) {
   for (int a = 0; a + len <= N && elapsed() < deadline; ++a) {
    int b = a + len, x = s.p[a], y = s.p[b - 1];
    int lo0 = 0, hi0 = N - len;
    for (int i = a; i < b; ++i) {
     int u = s.p[i];
     lo0 = max(lo0, lo[u] - (i - a));
     hi0 = min(hi0, hi[u] - (i - a));
     for (int v : pred[u]) if (s.pos[v] < a) lo0 = max(lo0, s.pos[v] + 1);
     for (int v : succ[u]) if (s.pos[v] >= b) hi0 = min(hi0, s.pos[v] - len);
    }
    if (lo0 > hi0) continue;
    int l = s.at(a - 1), h = s.at(b);
    auto valE = [&](int i, int j) { uint32_t z = sr(i, j); return int(z & 131071) * s.invQG * .001 - int(z >> 17) * 2e-6; };
    double base = valE(l, x) + valE(y, h) - valE(l, h);
    double alp = INV_B * (s.PP[b] - s.PP[a]), bet = INV_B * (s.PO[b] - s.PO[a]);
    double c0 = base - alp * s.PO[a] + bet * s.PP[a];
    int bestK = -1; double bestZ = c0 + 1e-11;
    for (int k = lo0; k <= hi0 + len; ++k) {
     if (k >= a && k <= b) continue;
     int np = k < a ? k : k - len;
     if (np < lo0 || np > hi0) continue;
     int i = s.at(k - 1), j = s.at(k);
     double z = valE(i, x) + valE(y, j) - valE(i, j) - alp * s.PO[k] + bet * s.PP[k];
     if (z > bestZ) {
      Move m; m.type = 0; m.a = min(a, k); m.c = max(b, k) - 1; m.b = k < a ? a : b;
      deltaBlock(s, m);
      if (deltaF(s, m, 1, 1.0) > 1e-11 && feasibleBlock(s, m)) {
       bestZ = z; bestK = k;
      }
     }
    }
    if (bestK >= 0) {
     Move m; m.type = 0; m.a = min(a, bestK); m.c = max(b, bestK) - 1; m.b = bestK < a ? a : b;
     deltaBlock(s, m);
     if (deltaF(s, m, 1, 1.0) > 1e-11 && feasibleBlock(s, m)) {
      applyMove(s, m);
      imp = true;
     }
    }
   }
  }
  return imp;
 };

 // Candidate-guided 3-opt + LK chainStep pass (deterministic T=0!)
 auto lkPass = [&](double allowDrop) -> int {
  win.init(s); win.total = 0;
  for (int u = 0; u < N; ++u) rerank(s, u);
  int closed = 0;
  static int ord[505];
  iota(ord, ord + N, 0);
  // Sort by worst outgoing edge first!
  sort(ord, ord + N, [&](int a, int b) {
   int pa = s.pos[a], pb = s.pos[b];
   double va = pa + 1 < N ? sv(a, s.p[pa+1]) * s.invQG - 0.002 * rv(a, s.p[pa+1]) - res[a] - bid[s.p[pa+1]] : 0.0;
   double vb = pb + 1 < N ? sv(b, s.p[pb+1]) * s.invQG - 0.002 * rv(b, s.p[pb+1]) - res[b] - bid[s.p[pb+1]] : 0.0;
   return va < vb;
  });
  for (int idx = 0; idx < N && elapsed() < deadline; ++idx) {
   int u = ord[idx];
   int x = s.pos[u];
   int lim = min(PREFN[u], 10);
   bool doneU = false;
   for (int ci = 0; ci < lim && !doneU && elapsed() < deadline; ++ci) {
    int v = PREF[24 * u + ci] & 65535;
    int y = s.pos[v];
    if (y == x || y == x + 1) continue;
    for (int side = 0; side < 2 && !doneU; ++side) {
     for (int gap = 1; gap <= 4 && !doneU; ++gap) {
      bool lt = x < y;
      int a1 = side ? x + 1 : max(0, x - gap + 1), b1p = side ? y : x + 1, c1 = side ? min(N - 1, y + gap - 1) : y - 1;
      int b2 = side ? min(x, y + gap) : max(y + 1, x - gap + 1);
      Move m; m.type = 0;
      m.a = lt ? a1 : y; m.b = lt ? b1p : b2; m.c = lt ? c1 : x;
      if (m.a >= m.b || m.b > m.c) continue;
      deltaBlock(s, m);
      double d = deltaF(s, m, 1, 1.0);
      if (!isfinite(d)) continue;
      if (d > 1e-11 && feasibleBlock(s, m)) {
       turn(s, win, m, 0);
       closed++; doneU = true; break;
      }
      if (d > -allowDrop && d <= 0 && precedenceBlock(s, m)) {
       tick++;
       prevDepth = 5;
       // Check if chainStep closes with strict gain > 0 and win.total == 0!
       if (chainStep(s, win, m, d, 1.0, pressure, prevDepth)) {
        closed++; doneU = true; break;
       }
      }
     }
    }
   }
  }
  return closed;
 };

 // Run VND rounds!
 for (int round = 0; round < 20 && elapsed() < deadline; ++round) {
  bool imp = bestRelocatePass(round == 0 ? 4 : 3);
  int lk = lkPass(1.8 * scal);
  if (!imp && lk == 0) break;
 }
 offerBest(s);
}
"""
assert "int main(){" in src
src = src.replace("int main(){", edu_code + "\nint main(){", 1)

# Replace main's search with fastEducate benchmark on ALL feasible seeds!
hook = """
 if (getenv("TEST_EDU")) {
  double t0 = elapsed();
  State st = cur;
  fastEducate(st, rng, t0 + 0.50);
  double t1 = elapsed();
  fprintf(stderr, "seed=%.4f -> fastEdu=%.4f in %.3fs (valid=%d)\\n",
          100.0*exp(cur.F())/U, 100.0*exp(st.F())/U, t1 - t0, validOrder(st.p) && st.cost <= B);
  // Also run 0.08s Band after fastEdu!
  static Band w;
  w.apply(st, rng, t1 + 0.12);
  fprintf(stderr, "  +0.12s Band -> %.4f (total %.3fs)\\n", 100.0*exp(st.F())/U, elapsed() - t0);
  return 0;
 }
"""
assert "   double cutoff=.82;" in src
src = src.replace("   double cutoff=.82;", hook + "\n   double cutoff=.82;", 1)

open("research/experiments/v39_fresh/solver_fast_edu.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_fast_edu.cpp", "-o", "research/experiments/v39_fresh/solver_fast_edu"])
print("Compiled solver_fast_edu OK!")
