import subprocess, concurrent.futures

src = open('research/sources/former_names/solver_v38_original.cpp').read()
idx = src.index('// Multi-Agent Collaboration Routing v38.')
base = src[:idx]

fast_bt = r'''
struct FastBigTrellis {
 using U64 = uint64_t;
 static constexpr int M = 20005, H = 65536, K = 40000, J = 8192;
 struct Arc { short v; uint16_t prev; };
 struct Front { int tail, next; double score; };
 struct Set { U64 key; int head; ll tokens; U64 sig; };
 struct Map {
  Set cells[M + 1]; int count = 0;
  int row[H] = {};
  int16_t first[4][J], next[4][M + 1];
  void init() { count = 0; memset(row, 0, sizeof(row)); memset(first, 0, sizeof first); }
  int slot(U64 x) {
   unsigned g = (x * 0x9e3779b97f4a7c15ull) >> (64 - 16);
   while (row[g] && cells[row[g]].key != x) g = (g + 1) & (H - 1);
   return g;
  }
  int add(U64 x, U64 sig = 0) {
   int& i = row[slot(x)];
   if (!i) {
    i = ++count; cells[i] = {x, -1, 0, sig};
    for (int b = 0; b < 4; b++) {
     auto& w = first[b][(sig >> (b * 13)) & (J - 1)];
     next[b][i] = w; w = i;
    }
   }
   return i;
  }
 } tables[2];
 Front line[2][K];
 Arc choice[505][K];
 int16_t p[M][505];
 U64 key[512], bits[M], tag[505], trace[M];
 int n = 0;
 int size = 20000;
 double start = 0.20, nextF = start;
 long lastAcc = -1;

 FastBigTrellis() {
  RNG r(93979);
  for (int z = 0; z < 512; z++) {
   key[z] = (r.next() & ~511ull) | z;
   if (z < 505) tag[z] = r.next() & ~(U64(J - 1) << ((z & 3) * 13));
  }
 }
 void save(const State& s, double frac, long acc) {
  if (frac < nextF || n >= size || n >= M - 1 || acc == lastAcc) return;
  copy_n(s.p.data(), N, p[n++]);
  lastAcc = acc;
  nextF += (0.985 - start) / size;
 }
 double solveSub(State s, int targetN, double& msOut, int& maxDist, int& qHits) {
  double t0 = elapsed();
  maxDist = 0; qHits = 0;
  static int sel[M];
  int r = 0;
  if (n <= targetN) {
   for (int j = 0; j < n; ++j) sel[r++] = j;
  } else {
   for (int t = 0; t < targetN; ++t) sel[r++] = (int)((long long)t * n / targetN);
  }
  copy_n(s.p.data(), N, p[n]);
  sel[r++] = n;

  fill_n(bits, r, 0); fill_n(trace, r, 0);
  Map* x = tables, *y = tables + 1;
  Front* u = line[0], *v = line[1]; x->init();
  x->cells[x->add(0)].head = 0; u[0] = {N, -1, 0};
  double slope = s.invQG * 0.001;
  double best = 1e-12; int end = -1, idx = -1;
  double carry = 0;
  auto w = [&](int a, int b) { uint32_t h = junction[a][b]; return (h & 524287) * slope - (h >> 19) * 0.000002; };
  static int by[M];
  for (int k = 0; k < N; k++) {
   y->init();
   for (int j = 0; j < r; j++) {
    int vj = p[sel[j]][k]; bits[j] ^= key[vj];
    trace[j] ^= tag[vj]; by[j] = y->add(bits[j], trace[j]);
   }
   if (y->count > maxDist) maxDist = y->count;
   int q = 0;
   int ref = s.p[k], prior = k ? s.p[k - 1] : N;
   carry += w(prior, ref) - s.PO[k] * PIN[ref] * INV_B;
   for (int h = 1; h <= x->count; h++) {
    Set& from = x->cells[h]; if (from.head < 0) continue;
    for (int b = 0; b < 4; b++) for (int t = y->first[b][(from.sig >> (13 * b)) & (J - 1)]; t; t = y->next[b][t]) {
     U64 diff = from.key ^ y->cells[t].key; int z = diff & 511;
     if ((z & 3) != b || z >= N || diff != key[z] || lo[z] > k || hi[z] < k) continue;
     double val = -1e30; int arg = 0;
     for (int i = from.head; i >= 0; i = u[i].next) {
      double f = u[i].score + w(u[i].tail, z);
      if (f > val) val = f, arg = i;
     }
     val -= from.tokens * PIN[z] * INV_B;
     Set& to = y->cells[t]; to.tokens = from.tokens + O[z];
     if (q >= K) { qHits++; continue; }
     choice[k][q] = {(short)z, (uint16_t)arg}; v[q] = {z, to.head, val}; to.head = q;
     if (t == by[r - 1]) {
      int last = k + 1 < N ? s.p[k + 1] : N;
      double f = val - carry + w(z, last) - w(ref, last);
      if (f > best) best = f, end = k, idx = q;
     }
     ++q;
    }
   }
   if (!q) break;
   swap(u, v); swap(x, y);
  }
  msOut = (elapsed() - t0) * 1000.0;
  if (end < 0) return 0.0;
  auto ans = s.p;
  for (int k = end; k >= 0; k--) { auto a = choice[k][idx]; idx = a.prev; ans[k] = a.v; }
  if (validOrder(ans) && fullCost(ans) <= B) return max(0.0, scoreF(ans) - s.F());
  return 0.0;
 }
};
static FastBigTrellis fbt;
'''

