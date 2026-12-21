// Falsification Experiment A: Global Zero-Sum Opportunity-Cost + Exact-Inversion-Regret Beam Search
// Builds a complete permutation from k=0..N-1 using exact AP duals (res, bid) + exact Smith inversion regret!
#include <algorithm>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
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
vector<uint64_t> ANC, DESC;
int AW;

inline double sv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : S[(size_t)a * N + b]; }
inline double rv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : R[(size_t)a * N + b]; }
inline bool isAnc(int a, int b) { return (ANC[(size_t)b * AW + (a >> 6)] >> (a & 63)) & 1ULL; }

struct Mask512 {
    uint64_t w[8] = {};
    void set(int i) { w[i >> 6] |= 1ULL << (i & 63); }
    void clr(int i) { w[i >> 6] &= ~(1ULL << (i & 63)); }
    bool has(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
    bool operator==(const Mask512& o) const { return memcmp(w, o.w, sizeof(w)) == 0; }
};

int main(int argc, char** argv) {
    if (argc < 2) return 1;
    int W = argc >= 3 ? atoi(argv[2]) : 300;
    ifstream in(argv[1]);
    in >> N >> L0 >> B; INV_B = 1.0 / (double)B;
    Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N); Qsum = 0;
    for (int i = 0; i < N; i++) { in >> Qv[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Qv[i]; }
    S.resize((size_t)N * N); R.resize((size_t)N * N);
    for (size_t i = 0; i < (size_t)N * N; i++) in >> S[i];
    for (size_t i = 0; i < (size_t)N * N; i++) in >> R[i];
    in >> M; succ.assign(N, {}); pred.assign(N, {});
    for (int e = 0; e < M; e++) { int u, v; in >> u >> v; --u; --v; succ[u].push_back(v); pred[v].push_back(u); }
    lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; --lo[i]; --hi[i]; }

    // Propagate windows
    vector<int> indeg(N, 0), topo, st;
    for (int u = 0; u < N; u++) for (int v : succ[u]) indeg[v]++;
    for (int u = 0; u < N; u++) if (!indeg[u]) st.push_back(u);
    while (!st.empty()) { int u = st.back(); st.pop_back(); topo.push_back(u); for (int v : succ[u]) if (--indeg[v] == 0) st.push_back(v); }
    AW = (N + 63) / 64; ANC.assign((size_t)N * AW, 0); DESC.assign((size_t)N * AW, 0);
    for (int i = N - 1; i >= 0; i--) {
        int u = topo[i];
        for (int v : succ[u]) {
            DESC[(size_t)u * AW + (v >> 6)] |= 1ULL << (v & 63);
            for (int w = 0; w < AW; w++) DESC[(size_t)u * AW + w] |= DESC[(size_t)v * AW + w];
        }
    }
    for (int i = 0; i < N; i++) {
        int v = topo[i];
        for (int u : pred[v]) {
            ANC[(size_t)v * AW + (u >> 6)] |= 1ULL << (u & 63);
            for (int w = 0; w < AW; w++) ANC[(size_t)v * AW + w] |= ANC[(size_t)u * AW + w];
        }
    }
    for (int r = 0; r < 4; r++) {
        for (int i = N - 1; i >= 0; i--) {
            int u = topo[i]; vector<int> hs;
            for (int v = 0; v < N; v++) if ((DESC[(size_t)u * AW + (v >> 6)] >> (v & 63)) & 1ULL) hs.push_back(hi[v]);
            sort(hs.begin(), hs.end());
            for (size_t k = 0; k < hs.size(); k++) hi[u] = min(hi[u], hs[k] - (int)(k + 1));
        }
        for (int i = 0; i < N; i++) {
            int v = topo[i]; vector<int> ls;
            for (int u = 0; u < N; u++) if ((ANC[(size_t)v * AW + (u >> 6)] >> (u & 63)) & 1ULL) ls.push_back(lo[u]);
            sort(ls.rbegin(), ls.rend());
            for (size_t k = 0; k < ls.size(); k++) lo[v] = max(lo[v], ls[k] + (int)(k + 1));
        }
    }

