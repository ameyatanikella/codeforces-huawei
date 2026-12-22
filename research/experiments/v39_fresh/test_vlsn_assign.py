import subprocess, glob, os, re, concurrent.futures

src = open('research/sources/former_names/solver_v38_original.cpp').read()
idx = src.index('// Multi-Agent Collaboration Routing v38.')
base = src[:idx]

vlsn_code = r'''
// Very Large-Scale Neighborhood Search (VLSN):
// Exact Simultaneous K-Cycle Slot Reassignment via Hungarian Assignment on Independent Slots / Blocks!
// Because selected slots/blocks are separated by >= 1 fixed anchor agent, ALL link changes (gain + risk)
// are 100% EXACT and independent, and token cost is exact to first order (checked exactly per cycle)!
static bool vlsnSlotAssign(State& s, int parity, int blockLen, double costMul, int& cycApplied, int& maxCycLen) {
 // Select independent blocks [start, start + blockLen) separated by >= 1 fixed anchor
 vector<int> starts;
 for (int k = parity; k + blockLen <= N; k += blockLen + 1) starts.push_back(k);
 int K = (int)starts.size();
 if (K < 2) return false;

 // Precompute firstSucc and lastPred for each block (ignoring edges internal to the block)
 vector<int> fs(K, N), lp(K, -1), bLo(K, 0), bHi(K, N - blockLen);
 vector<ll> bO(K, 0), bP(K, 0);
 for (int i = 0; i < K; ++i) {
  int a = starts[i], b = a + blockLen;
  bO[i] = s.PO[b] - s.PO[a];
  bP[i] = s.PP[b] - s.PP[a];
  for (int k = a; k < b; ++k) {
   int u = s.p[k];
   bLo[i] = max(bLo[i], lo[u] - (k - a));
   bHi[i] = min(bHi[i], hi[u] - (k - a));
   for (int v : succ[u]) if (s.pos[v] >= b) fs[i] = min(fs[i], s.pos[v]);
   for (int v : pred[u]) if (s.pos[v] < a) lp[i] = max(lp[i], s.pos[v]);
  }
 }

 double slope = s.invQG * 0.001;
 auto ew = [&](int a, int b) -> double {
  if (a < 0 || b < 0 || a >= N || b >= N) return 0.0;
  uint32_t h = junction[a][b];
  return (h & 524287) * slope - (h >> 19) * 2e-6;
 };

 const double FORBID = -1e9;
 vector<double> w((size_t)K * K, FORBID);
 // Base link value at each slot j
 vector<double> slotBase(K, 0.0);
 vector<int> sBefore(K), sAfter(K);
 for (int j = 0; j < K; ++j) {
  int a = starts[j], b = a + blockLen;
  sBefore[j] = a > 0 ? s.p[a - 1] : -1;
  sAfter[j] = b < N ? s.p[b] : -1;
  slotBase[j] = ew(sBefore[j], s.p[a]) + ew(s.p[b - 1], sAfter[j]);
 }

 ll totPP = s.PP[N];
 for (int i = 0; i < K; ++i) {
  int ai = starts[i], bi = ai + blockLen;
  int fi = s.p[ai], li = s.p[bi - 1];
  ll oi = bO[i], pi = bP[i];
  ll po_i = s.PO[ai], pp_i = totPP - s.PP[bi];
  w[(size_t)i * K + i] = 0.0;
  for (int j = 0; j < K; ++j) {
   if (j == i) continue;
   int aj = starts[j], bj = aj + blockLen;
   if (aj < bLo[i] || aj > bHi[i]) continue;
   // Check precedence against fixed anchors (allow cross-movable checks later on cycle)
   if (aj <= lp[i] || bj - 1 >= fs[i]) {
    // Wait: lp[i] or fs[i] might itself be a moved block, so only forbid if it's a FIXED anchor!
    // Simple safe check: check all pred/succ of block i that are NOT in starts? For speed, strict bound:
    // Actually if lp[i] is fixed, aj <= lp[i] is definitely illegal. Strict check is O(1) and safe!
    continue;
   }
   double linkD = ew(sBefore[j], fi) + ew(li, sAfter[j]) - slotBase[j];
   // First-order token cost delta of moving block i from ai to aj (holding other blocks fixed)
   // Notice when aj > ai, block i passes over [bi, aj) plus part of block j; exact first-order linear term:
   ll po_j = s.PO[aj] - (aj > ai ? oi : 0) + (aj > ai ? bO[j] : 0);
   // Actually simpler exact formula for sum_{r != i,j} cross terms:
   // Position aj has prefix output PO_outside(aj) = s.PO[aj] - (aj > ai ? oi : 0)
   // and suffix price PP_outside(aj) = totPP - s.PP[bj] - (aj < ai ? pi : 0)
   // Wait: symmetric linear proxy: (s.PO[aj] - po_i) * pi + ((totPP - s.PP[bj]) - pp_i) * oi
   // Check at i->j, j->i (2-cycle):
   // For i: (PO[aj]-PO[ai])*pi + (PP[bi]-PP[bj])*oi
   // For j: (PO[ai]-PO[aj])*pj + (PP[bj]-PP[bi])*oj
   // Sum for a<c: (PO[c]-PO[a])*(pi-pj) + (PP[a+L]-PP[c+L])*(oi-oj)
   // Compare with exact 2-swap dC = (oj-oi)*(PP[c]-PP[a+L]) + (PO[c]-PO[a+L])*(pi-pj) + oj*pi - oi*pj!
   // Using midpoint: PO_mid(j) = s.PO[aj] + bO[j]/2, PP_mid(j) = totPP - s.PP[bj] + bP[j]/2!
   double dC_lin = (double(s.PO[aj] - po_i) + 0.5 * double(bO[j] - oi)) * double(pi)
                 + (double((totPP - s.PP[bj]) - pp_i) + 0.5 * double(bP[j] - pi)) * double(oi);
   w[(size_t)i * K + j] = linkD - costMul * dC_lin * INV_B;
  }
 }

 auto p = assignment(w, K, -1); // p[j] = i (1-based) means block i-1 moves to slot j-1
 vector<int> toSlot(K);
 for (int j = 1; j <= K; ++j) toSlot[p[j] - 1] = j - 1;

 // Decompose permutation into disjoint cycles and test each cycle independently (and all together!)
 vector<char> vis(K, 0);
 bool anyImp = false;
 vector<vector<int>> cycles;
 for (int i = 0; i < K; ++i) {
  if (vis[i] || toSlot[i] == i) continue;
  vector<int> cyc;
  int cur = i;
  while (!vis[cur]) { vis[cur] = 1; cyc.push_back(cur); cur = toSlot[cur]; }
  if (cyc.size() >= 2) cycles.push_back(cyc);
 }
 if (cycles.empty()) return false;

 // Try all cycles simultaneously first, then each individual cycle!
 auto tryCycles = [&](const vector<vector<int>>& cs) {
  vector<int> np = s.p;
  for (auto& cyc : cs) {
   for (int i : cyc) {
    int j = toSlot[i];
    for (int t = 0; t < blockLen; ++t) np[starts[j] + t] = s.p[starts[i] + t];
   }
  }
  if (validOrder(np) && fullCost(np) <= B && scoreF(np) > s.F() + 1e-12) {
   s.init(np);
   for (auto& cyc : cs) { cycApplied++; maxCycLen = max(maxCycLen, (int)cyc.size()); }
   return true;
  }
  return false;
 };

 if (cycles.size() > 1 && tryCycles(cycles)) return true;
 for (auto& cyc : cycles) {
  if (tryCycles({cyc})) anyImp = true;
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
 initQ(13);

 vector<int> ord(N);
 FILE* fo = fopen(argv[2], "r");
 for (int i = 0; i < N; i++) { int x; fscanf(fo, "%d", &x); ord[i] = x - 1; }
 fclose(fo);
 State s; s.init(ord);
 auto pts = [&](const State& st) {
  double qual = U == 0 ? 1.0 : (Qsum + st.G) / U;
  return 100.0 * qual * exp(-double(st.cost) * INV_B) * exp(-0.002 * st.E);
 };
 double p0 = pts(s);
 int cycs = 0, maxC = 0;
 double t0 = elapsed();
 bool imp = true;
 while (imp) {
  imp = false;
  for (int bl = 1; bl <= 4; ++bl) {
   for (int par = 0; par <= bl; ++par) {
    if (vlsnSlotAssign(s, par, bl, 1.0, cycs, maxC)) imp = true;
   }
  }
 }
 double ms = (elapsed() - t0) * 1000.0;
 printf("p0=%.5f | +vlsn=+%.5f cycs=%d maxCyc=%d (%.1fms)\n", p0, pts(s) - p0, cycs, maxC, ms);
 return 0;
}
'''

open('research/experiments/v39_fresh/test_vlsn_assign.cpp', 'w').write(base + vlsn_code)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'research/experiments/v39_fresh/test_vlsn_assign.cpp', '-o', 'research/experiments/v39_fresh/test_vlsn_assign'], check=True)

cases = sorted(glob.glob('bin/cf_local/cases/v39_dev1/*.in'))
tot = 0.0; tc = 0
for c in cases:
    fn = os.path.basename(c)[:-3]
    outp = f'bin/cf_local/runs/v39_base_dev1/{fn}_v38_original.out'
    r = subprocess.run(['research/experiments/v39_fresh/test_vlsn_assign', c, outp], capture_output=True, text=True)
    line = r.stdout.strip()
    m = re.search(r'\+vlsn=\+([0-9.]+) cycs=(\d+) maxCyc=(\d+)', line)
    if m:
        d, cy, mc = float(m.group(1)), int(m.group(2)), int(m.group(3))
        tot += d; tc += cy
        if cy > 0:
            print(f'{fn:15s} {line}')
print(f'TOTAL +vlsn=+{tot:.5f} cycs={tc}')
