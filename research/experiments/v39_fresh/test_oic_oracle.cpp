#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;
using u64 = uint64_t;

struct RNG {
    u64 s;
    RNG(u64 x = 12345) : s(x * 2654435761ULL + 1) {}
    inline u64 next() { u64 x = s; x ^= x << 13; x ^= x >> 7; x ^= x << 17; return s = x; }
    inline int range(int n) { return (int)(((unsigned __int128)next() * n) >> 64); }
};

static int N; static ll L0, B;
static double Qsum, U_norm, INV_B;
static vector<double> Qv, S_mat, R_mat;
static vector<ll> O, PIN, POUT;
static vector<int> lo, hi;
static vector<vector<int>> succ, pred;

static inline double sv(int a, int b) { return (a < 0 || b < 0) ? 0.0 : S_mat[a * N + b]; }
static inline double rv(int a, int b) { return (a < 0 || b < 0) ? 0.0 : R_mat[a * N + b]; }

static pair<bool, double> evalRoute(const vector<int>& p) {
    if ((int)p.size() != N) return {false, 0};
    vector<int> pos(N, -1);
    for (int i = 0; i < N; i++) {
        int v = p[i];
        if (v < 0 || v >= N || pos[v] != -1 || i < lo[v] || i > hi[v]) return {false, 0};
        pos[v] = i;
    }
    for (int u = 0; u < N; u++) for (int v : succ[u]) if (pos[u] >= pos[v]) return {false, 0};
    ll ctx = L0, c = 0; double G = 0, E = 0;
    for (int i = 0; i < N; i++) {
        int a = p[i]; c += PIN[a] * ctx + POUT[a] * O[a]; ctx += O[a];
        if (i + 1 < N) { G += sv(a, p[i+1]); E += rv(a, p[i+1]); }
    }
    if (c > B) return {false, 0};
    return {true, 100.0 * ((Qsum + G) / U_norm) * exp(-(double)c * INV_B) * exp(-0.002 * E)};
}

// Exact 2-Parent Optimal Interleaving Crossover (OIC)!
// Given parents A and B, and binary partition color[v] in {0, 1}:
//   Chain 0 = {v : color[v]==0} in A's exact relative order
//   Chain 1 = {v : color[v]==1} in B's exact relative order
// Returns the PROVEN GLOBALLY OPTIMAL feasible interleaving of Chain 0 and Chain 1!
static vector<int> oicMerge(const vector<int>& A, const vector<int>& B_par, const vector<int>& color, double slope) {
    vector<int> c0, c1; c0.reserve(N); c1.reserve(N);
    vector<int> rk0(N, 0), rk1(N, 0);
    vector<ll> tok0{0}, tok1{0};
    for (int v : A) if (color[v] == 0) { c0.push_back(v); rk0[v] = (int)c0.size(); tok0.push_back(tok0.back() + O[v]); }
    for (int v : B_par) if (color[v] == 1) { c1.push_back(v); rk1[v] = (int)c1.size(); tok1.push_back(tok1.back() + O[v]); }
    int n0 = (int)c0.size(), n1 = (int)c1.size();
    if (n0 == 0 || n1 == 0) return {};

    // Required cross-chain predecessors (note: within-chain predecessors are ALREADY satisfied since A and B are valid!)
    vector<int> req0(n0, 0), req1(n1, 0);
    for (int i = 0; i < n0; i++) {
        int v = c0[i], need = 0;
        for (int u : pred[v]) if (color[u] == 1) need = max(need, rk1[u]);
        req0[i] = need;
    }
    for (int j = 0; j < n1; j++) {
        int v = c1[j], need = 0;
        for (int u : pred[v]) if (color[u] == 0) need = max(need, rk0[u]);
        req1[j] = need;
    }

    const int stride = 2 * (n1 + 1);
    const double NEG = -1e100;
    vector<double> dp((size_t)(n0 + 1) * stride, NEG);
    vector<uint8_t> par(dp.size(), 0);
    auto arc = [&](int u, int v) { return u < 0 ? 0.0 : (slope * sv(u, v) - 0.002 * rv(u, v)); };

    dp[0] = dp[1] = 0.0;
    for (int i = 0; i <= n0; i++) {
        int baseOff = i * stride;
        for (int j = 0; j <= n1; j++) {
            int off = baseOff + 2 * j;
            double d0 = dp[off], d1 = dp[off + 1];
            if (d0 <= -1e90 && d1 <= -1e90) continue;
            int k = i + j;
            int prev0 = i > 0 ? c0[i - 1] : -1;
            int prev1 = j > 0 ? c1[j - 1] : -1;
            ll ctx = L0 + tok0[i] + tok1[j];
            // Try placing c0[i]
            if (i < n0 && req0[i] <= j) {
                int v = c0[i];
                if (k >= lo[v] && k <= hi[v]) {
                    double f0 = d0 + arc(prev0, v);
                    double f1 = d1 + arc(prev1, v);
                    double best = max(f0, f1) - (double)(ctx * PIN[v]) * INV_B;
                    int dst = off + stride; // (i+1, j, 0)
                    if (best > dp[dst]) { dp[dst] = best; par[dst] = (f1 > f0); }
                }
            }
            // Try placing c1[j]
            if (j < n1 && req1[j] <= i) {
                int v = c1[j];
                if (k >= lo[v] && k <= hi[v]) {
                    double f0 = d0 + arc(prev0, v);
                    double f1 = d1 + arc(prev1, v);
                    double best = max(f0, f1) - (double)(ctx * PIN[v]) * INV_B;
                    int dst = off + 3; // (i, j+1, 1)
                    if (best > dp[dst]) { dp[dst] = best; par[dst] = (f1 > f0); }
                }
            }
        }
    }
    int finOff = n0 * stride + 2 * n1;
    if (dp[finOff] <= -1e90 && dp[finOff + 1] <= -1e90) return {};
    int d = (dp[finOff + 1] > dp[finOff]) ? 1 : 0;
    int i = n0, j = n1;
    vector<int> out(N);
    for (int k = N - 1; k >= 0; k--) {
        int prevD = par[i * stride + 2 * j + d];
        out[k] = d ? c1[--j] : c0[--i];
        d = prevD;
    }
    return out;
}

