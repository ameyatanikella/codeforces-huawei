#include <algorithm>
#include <chrono>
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

// Exact DP over narrow-window order ideals:
// At position k (after placing k nodes, about to place position k in 0..N-1):
// - Every node with hi[v] < k MUST already be placed!
// - Every node with lo[v] > k CANNOT be placed yet!
// - Every node with lo[v] < k && hi[v] >= k is in the "crossing set" C_k (size <= 20).
// The subset of C_k that has ALREADY been placed uniquely determines the ENTIRE prefix set of size k!
// And the exact context ctx = L0 + sum_{hi[v]<k} O[v] + sum_{v in mask} O[v]!
// Linearize log((Qsum + G)/U) around slope = 1/(Qsum + G_est) (iterate 2-3 times with exact slope & price if cost > B!).

int main(int argc, char** argv) {
    if (argc < 2) return 1;
    auto t0 = chrono::steady_clock::now();
    ifstream in(argv[1]);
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

    // Propagate windows
    for (int it = 0; it < N; it++) {
        bool ch = false;
        for (int u = 0; u < N; u++) for (int v : succ[u]) {
            if (lo[v] < lo[u] + 1) { lo[v] = lo[u] + 1; ch = true; }
            if (hi[u] > hi[v] - 1) { hi[u] = hi[v] - 1; ch = true; }
        }
        if (!ch) break;
    }

    // Build active set A[k] = {v : lo[v] <= k <= hi[v]} and crossing set C[k] = {v : lo[v] < k && hi[v] >= k}
    // Wait: at step k (0..N), state represents prefix of length k (positions 0..k-1 placed).
    // Forced placed before k: F[k] = {v : hi[v] < k}. Undecided: C[k] = {v : lo[v] < k && hi[v] >= k}.
    // Wait: to transition from k to k+1 by placing v at position k:
    //   v must satisfy lo[v] <= k <= hi[v].
    //   So v is either in C[k] (not yet in mask) OR lo[v] == k (freshly entering!).
    //   After placing v, we drop all u with hi[u] == k (they MUST be placed — i.e., either u == v or u already in mask!).
    //   And all freshly entering u with lo[u] == k (except v if u == v) enter C[k+1] as unplaced (bit 0); v enters C[k+1] as placed (bit 1) if hi[v] > k!
    vector<vector<int>> C(N + 1);
    vector<ll> forcedO(N + 1, L0);
    int maxC = 0;
    for (int k = 0; k <= N; k++) {
        for (int v = 0; v < N; v++) {
            if (hi[v] < k) forcedO[k] += O[v];
            else if (lo[v] < k && hi[v] >= k) C[k].push_back(v);
        }
        maxC = max(maxC, (int)C[k].size());
    }
    if (maxC > 22) {
        printf("maxC=%d too wide\n", maxC);
        return 0;
    }

    // Precompute bit index of each node in C[k]
    vector<vector<int>> bitOf(N + 1, vector<int>(N, -1));
    for (int k = 0; k <= N; k++) {
        for (int b = 0; b < (int)C[k].size(); b++) bitOf[k][C[k][b]] = b;
    }

    double U = Qsum + 100.0 * (N - 1), invB = 1.0 / (double)B;

    auto solveLinear = [&](double slope, double price) -> pair<double, vector<int>> {
        // State at layer k: key = (mask << 9) | (last + 1) -> (val, parent_idx)
        // Store states in compact vector per layer for fast iteration and backtracking!
        struct St { uint32_t mask; int16_t last; double val; int parent; };
        vector<vector<St>> layers(N + 1);
        layers[0].push_back({0u, -1, 0.0, -1});

        // Reusable open-addressing hash map for dedup
        int HSIZE = 1 << 18; // 262144
        vector<u64> hkey(HSIZE, ~0ULL);
        vector<int> hval(HSIZE, -1);
        vector<int> touched;
        touched.reserve(65536);
        int maxStates = 1;

        for (int k = 0; k < N; k++) {
            // Candidates to place at position k: all v with lo[v] <= k <= hi[v]
            vector<int> elig;
            int mustBitMask = 0; // bits in C[k] whose hi[u] == k (MUST be placed at or before k!)
            int mustCount = 0;
            int mustFresh = -1; // node with lo[v] == k && hi[v] == k
            for (int v = 0; v < N; v++) {
                if (lo[v] <= k && hi[v] >= k) {
                    elig.push_back(v);
                    if (hi[v] == k) {
                        if (bitOf[k][v] >= 0) mustBitMask |= (1 << bitOf[k][v]);
                        else mustFresh = v;
                        mustCount++;
                    }
                }
            }
            // Precompute transition bit mapping from C[k] to C[k+1]
            int szK = (int)C[k].size();
            int nextBitForOld[24];
            for (int b = 0; b < szK; b++) nextBitForOld[b] = bitOf[k + 1][C[k][b]];

            // Precompute for each v in elig: required pred bits in C[k], and whether any pred has lo > k (impossible) or lo == k (not yet placed!)
            struct EligInfo { int v; int oldBit; int newBit; uint32_t predReqMask; bool blocked; };
            vector<EligInfo> einf;
            for (int v : elig) {
                bool blk = false;
                uint32_t preq = 0;
                for (int u : pred[v]) {
                    if (hi[u] < k) continue; // guaranteed placed!
                    int bu = bitOf[k][u];
                    if (bu >= 0) preq |= (1u << bu);
                    else { blk = true; break; } // lo[u] >= k, so u cannot be placed before k!
                }
                if (!blk) einf.push_back({v, bitOf[k][v], bitOf[k + 1][v], preq, false});
            }

            auto& cur = layers[k];
            auto& nxt = layers[k + 1];
            for (int pos : touched) { hkey[pos] = ~0ULL; hval[pos] = -1; }
            touched.clear();

            for (int si = 0; si < (int)cur.size(); si++) {
                const St& st = cur[si];
                // Nodes in C[k] with hi == k that are NOT yet placed in st.mask:
                uint32_t missingMust = (uint32_t)mustBitMask & ~st.mask;
                int nMiss = __builtin_popcount(missingMust) + (mustFresh >= 0 ? 1 : 0);
                if (nMiss > 1) continue; // impossible to satisfy all hi==k!

                // Compute exact context ctx for st.mask
                ll ctx = forcedO[k];
                uint32_t mm = st.mask;
                while (mm) {
                    int b = __builtin_ctz(mm); mm &= mm - 1;
                    ctx += O[C[k][b]];
                }
                // Compute projected base mask in C[k+1]
                uint32_t projMask = 0;
                mm = st.mask;
                while (mm) {
                    int b = __builtin_ctz(mm); mm &= mm - 1;
                    int nb = nextBitForOld[b];
                    if (nb >= 0) projMask |= (1u << nb);
                }

                for (const auto& ei : einf) {
                    int v = ei.v;
                    if (ei.oldBit >= 0 && ((st.mask >> ei.oldBit) & 1u)) continue; // already placed
                    if (nMiss == 1) {
                        if (mustFresh >= 0) { if (v != mustFresh) continue; }
                        else { if (ei.oldBit < 0 || !((missingMust >> ei.oldBit) & 1u)) continue; }
                    }
                    if ((ei.predReqMask & ~st.mask) != 0) continue; // missing predecessor

                    uint32_t nmask = projMask;
                    if (ei.newBit >= 0) nmask |= (1u << ei.newBit);
                    double link = st.last >= 0 ? (slope * S[st.last * N + v] - 0.002 * R[st.last * N + v]) : 0.0;
                    double nval = st.val + link - price * (double)(ctx * PIN[v] + O[v] * POUT[v]) * invB;

                    u64 key = ((u64)nmask << 10) | (u64)(v + 1);
                    int h = (int)((key * 0x9e3779b97f4a7c15ULL) >> (64 - 18));
                    while (hkey[h] != ~0ULL && hkey[h] != key) h = (h + 1) & (HSIZE - 1);
                    if (hkey[h] == ~0ULL) {
                        hkey[h] = key;
                        hval[h] = (int)nxt.size();
                        touched.push_back(h);
                        nxt.push_back({nmask, (int16_t)v, nval, si});
                    } else {
                        int idx = hval[h];
                        if (nval > nxt[idx].val) {
                            nxt[idx].val = nval;
                            nxt[idx].parent = si;
                        }
                    }
                }
            }
            maxStates = max(maxStates, (int)nxt.size());
        }
        auto& fin = layers[N];
        if (fin.empty()) return {-1e99, {}};
        int bestI = 0;
        for (int i = 1; i < (int)fin.size(); i++) if (fin[i].val > fin[bestI].val) bestI = i;
        vector<int> ord(N);
        int ci = bestI;
        for (int k = N; k >= 1; k--) {
            ord[k - 1] = layers[k][ci].last;
            ci = layers[k][ci].parent;
        }
        return {(double)maxStates, ord};
    };

    double G_est = 70.0 * (N - 1);
    double price = 1.0, bestPts = -1;
    vector<int> bestOrd;
    int maxSt = 0;
    for (int iter = 0; iter < 6; iter++) {
        double slope = 1.0 / (Qsum + G_est);
        auto [ms, ord] = solveLinear(slope, price);
        maxSt = max(maxSt, (int)ms);
        if (ord.empty()) break;
        ll ctx = L0, cost = 0; double G = 0, E = 0;
        for (int i = 0; i < N; i++) {
            int a = ord[i]; cost += PIN[a] * ctx + POUT[a] * O[a]; ctx += O[a];
            if (i + 1 < N) { G += S[a * N + ord[i+1]]; E += R[a * N + ord[i+1]]; }
        }
        G_est = G;
        if (cost <= B) {
            double pts = 100.0 * ((Qsum + G) / U) * exp(-(double)cost * invB) * exp(-0.002 * E);
            if (pts > bestPts) { bestPts = pts; bestOrd = ord; }
            if (price == 1.0 && iter >= 1) break; // converged!
            if (price > 1.0) price = max(1.0, 0.5 * (1.0 + price));
        } else {
            price = price * 2.0 + 0.5;
        }
    }
    double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("maxC=%2d maxStates=%6d pts=%9.6f t=%.3fs\n", maxC, maxSt, bestPts, sec);
    if (argc >= 3 && !bestOrd.empty()) {
        ofstream out(argv[2]);
        for (int i = 0; i < N; i++) out << (bestOrd[i] + 1) << (i + 1 < N ? ' ' : '\n');
    }
    return 0;
}
