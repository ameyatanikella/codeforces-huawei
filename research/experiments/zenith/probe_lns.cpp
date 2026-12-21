// Offline falsification test: Can Ruin-and-Recreate (LNS with Regret-2 / Noisy Insertion)
// improve FINISHED summit routes where all local neighborhoods find 0 improvements?
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <numeric>
#include <vector>
using namespace std;
using ll = long long;

struct RNG {
    uint64_t s;
    explicit RNG(uint64_t x = 12345) : s(x) {}
    uint64_t next() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
    int range(int n) { return (int)(((next() >> 32) * (uint64_t)(uint32_t)n) >> 32); }
    double uni() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};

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

struct Eval { ll C; double G, E, F; bool ok; };
Eval evalPerm(const vector<int>& p) {
    vector<int> pos(N, -1);
    for (int i = 0; i < N; i++) {
        int u = p[i];
        if (u < 0 || u >= N || pos[u] != -1 || i < lo[u] || i > hi[u]) return {0,0,0,-1e18,false};
        pos[u] = i;
    }
    for (int u = 0; u < N; u++) for (int v : succ[u]) if (pos[u] >= pos[v]) return {0,0,0,-1e18,false};
    ll ctx = L0, C = 0; double G = 0, E = 0;
    for (int i = 0; i < N; i++) {
        int u = p[i];
        C += PIN[u] * ctx + POUT[u] * O[u];
        ctx += O[u];
        if (i + 1 < N) { G += sv(u, p[i + 1]); E += rv(u, p[i + 1]); }
    }
    if (C > B) return {C, G, E, -1e18, false};
    double F = log(max(1e-12, Qsum + G)) - (double)C * INV_B - 0.002 * E;
    return {C, G, E, F, true};
}

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    ifstream in(argv[1]), out(argv[2]);
    in >> N >> L0 >> B;
    INV_B = 1.0 / (double)B;
    Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N); Qsum = 0;
    for (int i = 0; i < N; i++) { in >> Qv[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Qv[i]; }
    S.resize((size_t)N * N); R.resize((size_t)N * N);
    for (size_t i = 0; i < (size_t)N * N; i++) in >> S[i];
    for (size_t i = 0; i < (size_t)N * N; i++) in >> R[i];
    in >> M;
    succ.assign(N, {}); pred.assign(N, {});
    for (int e = 0; e < M; e++) { int u, v; in >> u >> v; --u; --v; succ[u].push_back(v); pred[v].push_back(u); }
    lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; --lo[i]; --hi[i]; }

    vector<int> bestP(N);
    for (int i = 0; i < N; i++) { out >> bestP[i]; --bestP[i]; }
    Eval bestE = evalPerm(bestP);
    double startF = bestE.F;
    double slope = 1.0 / max(1.0, Qsum + bestE.G);
    auto lk = [&](int a, int b) { return sv(a, b) * slope - 0.002 * rv(a, b); };

    // Precompute transitive ancestors/descendants for fast precedence checks
    vector<int> indeg(N, 0), topo;
    for (int u = 0; u < N; u++) for (int v : succ[u]) indeg[v]++;
    vector<int> st;
    for (int u = 0; u < N; u++) if (!indeg[u]) st.push_back(u);
    while (!st.empty()) { int u = st.back(); st.pop_back(); topo.push_back(u); for (int v : succ[u]) if (--indeg[v] == 0) st.push_back(v); }
    AW = (N + 63) / 64;
    ANC.assign((size_t)N * AW, 0); DESC.assign((size_t)N * AW, 0);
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
    auto isAnc = [&](int a, int b) { return (ANC[(size_t)b * AW + (a >> 6)] >> (a & 63)) & 1ULL; };

    RNG rng(998244353);
    int improvements = 0;
    auto t0 = chrono::steady_clock::now();
    // 400 LNS trials (takes ~0.1-0.25s per case)
    vector<char> removed(N, 0);
    vector<int> back, U, posInBack(N);
    vector<ll> PO(N + 1), PP(N + 1);
    vector<int> sufMinHi(N + 1);

    for (int trial = 0; trial < 400; trial++) {
        if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > 0.35) break;
        const auto& cur = bestP;
        slope = 1.0 / max(1.0, Qsum + bestE.G);
        fill(removed.begin(), removed.end(), 0);
        U.clear();

        int mode = trial % 4;
        int K = min(N - 2, 6 + rng.range(18));
        if (mode == 0) {
            // Contiguous string ruin + a few scattered agents
            int c0 = rng.range(N - K + 1);
            for (int i = c0; i < c0 + K; i++) removed[cur[i]] = 1;
        } else if (mode == 1) {
            // Two disjoint strings (for cross-route swaps/transfers)
            int k1 = K / 2, k2 = K - k1;
            int c1 = rng.range(N - k1 + 1), c2 = rng.range(N - k2 + 1);
            for (int i = c1; i < c1 + k1; i++) removed[cur[i]] = 1;
            for (int i = c2; i < c2 + k2; i++) removed[cur[i]] = 1;
        } else if (mode == 2) {
            // Worst links + their neighbors
            vector<pair<double, int>> bad;
            for (int i = 0; i + 1 < N; i++) bad.push_back({lk(cur[i], cur[i + 1]), i});
            sort(bad.begin(), bad.end());
            int pick = rng.range(min((int)bad.size(), 25));
            int center = bad[pick].second;
            for (int t = 0; t < K; t++) {
                int idx = clamp(center + rng.range(41) - 20, 0, N - 1);
                removed[cur[idx]] = 1;
            }
        } else {
            // Random scattered agents within an overlapping window band
            int seed = cur[rng.range(N)];
            vector<int> cand;
            for (int v = 0; v < N; v++) if (max(lo[v], lo[seed]) <= min(hi[v], hi[seed])) cand.push_back(v);
            for (int t = 0; t < K && !cand.empty(); t++) removed[cand[rng.range((int)cand.size())]] = 1;
        }

        back.clear();
        for (int i = 0; i < N; i++) {
            if (removed[cur[i]]) U.push_back(cur[i]);
            else back.push_back(cur[i]);
        }
        int remK = (int)U.size();
        if (remK < 2) continue;

        // Reinsert agents in U one by one using Regret-2 (with small random noise)
        // Maintain exact feasibility: when inserting into `back` of size L,
        // agents at index >= g shift right by 1, so we need max_{i>=g} (i + 1 - hi[back[i]]) <= 0
        // Wait: actually, after all remK agents are inserted, positions will shift by up to remK!
        // So intermediate window check uses relaxed hi: agent at index i in back of size L can end up at [i, i + (N - L)].
        // Wait: exact feasibility check on final route! During insertion, require:
        // - precedence wrt already-placed agents (exact!)
        // - window feasible wrt current slack: lo[u] <= g + remLeft - 1 and g <= hi[u]
        // - every back[i] for i >= g has i + 1 <= hi[back[i]] (since inserting before it shifts it right by >= 1!)
        bool ok = true;
        double noiseAmp = (trial % 3 == 0) ? 0.0 : (0.0003 * (trial % 3));
        vector<char> usedU(remK, 0);

        for (int step = 0; step < remK; step++) {
            int L = (int)back.size();
            int leftAfter = remK - 1 - step;
            PO[0] = L0; PP[0] = 0;
            for (int i = 0; i < L; i++) {
                posInBack[back[i]] = i;
                PO[i + 1] = PO[i] + O[back[i]];
                PP[i + 1] = PP[i] + PIN[back[i]];
            }
            // Suffix min of (hi[back[i]] - i): inserting at g shifts all i >= g right by 1, so need hi[back[i]] - i >= 1
            sufMinHi[L] = 1e9;
            for (int i = L - 1; i >= 0; i--) sufMinHi[i] = min(sufMinHi[i + 1], hi[back[i]] - i);
            // Prefix max of (lo[back[i]] - i): agents before g won't move past g, wait their final pos is i + (future inserts before i) <= i + leftAfter
            // Check: if we insert at g, can all remaining unplaced agents STILL respect precedence & windows? Heuristic check!

            int bestIdx = -1, bestGap = -1;
            double bestPri = -1e100;

            for (int ui = 0; ui < remK; ui++) if (!usedU[ui]) {
                int u = U[ui];
                // Precedence bounds from already-placed agents in back
                int gLo = max(0, lo[u] - leftAfter), gHi = min(L, hi[u]);
                for (int i = 0; i < L; i++) {
                    if (isAnc(back[i], u)) gLo = max(gLo, i + 1);
                    if (isAnc(u, back[i])) gHi = min(gHi, i);
                }
                // Count how many remaining unplaced U are ancestors / descendants of u
                int unpAnc = 0, unpDesc = 0;
                for (int uj = 0; uj < remK; uj++) if (!usedU[uj] && uj != ui) {
                    if (isAnc(U[uj], u)) unpAnc++;
                    if (isAnc(u, U[uj])) unpDesc++;
                }
                gLo = max(gLo, lo[u] - leftAfter);
                gHi = min(gHi, hi[u] - unpAnc); // wait: unpAnc must go before u, so u's final pos >= g + unpAnc -> g <= hi[u] - unpAnc!
                gLo = max(gLo, lo[u] - (leftAfter - unpDesc)); // unpDesc must go after u, so at most leftAfter-unpDesc go before u!

                double top1 = -1e100, top2 = -1e100;
                int gap1 = -1;
                for (int g = gLo; g <= gHi; g++) {
                    if (sufMinHi[g] < 1) continue; // shifting back[g..L-1] right by 1 violates some hi!
                    int prevA = g ? back[g - 1] : -1;
                    int nextA = g < L ? back[g] : -1;
                    double dLink = lk(prevA, u) + lk(u, nextA) - lk(prevA, nextA);
                    // Incremental cost of inserting u at g: PO[g]*PIN[u] + O[u]*(PP[L]-PP[g])
                    ll addC = PO[g] * PIN[u] + O[u] * (PP[L] - PP[g]);
                    double val = dLink - (double)addC * INV_B + (noiseAmp > 0 ? noiseAmp * (rng.uni() - 0.5) : 0.0);
                    if (val > top1) { top2 = top1; top1 = val; gap1 = g; }
                    else if (val > top2) { top2 = val; }
                }
                if (gap1 < 0) { ok = false; break; }
                // Regret-2 priority (if only 1 gap, HUGE priority!)
                double regret = (top2 < -1e50) ? 1e9 : (top1 - top2);
                if (regret > bestPri) { bestPri = regret; bestIdx = ui; bestGap = gap1; }
            }
            if (!ok || bestIdx < 0) { ok = false; break; }
            usedU[bestIdx] = 1;
            back.insert(back.begin() + bestGap, U[bestIdx]);
        }
        if (!ok) continue;
        Eval e = evalPerm(back);
        if (e.ok && e.F > bestE.F + 1e-12) {
            improvements++;
            bestE = e;
            bestP = back;
        }
    }
    printf("%s impr=%d dF=%+.2fe-4\n", argv[2], improvements, (bestE.F - startF) * 1e4);
}
