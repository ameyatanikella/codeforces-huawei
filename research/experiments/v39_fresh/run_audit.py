import subprocess, glob, os, re, concurrent.futures

# Build an offline auditor by appending an audit main to a stripped copy of solver_v38_original.cpp
src = open('research/sources/former_names/solver_v38_original.cpp').read()
idx = src.index('// Multi-Agent Collaboration Routing v38.')
base = src[:idx]

audit_main = r'''
// Exact contiguous window bitmask DP of length L (<= 13)
static bool exactWindowDP(State& s, int start, int L) {
 if (start < 0 || start + L > N || L < 2 || L > 13) return false;
 int nodes[13];
 int need[13] = {};
 for (int i = 0; i < L; ++i) nodes[i] = s.p[start + i];
 for (int i = 0; i < L; ++i) {
  for (int j = 0; j < L; ++j) if (i != j && isAnc(nodes[j], nodes[i])) need[i] |= (1 << j);
 }
 const int S = 1 << L;
 static ll ctx[1 << 13];
 ctx[0] = L0 + s.PO[start];
 for (int m = 1; m < S; ++m) ctx[m] = ctx[m & (m - 1)] + O[nodes[__builtin_ctz(m)]];
 static double dp[1 << 13][13];
 static uint8_t par[1 << 13][13];
 const double NEG = -1e100;
 for (int m = 0; m < S; ++m) for (int i = 0; i < L; ++i) dp[m][i] = NEG;
 double slope = s.invQG * 0.001;
 auto ew = [&](int a, int b) { uint32_t h = junction[a][b]; return (h & 524287) * slope - (h >> 19) * 0.000002; };
 int before = start > 0 ? s.p[start - 1] : N;
 int after = start + L < N ? s.p[start + L] : N;
 for (int i = 0; i < L; ++i) {
  int u = nodes[i];
  if (need[i] == 0 && lo[u] <= start && start <= hi[u]) {
   dp[1 << i][i] = ew(before, u) - double(ctx[0] * PIN[u]) * INV_B;
  }
 }
 for (int m = 1; m < S - 1; ++m) {
  int pos = start + __builtin_popcount(m);
  ll c = ctx[m];
  for (int rem = (S - 1) ^ m; rem; rem &= rem - 1) {
   int j = __builtin_ctz(rem);
   int v = nodes[j];
   if ((need[j] & ~m) || pos < lo[v] || pos > hi[v]) continue;
   double ct = double(c * PIN[v]) * INV_B;
   double bv = NEG; int bu = -1;
   for (int mb = m; mb; mb &= mb - 1) {
    int i = __builtin_ctz(mb);
    double val = dp[m][i];
    if (val <= -1e90) continue;
    double nv = val + ew(nodes[i], v) - ct;
    if (nv > bv) { bv = nv; bu = i; }
   }
   if (bu >= 0 && bv > dp[m | (1 << j)][j]) {
    dp[m | (1 << j)][j] = bv;
    par[m | (1 << j)][j] = (uint8_t)bu;
   }
  }
 }
 double bv = NEG; int bl = -1;
 for (int i = 0; i < L; ++i) {
  double val = dp[S - 1][i];
  if (val <= -1e90) continue;
  double nv = val + ew(nodes[i], after);
  if (nv > bv) { bv = nv; bl = i; }
 }
 if (bl < 0) return false;
 vector<int> p = s.p;
 int m = S - 1, cur = bl;
 for (int k = L - 1; k >= 0; --k) {
  p[start + k] = nodes[cur];
  int pv = par[m][cur];
  m ^= (1 << cur);
  cur = pv;
 }
 if (p == s.p) return false;
 if (validOrder(p) && fullCost(p) <= B && scoreF(p) > s.F() + 1e-12) {
  s.init(p);
  return true;
 }
 return false;
}

// Exact k-agent global reinsertion DP (extracted agents can go ANYWHERE in 0..N-1)
static bool reinsertK(State& s, const vector<int>& sel) {
 int K = (int)sel.size();
 if (K < 2 || K > 5) return false;
 vector<char> isSel(N, 0);
 for (int u : sel) isSel[u] = 1;
 vector<int> rem; rem.reserve(N - K);
 for (int u : s.p) if (!isSel[u]) rem.push_back(u);
 int M = (int)rem.size();
 // Precompute for each extracted agent a: min/max index in rem where a can be inserted
 // i.e., after all rem ancestors, before all rem descendants
 int minGap[5], maxGap[5];
 int need[5] = {};
 for (int i = 0; i < K; ++i) {
  int u = sel[i];
  int loG = 0, hiG = M;
  for (int g = 0; g < M; ++g) {
   if (isAnc(rem[g], u)) loG = max(loG, g + 1);
   if (isAnc(u, rem[g])) hiG = min(hiG, g);
  }
  minGap[i] = loG; maxGap[i] = hiG;
  for (int j = 0; j < K; ++j) if (i != j && isAnc(sel[j], u)) need[i] |= (1 << j);
 }
 // Rem prefix O sums and window check for rem[g] at position g + popcount(mask)
 vector<ll> rPO(M + 1, 0);
 for (int g = 0; g < M; ++g) rPO[g + 1] = rPO[g] + O[rem[g]];
 ll selO[32] = {};
 for (int m = 1; m < (1 << K); ++m) selO[m] = selO[m & (m - 1)] + O[sel[__builtin_ctz(m)]];

 const int S = 1 << K;
 const int ST = K + 1; // 0..K-1 = last placed was sel[i], K = last placed was rem[g-1] (or start)
 const double NEG = -1e100;
 double slope = s.invQG * 0.001;
 auto ew = [&](int a, int b) { uint32_t h = junction[a][b]; return (h & 524287) * slope - (h >> 19) * 0.000002; };

 vector<double> dp((M + 1) * S * ST, NEG);
 vector<int16_t> par((M + 1) * S * ST, -1);
 auto idx = [&](int g, int m, int last) { return ((g * S + m) * ST + last); };
 dp[idx(0, 0, K)] = 0.0;

 for (int g = 0; g <= M; ++g) {
  for (int m = 0; m < S; ++m) {
   int cnt = __builtin_popcount(m);
   int pos = g + cnt;
   ll ctx = L0 + rPO[g] + selO[m];
   // 1) Try placing a selected agent sel[j] at pos (in gap g)
   for (int j = 0; j < K; ++j) {
    if (m & (1 << j)) continue;
    if ((need[j] & ~m) || g < minGap[j] || g > maxGap[j]) continue;
    int v = sel[j];
    if (pos < lo[v] || pos > hi[v]) continue;
    double ct = double(ctx * PIN[v]) * INV_B;
    double bv = NEG; int bl = -1;
    for (int last = 0; last < ST; ++last) {
     double val = dp[idx(g, m, last)];
     if (val <= -1e90) continue;
     int u = (last < K) ? sel[last] : (g > 0 ? rem[g - 1] : N);
     double nv = val + ew(u, v) - ct;
     if (nv > bv) { bv = nv; bl = last; }
    }
    if (bl >= 0) {
     int di = idx(g, m | (1 << j), j);
     if (bv > dp[di]) { dp[di] = bv; par[di] = (int16_t)(bl); }
    }
   }
   // 2) Try placing rem[g] at pos
   if (g < M) {
    int v = rem[g];
    if (pos >= lo[v] && pos <= hi[v]) {
     double ct = double(ctx * PIN[v]) * INV_B;
     double bv = NEG; int bl = -1;
     for (int last = 0; last < ST; ++last) {
      double val = dp[idx(g, m, last)];
      if (val <= -1e90) continue;
      int u = (last < K) ? sel[last] : (g > 0 ? rem[g - 1] : N);
      double nv = val + ew(u, v) - ct;
      if (nv > bv) { bv = nv; bl = last; }
     }
     if (bl >= 0) {
      int di = idx(g + 1, m, K);
      if (bv > dp[di]) { dp[di] = bv; par[di] = (int16_t)(bl); }
     }
    }
   }
  }
 }
 double bv = NEG; int bl = -1;
 for (int last = 0; last < ST; ++last) {
  double val = dp[idx(M, S - 1, last)];
  if (val > bv) { bv = val; bl = last; }
 }
 if (bl < 0) return false;
 vector<int> p(N);
 int g = M, m = S - 1, last = bl;
 for (int k = N - 1; k >= 0; --k) {
  int pl = par[idx(g, m, last)];
  if (last == K) {
   p[k] = rem[g - 1];
   g--;
  } else {
   p[k] = sel[last];
   m ^= (1 << last);
  }
  last = pl;
 }
 if (p == s.p) return false;
 if (validOrder(p) && fullCost(p) <= B && scoreF(p) > s.F() + 1e-12) {
  s.init(p);
  return true;
 }
 return false;
}

int main(int argc, char** argv) {
 if (argc < 3) return 2;
 FILE* f = fopen(argv[1], "rb");
 if (!f) return 2;
 fseek(f, 0, SEEK_END); size_t sz = ftell(f); fseek(f, 0, SEEK_SET);
 IN.resize(sz + 1); fread(IN.data(), 1, sz, f); IN[sz] = 0; fclose(f);
 IP = 0;
 T_START = chrono::steady_clock::now();
 CPU_START = clock();
 N = (int)readInt(); L0 = readInt(); B = readInt();
 Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N);
 Qsum = 0;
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
 for (int i = 0; i < N; i++) data0[i] = {int(O[i]), int(PIN[i]), int16_t(lo[i]), int16_t(hi[i])};
 double maxRowS = 0;
 for (int a = 0; a < N; a++) { double m = 0; for (int b = 0; b < N; b++) m = max(m, sv(a, b)); maxRowS += m; }
 QG_EST = max(1.0, Qsum + 0.7 * maxRowS);
 toll = 0.15; slotPrices();

 vector<int> ord(N);
 FILE* fo = fopen(argv[2], "r");
 for (int i = 0; i < N; i++) { int x; fscanf(fo, "%d", &x); ord[i] = x - 1; }
 fclose(fo);

 State baseS; baseS.init(ord);
 initQ(13);
 edgePrices(baseS.invQG);
 makeCandidates();
 RNG rng(99991);
 for (double &d : shock) { double u = (rng.range(1048576) + .5) / 1048576.; d = -log(-log(u)); }
 double f0 = baseS.F();
 auto pts = [&](const State& st) {
  double qual = U == 0 ? 1.0 : (Qsum + st.G) / U;
  return 100.0 * qual * exp(-double(st.cost) * INV_B) * exp(-0.002 * st.E);
 };
 double p0 = pts(baseS);

 // Audit 1: All-length single block rotations
 double d_rot = 0;
 {
  State s = baseS;
  bool imp = true;
  while (imp) {
   imp = false;
   for (int a = 0; a < N; ++a) for (int b = a + 1; b < N; ++b) for (int c = b; c < N; ++c) {
    Move m; m.type = 0; m.a = a; m.b = b; m.c = c;
    deltaBlock(s, m);
    if (deltaF(s, m, 1) > 1e-12 && feasibleBlock(s, m)) { applyMove(s, m); imp = true; goto next_r; }
   }
   next_r:;
  }
  d_rot = pts(s) - p0;
 }

 // Audit 2: Exact contiguous window DP (L=12, stride=4)
 double d_win = 0;
 {
  State s = baseS;
  if (N >= 12) {
   for (int pass = 0; pass < 2; ++pass) {
    bool any = false;
    for (int st = 0; st + 12 <= N; st += 4) if (exactWindowDP(s, st, 12)) any = true;
    if (exactWindowDP(s, N - 12, 12)) any = true;
    if (!any) break;
   }
  }
  d_win = pts(s) - p0;
 }

 // Audit 3: Exact 5-agent global reinsertion DP (20 trials on worst-regret/random clusters)
 double d_re5 = 0;
 {
  State s = baseS;
  if (N >= 10) {
   for (int tr = 0; tr < 30; ++tr) {
    vector<pair<double,int>> reg;
    for (int k = 0; k < N; ++k) {
     int u = s.p[k], pr = s.at(k-1), nx = s.at(k+1);
     double cur = (pr>=0?sv(pr,u)*s.invQG-0.002*rv(pr,u):0) + (nx>=0?sv(u,nx)*s.invQG-0.002*rv(u,nx):0);
     double ref = (pr>=0?bid[u]:0) + (nx>=0?res[u]:0);
     reg.push_back({cur - ref + 0.001 * rng.uni(), u});
    }
    sort(reg.begin(), reg.end());
    vector<int> sel;
    if (tr % 3 == 0) {
     for (int i = 0; i < 5; ++i) sel.push_back(reg[i].second);
    } else if (tr % 3 == 1) {
     int base = reg[rng.range(min(N, 20))].second;
     sel.push_back(base);
     for (int v : preferred[base]) { if ((int)sel.size() == 5) break; if (find(sel.begin(), sel.end(), v) == sel.end()) sel.push_back(v); }
     while ((int)sel.size() < 5) { int x = rng.range(N); if (find(sel.begin(), sel.end(), x) == sel.end()) sel.push_back(x); }
    } else {
     while ((int)sel.size() < 5) { int x = reg[rng.range(min(N, 30))].second; if (find(sel.begin(), sel.end(), x) == sel.end()) sel.push_back(x); }
    }
    reinsertK(s, sel);
   }
  }
  d_re5 = pts(s) - p0;
 }

 // Audit 4: Wider Band (width=512, cap=8, degree=22, fresh edgePrices) for 0.5s
 double d_band = 0;
 {
  State s = baseS;
  if (N >= 50) {
   static Band wb;
   wb.width = 512; wb.cap = 8; wb.degree = 22;
   double stop = elapsed() + 0.5;
   wb.apply(s, rng, stop);
  }
  d_band = pts(s) - p0;
 }

 // Audit 5: Exact Pivot sweep (extent=24, outer=10) across all h=1..N-1
 double d_piv = 0;
 {
  State s = baseS;
  if (N >= 20) {
   WindowPenalty wp; wp.freeAll = true;
   fill_n(wp.multiplier, N, 4); wp.init(s);
   wp.freeAll = false;
   Pivot pv; pv.extent = 20; pv.outer = 8; pv.mode = 1;
   for (int h = 1; h < N; ++h) {
    Pivot::Pick ans;
    if (pv.choose(s, wp, h, 1.0, 1e6, 0.0, 0.0, 1u, ans) && ans.diff == 0 && ans.value > 1e-12) {
     pv.apply(s, wp, ans);
    }
   }
  }
  d_piv = pts(s) - p0;
 }

 printf("p0=%.5f | +rot=%.5f +win12=%.5f +re5=%.5f +bandW=%.5f +piv=%.5f\n",
  p0, d_rot, d_win, d_re5, d_band, d_piv);
 return 0;
}
'''

open('research/experiments/v39_fresh/audit_final.cpp', 'w').write(base + audit_main)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'research/experiments/v39_fresh/audit_final.cpp', '-o', 'research/experiments/v39_fresh/audit_final'], check=True)

cases = sorted(glob.glob('bin/cf_local/cases/v39_dev1/*.in'))
def run_one(path):
    fn = os.path.basename(path)[:-3]
    outp = f'bin/cf_local/runs/v39_base_dev1/{fn}_v38_original.out'
    r = subprocess.run(['research/experiments/v39_fresh/audit_final', path, outp], capture_output=True, text=True)
    return fn, r.stdout.strip()

sums = [0.0]*6
with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:
    for fn, line in ex.map(run_one, cases):
        print(f'{fn:15s} {line}')
        vals = [float(x.split('=')[1]) for x in re.findall(r'[a-zA-Z0-9_+]+=[0-9.-]+', line)]
        for i, v in enumerate(vals): sums[i] += v
print(f'TOTAL           p0={sums[0]:.5f} | +rot={sums[1]:.5f} +win12={sums[2]:.5f} +re5={sums[3]:.5f} +bandW={sums[4]:.5f} +piv={sums[5]:.5f}')
