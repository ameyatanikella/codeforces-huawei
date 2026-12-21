
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;

int N, M;
ll L0, B;
vector<double> Qv;
vector<ll> O, PIN, POUT;
vector<uint32_t> SR;
vector<vector<int>> succ, pred;
vector<int> lo, hi;
double Qsum, INV_B;
uint32_t junction[505][505];

static inline double sv(int a, int b) { return (SR[(size_t)a*N+b] & 0x1FFFFu) * 0.001; }
static inline double rv(int a, int b) { return (SR[(size_t)a*N+b] >> 17) * 0.001; }
static ll fullCost(const vector<int>& p) {
    ll ctx = L0, c = 0;
    for (int v : p) { c += ctx * PIN[v] + O[v] * POUT[v]; ctx += O[v]; }
    return c;
}
static double scoreF(const vector<int>& p) {
    double G = 0, E = 0;
    for (int i = 0; i + 1 < N; i++) { G += sv(p[i], p[i+1]); E += rv(p[i], p[i+1]); }
    return log(max(1e-18, Qsum + G)) - (double)fullCost(p) * INV_B - 0.002 * E;
}
static bool validOrder(const vector<int>& p) {
    if ((int)p.size() != N) return false;
    vector<int> pos(N, -1);
    for (int i = 0; i < N; i++) {
        int v = p[i];
        if (v < 0 || v >= N || pos[v] != -1) return false;
        if (i < lo[v] || i > hi[v]) return false;
        pos[v] = i;
    }
    for (int u = 0; u < N; u++) for (int v : succ[u]) if (pos[u] >= pos[v]) return false;
    return true;
}

struct RNG {
    uint64_t s = 123456789ULL;
    uint64_t next() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
    int range(int n) { return (int)(next() % n); }
};

// Exact 2-Chain Interleaving DP: O(nA * nB)
static double dp0[502][502], dp1[502][502];
static uint8_t bt0[502][502], bt1[502][502];

