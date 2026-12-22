import subprocess, glob, os

src = open('research/sources/former_names/solver_v38_original.cpp').read()
idx = src.index('// Multi-Agent Collaboration Routing v38.')
base = src[:idx]

birkhoff_code = r'''
// Exact Birkhoff Order-Ideal Lattice Crossover DP:
// Searches ALL hybrid routes whose prefixes are A[0..i) U B[0..j) (forward)
// and A[i..N) U B[j..N) (reverse, i.e. prefix intersections A[0..i) \cap B[0..j)!).
// Guaranteed 100% precedence-feasible by Birkhoff's Theorem, exact windows, exact pair-cost!
static bool birkhoffMerge(const vector<int>& A, const vector<int>& B, double slope, double costPrice, bool rev, vector<int>& out) {
 vector<int> a = A, b = B;
 if (rev) { reverse(a.begin(), a.end()); reverse(b.begin(), b.end()); }
 vector<int> posA(N), posB(N);
 for (int i = 0; i < N; ++i) { posA[a[i]] = i; posB[b[i]] = i; }

 // Precompute k[i][j] = |a[0..i) U b[0..j)| and ctx[i][j] = sum O (or PIN if rev)
 const int W = N + 1;
 static int16_t card[505 * 505];
 static ll ctxA[505 * 505];
 // In rev mode, pair cost swaps O and PIN!
 auto getO = [&](int u) -> ll { return rev ? PIN[u] : O[u]; };
 auto getP = [&](int u) -> ll { return rev ? O[u] : PIN[u]; };
 auto getLo = [&](int u) -> int { return rev ? (N - 1 - hi[u]) : lo[u]; };
 auto getHi = [&](int u) -> int { return rev ? (N - 1 - lo[u]) : hi[u]; };
 auto ew = [&](int u, int v) -> double {
  if (u == N || v == N) return 0.0;
  uint32_t h = rev ? junction[v][u] : junction[u][v];
  return (h & 524287) * slope - (h >> 19) * 2e-6;
 };

 card[0] = 0; ctxA[0] = 0;
 for (int j = 0; j < N; ++j) {
  card[j + 1] = card[j] + 1;
  ctxA[j + 1] = ctxA[j] + getO(b[j]);
 }
 for (int i = 0; i < N; ++i) {
  int u = a[i];
  int pb = posB[u];
  ll ou = getO(u);
  int r0 = i * W, r1 = (i + 1) * W;
  for (int j = 0; j <= N; ++j) {
   if (pb >= j) {
    card[r1 + j] = card[r0 + j] + 1;
    ctxA[r1 + j] = ctxA[r0 + j] + ou;
   } else {
    card[r1 + j] = card[r0 + j];
    ctxA[r1 + j] = ctxA[r0 + j];
   }
  }
 }

 // Each DP cell keeps up to 2 best distinct last-agents!
 struct Cell {
  double v[2];
  int16_t u[2];
  uint8_t prev[2]; // bit 0: came from i-1 (0) or j-1 (1); bit 1: prev slot (0 or 1); bit 2: was placement (1) or skip (0)
 };
 static Cell dp[505 * 505];
 const double NEG = -1e100;
 for (int idx = 0; idx < W * W; ++idx) {
  dp[idx].v[0] = dp[idx].v[1] = NEG;
  dp[idx].u[0] = dp[idx].u[1] = -1;
 }
 dp[0].v[0] = 0.0; dp[0].u[0] = N; dp[0].prev[0] = 0;

 auto relax = [&](int idx, double val, int16_t u, uint8_t code) {
  auto& c = dp[idx];
  if (c.u[0] == u) {
   if (val > c.v[0]) { c.v[0] = val; c.prev[0] = code; }
   return;
  }
  if (c.u[1] == u) {
   if (val > c.v[1]) {
    c.v[1] = val; c.prev[1] = code;
    if (c.v[1] > c.v[0]) { swap(c.v[0], c.v[1]); swap(c.u[0], c.u[1]); swap(c.prev[0], c.prev[1]); }
   }
   return;
  }
  if (val > c.v[0]) {
   c.v[1] = c.v[0]; c.u[1] = c.u[0]; c.prev[1] = c.prev[0];
   c.v[0] = val; c.u[0] = u; c.prev[0] = code;
  } else if (val > c.v[1]) {
   c.v[1] = val; c.u[1] = u; c.prev[1] = code;
  }
 };

 double cw = costPrice * INV_B;
 for (int i = 0; i <= N; ++i) {
  int r0 = i * W;
  for (int j = 0; j <= N; ++j) {
   auto& c = dp[r0 + j];
   if (c.v[0] <= -1e90) continue;
   int k = card[r0 + j];
   ll cx = ctxA[r0 + j];
   // Advance i -> i+1
   if (i < N) {
    int z = a[i];
    int dst = r0 + W + j;
    if (posB[z] < j) {
     // Free skip (z already in b[0..j))
     for (int s = 0; s < 2 && c.v[s] > -1e90; ++s)
      relax(dst, c.v[s], c.u[s], (uint8_t)((s << 1) | 0));
    } else if (k >= getLo(z) && k <= getHi(z)) {
     double ct = cw * double(cx * getP(z));
     double bv = NEG; int bs = -1;
     for (int s = 0; s < 2 && c.v[s] > -1e90; ++s) {
      double nv = c.v[s] + ew(c.u[s], z) - ct;
      if (nv > bv) { bv = nv; bs = s; }
     }
     if (bs >= 0) relax(dst, bv, (int16_t)z, (uint8_t)((bs << 1) | 4));
    }
   }
   // Advance j -> j+1
   if (j < N) {
    int z = b[j];
    int dst = r0 + j + 1;
    if (posA[z] < i) {
     // Free skip (z already in a[0..i))
     for (int s = 0; s < 2 && c.v[s] > -1e90; ++s)
      relax(dst, c.v[s], c.u[s], (uint8_t)((s << 1) | 1));
    } else if (k >= getLo(z) && k <= getHi(z)) {
     double ct = cw * double(cx * getP(z));
     double bv = NEG; int bs = -1;
     for (int s = 0; s < 2 && c.v[s] > -1e90; ++s) {
      double nv = c.v[s] + ew(c.u[s], z) - ct;
      if (nv > bv) { bv = nv; bs = s; }
     }
     if (bs >= 0) relax(dst, bv, (int16_t)z, (uint8_t)((bs << 1) | 5));
    }
   }
  }
 }

 auto& fin = dp[N * W + N];
 if (fin.v[0] <= -1e90) return false;
 out.clear(); out.reserve(N);
 int i = N, j = N, s = 0;
 while (i > 0 || j > 0) {
  uint8_t code = dp[i * W + j].prev[s];
  int fromJ = code & 1;
  int ps = (code >> 1) & 1;
  int placed = (code >> 2) & 1;
  if (fromJ) {
   if (placed) out.push_back(b[j - 1]);
   --j;
  } else {
   if (placed) out.push_back(a[i - 1]);
   --i;
  }
  s = ps;
 }
 if (!rev) reverse(out.begin(), out.end());
 return (int)out.size() == N;
}

int main(int argc, char** argv) {
 FILE* f = fopen(argv[1], "rb");
 fseek(f, 0, SEEK_END); size_t sz = ftell(f); fseek(f, 0, SEEK_SET);
 IN.resize(sz + 1); fread(IN.data(), 1, sz, f); IN[sz] = 0; fclose(f);
 IP = 0; T_START = chrono::steady_clock::now(); CPU_START = clock();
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

 auto loadOrd = [&](const char* path) {
  vector<int> ord(N);
  FILE* fo = fopen(path, "r");
  for (int i = 0; i < N; i++) { int x; fscanf(fo, "%d", &x); ord[i] = x - 1; }
  fclose(fo);
  return ord;
 };
 auto o1 = loadOrd(argv[2]);
 auto o2 = loadOrd(argv[3]);
 State s1, s2; s1.init(o1); s2.init(o2);
 auto pts = [&](const State& st) {
  double qual = U == 0 ? 1.0 : (Qsum + st.G) / U;
  return 100.0 * qual * exp(-double(st.cost) * INV_B) * exp(-0.002 * st.E);
 };
 double p1 = pts(s1), p2 = pts(s2), pmax = max(p1, p2);
 State best = (p1 >= p2) ? s1 : s2;
 double t0 = elapsed();
 vector<int> out;
 for (int rev = 0; rev < 2; ++rev) {
  if (birkhoffMerge(o1, o2, best.invQG * 0.001, 1.0, rev, out)) {
   if (validOrder(out) && fullCost(out) <= B && scoreF(out) > best.F() + 1e-12) {
    best.init(out);
   }
  }
 }
 double dt = (elapsed() - t0) * 1000.0;
 double p3 = pts(best);
 // Also compare with Trellis on just (o1, o2)!
 State stT = (p1 >= p2) ? s1 : s2;
 static Trellis tr;
 copy_n(o1.data(), N, tr.p[0]);
 copy_n(o2.data(), N, tr.p[1]);
 tr.n = 2;
 tr.solve(stT, elapsed() + 1.0, 0);
 double pT = pts(stT);
 printf("p1=%.5f p2=%.5f max=%.5f | tre=+%.5f birk=+%.5f (%.1fms)\n",
  p1, p2, pmax, pT - pmax, p3 - pmax, dt);
 return 0;
}
'''

open('research/experiments/v39_fresh/test_birkhoff.cpp', 'w').write(base + birkhoff_code)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'research/experiments/v39_fresh/test_birkhoff.cpp', '-o', 'research/experiments/v39_fresh/test_birkhoff'], check=True)

cases = sorted(glob.glob('bin/cf_local/cases/v39_dev1/*.in'))
tot_m = tot_t = tot_b = 0.0
for c in cases:
    fn = os.path.basename(c)[:-3]
    o1 = f'research/experiments/v39_fresh/scale_tl2_s1_{fn}.out'
    o2 = f'research/experiments/v39_fresh/scale_tl2_s2_{fn}.out'
    r = subprocess.run(['research/experiments/v39_fresh/test_birkhoff', c, o1, o2], capture_output=True, text=True)
    line = r.stdout.strip()
    print(f'{fn:15s} {line}')
    import re
    m = re.search(r'max=([0-9.]+) \| tre=\+([0-9.-]+) birk=\+([0-9.-]+)', line)
    if m:
        tot_m += float(m.group(1)); tot_t += float(m.group(2)); tot_b += float(m.group(3))
print(f'TOTAL max={tot_m:.5f} | Trellis=+{tot_t:.5f} | Birkhoff=+{tot_b:.5f}')
