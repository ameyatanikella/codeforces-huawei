#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
using ll = long long;

int N;
ll L0, B;
double Qsum, INV_B;
vector<double> Qv;
vector<ll> O, PIN, POUT;
vector<double> Sv, Rv;
vector<vector<int>> succ, pred;
vector<int> lo, hi;

inline double sv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : Sv[(size_t)a * N + b]; }
inline double rv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : Rv[(size_t)a * N + b]; }

void readInstance(const string& path) {
    ifstream in(path);
    if (!in) { cerr << "cannot open " << path << "\n"; exit(1); }
    in >> N >> L0 >> B;
    Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N);
    Qsum = 0;
    for (int i = 0; i < N; ++i) { in >> Qv[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Qv[i]; }
    Sv.resize((size_t)N * N);
    Rv.resize((size_t)N * N);
    for (size_t i = 0; i < (size_t)N * N; ++i) in >> Sv[i];
    for (size_t i = 0; i < (size_t)N * N; ++i) in >> Rv[i];
    int M; in >> M;
    succ.assign(N, {}); pred.assign(N, {});
    for (int i = 0; i < M; ++i) {
        int u, v; in >> u >> v; --u; --v;
        succ[u].push_back(v); pred[v].push_back(u);
    }
    lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; ++i) { in >> lo[i] >> hi[i]; --lo[i]; --hi[i]; }
    INV_B = 1.0 / double(B);
}

bool evalOrder(const vector<int>& p, ll& outCost, double& outG, double& outE, double& outF) {
    if ((int)p.size() != N) return false;
    vector<int> pos(N, -1);
    for (int k = 0; k < N; ++k) {
        int v = p[k];
        if (v < 0 || v >= N || pos[v] != -1 || k < lo[v] || k > hi[v]) return false;
        pos[v] = k;
    }
    for (int u = 0; u < N; ++u)
        for (int v : succ[u])
            if (pos[u] >= pos[v]) return false;
    ll ctx = L0, cost = 0;
    double G = 0, E = 0;
    for (int k = 0; k < N; ++k) {
        int a = p[k];
        cost += PIN[a] * ctx + POUT[a] * O[a];
        ctx += O[a];
        if (k + 1 < N) {
            G += sv(a, p[k + 1]);
            E += rv(a, p[k + 1]);
        }
    }
    outCost = cost; outG = G; outE = E;
    outF = log(max(1e-18, Qsum + G)) - double(cost) * INV_B - 0.002 * E;
    return cost <= B;
}

