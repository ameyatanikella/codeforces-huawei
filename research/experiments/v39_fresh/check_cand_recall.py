import subprocess, glob, os

src = open('research/sources/former_names/solver_v38_original.cpp').read()
idx = src.index('// Multi-Agent Collaboration Routing v38.')
base = src[:idx]

checker = r'''
int main(int argc, char** argv) {
 FILE* f = fopen(argv[1], "rb");
 fseek(f, 0, SEEK_END); size_t sz = ftell(f); fseek(f, 0, SEEK_SET);
 IN.resize(sz + 1); fread(IN.data(), 1, sz, f); IN[sz] = 0; fclose(f);
 IP = 0;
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
 double maxRowS = 0;
 for (int a = 0; a < N; a++) { double m = 0; for (int b = 0; b < N; b++) m = max(m, sv(a, b)); maxRowS += m; }
 QG_EST = max(1.0, Qsum + 0.7 * maxRowS);
 toll = 0.15; slotPrices();

 vector<int> ord(N);
 FILE* fo = fopen(argv[2], "r");
 for (int i = 0; i < N; i++) { int x; fscanf(fo, "%d", &x); ord[i] = x - 1; }
 fclose(fo);
 State st; st.init(ord);

 auto measure = [&](double t, double tl, int Kmax) {
  toll = tl;
  fill_n(res, N, 0.0); fill_n(bid, N, 0.0);
  edgePrices(t); edgePrices(t);
  int in24 = 0, in36 = 0, in6 = 0, in12_inv = 0, in5_inv = 0;
  for (int k = 0; k + 1 < N; ++k) {
   int a = ord[k], b = ord[k + 1];
   vector<pair<double,int>> row;
   for (int v = 0; v < N; ++v) if (canBeAdj(a, v)) row.push_back({-(weight[a][v] - alpha * bid[v]), v});
   sort(row.begin(), row.end());
   int rk = 999;
   for (int i = 0; i < (int)row.size(); ++i) if (row[i].second == b) { rk = i; break; }
   if (rk < 6) in6++;
   if (rk < 24) in24++;
   if (rk < 36) in36++;
   vector<pair<double,int>> irow;
   for (int u = 0; u < N; ++u) if (canBeAdj(u, b)) irow.push_back({-(weight[u][b] - alpha * res[u]), u});
   sort(irow.begin(), irow.end());
   int irk = 999;
   for (int i = 0; i < (int)irow.size(); ++i) if (irow[i].second == a) { irk = i; break; }
   if (irk < 5) in5_inv++;
   if (irk < 12) in12_inv++;
  }
  return array<int,5>{in6, in24, in36, in5_inv, in12_inv};
 };

 auto a0 = measure(1.0 / QG_EST, 0.15, 24);
 auto a1 = measure(st.invQG, 0.15, 24);
 auto a2 = measure(st.invQG, 0.35, 24);
 auto a3 = measure(st.invQG, 0.60, 24);
 int E = N - 1;
 printf("N=%3d | t0(0.15): top6=%4.1f%% top24=%4.1f%% top36=%4.1f%% inv5=%4.1f%% | tReal(0.15): top24=%4.1f%% | tReal(0.35): top24=%4.1f%% | tReal(0.60): top24=%4.1f%%\n",
  N, 100.*a0[0]/E, 100.*a0[1]/E, 100.*a0[2]/E, 100.*a0[3]/E, 100.*a1[1]/E, 100.*a2[1]/E, 100.*a3[1]/E);
 return 0;
}
'''
open('research/experiments/v39_fresh/check_cand_recall.cpp', 'w').write(base + checker)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'research/experiments/v39_fresh/check_cand_recall.cpp', '-o', 'research/experiments/v39_fresh/check_cand_recall'], check=True)

for fn in ['p01_s00_N335','p02_s00_N406','p03_s00_N497','p04_s00_N335','p06_s00_N497','p10_s00_N497','p14_s00_N387','p15_s00_N493','p17_s00_N406','p18_s00_N478','p23_s00_N497']:
    inst = f'bin/cf_local/cases/v39_dev1/{fn}.in'
    outp = f'research/experiments/v39_fresh/scale_tl8_s1_{fn}.out'
    r = subprocess.run(['research/experiments/v39_fresh/check_cand_recall', inst, outp], capture_output=True, text=True)
    print(f'{fn:15s} {r.stdout.strip()}')
