#include <algorithm>
#include <bitset>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
using ll = long long;

// Pure Directed EAX (Edge Assembly Crossover) POC between two valid routes A and B!
// Extracts ALL directed AB-cycles of E(A) Δ E(B), tests:
//   (1) Every single AB-cycle (EAX-1AB)
//   (2) Pairs of AB-cycles & random subsets (EAX-Rand)
//   (3) Exact Karp-Steele / EAX minimum-loss subtour patching!
int main(int argc, char** argv) {
    ifstream in(argv[1]), fa(argv[2]), fb(argv[3]);
    const char* outBest = argc > 4 ? argv[4] : nullptr;

    int N; ll L0, B; in >> N >> L0 >> B;
    vector<double> Q(N); vector<ll> O(N), PIN(N), POUT(N);
    double Qsum = 0;
    for (int i = 0; i < N; i++) { in >> Q[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Q[i]; }
    static double S[505][505], R[505][505];
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) in >> S[i][j];
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) in >> R[i][j];
    int M; in >> M;
    vector<pair<int,int>> edges(M);
    vector<vector<int>> succ(N);
    for (int i = 0; i < M; i++) { int a, b; in >> a >> b; a--; b--; edges[i] = {a, b}; succ[a].push_back(b); }
    vector<int> lo(N), hi(N);
    for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; lo[i]--; hi[i]--; }

    vector<bitset<512>> anc(N);
    for (int u = 0; u < N; u++) {
        vector<int> st = succ[u];
        while (!st.empty()) { int v = st.back(); st.pop_back(); if (!anc[v][u]) { anc[v][u] = 1; for (int w : succ[v]) st.push_back(w); } }
    }
    auto canBeAdj = [&](int u, int v) {
        if (u == v || anc[u][v]) return false;
        return max(lo[u], lo[v] - 1) <= min(hi[u], hi[v] - 1);
    };

    vector<int> ordA(N), ordB(N);
    for (int i = 0; i < N; i++) { fa >> ordA[i]; ordA[i]--; }
    for (int i = 0; i < N; i++) { fb >> ordB[i]; ordB[i]--; }

    auto eval = [&](const vector<int>& p, bool& valid, int& wv, int& pv, ll& cout_) -> double {
        static int pos[505];
        wv = 0; pv = 0;
        for (int i = 0; i < N; i++) {
            int u = p[i]; pos[u] = i;
            if (i < lo[u]) wv += lo[u] - i;
            if (i > hi[u]) wv += i - hi[u];
        }
        for (auto [a, b] : edges) if (pos[a] >= pos[b]) pv++;
        ll ctx = L0, C = 0; double G = 0, E = 0;
        for (int i = 0; i < N; i++) {
            int u = p[i]; C += ctx * PIN[u] + O[u] * POUT[u]; ctx += O[u];
            if (i + 1 < N) { G += S[u][p[i+1]]; E += R[u][p[i+1]]; }
        }
        cout_ = C;
        valid = (wv == 0 && pv == 0 && C <= B);
        return log(max(1e-9, Qsum + G)) - (double)C / (double)B - 0.002 * E;
    };

    bool okA, okB; int wA, wB, pA, pB; ll cA, cB;
    double FA = eval(ordA, okA, wA, pA, cA);
    double FB = eval(ordB, okB, wB, pB, cB);
    double Fmax = max(FA, FB);
    double GA = 0; for (int i = 0; i + 1 < N; i++) GA += S[ordA[i]][ordA[i+1]];
    double sl = 1.0 / (Qsum + GA);

    int m = N + 1;
    vector<int> nxtA(m), prvA(m), nxtB(m), prvB(m);
    nxtA[N] = ordA[0]; prvA[ordA[0]] = N;
    for (int i = 0; i + 1 < N; i++) { nxtA[ordA[i]] = ordA[i+1]; prvA[ordA[i+1]] = ordA[i]; }
    nxtA[ordA[N-1]] = N; prvA[N] = ordA[N-1];
    nxtB[N] = ordB[0]; prvB[ordB[0]] = N;
    for (int i = 0; i + 1 < N; i++) { nxtB[ordB[i]] = ordB[i+1]; prvB[ordB[i+1]] = ordB[i]; }
    nxtB[ordB[N-1]] = N; prvB[N] = ordB[N-1];

    // Extract ALL disjoint directed AB-cycles: u --(nxtB)--> v --(prvA)--> w --(nxtB)--> ...
    vector<char> vis(m, 0);
    vector<vector<int>> abCycs;
    for (int s = 0; s < m; s++) {
        if (vis[s] || nxtA[s] == nxtB[s]) continue;
        vector<int> cyc; int x = s;
        while (!vis[x]) { vis[x] = 1; cyc.push_back(x); x = prvA[nxtB[x]]; }
        abCycs.push_back(std::move(cyc));
    }

    int nCyc = (int)abCycs.size();
    double bestValidF = Fmax, bestNearF = Fmax;
    int validBeats = 0, nearBeats = 0, bestWv = 0;
    vector<int> bestCand = (FA >= FB ? ordA : ordB);
    vector<int> bestNearCand = bestCand;

    auto trySubset = [&](const vector<int>& cycIds, bool baseIsB) {
        vector<int> nxt = baseIsB ? nxtB : nxtA;
        const auto& other = baseIsB ? nxtA : nxtB;
        for (int ci : cycIds) for (int u : abCycs[ci]) nxt[u] = other[u];

        // Subtour merging!
        vector<int> cid(m);
        auto label = [&]() {
            fill(cid.begin(), cid.end(), -1); int nc = 0;
            for (int i = 0; i < m; i++) if (cid[i] < 0) {
                int y = i; while (cid[y] < 0) { cid[y] = nc; y = nxt[y]; }
                nc++;
            }
            return nc;
        };
        int nc = label();
        while (nc > 1) {
            vector<int> sz(nc, 0); for (int i = 0; i < m; i++) sz[cid[i]]++;
            int sc = -1;
            for (int c = 0; c < nc; c++) if (c != cid[N] && (sc < 0 || sz[c] < sz[sc])) sc = c;
            double bestG = -1e18; int ba = -1, bb = -1;
            for (int a = 0; a < m; a++) if (cid[a] == sc) {
                double wa = (a == N || nxt[a] == N) ? 0.0 : (S[a][nxt[a]]*sl - 0.002*R[a][nxt[a]]);
                for (int b = 0; b < m; b++) if (cid[b] != sc) {
                    if (a != N && nxt[b] != N && !canBeAdj(a, nxt[b])) continue;
                    if (b != N && nxt[a] != N && !canBeAdj(b, nxt[a])) continue;
                    if (a == N && lo[nxt[b]] > 0) continue;
                    if (b == N && lo[nxt[a]] > 0) continue;
                    if (nxt[b] == N && hi[a] < N - 1) continue;
                    if (nxt[a] == N && hi[b] < N - 1) continue;
                    double wb = (b == N || nxt[b] == N) ? 0.0 : (S[b][nxt[b]]*sl - 0.002*R[b][nxt[b]]);
                    double w1 = (a == N || nxt[b] == N) ? 0.0 : (S[a][nxt[b]]*sl - 0.002*R[a][nxt[b]]);
                    double w2 = (b == N || nxt[a] == N) ? 0.0 : (S[b][nxt[a]]*sl - 0.002*R[b][nxt[a]]);
                    double g = w1 + w2 - wa - wb;
                    if (g > bestG) { bestG = g; ba = a; bb = b; }
                }
            }
            if (ba < 0) return;
            swap(nxt[ba], nxt[bb]);
            nc = label();
        }
        vector<int> cand; cand.reserve(N);
        for (int x = nxt[N]; x != N; x = nxt[x]) cand.push_back(x);
        if ((int)cand.size() != N) return;
        bool ok; int wv, pv; ll c;
        double F = eval(cand, ok, wv, pv, c);
        if (ok && F > bestValidF + 1e-12) {
            bestValidF = F; validBeats++; bestCand = cand;
        }
        if (pv == 0 && c <= B && wv <= 15 && F > bestNearF + 1e-12) {
            bestNearF = F; nearBeats++; bestWv = wv; bestNearCand = cand;
        }
    };

    // 1. All single AB-cycles (on both A and B!)
    for (int i = 0; i < nCyc; i++) {
        trySubset({i}, false);
        trySubset({i}, true);
    }
    // 2. All pairs of AB-cycles (if nCyc <= 25) + 120 random subsets!
    if (nCyc <= 25) {
        for (int i = 0; i < nCyc; i++) for (int j = i + 1; j < nCyc; j++) {
            trySubset({i, j}, false);
            trySubset({i, j}, true);
        }
    }
    mt19937 rng(12345);
    for (int t = 0; t < 120 && nCyc >= 2; t++) {
        vector<int> sub;
        int pPct = (t < 60) ? 25 : 50;
        for (int i = 0; i < nCyc; i++) if ((int)(rng() % 100) < pPct) sub.push_back(i);
        if (!sub.empty() && (int)sub.size() < nCyc) trySubset(sub, (t & 1) != 0);
    }

    printf("%-14s nAB=%2d | FA=%.5f FB=%.5f max=%.5f | RAW_VALID=%.5f (dF=%+.6f beats=%d) | NEAR(wv<=15)=%.5f (dF=%+.6f wv=%d)\n",
           argv[1], nCyc, FA, FB, Fmax, bestValidF, bestValidF - Fmax, validBeats, bestNearF, bestNearF - Fmax, bestWv);
    if (outBest) {
        const auto& outV = (bestValidF > Fmax + 1e-12) ? bestCand : bestNearCand;
        FILE* fp = fopen(outBest, "w");
        for (int i = 0; i < N; i++) fprintf(fp, "%d%c", outV[i] + 1, i + 1 == N ? '\n' : ' ');
        fclose(fp);
    }
}