    auto t0 = chrono::steady_clock::now();
    // Estimate G and compute exact Hungarian AP duals (u_i, v_j) for zero-sum link potential!
    double maxRow = 0;
    for (int i = 0; i < N; i++) { double m = 0; for (int j = 0; j < N; j++) if (i != j) m = max(m, S[(size_t)i * N + j]); maxRow += m; }
    double slope = 1.0 / max(1.0, Qsum + 0.75 * maxRow);
    // Exact Hungarian AP on N+1 nodes (N = dummy)
    int n1 = N + 1;
    const double INF = 1e18;
    vector<double> wmat((size_t)n1 * n1, INF);
    for (int a = 0; a < N; a++) {
        if (lo[a] == 0) wmat[(size_t)N * n1 + a] = 0.0;
        if (hi[a] == N - 1) wmat[(size_t)a * n1 + N] = 0.0;
        for (int b = 0; b < N; b++) {
            if (a == b || isAnc(b, a) || max(lo[a] + 1, lo[b]) > min(hi[a] + 1, hi[b])) continue;
            wmat[(size_t)a * n1 + b] = -(S[(size_t)a * N + b] * slope - 0.002 * R[(size_t)a * N + b]);
        }
    }
    vector<double> du(n1 + 1, 0), dv(n1 + 1, 0), minv(n1 + 1);
    vector<int> ap(n1 + 1, 0), way(n1 + 1, 0);
    vector<char> used(n1 + 1);
    for (int i = 1; i <= n1; i++) {
        ap[0] = i; int j0 = 0;
        fill(minv.begin(), minv.end(), INF); fill(used.begin(), used.end(), 0);
        do {
            used[j0] = 1; int i0 = ap[j0], j1 = 0; double delta = INF;
            const double* row = &wmat[(size_t)(i0 - 1) * n1];
            for (int j = 1; j <= n1; j++) if (!used[j]) {
                double cur = row[j - 1] - du[i0] - dv[j];
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            for (int j = 0; j <= n1; j++) if (used[j]) { du[ap[j]] += delta; dv[j] -= delta; } else minv[j] -= delta;
            j0 = j1;
        } while (ap[j0]);
        do { int j1 = way[j0]; ap[j0] = ap[j1]; j0 = j1; } while (j0);
    }
    // Dual potentials: for every edge (a,b), link(a,b) + du[a+1] + dv[b+1] <= 0!
    // Wait: wmat = -link, wmat - du - dv >= 0 => link + du + dv <= 0 => reduced_gain(a,b) = link(a,b) + du[a+1] + dv[b+1] <= 0!
    vector<double> potOut(N + 1), potIn(N + 1);
    for (int i = 0; i <= N; i++) { potOut[i] = du[i + 1]; potIn[i] = dv[i + 1]; }

    // Precompute exact pairwise Smith inversion matrix invC[u][v] = max(0, O[v]*PIN[u] - O[u]*PIN[v])
    // Note: when placing v before remaining set R, regret paid = sum_{u in R} max(0, O[v]*PIN[u] - O[u]*PIN[v])!
    vector<double> invC((size_t)N * N, 0.0);
    vector<double> initReg(N, 0.0);
    for (int v = 0; v < N; v++) for (int u = 0; u < N; u++) {
        ll d = O[v] * PIN[u] - O[u] * PIN[v];
        if (d > 0) {
            double val = (double)d * INV_B;
            invC[(size_t)v * N + u] = val;
            initReg[v] += val;
        }
    }
    // Zobrist hashes for dedup
    uint64_t zhash[505];
    uint64_t rs = 123456789ULL;
    for (int i = 0; i < N; i++) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; zhash[i] = rs; }

    // Precompute top-18 outgoing candidates per agent by reduced cost + Smith ratio
    vector<vector<int>> topOut(N + 1);
    for (int a = 0; a <= N; a++) {
        vector<pair<double, int>> c;
        for (int b = 0; b < N; b++) {
            if (a == b) continue;
            if (a < N && (isAnc(b, a) || max(lo[a] + 1, lo[b]) > min(hi[a] + 1, hi[b]))) continue;
            if (a == N && lo[b] > 0) continue;
            double rg = (a < N ? (S[(size_t)a * N + b] * slope - 0.002 * R[(size_t)a * N + b]) : 0.0) + potOut[a] + potIn[b];
            c.push_back({rg, b});
        }
        sort(c.rbegin(), c.rend());
        for (int k = 0; k < min(20, (int)c.size()); k++) topOut[a].push_back(c[k].second);
    }

    // Beam state
    struct BState {
        Mask512 placed;
        int last;
        ll ctx, cost;
        double score; // zero-sum reduced gain - exact inversion regret!
        uint64_t h;
        int parent;
    };
    struct Cand { double sc; int par, v; uint64_t h; };

    vector<vector<pair<int, int16_t>>> trace(N); // parent, v
    vector<BState> curB(1);
    curB[0].last = N; curB[0].ctx = L0; curB[0].cost = 0; curB[0].score = 0; curB[0].h = 0; curB[0].parent = -1;

    vector<int> byHi(N); iota(byHi.begin(), byHi.end(), 0);
    sort(byHi.begin(), byHi.end(), [&](int a, int b) { return hi[a] < hi[b]; });

