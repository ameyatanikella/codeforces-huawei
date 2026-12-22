import subprocess, glob, os, concurrent.futures

src = open('research/sources/former_names/solver_v38_original.cpp').read()
idx = src.index('// Multi-Agent Collaboration Routing v38.')
base = src[:idx]

# Write a test harness that runs v38_original's anneal (saving up to 10000 snapshots),
# then compares 3 Trellis solvers on the EXACT SAME saved snapshots & BEST:
#   T1: original 3840 snapshots, 1-step
#   T2: 10000 snapshots, 1-step
#   T3: 10000 snapshots, 1+2+3-step pigeonhole bridging!
harness = r'''
struct BigTrellis {
 using U64 = uint64_t;
 static constexpr int M = 10005, H = 32768, K = 32768, J = 4096;
 struct Arc { short v0, v1, v2; int prev; uint8_t step; };
 struct Front { int tail, next; double score; };
 struct Set { U64 key; int head; ll tokens; U64 sig; U64 bs[8]; };
 struct Map {
  Set cells[M + 1]; int count = 0;
  int row[H] = {};
  int16_t first[4][J], next[4][M + 1];
  void init() { count = 0; memset(row, 0, sizeof(row)); memset(first, 0, sizeof first); }
  int slot(U64 x) {
   unsigned g = (x * 0x9e3779b97f4a7c15ull) >> (64 - 15);
   while (row[g] && cells[row[g]].key != x) g = (g + 1) & (H - 1);
   return g;
  }
  int add(U64 x, U64 sig, const U64* bs, int W) {
   int& i = row[slot(x)];
   if (!i) {
    i = ++count;
    cells[i].key = x; cells[i].head = -1; cells[i].tokens = 0; cells[i].sig = sig;
    for (int w = 0; w < W; ++w) cells[i].bs[w] = bs[w];
    for (int b = 0; b < 4; b++) {
     auto& w = first[b][(sig >> (b * 12)) & (J - 1)];
     next[b][i] = w; w = i;
    }
   }
   return i;
  }
 };
 Map tables[4]; // ring buffer of last 4 layers (k-3, k-2, k-1, k)
 Front line[4][K];
 Arc choice[505][K];
 int16_t p[M][505];
 U64 key[512], bits[M], tag[505], trace[M];
 U64 curBS[M][8];
 int n = 0;
 int size = 10000;
 double start = 0.15, nextF = start;

 BigTrellis() {
  RNG r(93979);
  for (int z = 0; z < 512; z++) {
   key[z] = (r.next() & ~511ull) | z;
   // Pigeonhole 4-slot tag: element z ONLY modifies slot (z & 3)!
   if (z < 505) tag[z] = (r.next() & U64(J - 1)) << ((z & 3) * 12);
  }
 }
 void save(const State& s, double frac) {
  if (frac < nextF || n >= size || n >= M - 1) return;
  copy_n(s.p.data(), N, p[n++]);
  nextF += (0.985 - start) / size;
 }

 double solve(State s, int maxSnaps, int maxStep, double& msOut, long& b2Out, long& b3Out) {
  double t0 = elapsed();
  b2Out = b3Out = 0;
  int useN = min(n, maxSnaps);
  int stride = max(1, n / max(1, useN));
  static int selIdx[M];
  int r = 0;
  for (int j = 0; j < n && r < useN; j += stride) selIdx[r++] = j;
  copy_n(s.p.data(), N, p[n]);
  selIdx[r++] = n;

  int W = (N + 63) / 64;
  fill_n(bits, r, 0); fill_n(trace, r, 0);
  for (int j = 0; j < r; ++j) for (int w = 0; w < W; ++w) curBS[j][w] = 0;

  // Layer 0 (empty set) in slot 3 (so k=0 looks at prev1 = slot (k+3)&3 = 3)
  tables[3].init();
  U64 zeroBS[8] = {};
  int root = tables[3].add(0, 0, zeroBS, W);
  tables[3].cells[root].head = 0;
  line[3][0] = {N, -1, 0.0};

  double slope = s.invQG * 0.001;
  auto ew = [&](int a, int b) { uint32_t h = junction[a][b]; return (h & 524287) * slope - (h >> 19) * 0.000002; };

  double best = 1e-12; int endK = -1, endIdx = -1;
  double carry = 0;
  static int by[M];
  static int seenTok[M + 1];
  int seenGen = 0;

  for (int k = 0; k < N; ++k) {
   int curSlot = k & 3;
   Map& curM = tables[curSlot];
   Front* curF = line[curSlot];
   curM.init();
   for (int j = 0; j < r; ++j) {
    int v = p[selIdx[j]][k];
    bits[j] ^= key[v];
    trace[j] ^= tag[v];
    curBS[j][v >> 6] |= 1ULL << (v & 63);
    by[j] = curM.add(bits[j], trace[j], curBS[j], W);
   }
   int q = 0;
   int ref = s.p[k], prior = k ? s.p[k - 1] : N;
   carry += ew(prior, ref) - s.PO[k] * PIN[ref] * INV_B;

   auto recordEnd = [&](int t, int lastNode, double val, int qi) {
    if (t == by[r - 1]) {
     int nxt = k + 1 < N ? s.p[k + 1] : N;
     double f = val - carry + ew(lastNode, nxt) - ew(ref, nxt);
     if (f > best) { best = f; endK = k; endIdx = qi; }
    }
   };

   // 1-step transitions from prev1 (k - 1)
   {
    int pSlot = (k + 3) & 3;
    Map& prevM = tables[pSlot];
    Front* prevF = line[pSlot];
    for (int h = 1; h <= prevM.count; ++h) {
     Set& from = prevM.cells[h]; if (from.head < 0) continue;
     // Using slot 0 (catches z&3 != 0) and slot 1 (catches z&3 == 0)!
     ++seenGen;
     for (int b = 0; b < 2; ++b) {
      for (int t = curM.first[b][(from.sig >> (12 * b)) & (J - 1)]; t; t = curM.next[b][t]) {
       if (seenTok[t] == seenGen) continue;
       U64 diff = from.key ^ curM.cells[t].key;
       int z = diff & 511;
       if (z >= N || diff != key[z] || lo[z] > k || hi[z] < k) continue;
       // Verify z not in from
       if ((from.bs[z >> 6] >> (z & 63)) & 1ULL) continue;
       seenTok[t] = seenGen;
       double val = -1e30; int arg = 0;
       for (int i = from.head; i >= 0; i = prevF[i].next) {
        double f = prevF[i].score + ew(prevF[i].tail, z);
        if (f > val) val = f, arg = i;
       }
       val -= from.tokens * PIN[z] * INV_B;
       Set& to = curM.cells[t]; to.tokens = from.tokens + O[z];
       if (q >= K) continue;
       choice[k][q] = {(short)z, -1, -1, arg, 1};
       curF[q] = {z, to.head, val}; to.head = q;
       recordEnd(t, z, val, q);
       ++q;
      }
     }
    }
   }

   // 2-step bridges from prev2 (k - 2) -> cur (size k+1)
   if (maxStep >= 2 && k >= 1) {
    int pSlot = (k + 2) & 3;
    Map& prevM = tables[pSlot];
    Front* prevF = line[pSlot];
    for (int h = 1; h <= prevM.count; ++h) {
     Set& from = prevM.cells[h]; if (from.head < 0) continue;
     ++seenGen;
     // Any 2 elements leave >= 2 of 4 slots unchanged, so checking b=0,1,2 ALWAYS hits!
     for (int b = 0; b < 3; ++b) {
      for (int t = curM.first[b][(from.sig >> (12 * b)) & (J - 1)]; t; t = curM.next[b][t]) {
       if (seenTok[t] == seenGen) continue;
       seenTok[t] = seenGen;
       Set& to = curM.cells[t];
       // Check from is subset of to and |to \ from| == 2
       int elems[4], ne = 0; bool ok = true;
       for (int w = 0; w < W; ++w) {
        if (from.bs[w] & ~to.bs[w]) { ok = false; break; }
        U64 d = to.bs[w] & ~from.bs[w];
        while (d) {
         if (ne >= 2) { ok = false; break; }
         elems[ne++] = (w << 6) | __builtin_ctzll(d);
         d &= d - 1;
        }
        if (!ok) break;
       }
       if (!ok || ne != 2) continue;
       int e0 = elems[0], e1 = elems[1];
       to.tokens = from.tokens + O[e0] + O[e1];
       for (int ord = 0; ord < 2; ++ord) {
        int a = ord ? e1 : e0, c = ord ? e0 : e1;
        if (isAnc(c, a) || lo[a] > k - 1 || hi[a] < k - 1 || lo[c] > k || hi[c] < k) continue;
        double val = -1e30; int arg = 0;
        for (int i = from.head; i >= 0; i = prevF[i].next) {
         double f = prevF[i].score + ew(prevF[i].tail, a);
         if (f > val) val = f, arg = i;
        }
        val += ew(a, c) - double(from.tokens * PIN[a] + (from.tokens + O[a]) * PIN[c]) * INV_B;
        // Dominate existing entry with same tail c in to.head?
        bool merged = false;
        for (int i = to.head; i >= 0; i = curF[i].next) {
         if (curF[i].tail == c) {
          merged = true;
          if (val > curF[i].score) {
           curF[i].score = val;
           choice[k][i] = {(short)a, (short)c, -1, arg, 2};
           recordEnd(t, c, val, i);
           b2Out++;
          }
          break;
         }
        }
        if (!merged && q < K) {
         choice[k][q] = {(short)a, (short)c, -1, arg, 2};
         curF[q] = {c, to.head, val}; to.head = q;
         recordEnd(t, c, val, q);
         ++q; b2Out++;
        }
       }
      }
     }
    }
   }

   // 3-step bridges from prev3 (k - 3) -> cur (size k+1)
   if (maxStep >= 3 && k >= 2) {
    int pSlot = (k + 1) & 3;
    Map& prevM = tables[pSlot];
    Front* prevF = line[pSlot];
    for (int h = 1; h <= prevM.count; ++h) {
     Set& from = prevM.cells[h]; if (from.head < 0) continue;
     ++seenGen;
     for (int b = 0; b < 4; ++b) {
      for (int t = curM.first[b][(from.sig >> (12 * b)) & (J - 1)]; t; t = curM.next[b][t]) {
       if (seenTok[t] == seenGen) continue;
       seenTok[t] = seenGen;
       Set& to = curM.cells[t];
       int elems[4], ne = 0; bool ok = true;
       for (int w = 0; w < W; ++w) {
        if (from.bs[w] & ~to.bs[w]) { ok = false; break; }
        U64 d = to.bs[w] & ~from.bs[w];
        while (d) {
         if (ne >= 3) { ok = false; break; }
         elems[ne++] = (w << 6) | __builtin_ctzll(d);
         d &= d - 1;
        }
        if (!ok) break;
       }
       if (!ok || ne != 3) continue;
       to.tokens = from.tokens + O[elems[0]] + O[elems[1]] + O[elems[2]];
       static const int perms[6][3] = {{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
       for (auto& pm : perms) {
        int a = elems[pm[0]], c = elems[pm[1]], d = elems[pm[2]];
        if (isAnc(c, a) || isAnc(d, a) || isAnc(d, c)) continue;
        if (lo[a] > k - 2 || hi[a] < k - 2 || lo[c] > k - 1 || hi[c] < k - 1 || lo[d] > k || hi[d] < k) continue;
        double val = -1e30; int arg = 0;
        for (int i = from.head; i >= 0; i = prevF[i].next) {
         double f = prevF[i].score + ew(prevF[i].tail, a);
         if (f > val) val = f, arg = i;
        }
        ll t1 = from.tokens + O[a], t2 = t1 + O[c];
        val += ew(a, c) + ew(c, d) - double(from.tokens * PIN[a] + t1 * PIN[c] + t2 * PIN[d]) * INV_B;
        bool merged = false;
        for (int i = to.head; i >= 0; i = curF[i].next) {
         if (curF[i].tail == d) {
          merged = true;
          if (val > curF[i].score) {
           curF[i].score = val;
           choice[k][i] = {(short)a, (short)c, (short)d, arg, 3};
           recordEnd(t, d, val, i);
           b3Out++;
          }
          break;
         }
        }
        if (!merged && q < K) {
         choice[k][q] = {(short)a, (short)c, (short)d, arg, 3};
         curF[q] = {d, to.head, val}; to.head = q;
         recordEnd(t, d, val, q);
         ++q; b3Out++;
        }
       }
      }
     }
    }
   }

   if (!q) break;
  }
  msOut = (elapsed() - t0) * 1000.0;
  if (endK < 0) return 0.0;
  auto ans = s.p;
  int k = endK, idx = endIdx;
  while (k >= 0) {
   auto a = choice[k][idx];
   if (a.step == 1) { ans[k] = a.v0; k -= 1; }
   else if (a.step == 2) { ans[k - 1] = a.v0; ans[k] = a.v1; k -= 2; }
   else { ans[k - 2] = a.v0; ans[k - 1] = a.v1; ans[k] = a.v2; k -= 3; }
   idx = a.prev;
  }
  if (validOrder(ans) && fullCost(ans) <= B) {
   double df = scoreF(ans) - s.F();
   return max(0.0, df);
  }
  return -1.0; // invalid or over B!
 }
};
static BigTrellis bt;
'''

