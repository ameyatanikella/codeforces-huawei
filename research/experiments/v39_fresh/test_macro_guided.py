import subprocess, glob, os, re, concurrent.futures

src = open('research/sources/former_names/solver_v38_original.cpp').read()
idx = src.index('// Multi-Agent Collaboration Routing v38.')
base = src[:idx]

macro_code = r'''
// Candidate-Guided Multi-Level Macro-Block SA (with macro-fan + macro-chainStep + exact bitmask prec/windows/cost)
struct MacroGuidedSA {
 struct Block {
  int at, to, len, first, last;
  int early, late;
  ll o, p;
  uint64_t predA, predB, succA, succB;
 };
 Block blk[128];
 int ord[128], pos[128], startPos[129];
 ll PO[129], PP[129];
 uint32_t mJunc[129][129];
 int mPref[128][16], mPrefN[128];
 int M;

 static inline bool hasBit(uint64_t a, uint64_t b, int k) { return ((k < 64 ? a : b) >> (k & 63)) & 1ULL; }
 static inline void setBit(uint64_t& a, uint64_t& b, int k) { (k < 64 ? a : b) |= 1ULL << (k & 63); }

 void rebuild(int a, int c) {
  int sp = startPos[a];
  ll o = PO[a], p = PP[a];
  for (int k = a; k <= c; ++k) {
   int id = ord[k];
   pos[id] = k;
   startPos[k] = sp;
   sp += blk[id].len;
   PO[k + 1] = o += blk[id].o;
   PP[k + 1] = p += blk[id].p;
  }
  startPos[c + 1] = sp;
 }

 bool precRot(int a, int b, int c) const {
  uint64_t mA = 0, mB = 0;
  if (b - a <= c - b + 1) {
   for (int k = b; k <= c; ++k) setBit(mA, mB, ord[k]);
   for (int k = a; k < b; ++k) {
    int u = ord[k];
    if ((blk[u].succA & mA) | (blk[u].succB & mB)) return false;
   }
  } else {
   for (int k = a; k < b; ++k) setBit(mA, mB, ord[k]);
   for (int k = b; k <= c; ++k) {
    int u = ord[k];
    if ((blk[u].predA & mA) | (blk[u].predB & mB)) return false;
   }
  }
  return true;
 }

 bool winRot(int a, int b, int c) const {
  int shA = startPos[c + 1] - startPos[b];
  int shB = -(startPos[b] - startPos[a]);
  for (int k = a; k < b; ++k) if (startPos[k] + shA > blk[ord[k]].late) return false;
  for (int k = b; k <= c; ++k) if (startPos[k] + shB < blk[ord[k]].early) return false;
  return true;
 }

 void applyRot(int a, int b, int c) {
  int tmp[128];
  int x = b - a, y = c + 1 - b;
  memcpy(tmp, ord + a, sizeof(int) * x);
  memmove(ord + a, ord + b, sizeof(int) * y);
  memcpy(ord + a + y, tmp, sizeof(int) * x);
  rebuild(a, c);
 }

 bool run(State& s, RNG& rng, double budgetSec) {
  if (N < 30) return false;
  double stop = elapsed() + budgetSec;
  bool anyImp = false;
  double unit = 0.001 + 38.0 * min(0.01, s.invQG);
  double slope0 = s.invQG * 0.001;

  for (int round = 0; elapsed() < stop; ++round) {
   int targetM = min(N, (round % 3 == 0) ? 96 : (round % 3 == 1) ? 124 : 68);
   static double score[505];
   static int idxArr[505];
   double fuzz = 0.20 + 0.60 * rng.uni();
   double costW = (round & 1) ? 0.8 : 0.2;
   for (int k = 1; k < N; ++k) {
    int a = s.p[k - 1], b = s.p[k];
    double ev = sv(a, b) * s.invQG - 0.002 * rv(a, b);
    double reg = (ev - (res[a] + bid[b])) / unit;
    double invC = max(0.0, double(O[a] * PIN[b] - O[b] * PIN[a]) * INV_B) / unit;
    score[k] = reg - costW * invC + fuzz * (rng.uni() - 0.5);
    idxArr[k - 1] = k;
   }
   int cuts = targetM - 1;
   nth_element(idxArr, idxArr + cuts, idxArr + N - 1, [&](int a, int b) { return score[a] < score[b]; });
   static char isCut[505];
   fill_n(isCut, N + 1, 0);
   for (int i = 0; i < cuts; ++i) isCut[idxArr[i]] = 1;
   isCut[N] = 1;

   static int own[505];
   M = 0;
   for (int i = 0; i < N; ) {
    int j = i + 1;
    while (j < N && !isCut[j]) ++j;
    Block& b = blk[M];
    b.at = i; b.to = j; b.len = j - i;
    b.first = s.p[i]; b.last = s.p[j - 1];
    b.o = s.PO[j] - s.PO[i]; b.p = s.PP[j] - s.PP[i];
    int el = 0, lt = N - b.len;
    for (int k = i; k < j; ++k) {
     int u = s.p[k]; own[u] = M;
     el = max(el, lo[u] - (k - i));
     lt = min(lt, hi[u] - (k - i));
    }
    b.early = el; b.late = lt;
    b.predA = b.predB = b.succA = b.succB = 0;
    ++M; i = j;
   }
   if (M < 6) continue;
   for (int i = 0; i < M; ++i) {
    for (int k = blk[i].at; k < blk[i].to; ++k) {
     int u = s.p[k];
     for (int v : succ[u]) {
      int j = own[v];
      if (j != i) {
       setBit(blk[i].succA, blk[i].succB, j);
       setBit(blk[j].predA, blk[j].predB, i);
      }
     }
    }
   }
   // Transitive closure of macro DAG!
   for (int k = 0; k < M; ++k) {
    for (int i = 0; i < M; ++i) if (hasBit(blk[i].succA, blk[i].succB, k)) {
     blk[i].succA |= blk[k].succA; blk[i].succB |= blk[k].succB;
    }
   }
   for (int i = 0; i < M; ++i) blk[i].predA = blk[i].predB = 0;
   for (int i = 0; i < M; ++i) for (int j = 0; j < M; ++j) if (hasBit(blk[i].succA, blk[i].succB, j)) setBit(blk[j].predA, blk[j].predB, i);

   for (int i = 0; i <= M; ++i) {
    int u = (i == M) ? N : blk[i].last;
    for (int j = 0; j <= M; ++j) {
     int v = (j == M) ? N : blk[j].first;
     mJunc[i][j] = junction[u][v];
    }
   }
   // Build candidate outgoing list mPref[i] (top 14 by ev - bid)
   for (int i = 0; i < M; ++i) {
    pair<double, int> cand[128];
    int cn = 0;
    for (int j = 0; j < M; ++j) if (j != i && !hasBit(blk[j].succA, blk[j].succB, i)) {
     uint32_t e = mJunc[i][j];
     double v = (e & 524287) * slope0 - (e >> 19) * 2e-6 - 0.72 * bid[blk[j].first] - 0.15 * tax[blk[i].last][blk[j].first];
     cand[cn++] = {-v, j};
    }
    int k = min(14, cn);
    partial_sort(cand, cand + k, cand + cn);
    mPrefN[i] = k;
    for (int t = 0; t < k; ++t) mPref[i][t] = cand[t].second;
   }

   for (int i = 0; i < M; ++i) ord[i] = i;
   startPos[0] = 0; PO[0] = 0; PP[0] = 0;
   rebuild(0, M - 1);
   ll curCost = s.cost, curGi = s.Gi, curEi = s.Ei;
   double curG = s.G, curE = s.E, invQG = s.invQG;
   double bestF = s.F();
   int bestOrd[128];
   bool roundImp = false;

   double T0 = unit * (0.30 + 0.25 * rng.uni());
   double Tend = unit * 0.005;
   double rStart = elapsed();
   double rEnd = min(stop, rStart + 0.05);
   double invDur = 1.0 / max(1e-6, rEnd - rStart);
   double invT = 1.0 / T0;
   long acc = 0;

   for (int it = 0; ; ++it) {
    if ((it & 255) == 0) {
     double t = elapsed();
     if (t >= rEnd) break;
     double fr = (t - rStart) * invDur;
     invT = 1.0 / (T0 * pow(Tend / T0, fr));
    }
    // Candidate-guided 3-opt macro rotation (fan over 3rd cut!)
    int u = rng.range(M);
    if (!mPrefN[u]) continue;
    int x = pos[u];
    int v = mPref[u][rng.range(1 + rng.range(mPrefN[u]))];
    int y = pos[v];
    if (y == x || y == x + 1) continue;
    int i = x + 1, j = y;
    bool side = rng.next() & 1;
    int gap = 1 + rng.range(min(6, M));
    int mn = (i < j) ? (side ? j + 1 : 0) : (j + 1);
    int mx = (i < j) ? (side ? M : i - 1) : (i - 1);
    if (mn > mx) continue;
    int k0 = side ? min(mx, j + gap) : max(mn, i - gap);

    int xi = i < M ? ord[i] : M, yj = j ? ord[j - 1] : M;
    uint32_t l0 = mJunc[u][v], h0 = mJunc[u][xi] + mJunc[yj][v];
    ll q = PO[j] - PO[i], p_ = PP[j] - PP[i];
    double scale = invQG * 0.001, coin = -log((rng.range(4096) + 0.5) / 4096.0) / invT;

    int bestK = -1, bGi = 0, bEi = 0; ll bC = 0; double bestZ = 0;
    for (int t = 0; t < 4; ++t) {
     int k = k0 + (side ? t : -t);
     if (k < mn || k > mx) break;
     int ok_ = k ? ord[k - 1] : M, dk = k < M ? ord[k] : M;
     uint32_t ge = l0 + mJunc[yj][dk] + mJunc[ok_][xi];
     uint32_t old = h0 + mJunc[ok_][dk];
     int dg = int(ge & 524287) - int(old & 524287);
     int de = int(ge >> 19) - int(old >> 19);
     ll dc = (PO[k] - PO[i]) * p_ - (PP[k] - PP[i]) * q;
     if (curCost + dc > B && dc > 0) continue;
     double z = dg * scale - de * 2e-6 - double(dc) * INV_B + coin;
     if (z > bestZ) {
      int ma = min({i, j, k}), mc = max({i, j, k}) - 1, mb = i + j + k - ma - mc - 1;
      if (winRot(ma, mb, mc) && precRot(ma, mb, mc)) {
       bestZ = z; bestK = k; bGi = dg; bEi = de; bC = dc; break;
      }
     }
    }
    if (bestK < 0) continue;
    int ma = min({i, j, bestK}), mc = max({i, j, bestK}) - 1, mb = i + j + bestK - ma - mc - 1;
    applyRot(ma, mb, mc);
    curCost += bC; curGi += bGi; curEi += bEi;
    curG = curGi * 0.001; curE = curEi * 0.001; invQG = (Qsum + curG >= 1.0) ? (1.0 / (Qsum + curG)) : 2.0;
    acc++;
    if (curCost <= B) {
     double nf = logq(curG) - double(curCost) * INV_B - 0.002 * curE;
     if (nf > bestF + 1e-12) { bestF = nf; copy_n(ord, M, bestOrd); roundImp = true; }
    }
   }
   if (roundImp) {
    vector<int> p; p.reserve(N);
    for (int i = 0; i < M; ++i) {
     auto& b = blk[bestOrd[i]];
     for (int k = b.at; k < b.to; ++k) p.push_back(s.p[k]);
    }
    if (validOrder(p) && fullCost(p) <= B && scoreF(p) > s.F() + 1e-12) {
     s.init(p); offerBest(s); anyImp = true;
    }
   }
  }
  return anyImp;
 }
};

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
 for (int i = 0; i < N; i++) data0[i] = {int(O[i]), int(PIN[i]), int16_t(lo[i]), int16_t(hi[i])};
 double maxRowS = 0;
 for (int a = 0; a < N; a++) { double m = 0; for (int b = 0; b < N; b++) m = max(m, sv(a, b)); maxRowS += m; }
 QG_EST = max(1.0, Qsum + 0.7 * maxRowS);
 toll = 0.15; slotPrices();

 vector<int> ord(N);
 FILE* fo = fopen(argv[2], "r");
 for (int i = 0; i < N; i++) { int x; fscanf(fo, "%d", &x); ord[i] = x - 1; }
 fclose(fo);

 State s; s.init(ord);
 initQ(13);
 edgePrices(s.invQG); edgePrices(s.invQG);
 makeCandidates();
 RNG rng(77771);
 for (double &d : shock) { double u = (rng.range(1048576) + .5) / 1048576.; d = -log(-log(u)); }
 auto pts = [&](const State& st) {
  double qual = U == 0 ? 1.0 : (Qsum + st.G) / U;
  return 100.0 * qual * exp(-double(st.cost) * INV_B) * exp(-0.002 * st.E);
 };
 double p0 = pts(s);
 static MacroGuidedSA ms;
 ms.run(s, rng, 0.30);
 double p1 = pts(s);
 polish(s, elapsed() + 0.05);
 double p2 = pts(s);
 printf("p0=%.5f | +macro=%.5f | +polish=%.5f | total=+%.5f\n", p0, p1 - p0, p2 - p1, p2 - p0);
 return 0;
}
'''

open('research/experiments/v39_fresh/test_macro_guided.cpp', 'w').write(base + macro_code)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', 'research/experiments/v39_fresh/test_macro_guided.cpp', '-o', 'research/experiments/v39_fresh/test_macro_guided'], check=True)

cases = sorted(glob.glob('bin/cf_local/cases/v39_dev1/*.in'))
def run_one(path):
    fn = os.path.basename(path)[:-3]
    outp = f'bin/cf_local/runs/v39_base_dev1/{fn}_v38_original.out'
    r = subprocess.run(['research/experiments/v39_fresh/test_macro_guided', path, outp], capture_output=True, text=True)
    return fn, r.stdout.strip()

tot0 = totm = totp = 0.0
with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:
    for fn, line in ex.map(run_one, cases):
        print(f'{fn:15s} {line}')
        vals = [float(x.split('=')[1]) for x in re.findall(r'[a-zA-Z0-9_+]+=[0-9.+ -]+', line.replace('=+','='))]
        tot0 += vals[0]; totm += vals[1]; totp += vals[3]
print(f'TOTAL           p0={tot0:.5f} | +macro=+{totm:.5f} | +total=+{totp:.5f}')