    for (int k = 0; k < N; k++) {
        vector<Cand> cands;
        cands.reserve(curB.size() * 24);
        for (int si = 0; si < (int)curB.size(); si++) {
            const auto& st = curB[si];
            // Exact EDF deadline saturation cut!
            int dueCnt = 0, cut = N - 1;
            int dueHist[505]; memset(dueHist, 0, sizeof(int) * (N - k));
            for (int v = 0; v < N; v++) if (!st.placed.has(v)) {
                if (hi[v] < k) { cut = -1; break; }
                dueHist[hi[v] - k]++;
            }
            if (cut < 0) continue;
            for (int d = 0; d < N - k; d++) {
                dueCnt += dueHist[d];
                if (dueCnt >= d + 1) { cut = k + d; break; }
            }
            // Generate feasible next agents: topOut[last] + tightest deadline agents + highest Smith ratio available
            uint8_t tried[505] = {};
            vector<int> tryList;
            auto consider = [&](int v) {
                if (tried[v] || st.placed.has(v) || lo[v] > k || hi[v] > cut) return;
                for (int u : pred[v]) if (!st.placed.has(u)) return;
                tried[v] = 1; tryList.push_back(v);
            };
            for (int v : topOut[st.last]) consider(v);
            // Also always include the 6 earliest-deadline available agents & 6 highest Smith-ratio available agents!
            int addedHi = 0;
            for (int v : byHi) {
                if (hi[v] > cut) break;
                if (!st.placed.has(v) && lo[v] <= k) {
                    consider(v);
                    if (++addedHi >= 8) break;
                }
            }
            if (tryList.empty()) {
                for (int v = 0; v < N; v++) consider(v);
            }
            // Compute exact remaining inversion regret for each candidate v
            for (int v : tryList) {
                double reg = 0.0;
                const double* row = &invC[(size_t)v * N];
                for (int u = 0; u < N; u++) if (!st.placed.has(u) && u != v) reg += row[u];
                double lk = (st.last < N) ? (S[(size_t)st.last * N + v] * slope - 0.002 * R[(size_t)st.last * N + v]) : 0.0;
                double rg = lk + potOut[st.last] + potIn[v];
                // Also add small terminal potential if k == N-1
                if (k == N - 1) rg += potOut[v] + potIn[N];
                double ns = st.score + rg - reg;
                uint64_t nh = st.h ^ zhash[v];
                cands.push_back({ns, si, v, nh});
            }
        }
        sort(cands.begin(), cands.end(), [](const Cand& a, const Cand& b) { return a.sc > b.sc; });
        vector<BState> nxtB; nxtB.reserve(W);
        trace[k].clear();
        // Dedup by (h, last)
        vector<pair<uint64_t, int>> seen; seen.reserve(W);
        for (const auto& cd : cands) {
            bool dup = false;
            for (const auto& [hh, ll0] : seen) if (hh == cd.h && ll0 == cd.v) { dup = true; break; }
            if (dup) continue;
            seen.push_back({cd.h, cd.v});
            BState ns = curB[cd.par];
            ns.placed.set(cd.v);
            ns.cost += PIN[cd.v] * ns.ctx + POUT[cd.v] * O[cd.v];
            ns.ctx += O[cd.v];
            ns.last = cd.v;
            ns.score = cd.sc;
            ns.h = cd.h;
            ns.parent = cd.par;
            trace[k].push_back({cd.par, (int16_t)cd.v});
            nxtB.push_back(ns);
            if ((int)nxtB.size() >= W) break;
        }
        curB.swap(nxtB);
        if (curB.empty()) break;
    }

    double bestPts = 0;
    for (int i = 0; i < (int)curB.size(); i++) {
        vector<int> perm(N);
        int ci = i;
        for (int k = N - 1; k >= 0; k--) { perm[k] = trace[k][ci].second; ci = trace[k][ci].first; }
        ll ctx = L0, C = 0; double G = 0, E = 0;
        for (int k = 0; k < N; k++) {
            int u = perm[k];
            C += PIN[u] * ctx + POUT[u] * O[u]; ctx += O[u];
            if (k + 1 < N) { G += S[(size_t)u * N + perm[k + 1]]; E += R[(size_t)u * N + perm[k + 1]]; }
        }
        if (C > B) continue;
        double U = Qsum + 100.0 * (N - 1);
        double pts = 100.0 * ((Qsum + G) / U) * exp(-(double)C / B) * exp(-0.002 * E);
        bestPts = max(bestPts, pts);
    }
    double dt = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("%s W=%d pts=%.4f time=%.3fs\n", argv[1], W, bestPts, dt);
}
