import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")
src = "#include <fstream>\n" + src

# 1. Test Exact Variable-Length Backbone Band (upgraded Mask to 4 x uint64_t = 256 chains! + union-edge preference!)
# AND exact true-slot Backbone SA!
# Let's first write a super-clean, 100% exact 256-chain Band (using exact variable-length chains!) right before main(),
# that takes routes R_0..R_{R-1}, contracts unanimous edges into K <= 254 chains, boosts edges seen in ANY parent R_r,
# and runs wide-beam Band (width=1024, cap=10, degree=24) over ALL K chains (or chunks of 250)!

bb_band = r'''
struct BigBand {
 using U64 = uint64_t;
 struct Mask {
  U64 w[4] = {};
  Mask operator&(const Mask& x) const { return {{w[0]&x.w[0], w[1]&x.w[1], w[2]&x.w[2], w[3]&x.w[3]}}; }
  Mask operator|(const Mask& x) const { return {{w[0]|x.w[0], w[1]|x.w[1], w[2]|x.w[2], w[3]|x.w[3]}}; }
  void mark(int k) { w[k>>6] |= 1ULL << (k&63); }
  void del(int k) { w[k>>6] &= ~(1ULL << (k&63)); }
  bool has(int k) const { return (w[k>>6] >> (k&63)) & 1ULL; }
  int first() const {
   for (int i = 0; i < 4; ++i) if (w[i]) return (i<<6) + __builtin_ctzll(w[i]);
   return 256;
  }
  int pop() {
   for (int i = 0; i < 4; ++i) if (w[i]) { int b = __builtin_ctzll(w[i]); w[i] &= w[i]-1; return (i<<6) + b; }
   return 256;
  }
  int count() const { return __builtin_popcountll(w[0])+__builtin_popcountll(w[1])+__builtin_popcountll(w[2])+__builtin_popcountll(w[3]); }
  operator bool() const { return (w[0]|w[1]|w[2]|w[3]) != 0; }
  bool operator==(const Mask& o) const { return w[0]==o.w[0] && w[1]==o.w[1] && w[2]==o.w[2] && w[3]==o.w[3]; }
 };
 static Mask prefix(int i) {
  Mask m;
  for (int b = 0; b < 4; ++b) {
   int rem = i - (b<<6);
   if (rem <= 0) m.w[b] = 0;
   else if (rem >= 64) m.w[b] = ~0ULL;
   else m.w[b] = (1ULL << rem) - 1;
  }
  return m;
 }
 static Mask headsOf(const Mask& a) {
  Mask h;
  h.w[0] = a.w[0] & ~(a.w[0] << 1);
  h.w[1] = a.w[1] & ~((a.w[1] << 1) | (a.w[0] >> 63));
  h.w[2] = a.w[2] & ~((a.w[2] << 1) | (a.w[1] >> 63));
  h.w[3] = a.w[3] & ~((a.w[3] << 1) | (a.w[2] >> 63));
  return h;
 }
 static constexpr int M = 256, H = 1 << 17, W = 1024, K = 32;
 struct Job { int at, to, early, late, from, last, len, deadline; ll o, p; Mask pred, pref; };
 struct Line { Mask rem, due; int tm, last; unsigned hash; double value; };
 struct Ed { double raw, f; unsigned code; int src; short job; };
 struct Back { short father, job; };

 int generation = 0, tab[H] = {}, loc[H], own[505], dueOrder[M], units;
 unsigned key[M];
 double value[M][M], share[M], prior[M], slope, unit;
 ll po[M+1], pp[M+1]; int pi[M+1];
 Job job[M]; Ed pool[W * (K + 12)]; Line front[W], after[W]; Back route[M][W];
 int cutbin[W * (K + 12)];
 uint8_t parentEdge[505][505];

 BigBand() { RNG gen(212733); for (auto& x : key) x = (unsigned)gen.next(); }
 double w(int a, int b) const { uint32_t e = junction[a][b]; return (e & 524287) * slope - (e >> 19) * 0.000002; }

 // Break s[l..r) according to brk[0..N-1] (must produce <= 254 pieces) and run exact wide beam!
 bool runOnPieces(State& s, const vector<int>& brk, RNG& rng, int l, int r, bool rev,
                  int width, int cap, int degree, double fee, double noiseAmp, double stop) {
  unit = .001 + 38 * min(.01, s.invQG); slope = s.invQG * .001;
  int m = 0; fill_n(own, N, -1);
  for (int i = l; i < r; ) {
   int j = i + 1;
   while (j < r && !brk[j - 1]) ++j;
   if (m >= 254) return false;
   Job& z = job[m++]; z.at = i; z.to = j; i = j;
  }
  units = m;
  if (rev) reverse(job, job + m);
  po[0] = pp[0] = pi[0] = 0;
  for (int i = 0; i < m; ++i) {
   auto& z = job[i]; int a = z.at, b = z.to;
   int low = 0, high = N;
   for (int k = a; k < b; ++k) {
    int u = s.p[k]; own[u] = i;
    low = max(low, lo[u] - (k - a)); high = min(high, hi[u] - (k - a));
   }
   z.len = b - a;
   z.early = rev ? r - high - z.len : low - l;
   z.late  = rev ? r - low - z.len  : high - l;
   z.o = s.PO[b] - s.PO[a]; z.p = s.PP[b] - s.PP[a]; if (rev) swap(z.o, z.p);
   z.from = s.p[rev ? b - 1 : a]; z.last = s.p[rev ? a : b - 1];
   po[i + 1] = po[i] + z.o; pp[i + 1] = pp[i] + z.p; pi[i + 1] = pi[i] + z.len;
   dueOrder[i] = i;
  }
  sort(dueOrder, dueOrder + m, [&](int i, int j) { return job[i].late < job[j].late; });
  for (int i = 0; i < m; ++i) job[dueOrder[i]].deadline = i;
  int before = l ? s.p[l - 1] : N, nextN = r < N ? s.p[r] : N;
  job[m].last = rev ? nextN : before; job[m].from = rev ? before : nextN;
  auto arc = [&](int a, int b) { return rev ? w(b, a) : w(a, b); };
  auto inPar = [&](int a, int b) { if (a >= N || b >= N) return 0; return rev ? (int)parentEdge[b][a] : (int)parentEdge[a][b]; };
  for (int a = 0; a <= m; ++a) {
   int u = job[a].last, b = a == m ? 0 : a + 1, v = job[b].from;
   double z = arc(u, v); prior[b] = z;
   share[a] = (u == N || v == N) ? z * .5 : ((1 - .24) * .5 * (z + (rev ? bid[u] - res[v] : res[u] - bid[v])) + .24 * (rev ? bid[u] : res[u]));
  }
  for (int i = 0; i <= m; ++i) {
   Job& d = job[i]; d.pref = {}; d.pred = {};
   if (i < m) for (int k = d.at; k < d.to; ++k) {
    int v = s.p[k]; for (int a : (rev ? succ[v] : pred[v])) if (own[a] >= 0 && own[a] != i) d.pred.mark(own[a]);
   }
   double rank[K]; int nn = 0, ind[K]; int k = i == m ? 0 : i + 1;
   for (int j = 0; j <= m; ++j) {
    double delta = arc(d.last, job[j].from) - prior[j] + share[j ? j - 1 : m] - share[i];
    value[i][j] = delta / unit;
    if (j == m || j == i || j == k) continue;
    // ALWAYS include parent-union edges in pref!
    if (inPar(d.last, job[j].from) > 0) { d.pref.mark(j); continue; }
    double z = delta - 0.12 * unit * (.014 * abs(pi[k] - pi[j]) + .2 * min(4, max({0, job[j].early - pi[k], pi[k] - job[j].late})));
    if (nn == degree && rank[nn - 1] >= z) continue;
    int t = min(nn, degree - 1);
    while (t && rank[t - 1] < z) rank[t] = rank[t - 1], ind[t] = ind[t - 1], --t;
    rank[t] = z; ind[t] = j; nn = min(nn + 1, degree);
   }
   for (int j = 0; j < nn; ++j) d.pref.mark(ind[j]);
  }

  Line* x = front, *y = after;
  x[0] = {prefix(m), prefix(m), 0, m, 0, 0};
  int n = 1, best = -1, owner = 0, id0 = -1; double high = 1e-12, low = -1.0;
  double ev = fee, inv = INV_B / unit, bins = 126.0, margin = 0.14;
  double noise0[4096];
  for (int i = 0; i < 4096; ++i) noise0[i] = noiseAmp * shock[rng.next() & 65535];

  for (int k = 0; k < m && n; ++k) {
   if (!(k & 3) && elapsed() > stop) break;
   int num = 0; generation++; int counts[256] = {}; double floor = low - margin;
   Mask fullM = prefix(m), pk1 = prefix(k + 1);
   Mask suffix; for (int b = 0; b < 4; ++b) suffix.w[b] = (~pk1.w[b]) & fullM.w[b];

   for (int j = 0; j < n; ++j) {
    auto& t = x[j]; Mask a = t.rem;
    int wIdx = dueOrder[t.due.first()], expires = job[wIdx].late, at = t.tm;
    if (expires < at) continue;
    int v = t.last;
    Mask heads = headsOf(a);
    int gaps = heads.count();
    Mask choices = (heads | job[v].pref) & a;
    int base = heads.first();
    if (base + 1 < m && a.has(base + 1)) choices.mark(base + 1);
    if (expires == at) { choices = {}; choices.mark(wIdx); }
    while (choices) {
     int i = choices.pop(); auto& z = job[i];
     if (z.early > at || z.late < at || (i != wIdx && expires < at + z.len) || (z.pred & a)) continue;
     int g = gaps + int(i && a.has(i - 1)) + int(a.has(i + 1)) - 1;
     if (g > cap) continue;
     ll C = 0;
     if (i != base) {
      Mask b = a & prefix(i);
      while (b) {
       int u = b.first(); int e = u;
       // Find contiguous run of 1s starting at u in b!
       while (e < i && b.has(e)) { b.del(e); ++e; }
       C += (pp[e] - pp[u]) * z.o - (po[e] - po[u]) * z.p;
      }
     }
     double d = t.value + value[v][i] - C * inv;
     Mask tail = a; tail.del(i);
     if (tail == suffix) {
      double cost = d + value[i][k + 1];
      if (cost > high) high = cost, best = k, owner = j, id0 = i;
     }
     unsigned h = t.hash ^ key[i]; int hb = (int)((h + key[i] * 13585u) & (H - 1));
     double fit = d - ev * g + noise0[rng.next() & 4095];
     if (fit < floor && n > width / 2 && h != 0) continue;
     int e;
     if (tab[hb] == generation && pool[loc[hb]].code == h && pool[loc[hb]].job == i) {
      e = loc[hb];
      if (d <= pool[e].raw) continue;
      counts[cutbin[e]]--;
     } else {
      if (num >= W * (K + 12) - 2) continue;
      tab[hb] = generation; loc[hb] = e = num++;
     }
     int bin = 84 + int(clamp((fit - low) * bins, -84., 171.));
     counts[bin]++; cutbin[e] = bin;
     pool[e] = {d, fit, h, j, (short)i};
    }
   }
   int capW = width, minbin = 255;
   while (minbin > 0 && capW > counts[minbin]) capW -= counts[minbin--];
   if (num >= width) low += (minbin - 84) / bins; else low = max(-2.5, low - 0.2);
   n = 0;
   for (int a = 0; a < num && n < width; ++a) {
    int b = cutbin[a]; if (b < minbin || (b == minbin && --capW < 0)) continue;
    int j = n++; auto& c = pool[a]; int i = c.job; auto& z = job[i]; auto& t = y[j];
    t = x[c.src]; route[k][j] = {(short)c.src, (short)i};
    t.value = c.raw; t.rem.del(i); t.due.del(z.deadline); t.tm += z.len; t.last = i; t.hash = c.code;
   }
   swap(x, y);
  }
  if (best >= 0) {
   int ids[M]; ids[best] = id0; int ix = owner;
   for (int k = best - 1; k >= 0; --k) { auto z = route[k][ix]; ids[k] = z.job; ix = z.father; }
   auto p = s.p;
   int a = rev ? r - pi[best + 1] : l;
   for (int k = 0; k <= best; ++k) {
    auto& z = job[ids[rev ? best - k : k]];
    for (int j = z.at; j < z.to; ++j) p[a++] = s.p[j];
   }
   if (validOrder(p) && fullCost(p) <= B && scoreF(p) > s.F() + 1e-12) {
    s.init(p); offerBest(s); return true;
   }
  }
  return false;
 }
};
'''

