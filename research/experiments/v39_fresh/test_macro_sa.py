import subprocess, glob, os, re, concurrent.futures

src = open('research/sources/former_names/solver_v38_original.cpp').read()
idx = src.index('// Multi-Agent Collaboration Routing v38.')
base = src[:idx]

macro_code = r'''
// Multi-Level Coarsened Macro-Block Simulated Annealing
// Contracts contiguous strong segments of s.p into M <= 126 macro-blocks and
// runs ultra-fast exact-precedence, exact-window, exact-cost SA (3-opt, 4-opt, swap, heatBath)
// with ZERO gap cap and ZERO degree cap!
struct MacroSA {
 struct Block {
  int at, to, len, first, last;
  int early, late; // valid start position [early, late] in 0..N-len
  ll o, p;
  uint64_t predA, predB;
  uint64_t succA, succB;
 };
 Block blk[128];
 int ord[128], pos[128], startPos[129];
 ll PO[129], PP[129];
 int M;

 static inline bool hasBit(uint64_t a, uint64_t b, int k) {
  return ((k < 64 ? a : b) >> (k & 63)) & 1ULL;
 }
 static inline void setBit(uint64_t& a, uint64_t& b, int k) {
  (k < 64 ? a : b) |= 1ULL << (k & 63);
 }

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

 bool run(State& s, RNG& rng, double budgetSec) {
  if (N < 30) return false;
  double stop = elapsed() + budgetSec;
  bool anyImp = false;
  double unit = 0.001 + 38.0 * min(0.01, s.invQG);

  for (int round = 0; elapsed() < stop; ++round) {
   // Choose target number of macro-blocks M in [28, min(N, 120)]
   int mode = round % 4;
   int targetM = min(N, mode == 0 ? 48 : mode == 1 ? 76 : mode == 2 ? 108 : (32 + rng.range(88)));
   // Score every internal edge (k-1 -> k) for breaking
   static double score[505];
   static int idxArr[505];
   double costW = (mode == 2) ? 1.2 : 0.4;
   double fuzz = 0.25 + 0.5 * rng.uni();
   for (int k = 1; k < N; ++k) {
    int a = s.p[k - 1], b = s.p[k];
    double ev = sv(a, b) * s.invQG - 0.002 * rv(a, b);
    double reg = (ev - (res[a] + bid[b])) / unit;
    double invC = max(0.0, double(O[a] * PIN[b] - O[b] * PIN[a]) * INV_B) / unit;
    // Also consider slot cost profile regret at boundaries
    score[k] = reg - costW * invC + fuzz * (rng.uni() - 0.5);
    idxArr[k - 1] = k;
   }
   int cuts = targetM - 1;
   nth_element(idxArr, idxArr + cuts, idxArr + N - 1, [&](int a, int b) { return score[a] < score[b]; });
   static char isCut[505];
   fill_n(isCut, N + 1, 0);
   for (int i = 0; i < cuts; ++i) isCut[idxArr[i]] = 1;
   isCut[N] = 1;

   // Build macro-blocks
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
     int u = s.p[k];
     own[u] = M;
     el = max(el, lo[u] - (k - i));
     lt = min(lt, hi[u] - (k - i));
    }
    b.early = el; b.late = lt;
    b.predA = b.predB = b.succA = b.succB = 0;
    ++M;
    i = j;
   }
   if (M < 4) continue;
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
   // Precompute inter-block edge table (M x M)
   static uint32_t mJunc[129][129];
   for (int i = 0; i <= M; ++i) {
    int u = (i == M) ? N : blk[i].last;
    for (int j = 0; j <= M; ++j) {
     int v = (j == M) ? N : blk[j].first;
     mJunc[i][j] = junction[u][v];
    }
   }

   for (int i = 0; i < M; ++i) ord[i] = i;
   startPos[0] = 0; PO[0] = 0; PP[0] = 0;
   rebuild(0, M - 1);
   ll curCost = s.cost, curGi = s.Gi, curEi = s.Ei;
   double curG = s.G, curE = s.E, invQG = s.invQG;
   double bestF = s.F();
   int bestOrd[128];
   bool roundImp = false;

   double T0 = unit * (0.18 + 0.20 * rng.uni());
   double Tend = unit * 0.008;
   double rStart = elapsed();
   double rEnd = min(stop, rStart + 0.035);
   double invDur = 1.0 / max(1e-6, rEnd - rStart);
   double invT = 1.0 / T0;

   auto edgeD = [&](int a, int b) -> uint32_t { return mJunc[a][b]; };

   for (int it = 0; ; ++it) {
    if ((it & 255) == 0) {
     double t = elapsed();
     if (t >= rEnd) break;
     double fr = (t - rStart) * invDur;
     invT = 1.0 / (T0 * pow(Tend / T0, fr));
    }
    int mvType = (it & 31) == 0 ? 3 : (rng.range(10) < 7 ? 0 : (rng.range(2) ? 1 : 2));
    if (mvType == 0) {
     // 3-opt rotation of macro-blocks [a, b) and [b, c]
     int a = rng.range(M - 1);
     int lenA = 1 + rng.range(min(M - 1 - a, (rng.range(3) == 0) ? (M - 1 - a) : 6));
     int b = a + lenA;
     int lenB = 1 + rng.range(M - b);
     int c = b + lenB - 1;
     // Precedence check: no succ of [a,b) in [b,c]
     uint64_t mA = 0, mB = 0;
     if (b - a <= c - b + 1) {
      for (int k = b; k <= c; ++k) setBit(mA, mB, ord[k]);
      bool ok = true;
      for (int k = a; k < b; ++k) {
       int u = ord[k];
       if ((blk[u].succA & mA) | (blk[u].succB & mB)) { ok = false; break; }
      }
      if (!ok) continue;
     } else {
      for (int k = a; k < b; ++k) setBit(mA, mB, ord[k]);
      bool ok = true;
      for (int k = b; k <= c; ++k) {
       int u = ord[k];
       if ((blk[u].predA & mA) | (blk[u].predB & mB)) { ok = false; break; }
      }
      if (!ok) continue;
     }
     // Window check
     int shA = startPos[c + 1] - startPos[b];
     int shB = -(startPos[b] - startPos[a]);
     bool ok = true;
     for (int k = a; k < b; ++k) { int np = startPos[k] + shA; if (np > blk[ord[k]].late) { ok = false; break; } }
     if (!ok) continue;
     for (int k = b; k <= c; ++k) { int np = startPos[k] + shB; if (np < blk[ord[k]].early) { ok = false; break; } }
     if (!ok) continue;

     ll dC = (PO[c + 1] - PO[b]) * (PP[b] - PP[a]) - (PP[c + 1] - PP[b]) * (PO[b] - PO[a]);
     if (curCost + dC > B && dC > 0) continue;
     int pa = a ? ord[a - 1] : M, x1 = ord[a], xb = ord[b - 1], y1 = ord[b], yc = ord[c], nc = (c + 1 < M) ? ord[c + 1] : M;
     uint32_t g = edgeD(pa, y1) + edgeD(yc, x1) + edgeD(xb, nc);
     uint32_t h = edgeD(pa, x1) + edgeD(xb, y1) + edgeD(yc, nc);
     int dGi = int(g & 524287) - int(h & 524287);
     int dEi = int(g >> 19) - int(h >> 19);
     double df = dlogqFast(curG, invQG, dGi * 0.001) - double(dC) * INV_B - dEi * 2e-6;
     if (df < 0 && rng.uni() >= fastAccept(df * invT)) continue;

     int tmp[128];
     int x = b - a, y = c + 1 - b;
     memcpy(tmp, ord + a, sizeof(int) * x);
     memmove(ord + a, ord + b, sizeof(int) * y);
     memcpy(ord + a + y, tmp, sizeof(int) * x);
     rebuild(a, c);
     curCost += dC; curGi += dGi; curEi += dEi;
     curG = curGi * 0.001; curE = curEi * 0.001; invQG = (Qsum + curG >= 1.0) ? (1.0 / (Qsum + curG)) : 2.0;
     if (curCost <= B) {
      double nf = logq(curG) - double(curCost) * INV_B - 0.002 * curE;
      if (nf > bestF + 1e-12) { bestF = nf; copy_n(ord, M, bestOrd); roundImp = true; }
     }
    } else if (mvType == 1) {
     // Pairwise swap of two macro-blocks a < c (works even for different lengths!)
     if (M < 3) continue;
     int a = rng.range(M - 2);
     int c = a + 2 + rng.range(M - 2 - a);
     int u = ord[a], v = ord[c];
     int shM = blk[v].len - blk[u].len;
     int newA = startPos[a], newC = startPos[c] + shM;
     if (newC < blk[u].early || newC > blk[u].late || newA < blk[v].early || newA > blk[v].late) continue;
     bool ok = true;
     if (shM) {
      for (int k = a + 1; k < c; ++k) {
       int np = startPos[k] + shM;
       if (np < blk[ord[k]].early || np > blk[ord[k]].late) { ok = false; break; }
      }
      if (!ok) continue;
     }
     uint64_t mA = 0, mB = 0;
     for (int k = a + 1; k <= c; ++k) setBit(mA, mB, ord[k]);
     if ((blk[u].succA & mA) | (blk[u].succB & mB)) continue;
     mA = mB = 0;
     for (int k = a; k < c; ++k) setBit(mA, mB, ord[k]);
     if ((blk[v].predA & mA) | (blk[v].predB & mB)) continue;

     ll OM = PO[c] - PO[a + 1], PM = PP[c] - PP[a + 1];
     ll dC = (blk[v].o - blk[u].o) * PM + blk[v].o * blk[u].p + OM * blk[u].p - blk[u].o * blk[v].p - OM * blk[v].p;
     if (curCost + dC > B && dC > 0) continue;
     int pa = a ? ord[a - 1] : M, na = ord[a + 1], pc = ord[c - 1], nc = (c + 1 < M) ? ord[c + 1] : M;
     uint32_t g = edgeD(pa, v) + edgeD(v, na) + edgeD(pc, u) + edgeD(u, nc);
     uint32_t h = edgeD(pa, u) + edgeD(u, na) + edgeD(pc, v) + edgeD(v, nc);
     int dGi = int(g & 524287) - int(h & 524287);
     int dEi = int(g >> 19) - int(h >> 19);
     double df = dlogqFast(curG, invQG, dGi * 0.001) - double(dC) * INV_B - dEi * 2e-6;
     if (df < 0 && rng.uni() >= fastAccept(df * invT)) continue;

     swap(ord[a], ord[c]);
     rebuild(a, c);
     curCost += dC; curGi += dGi; curEi += dEi;
     curG = curGi * 0.001; curE = curEi * 0.001; invQG = (Qsum + curG >= 1.0) ? (1.0 / (Qsum + curG)) : 2.0;
     if (curCost <= B) {
      double nf = logq(curG) - double(curCost) * INV_B - 0.002 * curE;
      if (nf > bestF + 1e-12) { bestF = nf; copy_n(ord, M, bestOrd); roundImp = true; }
     }
    } else if (mvType == 2) {
     // 4-opt separated block swap: [a,b) M [c,d) -> [c,d) M [a,b)
     if (M < 5) continue;
     int a = rng.range(M - 3);
     int p1 = 1 + rng.range(min(4, M - 3 - a));
     int b = a + p1;
     int gap = 1 + rng.range(M - 1 - b);
     int c = b + gap;
     if (c >= M) continue;
     int p2 = 1 + rng.range(min(4, M - c));
     int d = c + p2;
     int shA = startPos[d] - startPos[b];
     int shC = startPos[a] - startPos[c];
     int shM = (startPos[d] - startPos[c]) - (startPos[b] - startPos[a]);
     bool ok = true;
     for (int k = a; k < b; ++k) if (startPos[k] + shA > blk[ord[k]].late) { ok = false; break; }
     if (!ok) continue;
     for (int k = c; k < d; ++k) if (startPos[k] + shC < blk[ord[k]].early) { ok = false; break; }
     if (!ok) continue;
     if (shM) for (int k = b; k < c; ++k) { int np = startPos[k] + shM; if (np < blk[ord[k]].early || np > blk[ord[k]].late) { ok = false; break; } }
     if (!ok) continue;
     uint64_t mA = 0, mB = 0;
     for (int k = b; k < d; ++k) setBit(mA, mB, ord[k]);
     for (int k = a; k < b; ++k) if ((blk[ord[k]].succA & mA) | (blk[ord[k]].succB & mB)) { ok = false; break; }
     if (!ok) continue;
     mA = mB = 0;
     for (int k = b; k < c; ++k) setBit(mA, mB, ord[k]);
     for (int k = c; k < d; ++k) if ((blk[ord[k]].predA & mA) | (blk[ord[k]].predB & mB)) { ok = false; break; }
     if (!ok) continue;

     ll dC = (PO[d] - PO[b]) * (PP[c] - PP[a]) - (PP[d] - PP[b]) * (PO[c] - PO[a]);
     if (curCost + dC > B && dC > 0) continue;
     auto cross = [&](int i, int j, int& dg, int& de) {
      int x = i ? ord[i - 1] : M, y = j ? ord[j - 1] : M, v = i < M ? ord[i] : M, w = j < M ? ord[j] : M;
      uint32_t l = edgeD(x, v), h = edgeD(y, w), t = edgeD(x, w), z = edgeD(y, v);
      dg += int((t & 524287) + (z & 524287)) - int((l & 524287) + (h & 524287));
      de += int((t >> 19) + (z >> 19)) - int((l >> 19) + (h >> 19));
     };
     int dGi = 0, dEi = 0;
     cross(a, c, dGi, dEi); cross(b, d, dGi, dEi);
     double df = dlogqFast(curG, invQG, dGi * 0.001) - double(dC) * INV_B - dEi * 2e-6;
     if (df < 0 && rng.uni() >= fastAccept(df * invT)) continue;

     int tmp[128];
     copy(ord + a, ord + b, tmp);
     copy(ord + c, ord + d, tmp + (b - a));
     memmove(ord + a + (d - c), ord + b, (c - b) * sizeof(int));
     copy(tmp, tmp + (b - a), ord + d - (b - a));
     copy(tmp + (b - a), tmp + (b - a) + (d - c), ord + a);
     rebuild(a, d - 1);
     curCost += dC; curGi += dGi; curEi += dEi;
     curG = curGi * 0.001; curE = curEi * 0.001; invQG = (Qsum + curG >= 1.0) ? (1.0 / (Qsum + curG)) : 2.0;
     if (curCost <= B) {
      double nf = logq(curG) - double(curCost) * INV_B - 0.002 * curE;
      if (nf > bestF + 1e-12) { bestF = nf; copy_n(ord, M, bestOrd); roundImp = true; }
     }
    } else {
     // Exact Macro Heat-Bath relocation of a 1..3 macro-block chain across ALL M positions!
     int a = rng.range(M);
     int len = 1 + rng.range(min(3, M - a));
     int b = a + len;
     int loK = 0, hiK = M;
     uint64_t pA = 0, pB = 0, sA = 0, sB = 0;
     for (int k = a; k < b; ++k) {
      int u = ord[k];
      pA |= blk[u].predA; pB |= blk[u].predB;
      sA |= blk[u].succA; sB |= blk[u].succB;
     }
     for (int k = 0; k < a; ++k) if (hasBit(pA, pB, ord[k])) loK = max(loK, k + 1);
     for (int k = b; k < M; ++k) if (hasBit(sA, sB, ord[k])) hiK = min(hiK, k);
     if (loK > hiK) continue;
     int x = ord[a], y = ord[b - 1];
     int l = a ? ord[a - 1] : M, h = b < M ? ord[b] : M;
     double slope = invQG * 0.001;
     auto ev = [&](int i, int j) { uint32_t z = edgeD(i, j); return (z & 524287) * slope - (z >> 19) * 2e-6; };
     ll oB = PO[b] - PO[a], pB_ = PP[b] - PP[a];
     double al = INV_B * pB_, be = INV_B * oB;
     double c0 = ev(l, x) + ev(y, h) - ev(l, h) - al * PO[a] + be * PP[a];
     double T = 1.0 / invT;
     double bestZ = c0 + T * shock[rng.next() & 65535];
     int bestK = -1;
     int blkLen = startPos[b] - startPos[a];
     for (int k = loK; k <= hiK; ++k) {
      if (k >= a && k <= b) continue;
      // Quick window check for moved chain
      int newStart = (k < a) ? startPos[k] : (startPos[k] - blkLen);
      bool ok = true;
      for (int i = a; i < b; ++i) {
       int np = newStart + (startPos[i] - startPos[a]);
       if (np < blk[ord[i]].early || np > blk[ord[i]].late) { ok = false; break; }
      }
      if (!ok) continue;
      int i0 = k ? ord[k - 1] : M, j0 = k < M ? ord[k] : M;
      double z = ev(i0, x) + ev(y, j0) - ev(i0, j0) - al * PO[k] + be * PP[k];
      double nx = T * shock[rng.next() & 65535];
      if (z + nx > bestZ) {
       // Check intermediate shifted blocks windows & budget
       int ma = min(a, k), mb = (k < a) ? a : b, mc = max(b, k) - 1;
       ll dC = (PO[mc + 1] - PO[mb]) * (PP[mb] - PP[ma]) - (PP[mc + 1] - PP[mb]) * (PO[mb] - PO[ma]);
       if (curCost + dC > B && dC > 0) continue;
       bool ok2 = true;
       if (k < a) {
        for (int t = k; t < a; ++t) if (startPos[t] + blkLen > blk[ord[t]].late) { ok2 = false; break; }
       } else {
        for (int t = b; t < k; ++t) if (startPos[t] - blkLen < blk[ord[t]].early) { ok2 = false; break; }
       }
       if (!ok2) continue;
       bestZ = z + nx; bestK = k;
      }
     }
     if (bestK < 0) continue;
     int ma = min(a, bestK), mb = (bestK < a) ? a : b, mc = max(b, bestK) - 1;
     ll dC = (PO[mc + 1] - PO[mb]) * (PP[mb] - PP[ma]) - (PP[mc + 1] - PP[mb]) * (PO[mb] - PO[ma]);
     int pa = ma ? ord[ma - 1] : M, x1 = ord[ma], xb = ord[mb - 1], y1 = ord[mb], yc = ord[mc], nc = (mc + 1 < M) ? ord[mc + 1] : M;
     uint32_t g = edgeD(pa, y1) + edgeD(yc, x1) + edgeD(xb, nc);
     uint32_t h0 = edgeD(pa, x1) + edgeD(xb, y1) + edgeD(yc, nc);
     int dGi = int(g & 524287) - int(h0 & 524287);
     int dEi = int(g >> 19) - int(h0 >> 19);
     int tmp[128];
     int xl = mb - ma, yl = mc + 1 - mb;
     memcpy(tmp, ord + ma, sizeof(int) * xl);
     memmove(ord + ma, ord + mb, sizeof(int) * yl);
     memcpy(ord + ma + yl, tmp, sizeof(int) * xl);
     rebuild(ma, mc);
     curCost += dC; curGi += dGi; curEi += dEi;
     curG = curGi * 0.001; curE = curEi * 0.001; invQG = (Qsum + curG >= 1.0) ? (1.0 / (Qsum + curG)) : 2.0;
     if (curCost <= B) {
      double nf = logq(curG) - double(curCost) * INV_B - 0.002 * curE;
      if (nf > bestF + 1e-12) { bestF = nf; copy_n(ord, M, bestOrd); roundImp = true; }
     }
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
 static MacroSA ms;
 ms.run(s, rng, 0.30);
 double p1 = pts(s);
 // Also run polish after MacroSA to see full unlocked gain!
 polish(s, elapsed() + 0.05);
 double p2 = pts(s);
 printf("p0=%.5f | +macroSA=%.5f | +polish=%.5f | total=+%.5f\n", p0, p1 - p0, p2 - p1, p2 - p0);
 return 0;
}
'''

open('research/experiments/v39_fresh/test_macro_sa.cpp', 'w').write(base + macro_code)
subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', '-Wall', 'research/experiments/v39_fresh/test_macro_sa.cpp', '-o', 'research/experiments/v39_fresh/test_macro_sa'], check=True)

cases = sorted(glob.glob('bin/cf_local/cases/v39_dev1/*.in'))
def run_one(path):
    fn = os.path.basename(path)[:-3]
    outp = f'bin/cf_local/runs/v39_base_dev1/{fn}_v38_original.out'
    r = subprocess.run(['research/experiments/v39_fresh/test_macro_sa', path, outp], capture_output=True, text=True)
    return fn, r.stdout.strip()

tot0 = totm = totp = 0.0
with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:
    for fn, line in ex.map(run_one, cases):
        print(f'{fn:15s} {line}')
        vals = [float(x.split('=')[1]) for x in re.findall(r'[a-zA-Z0-9_+]+=[0-9.+ -]+', line.replace('=+','='))]
        tot0 += vals[0]; totm += vals[1]; totp += vals[3]
print(f'TOTAL           p0={tot0:.5f} | +macroSA=+{totm:.5f} | +total=+{totp:.5f}')
