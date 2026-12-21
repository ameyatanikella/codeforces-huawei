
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
    if (top <= NEG * 0.5){static int d2=0; if(d2<5){d2++; fprintf(stderr,"DBG UNREACHABLE nA=%d nB=%d\n",nA,nB);} return false;}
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
    static int dbg=0; if(dbg<5){dbg++; fprintf(stderr,"DBG top=%.6f val=%d cost=%lld/%lld nf=%.6f curF=%.6f\n",top,(int)validOrder(ans),fullCost(ans),B,scoreF(ans),curF);} if (!validOrder(ans) || fullCost(ans) > B) return false;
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
    while (chrono::duration<double>(chrono::steady_clock::now() - t0).count() < 0.25) {
        int mode = runs % 5;
        vector<int> A, B;
        if (mode == 0) {
            // Random cohesive-block split (cut at weak edges, assign each block to A or B)
            vector<pair<double,int>> edges;
            for (int i = 1; i < N; i++) {
                double ev = sv(cur[i-1], cur[i])*invQG - 0.002*rv(cur[i-1], cur[i]);
                edges.push_back({ev, i});
            }
            sort(edges.begin(), edges.end());
            int nCuts = min(N - 1, 10 + rng.range(60));
            vector<char> isCut(N, 0);
            for (int c = 0; c < nCuts; c++) isCut[edges[c].second] = 1;
            int toA = rng.range(2);
            for (int i = 0; i < N; i++) {
                if (i && isCut[i]) toA = rng.range(2);
                if (toA) A.push_back(cur[i]); else B.push_back(cur[i]);
            }
        } else if (mode == 1) {
            // Weak-edge endpoint extraction: extract 15..50 agents at worst edges into A
            vector<pair<double,int>> edges;
            for (int i = 1; i < N; i++) {
                double ev = sv(cur[i-1], cur[i])*invQG - 0.002*rv(cur[i-1], cur[i]);
                edges.push_back({ev, i});
            }
            sort(edges.begin(), edges.end());
            vector<char> inA(N, 0);
            int k = min(N / 3, 8 + rng.range(35));
            for (int c = 0; c < k; c++) {
                int idx = edges[c].second - (rng.range(2));
                int bl = 1 + rng.range(4);
                for (int t = 0; t < bl && idx + t < N; t++) inA[idx + t] = 1;
            }
            for (int i = 0; i < N; i++) if (inA[i]) A.push_back(cur[i]); else B.push_back(cur[i]);
        } else if (mode == 2) {
            // Reorder two cohesive blocks inside A! (lets DP swap 2 blocks AND re-interleave everything around them!)
            int m1 = 1 + rng.range(max(1, N - 20));
            int l1 = 2 + rng.range(18);
            int m2 = m1 + l1 + rng.range(max(1, min(150, N - m1 - l1 - 2)));
            int l2 = min(N - m2, 2 + rng.range(18));
            if (m2 + l2 <= N && m2 > m1 + l1) {
                vector<char> inA(N, 0);
                for (int i = m2; i < m2 + l2; i++) { A.push_back(cur[i]); inA[i] = 1; }
                for (int i = m1; i < m1 + l1; i++) { A.push_back(cur[i]); inA[i] = 1; }
                for (int i = 0; i < N; i++) if (!inA[i]) B.push_back(cur[i]);
            }
        } else if (mode == 3) {
            // Random contiguous-block extraction (2..6 random blocks of length 2..20)
            vector<char> inA(N, 0);
            int nb = 2 + rng.range(6);
            for (int t = 0; t < nb; t++) {
                int s0 = rng.range(N), ln = 1 + rng.range(16);
                for (int i = s0; i < min(N, s0 + ln); i++) inA[i] = 1;
            }
            for (int i = 0; i < N; i++) if (inA[i]) A.push_back(cur[i]); else B.push_back(cur[i]);
        } else {
            // Random 1-element-per-window split (50/50 or 20/80)
            int prob = 15 + rng.range(40);
            for (int i = 0; i < N; i++) if (rng.range(100) < prob) A.push_back(cur[i]); else B.push_back(cur[i]);
        }
        runs++;
        if (runInterleaveDP(cur, A, B, invQG, curF)) {
            imps++; imp_by[mode]++;
            double nG = 0; for (int i = 0; i + 1 < N; i++) nG += sv(cur[i], cur[i+1]);
            invQG = 1.0 / max(1.0, Qsum + nG);
        }
    }
    printf("dF=+%.6f runs=%d imps=%d [%d,%d,%d,%d,%d]\n", curF - f0, runs, imps, imp_by[0], imp_by[1], imp_by[2], imp_by[3], imp_by[4]);
    return 0;
}
