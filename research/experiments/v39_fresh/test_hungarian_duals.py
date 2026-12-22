import subprocess, glob, os

src = open('research/sources/former_names/solver_v38_original.cpp').read()
idx = src.index('// Multi-Agent Collaboration Routing v38.')
base = src[:idx]

code = r'''
// Return exact Hungarian duals a[u], b[v] such that w[u][v] <= a[u] + b[v] for all u,v
static void exactDuals(double t, double tl, vector<double>& aOut, vector<double>& bOut) {
 int n = N + 1;
 const double FORBID = -1e7;
 vector<double> w((size_t)n * n, FORBID);
 for (int u = 0; u < N; ++u) for (int v = 0; v < N; ++v)
  if (canBeAdj(u, v)) w[(size_t)u * n + v] = sv(u, v) * t - 0.002 * rv(u, v) - tl * tax[u][v];
 for (int v = 0; v < N; ++v) {
  if (lo[v] == 0) w[(size_t)N * n + v] = 0;
  if (hi[v] == N - 1) w[(size_t)v * n + N] = 0;
 }
 const double INF = numeric_limits<double>::infinity();
 vector<double> u(n + 1, 0), v(n + 1, 0), minv(n + 1);
 vector<int> p(n + 1, 0), way(n + 1, 0);
 vector<char> used(n + 1);
 for (int i = 1; i <= n; i++) {
  p[0] = i; int j0 = 0;
  fill(minv.begin(), minv.end(), INF);
  fill(used.begin(), used.end(), 0);
  do {
   used[j0] = 1;
   int i0 = p[j0], j1 = 0;
   double delta = INF;
   const double* row = &w[(size_t)(i0 - 1) * n];
   for (int j = 1; j <= n; j++) if (!used[j]) {
    double cur = -row[j - 1] - u[i0] - v[j];
    if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
    if (minv[j] < delta) { delta = minv[j]; j1 = j; }
   }
   for (int j = 0; j <= n; j++) {
    if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
    else minv[j] -= delta;
   }
   j0 = j1;
  } while (p[j0] != 0);
  do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
 }
 aOut.resize(N); bOut.resize(N);
 for (int i = 0; i < N; ++i) { aOut[i] = -u[i + 1]; bOut[i] = -v[i + 1]; }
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

 // Compare 4-pass edgePrices vs Exact Hungarian duals at QG_EST
 fill_n(res, N, 0.0); fill_n(bid, N, 0.0);
 edgePrices(1.0 / QG_EST); edgePrices(1.0 / QG_EST);
 double t0 = elapsed();
 vector<double> aH, bH;
 exactDuals(1.0 / QG_EST, 0.15, aH, bH);
 double dt = (elapsed() - t0) * 1000.0;

 auto evalRecall = [&](const double* A, const double* Bv, double al) {
  int in6 = 0, in13 = 0, in24 = 0, inv5 = 0;
  for (int k = 0; k + 1 < N; ++k) {
   int a = ord[k], b = ord[k + 1];
   vector<pair<double,int>> r;
   for (int v = 0; v < N; ++v) if (canBeAdj(a, v)) r.push_back({-(weight[a][v] - al * Bv[v]), v});
   sort(r.begin(), r.end());
   int rk = 999; for (int i = 0; i < (int)r.size(); ++i) if (r[i].second == b) { rk = i; break; }
   if (rk < 6) in6++; if (rk < 13) in13++; if (rk < 24) in24++;
   vector<pair<double,int>> ir;
   for (int u = 0; u < N; ++u) if (canBeAdj(u, b)) ir.push_back({-(weight[u][b] - al * A[u]), u});
   sort(ir.begin(), ir.end());
   int irk = 999; for (int i = 0; i < (int)ir.size(); ++i) if (ir[i].second == a) { irk = i; break; }
   if (irk < 5) inv5++;
  }
  return array<int,4>{in6, in13, in24, inv5};
 };
 auto rOld = evalRecall(res, bid, 0.72);
 auto rH72 = evalRecall(aH.data(), bH.data(), 0.72);
 auto rH10 = evalRecall(aH.data(), bH.data(), 1.00);
 int E = N - 1;
 printf("old: top6=%4.1f%% top13=%4.1f%% top24=%4.1f%% inv5=%4.1f%% | Hung(.72): %4.1f%% %4.1f%% %4.1f%% %4.1f%% | Hung(1.0): %4.1f%% %4.1f%% %4.1f%% %4.1f%% (%.1fms)\n",
  100.*rOld[0]/E, 100.*rOld[1]/E, 100.*rOld[2]/E, 100.*rOld[3]/E,
  100.*rH72[0]/E, 100.*rH72[1]/E, 100.*rH72[2]/E, 100.*rH72[3]/E,
  100.*rH10[0]/E, 100.*rH10[1]/E, 100.*rH10[2]/E, 100.*rH10[3]/E, dt);
 return 0;
}
'''
open('research/experiments/v39_fresh/test_hungarian_duals.cpp', 'w').write(base + code)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'research/experiments/v39_fresh/test_hungarian_duals.cpp', '-o', 'research/experiments/v39_fresh/test_hungarian_duals'], check=True)
for fn in ['p01_s00_N335','p02_s00_N406','p03_s00_N497','p04_s00_N335','p06_s00_N497','p10_s00_N497','p15_s00_N493','p23_s00_N497']:
    inst = f'bin/cf_local/cases/v39_dev1/{fn}.in'
    outp = f'research/experiments/v39_fresh/scale_tl8_s1_{fn}.out'
    r = subprocess.run(['research/experiments/v39_fresh/test_hungarian_duals', inst, outp], capture_output=True, text=True)
    print(f'{fn:15s} {r.stdout.strip()}')