// Global Corridor Exact/Beam DP around current route `cur` with half-width R (up to R=15 -> maxC <= 30)
// Every agent v at pos[v] gets corridor window [max(lo[v], pos[v]-R), min(hi[v], pos[v]+R)].
// Uses beam pruning to `beamW` states per layer when layer exceeds beamW (100% exact when <= beamW!).
vector<int> corridorDP(const vector<int>& cur, double slope, double price, int R, int beamW, double deadlineSec,
                       chrono::steady_clock::time_point tStart) {
    vector<int> pos(N);
    for (int k = 0; k < N; ++k) pos[cur[k]] = k;
    vector<int> clo(N), chi(N);
    for (int v = 0; v < N; ++v) {
        clo[v] = max(lo[v], pos[v] - R);
        chi[v] = min(hi[v], pos[v] + R);
    }
    // Propagate precedence tightening inside corridor (guaranteed feasible because cur is feasible!)
    for (int k = 0; k < N; ++k) {
        int u = cur[k];
        for (int v : succ[u]) clo[v] = max(clo[v], clo[u] + 1);
    }
    for (int k = N - 1; k >= 0; --k) {
        int v = cur[k];
        for (int u : pred[v]) chi[u] = min(chi[u], chi[v] - 1);
    }

    // Active set C[k]: agents with clo[v] < k && chi[v] >= k. Size <= 2*R <= 30 (fits in uint32_t!).
    vector<vector<int>> C(N + 1);
    vector<ll> forcedO(N + 1, L0);
    int maxC = 0;
    for (int k = 0; k <= N; ++k) {
        for (int v = 0; v < N; ++v) {
            if (chi[v] < k) forcedO[k] += O[v];
            else if (clo[v] < k && chi[v] >= k) C[k].push_back(v);
        }
        maxC = max(maxC, (int)C[k].size());
    }
    if (maxC > 31) return {};

    vector<vector<int>> bitOf(N + 1, vector<int>(N, -1));
    for (int k = 0; k <= N; ++k)
        for (int b = 0; b < (int)C[k].size(); ++b)
            bitOf[k][C[k][b]] = b;

    // Precompute reference prefix score for lookahead/baseline comparison
    struct St {
        uint32_t mask;
        int16_t last;
        double val;
        int parent;
    };
    vector<vector<St>> lay(N + 1);
    lay[0].push_back({0u, -1, 0.0, -1});

    constexpr int HBITS = 17;
    constexpr int HSIZE = 1 << HBITS;
    vector<uint64_t> hkey(HSIZE, ~0ULL);
    vector<int> hval(HSIZE, -1), touched;
    touched.reserve(32768);

    // Precompute Smith-order suffix potential heuristic h(mask) for beam pruning?
    // Even simpler: compare val against reference value of the SAME set of placed agents!
    // Wait: two states at layer k have DIFFERENT remaining sets of agents!
    // CRITICAL BEAM INSIGHT: An agent with LOW O[v] or HIGH PIN[v] placed early has LOWER cost so far,
    // while an agent with HIGH potential edge weight placed early has HIGHER G so far!
    // Subtracting a per-agent baseline potential `pot[v]` makes states with DIFFERENT placed sets comparable!
    vector<double> pot(N, 0.0);
    // Expected contribution of agent v in the reference route cur:
    {
        ll ctx = L0;
        for (int k = 0; k < N; ++k) {
            int v = cur[k];
            double lk = k ? (slope * sv(cur[k - 1], v) - 0.002 * rv(cur[k - 1], v)) : 0.0;
            double cTerm = price * double(ctx * PIN[v] + O[v] * POUT[v]) * INV_B;
            pot[v] = lk - cTerm;
            ctx += O[v];
        }
    }
    // Note: if we add -pot[v] to each transition placing v, the total sum of -pot[v] over all N agents
    // is an EXACT CONSTANT! So exact DP optimal path is 100% UNCHANGED, while beam pruning compares
    // every state's SURPLUS over the reference route for the EXACT subset of agents it has placed!!
    // GENIUS!!

    auto elapsed = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - tStart).count(); };

    for (int k = 0; k < N; ++k) {
        if ((k & 7) == 0 && elapsed() > deadlineSec) return {};
        uint32_t mustBitMask = 0;
        int mustFresh = -1;
        vector<int> elig;
        for (int v = 0; v < N; ++v) {
            if (clo[v] <= k && chi[v] >= k) {
                elig.push_back(v);
                if (chi[v] == k) {
                    if (bitOf[k][v] >= 0) mustBitMask |= 1u << bitOf[k][v];
                    else mustFresh = v;
                }
            }
        }
        int szK = (int)C[k].size();
        int nextBit[32];
        for (int b = 0; b < szK; ++b) nextBit[b] = bitOf[k + 1][C[k][b]];

        struct EI { int v, ob, nb; uint32_t preq; };
        vector<EI> einf;
        einf.reserve(elig.size());
        for (int v : elig) {
            bool blk = false;
            uint32_t preq = 0;
            for (int u : pred[v]) {
                if (chi[u] < k) continue;
                int bu = bitOf[k][u];
                if (bu >= 0) preq |= 1u << bu;
                else { blk = true; break; }
            }
            if (!blk) einf.push_back({v, bitOf[k][v], bitOf[k + 1][v], preq});
        }

        auto& curL = lay[k];
        auto& nxtL = lay[k + 1];
        for (int p : touched) { hkey[p] = ~0ULL; hval[p] = -1; }
        touched.clear();

        for (int si = 0; si < (int)curL.size(); ++si) {
            const St& st = curL[si];
            uint32_t missM = mustBitMask & ~st.mask;
            int nMiss = __builtin_popcount(missM) + (mustFresh >= 0 ? 1 : 0);
            if (nMiss > 1) continue;
            ll ctx = forcedO[k];
            uint32_t mm = st.mask, proj = 0;
            while (mm) {
                int b = __builtin_ctz(mm);
                mm &= mm - 1;
                ctx += O[C[k][b]];
                int nb = nextBit[b];
                if (nb >= 0) proj |= 1u << nb;
            }
            for (const auto& ei : einf) {
                int v = ei.v;
                if (ei.ob >= 0 && ((st.mask >> ei.ob) & 1u)) continue;
                if (nMiss == 1) {
                    if (mustFresh >= 0) { if (v != mustFresh) continue; }
                    else if (ei.ob < 0 || !((missM >> ei.ob) & 1u)) continue;
                }
                if ((ei.preq & ~st.mask) != 0) continue;
                uint32_t nm = proj | (ei.nb >= 0 ? (1u << ei.nb) : 0u);
                double lk = st.last >= 0 ? (slope * sv(st.last, v) - 0.002 * rv(st.last, v)) : 0.0;
                double nv = st.val + lk - price * double(ctx * PIN[v] + O[v] * POUT[v]) * INV_B - pot[v];
                uint64_t key = ((uint64_t)nm << 10) | (uint64_t)(v + 1);
                int h = int((key * 0x9e3779b97f4a7c15ULL) >> (64 - HBITS));
                while (hkey[h] != ~0ULL && hkey[h] != key) h = (h + 1) & (HSIZE - 1);
                if (hkey[h] == ~0ULL) {
                    hkey[h] = key;
                    hval[h] = (int)nxtL.size();
                    touched.push_back(h);
                    nxtL.push_back({nm, (int16_t)v, nv, si});
                    if ((int)nxtL.size() >= (HSIZE >> 1)) break; // safety cap
                } else {
                    int ix = hval[h];
                    if (nv > nxtL[ix].val) { nxtL[ix].val = nv; nxtL[ix].parent = si; }
                }
            }
            if ((int)nxtL.size() >= (HSIZE >> 1)) break;
        }
        if (nxtL.empty()) return {};
        if ((int)nxtL.size() > beamW) {
            nth_element(nxtL.begin(), nxtL.begin() + beamW, nxtL.end(),
                        [](const St& a, const St& b) { return a.val > b.val; });
            nxtL.resize(beamW);
        }
    }
    auto& fin = lay[N];
    if (fin.empty()) return {};
    int bi = 0;
    for (int i = 1; i < (int)fin.size(); ++i) if (fin[i].val > fin[bi].val) bi = i;
    vector<int> ord(N);
    int ci = bi;
    for (int k = N; k >= 1; --k) { ord[k - 1] = lay[k][ci].last; ci = lay[k][ci].parent; }
    return ord;
}