base2 = base.replace('static Trellis net;', 'static Trellis net;\n' + fast_bt, 1)
# Save inside anneal every 128 iters (not just 256!)
base2 = base2.replace('  if((iters&255)==0){', '  if(mainPass&&shortlist&&(iters&127)==0&&iters>0)fbt.save(s,fraction,accepted);\n  if((iters&255)==0){', 1)

orig_main = src[idx:]
old_post = '''   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    static Band w;
    w.apply(cur,rng,TL*.98);
   }'''
new_post = '''   if(N>=50&&!BEST.p.empty()){
    double ms1,ms2,ms3,ms4; int d1,d2,d3,d4,q1,q2,q3,q4;
    double g1=fbt.solveSub(cur, 3840, ms1, d1, q1);
    double g2=fbt.solveSub(cur, 8000, ms2, d2, q2);
    double g3=fbt.solveSub(cur, 14000, ms3, d3, q3);
    double g4=fbt.solveSub(cur, 20000, ms4, d4, q4);
    fprintf(stderr, "FBT n=%d | 3.8k:+%.6f(%.0fms,d=%d) | 8k:+%.6f(%.0fms,d=%d) | 14k:+%.6f(%.0fms,d=%d,q=%d) | 20k:+%.6f(%.0fms,d=%d,q=%d)\\n",
     fbt.n, g1,ms1,d1, g2,ms2,d2, g3,ms3,d3,q3, g4,ms4,d4,q4);
   }'''
assert old_post in orig_main
full = base2 + orig_main.replace(old_post, new_post, 1)
open('research/experiments/v39_fresh/test_fast_big_trellis.cpp', 'w').write(full)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'research/experiments/v39_fresh/test_fast_big_trellis.cpp', '-o', 'research/experiments/v39_fresh/test_fast_big_trellis'], check=True)

cases = ['p01_s00_N335','p02_s00_N406','p03_s00_N497','p05_s00_N434','p06_s00_N497','p10_s00_N497','p14_s00_N387','p15_s00_N493','p18_s00_N478','p23_s00_N497']
def run_one(fn):
    p = f'bin/cf_local/cases/v39_dev1/{fn}.in'
    r = subprocess.run(['research/experiments/v39_fresh/test_fast_big_trellis'], stdin=open(p,'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True, env={'ROUTE_TL':'2.0'})
    return fn, r.stderr.strip()

with concurrent.futures.ThreadPoolExecutor(max_workers=5) as ex:
    for fn, out in ex.map(run_one, cases):
        print(f'{fn:15s} {out}')
