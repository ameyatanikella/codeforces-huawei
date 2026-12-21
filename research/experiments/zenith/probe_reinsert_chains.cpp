// Offline falsification test: Exact Bitmask DP Simultaneous Reinsertion of K=5 WHOLE CHAINS
// (totaling 10-30 agents!) across all N positions of a FINISHED summit route.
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
inline bool isAnc(int a, int b) { return (ANC[(size_t)b * AW + (a >> 6)] >> (a & 63)) & 1ULL; }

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

    vector<int> bestP(N);
    for (int i = 0; i < N; i++) { out >> bestP[i]; --bestP[i]; }
    Eval bestE = evalPerm(bestP);
    double startF = bestE.F;

    constexpr int K = 5, MS = 1 << K;
    static double dp[505][MS][K + 1];
    static int16_t parM[505][MS][K + 1];
    static int8_t parL[505][MS][K + 1];
    const double NEG = -1e100;

    RNG rng(777123);
    int impr = 0;
    auto t0 = chrono::steady_clock::now();

    for (int trial = 0; trial < 200; trial++) {
        if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > 0.35) break;
        const auto& cur = bestP;
        double slope = 1.0 / max(1.0, Qsum + bestE.G);
        auto lk = [&](int a, int b) { return (a < 0 || b < 0) ? 0.0 : (sv(a, b) * slope - 0.002 * rv(a, b)); };

        // Segment cur into natural chains by cutting weak edges (bottom ~35%)
        vector<double> ev(N - 1);
        for (int i = 0; i + 1 < N; i++) ev[i] = lk(cur[i], cur[i + 1]);
        vector<double> tmp = ev;
        int qidx = (int)((N - 1) * (0.25 + 0.30 * (trial % 3) / 2.0));
        nth_element(tmp.begin(), tmp.begin() + qidx, tmp.end());
        double thr = tmp[qidx];

        struct Chain { int at, to, len, head, tail, loR, hiR; ll o, p; };
        vector<Chain> allC;
        for (int i = 0; i < N; ) {
            int j = i + 1;
            while (j < N && ev[j - 1] >= thr && j - i < 8) j++;
            Chain ch{i, j, j - i, cur[i], cur[j - 1], 0, N - (j - i), 0, 0};
            for (int k = i; k < j; k++) {
                int u = cur[k];
                ch.o += O[u]; ch.p += PIN[u];
                ch.loR = max(ch.loR, lo[u] - (k - i));
                ch.hiR = min(ch.hiR, hi[u] - (k - i));
            }
            allC.push_back(ch);
            i = j;
        }
        int nC = (int)allC.size();
        if (nC <= K + 2) continue;

        // Pick K distinct chains (either biased toward worst boundary links or spread across route)
        vector<int> pick;
        vector<char> chosen(nC, 0);
        if (trial % 2 == 0) {
            // Bias around weak seams + nearby chains
            int c0 = rng.range(nC);
            for (int t = 0; t < 40 && (int)pick.size() < K; t++) {
                int c = clamp(c0 + rng.range(31) - 15, 0, nC - 1);
                if (!chosen[c]) { chosen[c] = 1; pick.push_back(c); }
            }
        } else {
            // Global across entire route (for long-range Smith/link swaps!)
            while ((int)pick.size() < K) {
                int c = rng.range(nC);
                if (!chosen[c]) { chosen[c] = 1; pick.push_back(c); }
            }
        }
        if ((int)pick.size() < K) continue;

        vector<Chain> U(K);
        vector<char> inU(N, 0);
        for (int a = 0; a < K; a++) {
            U[a] = allC[pick[a]];
            for (int k = U[a].at; k < U[a].to; k++) inU[cur[k]] = 1;
        }
        vector<int> back; back.reserve(N);
        for (int i = 0; i < N; i++) if (!inU[cur[i]]) back.push_back(cur[i]);
        int L = (int)back.size();
        vector<ll> PO(L + 1, L0);
        for (int i = 0; i < L; i++) PO[i + 1] = PO[i] + O[back[i]];

        // Precedence between U chains and backbone
        int uNeed[K] = {};
        int uMinI[K], uMaxI[K];
        for (int a = 0; a < K; a++) {
            uMinI[a] = 0; uMaxI[a] = L;
            for (int b = 0; b < K; b++) if (a != b) {
                bool anc = false;
                for (int ka = U[a].at; ka < U[a].to && !anc; ka++)
                    for (int kb = U[b].at; kb < U[b].to; kb++)
                        if (isAnc(cur[kb], cur[ka])) { anc = true; break; }
                if (anc) uNeed[a] |= 1 << b;
            }
            for (int i = 0; i < L; i++) {
                for (int ka = U[a].at; ka < U[a].to; ka++) {
                    if (isAnc(back[i], cur[ka])) uMinI[a] = max(uMinI[a], i + 1);
                    if (isAnc(cur[ka], back[i])) uMaxI[a] = min(uMaxI[a], i);
                }
            }
        }
        ll maskO[MS] = {}; int maskLen[MS] = {};
        for (int m = 1; m < MS; m++) {
            int b = __builtin_ctz(m);
            maskO[m] = maskO[m ^ (1 << b)] + U[b].o;
            maskLen[m] = maskLen[m ^ (1 << b)] + U[b].len;
        }

        // Exact DP over i = 0..L (backbone index) and m = 0..MS-1 (mask of placed chains)!
        // Total slot t = i + maskLen[m]! (Super clean: order by increasing i + popcount(m) -> i then m!)
        for (int i = 0; i <= L; i++) for (int m = 0; m < MS; m++) for (int l = 0; l <= K; l++) dp[i][m][l] = NEG;
        dp[0][0][K] = 0.0;
        double cw = INV_B;

        for (int i = 0; i <= L; i++) {
            for (int m = 0; m < MS; m++) {
                int t = i + maskLen[m];
                ll ctx = PO[i] + maskO[m];
                bool any = false;
                for (int l = 0; l <= K; l++) if (dp[i][m][l] > -1e90) { any = true; break; }
                if (!any) continue;

                // Option 1: advance backbone[i]
                if (i < L) {
                    int v = back[i];
                    if (t >= lo[v] && t <= hi[v]) {
                        bool pok = true;
                        for (int a = 0; a < K; a++) if (!((m >> a) & 1) && uMaxI[a] <= i) { pok = false; break; }
                        if (pok) {
                            double costTerm = cw * (double)(ctx * PIN[v]);
                            double bv = NEG; int bl = -1;
                            for (int l = 0; l <= K; l++) {
                                double val = dp[i][m][l];
                                if (val < -1e90) continue;
                                int prevA = (t == 0) ? -1 : (l == K ? back[i - 1] : U[l].tail);
                                double nv = val + lk(prevA, v) - costTerm;
                                if (nv > bv) { bv = nv; bl = l; }
                            }
                            if (bl >= 0 && bv > dp[i + 1][m][K]) {
                                dp[i + 1][m][K] = bv; parM[i + 1][m][K] = m; parL[i + 1][m][K] = (int8_t)bl;
                            }
                        }
                    }
                }
                // Option 2: place chain U[a] at slot t!
                for (int a = 0; a < K; a++) if (!((m >> a) & 1)) {
                    if ((uNeed[a] & ~m) != 0) continue;
                    if (i < uMinI[a] || i > uMaxI[a]) continue;
                    if (t < U[a].loR || t > U[a].hiR) continue;
                    // Extra cost of placing U[a] at context ctx (internal cost is constant across all placements!)
                    double costTerm = cw * (double)(ctx * U[a].p);
                    int nm = m | (1 << a);
                    double bv = NEG; int bl = -1;
                    for (int l = 0; l <= K; l++) {
                        double val = dp[i][m][l];
                        if (val < -1e90) continue;
                        int prevA = (t == 0) ? -1 : (l == K ? back[i - 1] : U[l].tail);
                        double nv = val + lk(prevA, U[a].head) - costTerm;
                        if (nv > bv) { bv = nv; bl = l; }
                    }
                    if (bl >= 0 && bv > dp[i][nm][a]) {
                        dp[i][nm][a] = bv; parM[i][nm][a] = m; parL[i][nm][a] = (int8_t)bl;
                    }
                }
            }
        }
        double bv = NEG; int bl = -1;
        for (int l = 0; l <= K; l++) if (dp[L][MS - 1][l] > bv) { bv = dp[L][MS - 1][l]; bl = l; }
        if (bl < 0) continue;
        // Reconstruct permutation
        vector<int> ord; ord.reserve(N);
        int ci = L, cm = MS - 1, cl = bl;
        vector<int> chunks; // >=0: chain index, <0: -(back index + 1)
        while (ci > 0 || cm > 0) {
            int pm = parM[ci][cm][cl], pl = parL[ci][cm][cl];
            if (cl == K) { chunks.push_back(-(ci)); ci--; }
            else { chunks.push_back(cl); }
            cm = pm; cl = pl;
        }
        reverse(chunks.begin(), chunks.end());
        for (int ch : chunks) {
            if (ch < 0) ord.push_back(back[-ch - 1]);
            else for (int k = U[ch].at; k < U[ch].to; k++) ord.push_back(cur[k]);
        }
        if ((int)ord.size() != N) continue;
        Eval e = evalPerm(ord);
        if (e.ok && e.F > bestE.F + 1e-12) {
            impr++; bestE = e; bestP = std::move(ord);
        }
    }
    printf("%s impr=%d dF=%+.2fe-4\n", argv[2], impr, (bestE.F - startF) * 1e4);
}
