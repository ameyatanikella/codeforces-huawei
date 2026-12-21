import os, subprocess, statistics

# 1. Generate 4 seeds on p23_s00_N497 too
os.makedirs("research/experiments/v39_fresh/ablate", exist_ok=True)
for seed in [12345, 22222, 33333, 44444]:
    outp = f"research/experiments/v39_fresh/ablate/p23_orig_s{seed}.out"
    if not os.path.exists(outp):
        env = os.environ.copy(); env["ROUTE_TL"] = "2.0"; env["ROUTE_RNG"] = str(seed)
        out = subprocess.check_output(["bin/v38_original"], stdin=open("bin/cf_local/cases/s1217a/p23_s00_N497.in"), env=env, text=True)
        open(outp, "w").write(out)

# 2. Build a tiny C++ program that runs Exact Prefix-Set Trellis DP + Path Relinking across 4 routes!
cpp = r'''
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;
using ll = long long;
using u64 = uint64_t;

int main(int argc, char** argv) {
    // args: instance out1 out2 out3 out4
    ifstream in(argv[1]);
    int N; ll L0, B; in >> N >> L0 >> B;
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
    double U = Qsum + 100.0 * (N - 1), invB = 1.0 / (double)B;
    auto sv = [&](int a, int b) { return (a < 0 || b < 0) ? 0.0 : S[a * N + b]; };
    auto rv = [&](int a, int b) { return (a < 0 || b < 0) ? 0.0 : R[a * N + b]; };
    auto eval = [&](const vector<int>& p) -> pair<bool, double> {
        vector<int> pos(N, -1);
        for (int i = 0; i < N; i++) { if (pos[p[i]] != -1 || i < lo[p[i]] || i > hi[p[i]]) return {false, 0}; pos[p[i]] = i; }
        for (int u = 0; u < N; u++) for (int v : succ[u]) if (pos[u] >= pos[v]) return {false, 0};
        ll ctx = L0, c = 0; double G = 0, E = 0;
        for (int i = 0; i < N; i++) {
            int a = p[i]; c += PIN[a] * ctx + POUT[a] * O[a]; ctx += O[a];
            if (i + 1 < N) { G += sv(a, p[i+1]); E += rv(a, p[i+1]); }
        }
        if (c > B) return {false, 0};
        return {true, 100.0 * ((Qsum + G) / U) * exp(-(double)c * invB) * exp(-0.002 * E)};
    };

    int K = argc - 2;
    vector<vector<int>> routes(K, vector<int>(N));
    double maxSingle = 0, meanSingle = 0;
    for (int r = 0; r < K; r++) {
        ifstream f(argv[2 + r]);
        for (int i = 0; i < N; i++) { f >> routes[r][i]; routes[r][i]--; }
        auto [ok, pts] = eval(routes[r]);
        maxSingle = max(maxSingle, pts);
        meanSingle += pts / K;
    }

    // 1. Check exact prefix-set intersection splicing (Trellis over the K routes)
    vector<u64> z(N); u64 s = 123456789ULL;
    for (int i = 0; i < N; i++) { s ^= s<<13; s ^= s>>7; s ^= s<<17; z[i] = s * 0x9e3779b97f4a7c15ULL; }
    // Count how many matching prefix sets exist across routes!
    int matches = 0;
    vector<vector<u64>> prefH(K, vector<u64>(N + 1, 0));
    for (int r = 0; r < K; r++) for (int i = 0; i < N; i++) prefH[r][i+1] = prefH[r][i] ^ z[routes[r][i]];
    // DP over all prefix sets seen in the K routes
    // Group by k (length 0..N): each state is (route, k) merged by hash
    double bestTrellis = maxSingle;
    // Exact shortest-path / max-score on the DAG of matching prefix cuts:
    // Find all cut positions k where at least 2 routes share the same prefix set!
    vector<int> sharedCuts;
    for (int k = 1; k < N; k++) {
        bool sh = false;
        for (int a = 0; a < K && !sh; a++)
            for (int b = a + 1; b < K; b++)
                if (prefH[a][k] == prefH[b][k]) sh = true;
        if (sh) { matches++; sharedCuts.push_back(k); }
    }
    // Now run exact Trellis DP over all (prefix_set, last_node) seen in the K routes!
    // Approximate slope from route 0
    double G0 = 0; for (int i = 0; i + 1 < N; i++) G0 += sv(routes[0][i], routes[0][i+1]);
    double slope = 1.0 / (Qsum + G0);
    // For each length k, collect distinct (hash, last) -> best (val, cost, G, E, prev_state)
    struct St { double val; ll cost; double G, E; int pr; int r_from; };
    unordered_map<u64, pair<double, vector<int>>> dp, ndp;
    dp[0] = {0.0, {}};
    // Simpler: exact interval DP between shared prefix cuts for pairs of routes (a, b)!
    double bestPairSplice = maxSingle;
    for (int a = 0; a < K; a++) for (int b = a + 1; b < K; b++) {
        vector<int> cuts = {0};
        for (int k = 1; k < N; k++) if (prefH[a][k] == prefH[b][k]) cuts.push_back(k);
        cuts.push_back(N);
        int C = (int)cuts.size() - 1;
        // DP over segment i = 0..C-1 choosing route a or b!
        // State: dp[i][side] = best score of prefix up to cuts[i+1] ending on side (0=a, 1=b)
        vector<array<double, 2>> f(C, {-1e99, -1e99});
        vector<array<int, 2>> par(C, {-1, -1});
        auto segScore = [&](int r, int l, int hi_k, int prevNode) {
            ll ctx = L0;
            for (int i = 0; i < l; i++) ctx += O[routes[a][i]]; // same prefix set => exact same ctx!
            ll cost = 0; double g = 0, e = 0;
            for (int i = l; i < hi_k; i++) {
                int v = routes[r][i];
                cost += PIN[v] * ctx + POUT[v] * O[v];
                ctx += O[v];
                int pr = (i == l) ? prevNode : routes[r][i - 1];
                if (pr >= 0) { g += sv(pr, v); e += rv(pr, v); }
            }
            return slope * g - (double)cost * invB - 0.002 * e;
        };
        f[0][0] = segScore(a, 0, cuts[1], -1);
        f[0][1] = segScore(b, 0, cuts[1], -1);
        for (int s_i = 1; s_i < C; s_i++) {
            int l = cuts[s_i], hi_k = cuts[s_i + 1];
            for (int curS = 0; curS < 2; curS++) {
                int rCur = curS ? b : a;
                for (int preS = 0; preS < 2; preS++) {
                    int rPre = preS ? b : a;
                    double v = f[s_i - 1][preS] + segScore(rCur, l, hi_k, routes[rPre][l - 1]);
                    if (v > f[s_i][curS]) { f[s_i][curS] = v; par[s_i][curS] = preS; }
                }
            }
        }
        int side = f[C - 1][1] > f[C - 1][0] ? 1 : 0;
        vector<int> comb(N);
        for (int s_i = C - 1; s_i >= 0; s_i--) {
            int rCur = side ? b : a;
            for (int k = cuts[s_i]; k < cuts[s_i + 1]; k++) comb[k] = routes[rCur][k];
            side = par[s_i][side];
        }
        auto [ok, pts] = eval(comb);
        if (ok) bestPairSplice = max(bestPairSplice, pts);
    }

    // 2. Check common edges across pairs AND across all 4!
    int commonAll = 0;
    for (int i = 0; i + 1 < N; i++) {
        int u = routes[0][i], v = routes[0][i+1];
        bool all = true;
        for (int r = 1; r < K; r++) {
            bool fnd = false;
            for (int j = 0; j + 1 < N; j++) if (routes[r][j] == u && routes[r][j+1] == v) { fnd = true; break; }
            if (!fnd) { all = false; break; }
        }
        if (all) commonAll++;
    }
    printf("mean=%7.4f max=%7.4f | sharedPrefCuts=%3d | pairSplice=%7.4f (dMax=%+6.4f, dMean=%+6.4f) | commonAll4=%3d/%d\n",
           meanSingle, maxSingle, matches, bestPairSplice, bestPairSplice - maxSingle, bestPairSplice - meanSingle, commonAll, N-1);
    return 0;
}
'''
open("research/experiments/v39_fresh/probe_union.cpp", "w").write(cpp)
subprocess.check_call(["g++", "-O3", "-std=c++23", "research/experiments/v39_fresh/probe_union.cpp", "-o", "research/experiments/v39_fresh/probe_union"])

for tag, inp in [
    ("p03", "bin/cf_local/cases/s1217a/p03_s00_N497.in"),
    ("p10", "bin/cf_local/cases/s1217a/p10_s00_N497.in"),
    ("p23", "bin/cf_local/cases/s1217a/p23_s00_N497.in"),
]:
    outs = [f"research/experiments/v39_fresh/ablate/{tag}_orig_s{s}.out" for s in [12345, 22222, 33333, 44444]]
    print(f"{tag}: ", end="", flush=True)
    subprocess.check_call(["research/experiments/v39_fresh/probe_union", inp] + outs)
