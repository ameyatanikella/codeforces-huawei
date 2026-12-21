#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
using ll = long long;

int N, M;
ll L0, B;
double Qsum, INV_B;
vector<double> Qv;
vector<ll> O, PIN, POUT;
vector<double> S, R;
vector<vector<int>> succ, pred;
vector<int> lo, hi;

inline double sv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : S[(size_t)a * N + b]; }
inline double rv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : R[(size_t)a * N + b]; }

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    ifstream in(argv[1]), out(argv[2]);
    in >> N >> L0 >> B;
    INV_B = 1.0 / (double)B;
    Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N);
    Qsum = 0;
    for (int i = 0; i < N; i++) { in >> Qv[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Qv[i]; }
    S.resize((size_t)N * N); R.resize((size_t)N * N);
    for (size_t i = 0; i < (size_t)N * N; i++) in >> S[i];
    for (size_t i = 0; i < (size_t)N * N; i++) in >> R[i];
    in >> M;
    succ.assign(N, {}); pred.assign(N, {});
    for (int e = 0; e < M; e++) { int u, v; in >> u >> v; --u; --v; succ[u].push_back(v); pred[v].push_back(u); }
    lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; --lo[i]; --hi[i]; }

    vector<int> p(N), pos(N);
    for (int i = 0; i < N; i++) { out >> p[i]; --p[i]; pos[p[i]] = i; }
    vector<ll> PO(N + 1, 0), PP(N + 1, 0);
    ll ctx = L0, C = 0;
    double G = 0, E = 0;
    for (int i = 0; i < N; i++) {
        int u = p[i];
        PO[i + 1] = PO[i] + O[u];
        PP[i + 1] = PP[i] + PIN[u];
        C += PIN[u] * ctx + POUT[u] * O[u];
        ctx += O[u];
        if (i + 1 < N) { G += sv(u, p[i + 1]); E += rv(u, p[i + 1]); }
    }
    double F0 = log(max(1e-12, Qsum + G)) - (double)C * INV_B - 0.002 * E;
    auto at = [&](int k) { return (k < 0 || k >= N) ? -1 : p[k]; };
    auto link = [&](int a, int b) { return sv(a, b) / max(1.0, Qsum + G) - 0.002 * rv(a, b); };

    // Precompute firstSucc and lastPred per position
    vector<int> fSucc(N, N), lPred(N, -1);
    for (int i = 0; i < N; i++) {
        for (int v : succ[p[i]]) fSucc[i] = min(fSucc[i], pos[v]);
        for (int u : pred[p[i]]) lPred[i] = max(lPred[i], pos[u]);
    }

    // 1. Long block relocations (len = 5..80)
    int cntRel = 0; double bestRel = 0; int relL = 0, relD = 0;
    for (int len = 5; len <= min(80, N - 1); len++) {
        for (int a = 0; a + len <= N; a++) {
            int b = a + len;
            int minSucc = N, maxPred = -1, maxHi = N - len, minLo = 0;
            for (int k = a; k < b; k++) {
                minSucc = min(minSucc, fSucc[k]);
                maxPred = max(maxPred, lPred[k]);
                maxHi = min(maxHi, hi[p[k]] - (k - a));
                minLo = max(minLo, lo[p[k]] - (k - a));
            }
            // Move right: b..c shifts left by len
            int cLim = min(minSucc - 1, maxHi + len - 1);
            ll OA = PO[b] - PO[a], PA = PP[b] - PP[a];
            for (int c = b; c <= cLim; c++) {
                if (c - len < lo[p[c]]) break; // middle agent c violates lo when shifted left by len
                // Check precedence: none of p[b..c] has pred in a..b-1? Already covered by minSucc > c!
                ll OB = PO[c + 1] - PO[b], PB = PP[c + 1] - PP[b];
                ll dC = OB * PA - OA * PB;
                if (C + dC > B) continue;
                int pa = at(a - 1), x1 = p[a], xb = p[b - 1], y1 = p[b], yc = p[c], nc = at(c + 1);
                double dG = sv(pa, y1) + sv(yc, x1) + sv(xb, nc) - sv(pa, x1) - sv(xb, y1) - sv(yc, nc);
                double dE = rv(pa, y1) + rv(yc, x1) + rv(xb, nc) - rv(pa, x1) - rv(xb, y1) - rv(yc, nc);
                double dF = log(max(1e-12, Qsum + G + dG)) - log(max(1e-12, Qsum + G)) - (double)dC * INV_B - 0.002 * dE;
                if (dF > 1e-9) {
                    cntRel++;
                    if (dF > bestRel) { bestRel = dF; relL = len; relD = c - b + 1; }
                }
            }
            // Move left: c..a-1 shifts right by len
            int cLow = max(maxPred + 1, minLo);
            for (int c = a - 1; c >= cLow; c--) {
                if (c + len > hi[p[c]]) break;
                ll OB = PO[a] - PO[c], PB = PP[a] - PP[c];
                ll dC = OA * PB - OB * PA;
                if (C + dC > B) continue;
                int pc = at(c - 1), xc = p[c], xa1 = p[a - 1], x1 = p[a], xb = p[b - 1], nb = at(b);
                double dG = sv(pc, x1) + sv(xb, xc) + sv(xa1, nb) - sv(pc, xc) - sv(xa1, x1) - sv(xb, nb);
                double dE = rv(pc, x1) + rv(xb, xc) + rv(xa1, nb) - rv(pc, xc) - rv(xa1, x1) - rv(xb, nb);
                double dF = log(max(1e-12, Qsum + G + dG)) - log(max(1e-12, Qsum + G)) - (double)dC * INV_B - 0.002 * dE;
                if (dF > 1e-9) {
                    cntRel++;
                    if (dF > bestRel) { bestRel = dF; relL = len; relD = -(a - c); }
                }
            }
        }
    }

    // 2. Equal-length block swaps (len = 2..30, non-adjacent)
    int cntEqSw = 0; double bestEqSw = 0; int eqL = 0, eqD = 0;
    for (int len = 2; len <= min(30, N / 2); len++) {
        vector<int> bLo(N - len + 1), bHi(N - len + 1), bFS(N - len + 1), bLP(N - len + 1);
        for (int a = 0; a + len <= N; a++) {
            int l = 0, h = N - len, fs = N, lp = -1;
            for (int k = a; k < a + len; k++) {
                l = max(l, lo[p[k]] - (k - a));
                h = min(h, hi[p[k]] - (k - a));
                fs = min(fs, fSucc[k]);
                lp = max(lp, lPred[k]);
            }
            bLo[a] = l; bHi[a] = h; bFS[a] = fs; bLP[a] = lp;
        }
        for (int a = 0; a + 2 * len < N; a++) {
            int b = a + len;
            int cMax = min(bHi[a], bFS[a] - len);
            ll OX = PO[b] - PO[a], PX = PP[b] - PP[a];
            for (int c = b + 1; c <= cMax; c++) {
                if (bLo[c] > a || bLP[c] >= a) continue;
                // Exact precedence check for internal X->Y or M->Y or X->M:
                // bFS[a] >= c + len => no succ of X in [b, c+len-1]
                // bLP[c] < a => no pred of Y in [a, c-1]
                // That's 100% EXACT!
                int d = c + len;
                ll dC = (PO[d] - PO[b]) * (PP[c] - PP[a]) - (PP[d] - PP[b]) * (PO[c] - PO[a]);
                if (C + dC > B) continue;
                int pa = at(a - 1), xa = p[a], xb = p[b - 1], nb = p[b];
                int pc = p[c - 1], yc = p[c], yd = p[d - 1], nd = at(d);
                double dG = sv(pa, yc) + sv(yd, nb) + sv(pc, xa) + sv(xb, nd)
                          - sv(pa, xa) - sv(xb, nb) - sv(pc, yc) - sv(yd, nd);
                double dE = rv(pa, yc) + rv(yd, nb) + rv(pc, xa) + rv(xb, nd)
                          - rv(pa, xa) - rv(xb, nb) - rv(pc, yc) - rv(yd, nd);
                double dF = log(max(1e-12, Qsum + G + dG)) - log(max(1e-12, Qsum + G)) - (double)dC * INV_B - 0.002 * dE;
                if (dF > 1e-9) {
                    cntEqSw++;
                    if (dF > bestEqSw) { bestEqSw = dF; eqL = len; eqD = c - a; }
                }
            }
        }
    }

    // 3. Reversal of length 2..20
    int cntRev = 0; double bestRev = 0; int revL = 0;
    for (int len = 2; len <= min(20, N); len++) {
        for (int a = 0; a + len <= N; a++) {
            int b = a + len - 1;
            bool ok = true;
            for (int k = a; k <= b && ok; k++) {
                int np = a + b - k;
                if (np < lo[p[k]] || np > hi[p[k]]) ok = false;
                if (fSucc[k] <= b) ok = false;
            }
            if (!ok) continue;
            // Compute exact dC, dG, dE
            ll dC = 0;
            for (int i = a; i <= b; i++) for (int j = i + 1; j <= b; j++)
                dC += O[p[j]] * PIN[p[i]] - O[p[i]] * PIN[p[j]];
            if (C + dC > B) continue;
            double dG = sv(at(a - 1), p[b]) + sv(p[a], at(b + 1)) - sv(at(a - 1), p[a]) - sv(p[b], at(b + 1));
            double dE = rv(at(a - 1), p[b]) + rv(p[a], at(b + 1)) - rv(at(a - 1), p[a]) - rv(p[b], at(b + 1));
            for (int k = a; k < b; k++) {
                dG += sv(p[k + 1], p[k]) - sv(p[k], p[k + 1]);
                dE += rv(p[k + 1], p[k]) - rv(p[k], p[k + 1]);
            }
            double dF = log(max(1e-12, Qsum + G + dG)) - log(max(1e-12, Qsum + G)) - (double)dC * INV_B - 0.002 * dE;
            if (dF > 1e-9) { cntRev++; if (dF > bestRev) { bestRev = dF; revL = len; } }
        }
    }

    printf("%s rel=%d(%.2fe-4 L%d D%d) eqSw=%d(%.2fe-4 L%d D%d) rev=%d(%.2fe-4 L%d)\n",
           argv[2], cntRel, bestRel * 1e4, relL, relD, cntEqSw, bestEqSw * 1e4, eqL, eqD, cntRev, bestRev * 1e4, revL);
}
