#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <string>
#include <vector>
using namespace std;
using ll = long long;
using u64 = uint64_t;

struct Bitset512 {
    u64 w[8] = {};
    inline void set(int i) { w[i >> 6] |= 1ULL << (i & 63); }
    inline void reset(int i) { w[i >> 6] &= ~(1ULL << (i & 63)); }
    inline bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
    inline bool intersects(const Bitset512& o) const {
        u64 x = 0;
        for (int i = 0; i < 8; i++) x |= (w[i] & o.w[i]);
        return x != 0;
    }
    inline bool operator==(const Bitset512& o) const {
        for (int i = 0; i < 8; i++) if (w[i] != o.w[i]) return false;
        return true;
    }
};

// Hungarian max weight on n x n matrix; returns U[0..n-1], V[0..n-1] with U[i]+V[j] >= W[i*n+j]
static double hungarian_duals(const vector<double>& W, int n, vector<double>& U, vector<double>& V) {
    const double INF = 1e30;
    vector<double> u(n + 1, 0), v(n + 1, 0);
    vector<int> p(n + 1, 0), way(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        vector<double> minv(n + 1, INF);
        vector<char> used(n + 1, 0);
        do {
            used[j0] = 1;
            int i0 = p[j0], j1 = 0;
            double delta = INF;
            const double* row = &W[(size_t)(i0 - 1) * n];
            for (int j = 1; j <= n; ++j) if (!used[j]) {
                double cur = -row[j - 1] - u[i0] - v[j];
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            for (int j = 0; j <= n; ++j) {
                if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
    }
    U.resize(n); V.resize(n);
    for (int i = 0; i < n; i++) { U[i] = -u[i + 1]; V[i] = -v[i + 1]; }
    double ans = 0;
    for (int j = 1; j <= n; ++j) ans += W[(size_t)(p[j] - 1) * n + (j - 1)];
    return ans;
}

int main(int argc, char** argv) {
    if (argc < 2) return 1;
    int WIDTH = argc >= 3 ? atoi(argv[2]) : 500;
    double CW = argc >= 4 ? atof(argv[3]) : 1.0; // cost weight in heuristic
    double LW = argc >= 5 ? atof(argv[4]) : 1.0; // link dual regret weight in heuristic
    string outPath = argc >= 6 ? argv[5] : "";

    auto t0 = chrono::steady_clock::now();
    ifstream in(argv[1]);
    int N; ll L0, B;
    in >> N >> L0 >> B;
    vector<double> Q(N);
    vector<ll> O_orig(N), P_orig(N), POUT_orig(N);
    double Qsum = 0;
    for (int i = 0; i < N; i++) { in >> Q[i] >> O_orig[i] >> P_orig[i] >> POUT_orig[i]; Qsum += Q[i]; }
    vector<double> S_orig(N * N), R_orig(N * N);
    for (int i = 0; i < N * N; i++) in >> S_orig[i];
    for (int i = 0; i < N * N; i++) in >> R_orig[i];
    int M; in >> M;
    vector<vector<int>> succ_o(N), pred_o(N);
    for (int i = 0; i < M; i++) { int a, b; in >> a >> b; succ_o[a-1].push_back(b-1); pred_o[b-1].push_back(a-1); }
    vector<int> lo_o(N), hi_o(N);
    for (int i = 0; i < N; i++) { in >> lo_o[i] >> hi_o[i]; lo_o[i]--; hi_o[i]--; }

    // Propagate windows
    for (int it = 0; it < N; it++) {
        bool ch = false;
        for (int u = 0; u < N; u++) {
            for (int v : succ_o[u]) {
                if (lo_o[v] < lo_o[u] + 1) { lo_o[v] = lo_o[u] + 1; ch = true; }
                if (hi_o[u] > hi_o[v] - 1) { hi_o[u] = hi_o[v] - 1; ch = true; }
            }
        }
        if (!ch) break;
    }

    // Reindex nodes in Smith order: PIN/O descending (O==0 && PIN>0 first, O==0 && PIN==0 neutral at end)
    vector<int> perm(N);
    iota(perm.begin(), perm.end(), 0);
    auto smithClass = [&](int a) {
        if (O_orig[a] == 0 && P_orig[a] == 0) return 3;
        if (O_orig[a] == 0) return 0; // +inf ratio
        if (P_orig[a] == 0) return 2; // 0 ratio
        return 1;
    };
    sort(perm.begin(), perm.end(), [&](int a, int b) {
        int ca = smithClass(a), cb = smithClass(b);
        if (ca != cb) return ca < cb;
        if (ca == 1) {
            __int128 lhs = (__int128)P_orig[a] * O_orig[b];
            __int128 rhs = (__int128)P_orig[b] * O_orig[a];
            if (lhs != rhs) return lhs > rhs;
        }
        if (hi_o[a] != hi_o[b]) return hi_o[a] < hi_o[b];
        return lo_o[a] < lo_o[b];
    });
    vector<int> invPerm(N);
    for (int i = 0; i < N; i++) invPerm[perm[i]] = i;

    vector<ll> O(N), PIN(N), POUT(N);
    vector<int> lo(N), hi(N);
    vector<double> S(N * N), R(N * N);
    vector<vector<int>> succ(N), pred(N);
    for (int i = 0; i < N; i++) {
        int oi = perm[i];
        O[i] = O_orig[oi]; PIN[i] = P_orig[oi]; POUT[i] = POUT_orig[oi];
        lo[i] = lo_o[oi]; hi[i] = hi_o[oi];
        for (int j = 0; j < N; j++) {
            int oj = perm[j];
            S[i * N + j] = S_orig[oi * N + oj];
            R[i * N + j] = R_orig[oi * N + oj];
        }
        for (int v : succ_o[oi]) succ[i].push_back(invPerm[v]);
        for (int u : pred_o[oi]) pred[i].push_back(invPerm[u]);
    }

    // Transitive closure
    vector<Bitset512> anc(N), predMask(N);
    vector<int> indeg(N, 0);
    for (int u = 0; u < N; u++) for (int v : succ[u]) { indeg[v]++; predMask[v].set(u); }
    queue<int> q;
    for (int i = 0; i < N; i++) if (!indeg[i]) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : succ[u]) {
            for (int w = 0; w < 8; w++) anc[v].w[w] |= anc[u].w[w];
            anc[v].set(u);
            if (--indeg[v] == 0) q.push(v);
        }
    }

    // Estimate Q+G
    double maxRowS = 0;
    for (int i = 0; i < N; i++) {
        double m = 0;
        for (int j = 0; j < N; j++) if (i != j) m = max(m, S[i * N + j]);
        maxRowS += m;
    }
    double slope = 1.0 / max(1.0, Qsum + 0.78 * maxRowS);

    // Exact Hungarian AP duals on (N+1)x(N+1)
    int K = N + 1;
    vector<double> W(K * K, 0.0);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            bool forb = (i == j) || anc[i].test(j) || (lo[i] + 1 > hi[j]) || (hi[i] + 1 < lo[j]);
            W[i * K + j] = forb ? -1e4 : (slope * S[i * N + j] - 0.002 * R[i * N + j]);
        }
        W[i * K + N] = (hi[i] == N - 1) ? 0.0 : -1e4;
        W[N * K + i] = (lo[i] == 0) ? 0.0 : -1e4;
    }
    W[N * K + N] = -1e4;
    vector<double> U, V;
    double apVal = hungarian_duals(W, K, U, V);
    double invB = 1.0 / (double)B;

    // Precompute reduced cost red[i][j] = U[i] + V[j] - W[i][j] >= 0, and top-40 candidate lists per i
    vector<double> red(N * N);
    vector<vector<int>> cand(N);
    for (int i = 0; i < N; i++) {
        vector<pair<double, int>> tmp;
        for (int j = 0; j < N; j++) {
            double r = max(0.0, U[i] + V[j] - W[i * K + j]);
            red[i * N + j] = r;
            if (W[i * K + j] > -1e3) tmp.push_back({r, j});
        }
        int take = min((int)tmp.size(), 40);
        partial_sort(tmp.begin(), tmp.begin() + take, tmp.end());
        cand[i].reserve(take);
        for (int t = 0; t < take; t++) cand[i].push_back(tmp[t].second);
    }

    // Also sort nodes by hi[v] ascending for fast deadline feasibility checking
    vector<int> byHi(N);
    iota(byHi.begin(), byHi.end(), 0);
    sort(byHi.begin(), byHi.end(), [&](int a, int b) { return hi[a] < hi[b]; });
    // Group by deadline bucket: atDue[d] = list of nodes with hi[v] == d
    vector<vector<int>> atDue(N);
    for (int v = 0; v < N; v++) atDue[hi[v]].push_back(v);
    // Group by lo[v]
    vector<vector<int>> byLo(N);
    for (int v = 0; v < N; v++) byLo[lo[v]].push_back(v);

    // Zobrist hash keys
    vector<u64> zkey(N);
    u64 seed = 0x9e3779b97f4a7c15ULL;
    for (int i = 0; i < N; i++) {
        seed ^= seed >> 12; seed ^= seed << 25; seed ^= seed >> 27;
        zkey[i] = seed * 2685821657736338717ULL;
    }

    struct Node {
        Bitset512 rem;
        u64 hash;
        double score; // lower is better (total regret)
        double linkReg;
        double costReg;
        ll cost;
        ll ctx;
        int last;
        int parent; // index in prev layer
    };
    struct Back { int parent; int16_t v; };
    vector<vector<Back>> back(N);

    Bitset512 allMask;
    for (int i = 0; i < N; i++) allMask.set(i);

    vector<Node> cur, nxt;
    // Layer 0: place first node
    {
        // Eligible at k=0: lo[v]==0 and pred[v].empty()
        for (int v = 0; v < N; v++) {
            if (lo[v] > 0 || !pred[v].empty()) continue;
            // Check if any other node has hi[w] == 0
            bool bad = false;
            for (int w : atDue[0]) if (w != v) { bad = true; break; }
            if (bad) continue;
            ll c0 = PIN[v] * L0 + POUT[v] * O[v];
            // Exact Smith inversion cost against all u < v in allMask
            ll invC = 0;
            for (int u = 0; u < v; u++) {
                ll d = O[v] * PIN[u] - O[u] * PIN[v];
                if (d > 0) invC += d;
            }
            double cr = invC * invB;
            double lr = max(0.0, U[N] + V[v] - W[N * K + v]);
            Bitset512 rm = allMask; rm.reset(v);
            cur.push_back({rm, zkey[v], LW * lr + CW * cr, lr, cr, c0, L0 + O[v], v, -1});
        }
        sort(cur.begin(), cur.end(), [](const Node& a, const Node& b) { return a.score < b.score; });
        if ((int)cur.size() > WIDTH) cur.resize(WIDTH);
        back[0].resize(cur.size());
        for (size_t i = 0; i < cur.size(); i++) back[0][i] = {-1, (int16_t)cur[i].last};
    }

    // Hash table for dedup
    const int HSIZE = 1 << 17; // 131072
    vector<int> hgen(HSIZE, 0), hloc(HSIZE, 0);
    int gen = 0;
    struct CandExp {
        double score, lr, cr;
        ll cost, ctx;
        int src, v;
        u64 hash;
    };
    vector<CandExp> pool;
    pool.reserve(WIDTH * 32);

    // Precompute Smith prefix helper for each state in O(N) or O(8 + popcount)
    ll blkO[8], blkP[8];
    int nWords = (N + 63) >> 6;

    for (int k = 1; k < N && !cur.empty(); k++) {
        pool.clear();
        gen++;
        for (int si = 0; si < (int)cur.size(); si++) {
            const Node& st = cur[si];
            // Deadline check: count unplaced with hi == k, k+1, k+2
            int forced = -1, cnt0 = 0;
            for (int w : atDue[k]) if (st.rem.test(w)) { forced = w; cnt0++; }
            if (cnt0 > 1) continue;
            // Also check cnt(hi <= k+1) <= 2, cnt(hi <= k+2) <= 3
            if (k + 1 < N) {
                int cnt1 = cnt0;
                for (int w : atDue[k + 1]) if (st.rem.test(w)) cnt1++;
                if (cnt1 > 2) continue;
                if (k + 2 < N) {
                    int cnt2 = cnt1;
                    for (int w : atDue[k + 2]) if (st.rem.test(w)) cnt2++;
                    if (cnt2 > 3) continue;
                }
            }

            // Precompute word totals of O and PIN in st.rem
            for (int wi = 0; wi < nWords; wi++) {
                u64 bits = st.rem.w[wi];
                ll so = 0, sp = 0;
                while (bits) {
                    int b = __builtin_ctzll(bits);
                    bits &= bits - 1;
                    int idx = (wi << 6) + b;
                    so += O[idx]; sp += PIN[idx];
                }
                blkO[wi] = so; blkP[wi] = sp;
            }
            auto smithInv = [&](int v) -> ll {
                int wc = v >> 6, bc = v & 63;
                ll so = 0, sp = 0;
                for (int wi = 0; wi < wc; wi++) { so += blkO[wi]; sp += blkP[wi]; }
                u64 bits = st.rem.w[wc] & ((1ULL << bc) - 1);
                while (bits) {
                    int b = __builtin_ctzll(bits);
                    bits &= bits - 1;
                    int idx = (wc << 6) + b;
                    so += O[idx]; sp += PIN[idx];
                }
                // Wait: O[v]*PIN[u] - O[u]*PIN[v] >= 0 for all u < v (except neutral class 3 where O=PIN=0 -> term is 0!)
                return O[v] * sp - PIN[v] * so;
            };

            // Build candidate list for this state
            int cands[64]; int nc = 0;
            uint8_t seenC[512] = {};
            auto addCand = [&](int v) {
                if (seenC[v] || !st.rem.test(v)) return;
                if (lo[v] > k || hi[v] < k) return;
                if (predMask[v].intersects(st.rem)) return;
                seenC[v] = 1;
                cands[nc++] = v;
            };
            if (forced >= 0) {
                addCand(forced);
            } else {
                // 1. Top reduced-cost link successors of st.last
                int added = 0;
                for (int v : cand[st.last]) {
                    addCand(v);
                    if (nc >= 18) break;
                }
                // 2. Earliest-Smith-index unplaced eligible nodes (up to 6)
                int smAdded = 0;
                for (int wi = 0; wi < nWords && smAdded < 6; wi++) {
                    u64 bits = st.rem.w[wi];
                    while (bits && smAdded < 6) {
                        int b = __builtin_ctzll(bits);
                        bits &= bits - 1;
                        int v = (wi << 6) + b;
                        if (!seenC[v] && lo[v] <= k && hi[v] >= k && !predMask[v].intersects(st.rem)) {
                            seenC[v] = 1; cands[nc++] = v; smAdded++;
                        }
                    }
                }
                // 3. Earliest-deadline unplaced eligible nodes (up to 4)
                int dlAdded = 0;
                for (int d = k + 1; d < N && dlAdded < 4; d++) {
                    for (int v : atDue[d]) {
                        if (!seenC[v] && st.rem.test(v) && lo[v] <= k && !predMask[v].intersects(st.rem)) {
                            seenC[v] = 1; cands[nc++] = v; dlAdded++;
                            if (dlAdded >= 4) break;
                        }
                    }
                }
                // Fallback if still 0
                if (nc == 0) {
                    for (int wi = 0; wi < nWords && nc < 8; wi++) {
                        u64 bits = st.rem.w[wi];
                        while (bits && nc < 8) {
                            int b = __builtin_ctzll(bits); bits &= bits - 1;
                            addCand((wi << 6) + b);
                        }
                    }
                }
            }

            for (int ci = 0; ci < nc; ci++) {
                int v = cands[ci];
                ll ncost = st.cost + PIN[v] * st.ctx + POUT[v] * O[v];
                if (ncost > B) continue;
                ll invC = smithInv(v);
                double ncr = st.costReg + max(0LL, invC) * invB;
                double nlr = st.linkReg + red[st.last * N + v];
                if (k == N - 1) nlr += max(0.0, U[v] + V[N] - W[v * K + N]);
                double nsc = LW * nlr + CW * ncr;
                u64 nh = st.hash ^ zkey[v];
                int bucket = (int)((nh ^ (u64)v * 0x9e3779b97f4a7c15ULL) & (HSIZE - 1));
                if (hgen[bucket] == gen) {
                    auto& ex = pool[hloc[bucket]];
                    if (ex.hash == nh && ex.v == v) {
                        if (nsc < ex.score) {
                            ex = {nsc, nlr, ncr, ncost, st.ctx + O[v], si, v, nh};
                        }
                        continue;
                    }
                }
                hgen[bucket] = gen;
                hloc[bucket] = (int)pool.size();
                pool.push_back({nsc, nlr, ncr, ncost, st.ctx + O[v], si, v, nh});
            }
        }
        int keep = min((int)pool.size(), WIDTH);
        if (keep < (int)pool.size()) {
            nth_element(pool.begin(), pool.begin() + keep, pool.end(),
                        [](const CandExp& a, const CandExp& b) { return a.score < b.score; });
            pool.resize(keep);
        }
        sort(pool.begin(), pool.end(), [](const CandExp& a, const CandExp& b) { return a.score < b.score; });
        nxt.clear(); nxt.reserve(keep);
        back[k].resize(keep);
        for (int i = 0; i < keep; i++) {
            const auto& e = pool[i];
            Bitset512 rm = cur[e.src].rem;
            rm.reset(e.v);
            nxt.push_back({rm, e.hash, e.score, e.lr, e.cr, e.cost, e.ctx, e.v, e.src});
            back[k][i] = {e.src, (int16_t)e.v};
        }
        cur.swap(nxt);
    }

    auto t1 = chrono::steady_clock::now();
    double sec = chrono::duration<double>(t1 - t0).count();
    if (cur.empty()) {
        printf("FAILED (no complete route) in %.3fs\n", sec);
        return 0;
    }
    // Evaluate all surviving final states with exact true objective!
    double bestPts = -1;
    vector<int> bestOrd;
    double bestG = 0, bestE = 0; ll bestC = 0;
    double U_norm = Qsum + 100.0 * (N - 1);
    for (int idx = 0; idx < (int)cur.size(); idx++) {
        vector<int> ord(N);
        int ci = idx;
        for (int k = N - 1; k >= 0; k--) {
            ord[k] = perm[back[k][ci].v];
            ci = back[k][ci].parent;
        }
        ll ctx = L0, cost = 0; double G = 0, E = 0;
        for (int k = 0; k < N; k++) {
            int a = ord[k];
            cost += P_orig[a] * ctx + POUT_orig[a] * O_orig[a];
            ctx += O_orig[a];
            if (k + 1 < N) { G += S_orig[a * N + ord[k+1]]; E += R_orig[a * N + ord[k+1]]; }
        }
        if (cost <= B) {
            double pts = 100.0 * ((Qsum + G) / U_norm) * exp(-(double)cost / B) * exp(-0.002 * E);
            if (pts > bestPts) { bestPts = pts; bestOrd = ord; bestG = G; bestE = E; bestC = cost; }
        }
    }
    printf("W=%4d CW=%.2f LW=%.2f | pts=%7.4f C/B=%.4f G=%7.1f E=%5.1f | t=%.3fs\n",
           WIDTH, CW, LW, bestPts, (double)bestC / B, bestG, bestE, sec);
    if (!outPath.empty() && !bestOrd.empty()) {
        ofstream out(outPath);
        for (int i = 0; i < N; i++) out << (bestOrd[i] + 1) << (i + 1 < N ? ' ' : '\n');
    }
    return 0;
}
