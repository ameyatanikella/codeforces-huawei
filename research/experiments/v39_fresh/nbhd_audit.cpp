#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    ifstream in(argv[1]), out(argv[2]);
    int N; ll L0, B;
    in >> N >> L0 >> B;
    vector<double> Q(N); vector<ll> O(N), PIN(N), POUT(N);
    double Qsum = 0;
    for (int i = 0; i < N; i++) { in >> Q[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Q[i]; }
    vector<double> S(N * N), R(N * N);
    for (int i = 0; i < N * N; i++) in >> S[i];
    for (int i = 0; i < N * N; i++) in >> R[i];
    int M; in >> M;
    vector<vector<int>> succ(N), pred(N);
    for (int i = 0; i < M; i++) { int a, b; in >> a >> b; succ[a-1].push_back(b-1); pred[b-1].push_back(a-1); }
    vector<int> lo(N), hi(N);
    for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; lo[i]--; hi[i]--; }
    vector<int> p(N), pos(N);
    for (int i = 0; i < N; i++) { out >> p[i]; p[i]--; pos[p[i]] = i; }

    auto sv = [&](int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : S[a * N + b]; };
    auto rv = [&](int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : R[a * N + b]; };
    double U = Qsum + 100.0 * (N - 1), invB = 1.0 / (double)B;

    vector<ll> PO(N + 1, 0), PP(N + 1, 0);
    ll ctx = L0, cost = 0; double G = 0, E = 0;
    for (int i = 0; i < N; i++) {
        int a = p[i];
        PO[i + 1] = PO[i] + O[a];
        PP[i + 1] = PP[i] + PIN[a];
        cost += PIN[a] * ctx + POUT[a] * O[a];
        ctx += O[a];
        if (i + 1 < N) { G += sv(a, p[i+1]); E += rv(a, p[i+1]); }
    }
    double baseF = log((Qsum + G) / U) - (double)cost * invB - 0.002 * E;
    double pts = 100.0 * exp(baseF);

    // 1. Exhaustive 2-opt segment reversal [a..b] (len 2..N)
    int cntRev = 0; double bestRev = 0; int revLen = 0;
    for (int a = 0; a < N; a++) {
        // Maintain internal revG, revR, revC incrementally as b grows!
        // When reversing [a..b], every pair (i, j) with a<=i<j<=b is inverted:
        // dC = sum_{a<=i<j<=b} (O[p[j]]*PIN[p[i]] - O[p[i]]*PIN[p[j]])
        ll dC = 0;
        double dG_int = 0, dR_int = 0;
        bool precBad = false;
        for (int b = a + 1; b < N; b++) {
            int vb = p[b];
            // Check if vb has any pred in [a..b-1]
            for (int u : pred[vb]) if (pos[u] >= a && pos[u] < b) { precBad = true; break; }
            if (precBad) break;
            // Incremental dC for adding b to reversed [a..b]:
            // pairs (i, b) for i in [a..b-1]: O[vb]*PIN[p[i]] - O[p[i]]*PIN[vb]
            dC += O[vb] * (PP[b] - PP[a]) - PIN[vb] * (PO[b] - PO[a]);
            // Incremental internal edge flip: (p[b-1] -> p[b]) becomes (p[b] -> p[b-1])
            dG_int += sv(vb, p[b-1]) - sv(p[b-1], vb);
            dR_int += rv(vb, p[b-1]) - rv(p[b-1], vb);
            if (cost + dC > B) continue;
            int preA = a > 0 ? p[a-1] : -1, nxtB = b + 1 < N ? p[b+1] : -1;
            double dG = dG_int + sv(preA, vb) + sv(p[a], nxtB) - sv(preA, p[a]) - sv(vb, nxtB);
            double dR = dR_int + rv(preA, vb) + rv(p[a], nxtB) - rv(preA, p[a]) - rv(vb, nxtB);
            double dF = log((Qsum + G + dG) / (Qsum + G)) - (double)dC * invB - 0.002 * dR;
            if (dF > 1e-11) {
                // Check windows for [a..b]
                bool ok = true;
                for (int i = a; i <= b; i++) {
                    int np = a + b - i;
                    if (np < lo[p[i]] || np > hi[p[i]]) { ok = false; break; }
                }
                if (ok) {
                    cntRev++;
                    if (dF > bestRev) { bestRev = dF; revLen = b - a + 1; }
                }
            }
        }
    }

    // 2. Exhaustive big-block relocate (len 5..80)
    int cntBlk = 0; double bestBlk = 0; int blkLen = 0;
    for (int len = 5; len <= min(80, N - 1); len++) {
        for (int a = 0; a + len <= N; a++) {
            int b = a + len;
            int x = p[a], y = p[b - 1];
            int lo0 = 0, hi0 = N - len;
            for (int i = a; i < b; i++) {
                int u = p[i];
                lo0 = max(lo0, lo[u] - (i - a));
                hi0 = min(hi0, hi[u] - (i - a));
                for (int v : pred[u]) if (pos[v] < a) lo0 = max(lo0, pos[v] + 1);
                for (int v : succ[u]) if (pos[v] >= b) hi0 = min(hi0, pos[v] - len);
            }
            if (lo0 > hi0) continue;
            int preA = a > 0 ? p[a-1] : -1, nxtB = b < N ? p[b] : -1;
            double baseG = sv(preA, x) + sv(y, nxtB) - sv(preA, nxtB);
            double baseR = rv(preA, x) + rv(y, nxtB) - rv(preA, nxtB);
            ll bO = PO[b] - PO[a], bP = PP[b] - PP[a];
            for (int k = lo0; k <= hi0 + len; k++) {
                if (k >= a && k <= b) continue;
                int np = k < a ? k : k - len;
                if (np < lo0 || np > hi0) continue;
                int preK = k > 0 ? p[k-1] : -1, atK = k < N ? p[k] : -1;
                double dG = sv(preK, x) + sv(y, atK) - sv(preK, atK) - baseG;
                double dR = rv(preK, x) + rv(y, atK) - rv(preK, atK) - baseR;
                ll dC = (k < a) ? (bO * (PP[a] - PP[k]) - bP * (PO[a] - PO[k]))
                                : ((PO[k] - PO[b]) * bP - (PP[k] - PP[b]) * bO);
                if (cost + dC > B) continue;
                double dF = log((Qsum + G + dG) / (Qsum + G)) - (double)dC * invB - 0.002 * dR;
                if (dF > 1e-11) {
                    bool ok = true;
                    if (k < a) { for (int i = k; i < a; i++) if (i + len > hi[p[i]]) { ok = false; break; } }
                    else { for (int i = b; i < k; i++) if (i - len < lo[p[i]]) { ok = false; break; } }
                    if (ok) {
                        cntBlk++;
                        if (dF > bestBlk) { bestBlk = dF; blkLen = len; }
                    }
                }
            }
        }
    }

    // 3. Exhaustive equal-length big-block swap (len 2..25)
    int cntSwp = 0; double bestSwp = 0; int swpLen = 0;
    for (int len = 2; len <= min(25, N / 2); len++) {
        for (int a = 0; a + 2 * len <= N; a++) {
            int b = a + len;
            // Check window bounds for block A moving to c
            int cMax = N - len;
            for (int i = a; i < b; i++) {
                cMax = min(cMax, hi[p[i]] - (i - a));
                for (int v : succ[p[i]]) if (pos[v] >= b) cMax = min(cMax, pos[v] - len);
            }
            for (int c = b + 1; c <= cMax; c++) {
                int d = c + len;
                // Quick endpoint window check for C moving to a
                if (a < lo[p[c]]) continue;
                int preA = a > 0 ? p[a-1] : -1, atA = p[a], endA = p[b-1], nxtA = p[b];
                int preC = p[c-1], atC = p[c], endC = p[d-1], nxtC = d < N ? p[d] : -1;
                double dG = sv(preA, atC) + sv(endC, nxtA) + sv(preC, atA) + sv(endA, nxtC)
                          - sv(preA, atA) - sv(endA, nxtA) - sv(preC, atC) - sv(endC, nxtC);
                double dR = rv(preA, atC) + rv(endC, nxtA) + rv(preC, atA) + rv(endA, nxtC)
                          - rv(preA, atA) - rv(endA, nxtA) - rv(preC, atC) - rv(endC, nxtC);
                ll dC = (PO[d] - PO[b]) * (PP[c] - PP[a]) - (PP[d] - PP[b]) * (PO[c] - PO[a]);
                if (cost + dC > B) continue;
                double dF = log((Qsum + G + dG) / (Qsum + G)) - (double)dC * invB - 0.002 * dR;
                if (dF > 1e-11) {
                    bool ok = true;
                    for (int i = c; i < d && ok; i++) {
                        if (a + (i - c) < lo[p[i]]) ok = false;
                        for (int u : pred[p[i]]) if (pos[u] >= a && pos[u] < c) { ok = false; break; }
                    }
                    if (ok) {
                        cntSwp++;
                        if (dF > bestSwp) { bestSwp = dF; swpLen = len; }
                    }
                }
            }
        }
    }

    // 4. Exhaustive 2-block unequal swap (len1 in 1..4, len2 in 1..4, len1 != len2) — skip if slow, just check S symmetry!
    double numSym = 0, denSym = 0;
    for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) {
        numSym += fabs(S[i * N + j] - S[j * N + i]);
        denSym += S[i * N + j] + S[j * N + i];
    }
    double sym = 1.0 - numSym / max(1.0, denSym);

    printf("sym=%.2f | 2optRev:%3d(%+6.4f L=%2d) | bigBlk:%3d(%+6.4f L=%2d) | eqSwp:%3d(%+6.4f L=%2d)\n",
           sym, cntRev, pts * bestRev, revLen, cntBlk, pts * bestBlk, blkLen, cntSwp, pts * bestSwp, swpLen);
    return 0;
}