# Hook bt.save into anneal right next to net.save!
base2 = base.replace('static Trellis net;', 'static Trellis net;\n' + harness, 1)
base2 = base2.replace('if(mainPass&&shortlist)net.save(s,frac);', 'if(mainPass&&shortlist){net.save(s,frac);bt.save(s,frac);}', 1)
# Keep original main up to end of anneal, then test T1/T2/T3 on the EXACT same BEST!
orig_main = src[idx:]
old_post = '''   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    static Band w;
    w.apply(cur,rng,TL*.98);
   }'''
new_post = '''   if(N>=50&&!BEST.p.empty()){
    double ms1=0,ms2=0,ms3=0,ms4=0; long b2=0,b3=0,d1=0,d2=0;
    double g1=bt.solve(cur, 3840, 1, ms1, d1, d2);
    double g2=bt.solve(cur, 10000, 1, ms2, d1, d2);
    double g3=bt.solve(cur, 3840, 2, ms3, b2, d2);
    double g4=bt.solve(cur, 3840, 3, ms4, b2, b3);
    fprintf(stderr, "TRE snaps=%d | 3.8k-1s: +%.6f(%.0fms) | 10k-1s: +%.6f(%.0fms) | 3.8k-2s: +%.6f(%.0fms,b2=%ld) | 3.8k-3s: +%.6f(%.0fms,b3=%ld)\\n",
     bt.n, g1, ms1, g2, ms2, g3, ms3, b2, g4, ms4, b3);
   }'''
assert old_post in orig_main
full = base2 + orig_main.replace(old_post, new_post, 1)
open('research/experiments/v39_fresh/test_trellis_bridge.cpp', 'w').write(full)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'research/experiments/v39_fresh/test_trellis_bridge.cpp', '-o', 'research/experiments/v39_fresh/test_trellis_bridge'], check=True)

cases = ['p01_s00_N335','p02_s00_N406','p03_s00_N497','p05_s00_N434','p06_s00_N497','p10_s00_N497','p14_s00_N387','p15_s00_N493','p18_s00_N478','p23_s00_N497']
def run_one(fn):
    p = f'bin/cf_local/cases/v39_dev1/{fn}.in'
    r = subprocess.run(['research/experiments/v39_fresh/test_trellis_bridge'], stdin=open(p,'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True, env={'ROUTE_TL':'2.0'})
    return fn, r.stderr.strip()

with concurrent.futures.ThreadPoolExecutor(max_workers=5) as ex:
    for fn, out in ex.map(run_one, cases):
        print(f'{fn:15s} {out}')