int main(int argc, char** argv) {
    ifstream in(argv[1]);
    in >> N >> L0 >> B;
    Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N);
    Qsum = 0;
    for (int i = 0; i < N; i++) { in >> Qv[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Qv[i]; }
    S_mat.resize(N * N); R_mat.resize(N * N);
    for (int i = 0; i < N * N; i++) in >> S_mat[i];
    for (int i = 0; i < N * N; i++) in >> R_mat[i];
    int M; in >> M;
    succ.assign(N, {}); pred.assign(N, {});
    for (int i = 0; i < M; i++) { int a, b; in >> a >> b; succ[a-1].push_back(b-1); pred[b-1].push_back(a-1); }
    lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; lo[i]--; hi[i]--; }
    U_norm = Qsum + 100.0 * (N - 1); INV_B = 1.0 / (double)B;

    int K = argc - 2;
    vector<vector<int>> routes(K, vector<int>(N));
    double maxSingle = 0, meanSingle = 0, G0 = 0;
    for (int r = 0; r < K; r++) {
        ifstream f(argv[2 + r]);
        for (int i = 0; i < N; i++) { f >> routes[r][i]; routes[r][i]--; }
        auto [ok, pts] = evalRoute(routes[r]);
        maxSingle = max(maxSingle, pts);
        meanSingle += pts / K;
    }
    for (int i = 0; i + 1 < N; i++) G0 += sv(routes[0][i], routes[0][i+1]);
    double slope = 1.0 / (Qsum + G0);

    RNG rng(12345);
    auto t0 = chrono::steady_clock::now();
    double bestPts = maxSingle;
    int validCnt = 0, beatMax = 0, total = 0;
    vector<int> bestChild;

    // Try 120 OIC trials across pairs (a, b) with 3 partition modes!
    for (int t = 0; t < 120; t++) {
        int a = rng.range(K), b = rng.range(K - 1);
        if (b >= a) b++;
        const auto& A = routes[a];
        const auto& Bp = routes[b];
        vector<int> color(N, 1);
        int mode = t % 3;
        if (mode == 0) {
            // Contiguous interval of A
            int len = N / 4 + rng.range(N / 2);
            int l = rng.range(N - len + 1);
            for (int i = l; i < l + len; i++) color[A[i]] = 0;
        } else if (mode == 1) {
            // Two intervals of A (alternating bands)
            int cur = 0;
            int blk = 15 + rng.range(60);
            for (int i = 0; i < N; ) {
                int stop = min(N, i + 10 + rng.range(blk));
                for (; i < stop; i++) color[A[i]] = cur;
                cur ^= 1;
            }
        } else {
            // Common-edge-preserving chain coloring! Keep edges present in BOTH A and B together!
            vector<int> nextB(N, -1);
            for (int i = 0; i + 1 < N; i++) nextB[Bp[i]] = Bp[i + 1];
            int cur = rng.range(2);
            for (int i = 0; i < N; i++) {
                color[A[i]] = cur;
                bool keepEdge = (i + 1 < N) && (nextB[A[i]] == A[i + 1] || sv(A[i], A[i + 1]) > 75.0);
                if (!keepEdge && rng.range(4) == 0) cur ^= 1;
            }
        }
        total++;
        auto ch = oicMerge(A, Bp, color, slope);
        auto [ok, pts] = evalRoute(ch);
        if (ok) {
            validCnt++;
            if (pts > maxSingle + 1e-9) beatMax++;
            if (pts > bestPts) { bestPts = pts; bestChild = ch; }
        }
    }
    double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("mean=%7.4f max=%7.4f | OIC_best=%7.4f (dMax=%+7.4f, dMean=%+7.4f) | valid=%d/%d beatMax=%d | t=%.3fs\n",
           meanSingle, maxSingle, bestPts, bestPts - maxSingle, bestPts - meanSingle, validCnt, total, beatMax, sec);
    return 0;
}