int main(int argc, char** argv) {
    if (argc < 3) { cerr << "usage: probe_corridor IN OUT [R] [beamW] [iters]\n"; return 1; }
    readInstance(argv[1]);
    vector<int> p(N);
    {
        ifstream in(argv[2]);
        for (int i = 0; i < N; ++i) { in >> p[i]; --p[i]; }
    }
    int R = argc > 3 ? atoi(argv[3]) : 7;
    int beamW = argc > 4 ? atoi(argv[4]) : 2500;
    int maxIt = argc > 5 ? atoi(argv[5]) : 4;

    ll cost; double G, E, F0;
    if (!evalOrder(p, cost, G, E, F0)) { cerr << "Invalid initial route\n"; return 1; }
    double F = F0;
    auto t0 = chrono::steady_clock::now();
    int hits = 0;
    for (int it = 0; it < maxIt; ++it) {
        double slope = 1.0 / max(1.0, Qsum + G);
        double price = 1.0;
        bool improved = false;
        for (int tr = 0; tr < 3; ++tr) {
            auto cand = corridorDP(p, slope, price, R, beamW, 0.8, t0);
            if (cand.empty()) break;
            ll nc; double ng, ne, nf;
            bool ok = evalOrder(cand, nc, ng, ne, nf);
            if (ok && nf > F + 1e-12) {
                p = std::move(cand);
                cost = nc; G = ng; E = ne; F = nf;
                ++hits; improved = true;
                break;
            }
            if (!ok && nc > B) price *= 1.35;
            else break;
        }
        if (!improved) break;
    }
    double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    double U = Qsum + 100.0 * (N - 1);
    double dPts = 100.0 * (exp(F) - exp(F0)) / U;
    printf("dF=%+.6e dPts=%+.5f hits=%d sec=%.3f\n", F - F0, dPts, hits, sec);
    return 0;
}