assert "int main(){" in src
src = src.replace("int main(){", bb_band + "\nint main(){", 1)

hook = r'''
 if (getenv("BB_ROUTES")) {
  string list = getenv("BB_ROUTES");
  vector<vector<int>> rts;
  size_t pos = 0;
  while (pos < list.size()) {
   size_t comma = list.find(',', pos);
   string fn = list.substr(pos, comma == string::npos ? string::npos : comma - pos);
   ifstream fin(fn); vector<int> p(N);
   for (int i = 0; i < N; ++i) { fin >> p[i]; p[i]--; }
   rts.push_back(p);
   if (comma == string::npos) break;
   pos = comma + 1;
  }
  // Init junction + shock + edgePrices
  for (double& d : shock) { double u = (rng.range(1048576) + .5) / 1048576.; d = -log(-log(u)); }
  State sBest; double bestF = -1e99;
  for (auto& rt : rts) { State st; st.init(rt); if (st.F() > bestF) { bestF = st.F(); sBest = st; } }
  edgePrices(1.0 / max(1.0, Qsum + sBest.G));
  initQ(13);
  static BigBand bb;
  memset(bb.parentEdge, 0, sizeof(bb.parentEdge));
  for (auto& rt : rts) for (int i = 0; i + 1 < N; ++i) bb.parentEdge[rt[i]][rt[i + 1]]++;
  int R = (int)rts.size();
  // Lock unanimous edges (parentEdge == R)!
  vector<int> brk(N, 0);
  int nPieces = 1;
  for (int i = 0; i + 1 < N; ++i) {
   if (bb.parentEdge[sBest.p[i]][sBest.p[i + 1]] < R) { brk[i] = 1; nPieces++; }
  }
  double origPts = 100.0 * exp(sBest.F()) / U;
  double t0 = elapsed();
  int imps = 0;
  // Run multiple fwd/bwd sweeps with varying fee & noise over ALL pieces (or sliding 250-piece windows if nPieces > 254)!
  for (int pass = 0; pass < 12 && elapsed() < t0 + 0.80; ++pass) {
   bool rev = pass & 1;
   double fee = (pass < 4) ? 0.0 : (0.04 + 0.08 * (pass % 3));
   double noise = (pass < 2) ? 0.0 : 0.06;
   int l = 0, r = N;
   if (nPieces > 254) {
    // Pick a contiguous slice of ~240 pieces!
    int startP = (pass * 47) % max(1, nPieces - 240);
    int pc = 0;
    for (int i = 0; i < N; ++i) {
     if (pc == startP && l == 0 && startP > 0) l = i;
     if (i + 1 < N && brk[i]) pc++;
     if (pc == startP + 240) { r = i + 1; break; }
    }
   }
   if (bb.runOnPieces(sBest, brk, rng, l, r, rev, 800, 10, 20, fee, noise, t0 + 0.80)) {
    imps++;
    // Rebuild brk on improved sBest
    nPieces = 1;
    for (int i = 0; i + 1 < N; ++i) {
     brk[i] = (bb.parentEdge[sBest.p[i]][sBest.p[i + 1]] < R) ? 1 : 0;
     nPieces += brk[i];
    }
   }
  }
  double endPts = 100.0 * exp(sBest.F()) / U;
  fprintf(stderr, "  BigBand pieces=%d | imps=%d | orig=%.4f -> end=%.4f (d=%+.4f) in %.3fs\n",
          nPieces, imps, origPts, endPts, endPts - origPts, elapsed() - t0);
  return 0;
 }
'''
assert "   double cutoff=.82;" in src
src = src.replace("   double cutoff=.82;", hook + "\n   double cutoff=.82;", 1)

open("research/experiments/v39_fresh/solver_bb_band.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_bb_band.cpp", "-o", "research/experiments/v39_fresh/solver_bb_band"])
print("Compiled solver_bb_band OK!")
