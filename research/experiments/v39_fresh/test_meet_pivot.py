import subprocess, glob, os, re, concurrent.futures

src = open('research/sources/former_names/solver_v38_original.cpp').read()
idx = src.index('// Multi-Agent Collaboration Routing v38.')
base = src[:idx]

meet_code = r'''
// Exact Meet-in-the-Middle Double-Rotation (MeetPivot):
// Given candidate edge u -> v with pu = pos[u] < pv = pos[v] (pv - pu >= 2),
// choose meeting cut h in [pu+1, pv] (strictly inside: pu+1 < h < pv so BOTH sides rotate!)
// Left side rotates [a, pu+1) right to h -> u lands at h-1.
// Right side rotates [pv, c) left to h -> v lands at h.
// Left and right cost, window, and precedence checks are 100% independent!
static bool meetPivotSweep(State& s, int& hitsOut, int& blockedBothOut) {
 WindowPenalty w;
 w.freeAll = true;
 for (int u = 0; u < N; ++u) if (lo[u] || hi[u] != N - 1) w.freeAll = false;
 fill_n(w.multiplier, N, 4);
 w.init(s);

 double slope = s.invQG * 0.001;
 bool anyImp = false;
 hitsOut = 0; blockedBothOut = 0;

 struct Opt { ll cost; double key; int cut, gain, risk, diff; };

 for (int u = 0; u < N; ++u) {
  int pu = s.pos[u];
  for (int idx = 0; idx < min(12, PREFN[u]); ++idx) {
   int v = PREF[24 * u + idx] & 65535;
   int pv = s.pos[v];
   if (pv <= pu + 2) continue;
   // Check if both single-sided moves are window-blocked
   if (pv - 1 > hi[u] && pu + 1 < lo[v]) blockedBothOut++;

   int hLo = max(pu + 2, lo[v]);
   int hHi = min(pv - 1, hi[u] + 1);
   if (hLo > hHi) continue;

   // Pick up to 3 candidate meeting cuts h in [hLo, hHi]:
   // (1) min prof[u][h-1]+prof[v][h], (2) weakest existing junction, (3) midpoint
   int candH[3], nc = 0;
   {
    // Weakest existing junction in [hLo, hHi]
    int bestH = -1; double worstEv = 1e9;
    for (int h = hLo; h <= hHi; ++h) {
     uint32_t e = junction[s.p[h - 1]][s.p[h]];
     double ev = (e & 524287) * slope - (e >> 19) * 2e-6;
     if (ev < worstEv) { worstEv = ev; bestH = h; }
    }
    if (bestH > 0) candH[nc++] = bestH;
   }
   {
    // Best cost-profile slot h in [hLo, hHi]
    int bestH = -1; ll bestP = (1LL << 62);
    for (int h = hLo; h <= hHi; ++h) {
     if (h - 1 >= lowP[u] && h - 1 <= highP[u] && h >= lowP[v] && h <= highP[v]) {
      ll sc = prof[u][h - 1] + prof[v][h];
      if (sc < bestP) { bestP = sc; bestH = h; }
     }
    }
    if (bestH > 0 && (nc == 0 || bestH != candH[0])) candH[nc++] = bestH;
   }
   int midH = (hLo + hHi) / 2;
   if ((nc == 0 || midH != candH[0]) && (nc < 2 || midH != candH[1])) candH[nc++] = midH;

   for (int ci = 0; ci < nc; ++ci) {
    int h = candH[ci];
    int f = s.p[h - 1], t = s.p[h];
    uint32_t base = junction[f][t], newE = junction[u][v];
    int cg = int(newE & 524287) - int(base & 524287);
    int cr = int(newE >> 19) - int(base >> 19);

    // Enumerate left rotations [a, pu+1, h) for lenL = 1..8
    Opt L[10], R[10]; int nL = 0, nR = 0;
    for (int len = 1; len <= min(8, pu + 1); ++len) {
     int a = pu + 1 - len;
     Move m; m.type = 0; m.a = a; m.b = pu + 1; m.c = h - 1;
     if (!feasibleBlock(s, m)) {
      if (!precedenceBlock(s, m)) break;
      continue;
     }
     int p = a ? s.p[a - 1] : N;
     uint32_t oldJ = junction[p][s.p[a]] + junction[u][s.p[pu + 1]];
     uint32_t newJ = junction[p][s.p[pu + 1]] + junction[f][s.p[a]];
     int g = int(newJ & 524287) - int(oldJ & 524287);
     int r = int(newJ >> 19) - int(oldJ >> 19);
     ll dc = (s.PO[h] - s.PO[pu + 1]) * (s.PP[pu + 1] - s.PP[a]) -
             (s.PP[h] - s.PP[pu + 1]) * (s.PO[pu + 1] - s.PO[a]);
     L[nL++] = {dc, g * slope - r * 2e-6 - double(dc) * INV_B, a, g, r, 0};
    }
    if (!nL) continue;
    for (int len = 1; len <= min(8, N - pv); ++len) {
     int c = pv + len;
     Move m; m.type = 0; m.a = h; m.b = pv; m.c = c - 1;
     if (!feasibleBlock(s, m)) {
      if (!precedenceBlock(s, m)) break;
      continue;
     }
     int d = c < N ? s.p[c] : N;
     uint32_t oldJ = junction[s.p[pv - 1]][v] + junction[s.p[c - 1]][d];
     uint32_t newJ = junction[s.p[c - 1]][t] + junction[s.p[pv - 1]][d];
     int g = int(newJ & 524287) - int(oldJ & 524287);
     int r = int(newJ >> 19) - int(oldJ >> 19);
     ll dc = (s.PO[c] - s.PO[pv]) * (s.PP[pv] - s.PP[h]) -
             (s.PP[c] - s.PP[pv]) * (s.PO[pv] - s.PO[h]);
     R[nR++] = {dc, g * slope - r * 2e-6 - double(dc) * INV_B, c, g, r, 0};
    }
    if (!nR) continue;

    double bestV = 1e-12; int bi = -1, bj = -1;
    for (int i = 0; i < nL; ++i) for (int j = 0; j < nR; ++j) {
     Move m; m.dGi = cg + L[i].gain + R[j].gain; m.dEi = cr + L[i].risk + R[j].risk; m.dC = L[i].cost + R[j].cost;
     double val = deltaF(s, m, 1, 1.0);
     if (val > bestV) { bestV = val; bi = i; bj = j; }
    }
    if (bi >= 0) {
     Pivot::Pick pk;
     pk.m.a = L[bi].cut; pk.m.b = pu + 1; pk.m.j = pv; pk.m.c = R[bj].cut - 1;
     pk.m.dGi = cg + L[bi].gain + R[bj].gain;
     pk.m.dEi = cr + L[bi].risk + R[bj].risk;
     pk.m.dC = L[bi].cost + R[bj].cost;
     pk.mid = h; pk.diff = 0; pk.value = bestV;
     // Apply and verify!
     State tst = s;
     auto b = tst.p.begin();
     rotate(b + pk.m.a, b + pk.m.b, b + h);
     rotate(b + h, b + pk.m.j, b + pk.m.c + 1);
     tst.init(tst.p);
     if (validOrder(tst.p) && tst.cost <= B && tst.F() > s.F() + 1e-12) {
      s = tst; hitsOut++; anyImp = true;
      goto next_u;
     }
    }
   }
  }
  next_u:;
 }
 return anyImp;
}

int main(int argc, char** argv) {
 FILE* f = fopen(argv[1], "rb");
 fseek(f, 0, SEEK_END); size_t sz = ftell(f); fseek(f, 0, SEEK_SET);
 IN.resize(sz + 1); fread(IN.data(), 1, sz, f); IN[sz] = 0; fclose(f);
 IP = 0; T_START = chrono::steady_clock::now();
 N = (int)readInt(); L0 = readInt(); B = readInt();
 Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N); Qsum = 0;
 for (int i = 0; i < N; i++) { Qv[i] = readReal(); O[i] = readInt(); PIN[i] = readInt(); POUT[i] = readInt(); Qsum += Qv[i]; }
 SR.assign((size_t)N * N, 0);
 for (size_t i = 0; i < (size_t)N * N; i++) SR[i] = min(readMilli(), 100000u);
 for (size_t i = 0; i < (size_t)N * N; i++) SR[i] |= min(readMilli(), 1000u) << 17;
 int M = (int)readInt();
 succ.assign(N, {}); pred.assign(N, {});
 for (int e = 0; e < M; e++) { int u = (int)readInt() - 1, v = (int)readInt() - 1; succ[u].push_back(v); pred[v].push_back(u); }
 lo.resize(N); hi.resize(N);
 for (int i = 0; i < N; i++) { lo[i] = (int)readInt() - 1; hi[i] = (int)readInt() - 1; }
 U = Qsum + 100.0 * (N - 1); INV_B = 1.0 / (double)B;
 propagateWindows();
 double maxRowS = 0;
 for (int a = 0; a < N; a++) { double m = 0; for (int b = 0; b < N; b++) m = max(m, sv(a, b)); maxRowS += m; }
 QG_EST = max(1.0, Qsum + 0.7 * maxRowS);
 toll = 0.15; slotPrices();

 vector<int> ord(N);
 FILE* fo = fopen(argv[2], "r");
 for (int i = 0; i < N; i++) { int x; fscanf(fo, "%d", &x); ord[i] = x - 1; }
 fclose(fo);
 State s; s.init(ord);
 edgePrices(s.invQG); edgePrices(s.invQG);
 makeCandidates(); initQ(13);
 auto pts = [&](const State& st) {
  double qual = U == 0 ? 1.0 : (Qsum + st.G) / U;
  return 100.0 * qual * exp(-double(st.cost) * INV_B) * exp(-0.002 * st.E);
 };
 double p0 = pts(s);
 int hits = 0, blk = 0;
 double t0 = elapsed();
 meetPivotSweep(s, hits, blk);
 double ms = (elapsed() - t0) * 1000.0;
 printf("p0=%.5f | +meet=+%.5f hits=%d blockedBoth=%d (%.1fms)\n", p0, pts(s) - p0, hits, blk, ms);
 return 0;
}
'''

open('research/experiments/v39_fresh/test_meet_pivot.cpp', 'w').write(base + meet_code)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'research/experiments/v39_fresh/test_meet_pivot.cpp', '-o', 'research/experiments/v39_fresh/test_meet_pivot'], check=True)

cases = sorted(glob.glob('bin/cf_local/cases/v39_dev1/*.in'))
tot = 0.0; th = 0; tb = 0
for c in cases:
    fn = os.path.basename(c)[:-3]
    outp = f'bin/cf_local/runs/v39_base_dev1/{fn}_v38_original.out'
    r = subprocess.run(['research/experiments/v39_fresh/test_meet_pivot', c, outp], capture_output=True, text=True)
    line = r.stdout.strip()
    m = re.search(r'\+meet=\+([0-9.]+) hits=(\d+) blockedBoth=(\d+)', line)
    if m:
        d, h, b = float(m.group(1)), int(m.group(2)), int(m.group(3))
        tot += d; th += h; tb += b
        if h > 0 or b > 0:
            print(f'{fn:15s} {line}')
print(f'TOTAL +meet=+{tot:.5f} hits={th} blockedBoth={tb}')