bool runInterleaveDP(vector<int>& cur, const vector<int>& A, const vector<int>& Bseq, double invQG, double& curF) {
    int nA = (int)A.size(), nB = (int)Bseq.size();
    if (nA == 0 || nB == 0) return false;
    static int idxA[505], idxB[505], reqB[505], reqA[505];
    static ll poA[505], poB[505];
    fill_n(idxA, N, -1); fill_n(idxB, N, -1);
    poA[0] = 0;
    for (int i = 0; i < nA; i++) { idxA[A[i]] = i; poA[i+1] = poA[i] + O[A[i]]; }
    poB[0] = 0;
    for (int j = 0; j < nB; j++) { idxB[Bseq[j]] = j; poB[j+1] = poB[j] + O[Bseq[j]]; }
    // Verify internal topological validity of A and B (needed if we permuted blocks in A)
    for (int i = 0; i < nA; i++) {
        int r = 0;
        for (int p : pred[A[i]]) {
            if (idxA[p] >= i) return false; // internal precedence broken in A
            if (idxB[p] >= 0) r = max(r, idxB[p] + 1);
        }
        reqB[i] = r;
    }
    for (int j = 0; j < nB; j++) {
        int r = 0;
        for (int p : pred[Bseq[j]]) {
            if (idxB[p] >= j) return false;
            if (idxA[p] >= 0) r = max(r, idxA[p] + 1);
        }
        reqA[j] = r;
    }
    const double slope = invQG * 0.001;
    auto w = [&](int a, int b) -> double {
        uint32_t h = junction[a][b];
        return (h & 524287) * slope - (h >> 19) * 2e-6;
    };
    const double NEG = -1e30;
    for (int i = 0; i <= nA; i++) {
        fill_n(dp0[i], nB + 1, NEG);
        fill_n(dp1[i], nB + 1, NEG);
    }
    // Initial transitions from (0,0)
    if (reqB[0] == 0 && lo[A[0]] <= 0 && 0 <= hi[A[0]]) {
        dp0[1][0] = w(N, A[0]);
        bt0[1][0] = 2;
    }
    if (reqA[0] == 0 && lo[Bseq[0]] <= 0 && 0 <= hi[Bseq[0]]) {
        dp1[0][1] = w(N, Bseq[0]);
        bt1[0][1] = 2;
    }
    for (int i = 0; i <= nA; i++) {
        int uPrev = i ? A[i-1] : N;
        int uNext = i < nA ? A[i] : N;
        int loU = i < nA ? lo[uNext] : 0, hiU = i < nA ? hi[uNext] : -1;
        int rBU = i < nA ? reqB[i] : nB + 1;
        double pinU = i < nA ? PIN[uNext] * INV_B : 0.0;
        double wAA = (i > 0 && i < nA) ? w(uPrev, uNext) : 0.0;
        ll pAi = poA[i];
        for (int j = 0; j <= nB; j++) {
            double v0 = dp0[i][j], v1 = dp1[i][j];
            if (v0 <= NEG * 0.5 && v1 <= NEG * 0.5) continue;
            int k = i + j;
            ll poTot = pAi + poB[j];
            // Transition to (i+1, j): place A[i] at k
            if (i < nA && j >= rBU && k >= loU && k <= hiU) {
                double c0 = v0 > NEG * 0.5 ? v0 + wAA : NEG;
                double c1 = v1 > NEG * 0.5 ? v1 + w(Bseq[j-1], uNext) : NEG;
                double best = c0 >= c1 ? c0 : c1;
                uint8_t src = c0 >= c1 ? 0 : 1;
                best -= (double)poTot * pinU;
                if (best > dp0[i+1][j]) { dp0[i+1][j] = best; bt0[i+1][j] = src; }
            }
            // Transition to (i, j+1): place Bseq[j] at k
            if (j < nB && i >= reqA[j]) {
                int vNext = Bseq[j];
                if (k >= lo[vNext] && k <= hi[vNext]) {
                    double c0 = v0 > NEG * 0.5 ? v0 + w(uPrev, vNext) : NEG;
                    double c1 = v1 > NEG * 0.5 ? v1 + w(Bseq[j-1], vNext) : NEG;
                    double best = c0 >= c1 ? c0 : c1;
                    uint8_t src = c0 >= c1 ? 0 : 1;
                    best -= (double)poTot * (PIN[vNext] * INV_B);
                    if (best > dp1[i][j+1]) { dp1[i][j+1] = best; bt1[i][j+1] = src; }
                }
            }
        }
    }
    int last = (dp0[nA][nB] >= dp1[nA][nB]) ? 0 : 1;
    double top = last == 0 ? dp0[nA][nB] : dp1[nA][nB];
    if (top <= NEG * 0.5) return false;
    vector<int> ans(N);
    int i = nA, j = nB;
    for (int k = N - 1; k >= 0; k--) {
        if (last == 0) {
            ans[k] = A[i-1];
            last = bt0[i][j];
            i--;
        } else {
            ans[k] = Bseq[j-1];
            last = bt1[i][j];
            j--;
        }
    }
    if (!validOrder(ans) || fullCost(ans) > B) return false;
    double nf = scoreF(ans);
    if (nf > curF + 1e-12) {
        cur = ans;
        curF = nf;
        return true;
    }
    return false;
}

int main(int argc, char** argv) {
    ifstream fin(argv[1]), fout(argv[2]);
    fin >> N >> L0 >> B;
    Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N);
    Qsum = 0;
    for (int i = 0; i < N; i++) { fin >> Qv[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Qv[i]; }
    SR.assign((size_t)N*N, 0);
    for (size_t i = 0; i < (size_t)N*N; i++) { double x; fin >> x; SR[i] = (uint32_t)llround(x * 1000.0); }
    for (size_t i = 0; i < (size_t)N*N; i++) { double x; fin >> x; SR[i] |= ((uint32_t)llround(x * 1000.0)) << 17; }
    fin >> M;
    succ.assign(N, {}); pred.assign(N, {});
    for (int e = 0; e < M; e++) { int u, v; fin >> u >> v; u--; v--; succ[u].push_back(v); pred[v].push_back(u); }
    lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; i++) { fin >> lo[i] >> hi[i]; lo[i]--; hi[i]--; }
    INV_B = 1.0 / (double)B;
    memset(junction, 0, sizeof(junction));
    for (int a = 0; a < N; a++) for (int b = 0; b < N; b++) {
        uint32_t e = SR[(size_t)a*N+b];
        junction[a][b] = (e & 0x1FFFFu) | ((e >> 17) << 19);
    }
    vector<int> cur(N);
    for (int i = 0; i < N; i++) { fout >> cur[i]; cur[i]--; }
    double f0 = scoreF(cur), curF = f0;
    double G = 0; for (int i = 0; i + 1 < N; i++) G += sv(cur[i], cur[i+1]);
    double invQG = 1.0 / max(1.0, Qsum + G);

    RNG rng;
    auto t0 = chrono::steady_clock::now();
    int runs = 0, imps = 0, imp_by[5] = {};
    // Precompute top-12 outgoing candidates per vertex (by S*invQG - 0.002*R)
    vector<vector<int>> pref(N);
    for (int u = 0; u < N; u++) {
        vector<pair<double,int>> cand;
        for (int v = 0; v < N; v++) if (u != v && lo[u] < hi[v]) {
            cand.push_back({sv(u,v)*invQG - 0.002*rv(u,v), v});
        }
        int k = min(12, (int)cand.size());
        partial_sort(cand.begin(), cand.begin()+k, cand.end(), greater<>());
        for (int i = 0; i < k; i++) pref[u].push_back(cand[i].second);
    }
    vector<int> posCur(N);
    auto syncPos = [&]() { for (int i = 0; i < N; i++) posCur[cur[i]] = i; };
    syncPos();
    while (chrono::duration<double>(chrono::steady_clock::now() - t0).count() < 0.25) {
        int mode = runs % 3;
        vector<int> A, B;
        if (mode == 0) {
            // Build a candidate-guided directed chain A of length 2..8 starting from a weak-edge vertex!
            int startIdx = rng.range(N);
            int u = cur[startIdx];
            vector<char> inA(N, 0);
            A.push_back(u); inA[u] = 1;
            int targetL = 2 + rng.range(7);
            for (int step = 1; step < targetL; step++) {
                if (pref[u].empty()) break;
                int v = pref[u][rng.range(min(6, (int)pref[u].size()))];
                if (inA[v]) break;
                A.push_back(v); inA[v] = 1;
                u = v;
            }
            for (int i = 0; i < N; i++) if (!inA[cur[i]]) B.push_back(cur[i]);
        } else if (mode == 1) {
            // Build a chain around a missing top-3 edge (u -> v) where pos[v] != pos[u]+1,
            // plus 1-2 neighbors of u and v, and let 2-Chain DP optimally interleave them!
            int u = rng.range(N);
            if (!pref[u].empty()) {
                int v = pref[u][rng.range(min(4, (int)pref[u].size()))];
                if (posCur[v] != posCur[u] + 1) {
                    vector<char> inA(N, 0);
                    int pu = posCur[u], pv = posCur[v];
                    int l1 = 1 + rng.range(3), l2 = 1 + rng.range(3);
                    for (int i = max(0, pu - l1 + 1); i <= pu; i++) if (!inA[cur[i]]) { A.push_back(cur[i]); inA[cur[i]] = 1; }
                    for (int i = pv; i < min(N, pv + l2); i++) if (!inA[cur[i]]) { A.push_back(cur[i]); inA[cur[i]] = 1; }
                    for (int i = 0; i < N; i++) if (!inA[cur[i]]) B.push_back(cur[i]);
                }
            }
        } else {
            // Pick TWO non-adjacent edges (u1->v1) and (u2->v2) from pref, order A=[u1,v1,u2,v2] by avg pos, interleave!
            int u1 = rng.range(N), u2 = rng.range(N);
            if (!pref[u1].empty() && !pref[u2].empty()) {
                int v1 = pref[u1][rng.range(min(4, (int)pref[u1].size()))];
                int v2 = pref[u2][rng.range(min(4, (int)pref[u2].size()))];
                if (u1 != v1 && u2 != v2 && u1 != u2 && u1 != v2 && v1 != u2 && v1 != v2) {
                    if (posCur[u1] > posCur[u2]) { swap(u1, u2); swap(v1, v2); }
                    vector<char> inA(N, 0);
                    A = {u1, v1, u2, v2};
                    for (int x : A) inA[x] = 1;
                    for (int i = 0; i < N; i++) if (!inA[cur[i]]) B.push_back(cur[i]);
                }
            }
        }
        runs++;
        if (!A.empty() && !B.empty() && runInterleaveDP(cur, A, B, invQG, curF)) {
            imps++; imp_by[mode]++;
            syncPos();
            double nG = 0; for (int i = 0; i + 1 < N; i++) nG += sv(cur[i], cur[i+1]);
            invQG = 1.0 / max(1.0, Qsum + nG);
        }
    }
    printf("dF=+%.6f runs=%d imps=%d [%d,%d,%d]\n", curF - f0, runs, imps, imp_by[0], imp_by[1], imp_by[2]);
    return 0;
}
