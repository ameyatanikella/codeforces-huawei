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

struct RNG {
    uint64_t s;
    explicit RNG(uint64_t seed = 1) : s(seed ? seed : 1) {}
    inline uint64_t next() {
        uint64_t x = s;
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        return s = x;
    }
    inline int range(int n) { return int(((__uint128_t)next() * n) >> 64); }
    inline double uni() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};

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

// Compute simple dual prices (res, bid) on original graph at invQG
vector<double> resP, bidP;
void computeDuals(double invQG) {
    resP.assign(N, 0.0);
    bidP.assign(N, 0.0);
    vector<double> w((size_t)N * N, -1e9);
    for (int u = 0; u < N; ++u)
        for (int v = 0; v < N; ++v)
            if (u != v) w[(size_t)u * N + v] = sv(u, v) * invQG - 0.002 * rv(u, v);
    for (int pass = 0; pass < 6; ++pass) {
        for (int i = 0; i < N; ++i) {
            double best = -1e6, second = -1e6;
            for (int j = 0; j < N; ++j) {
                double q = (pass & 1) ? (w[(size_t)j * N + i] - resP[j]) : (w[(size_t)i * N + j] - bidP[j]);
                if (q > best) { second = best; best = q; }
                else if (q > second) second = q;
            }
            if (second < -10) second = best < -10 ? 0.0 : best;
            double& x = (pass & 1) ? bidP[i] : resP[i];
            x = 0.55 * x + 0.45 * (0.55 * second + 0.45 * best);
        }
    }
}

struct SuperNode {
    int at, to, len, first, last;
    int early, late;
    ll o, p;
};

// Optimize a contracted instance of M super-nodes via hot-to-cold SA with soft windows
bool coarsePass(vector<int>& bestP, double& bestF, ll& bestCost, double& bestG, double& bestE,
                int targetM, double durSec, RNG& rng, double noiseLvl, double heatMult) {
    if (N <= 20) return false;
    double invQG = 1.0 / max(1.0, Qsum + bestG);
    double unit = 0.001 + 38.0 * min(0.01, invQG);

    // Score each junction i-1 -> i in bestP: lower score = weaker junction = better place to break!
    vector<pair<double, int>> juncs;
    juncs.reserve(N - 1);
    for (int i = 1; i < N; ++i) {
        int a = bestP[i - 1], b = bestP[i];
        double ev = sv(a, b) * invQG - 0.002 * rv(a, b);
        double surp = (ev - (resP[a] + bidP[b])) / unit;
        // Also favor breaking where Smith order is inverted!
        double smithInv = double(O[a] * PIN[b] - PIN[a] * O[b]) * INV_B / unit;
        double score = surp - 0.35 * smithInv + noiseLvl * (rng.uni() - 0.5);
        juncs.push_back({score, i});
    }
    int nBreaks = min(N - 1, max(10, targetM - 1));
    nth_element(juncs.begin(), juncs.begin() + nBreaks, juncs.end());
    vector<char> isBreak(N, 0);
    for (int k = 0; k < nBreaks; ++k) isBreak[juncs[k].second] = 1;

    vector<SuperNode> nodes;
    vector<int> own(N, -1);
    for (int i = 0; i < N; ) {
        int j = i + 1;
        while (j < N && !isBreak[j]) ++j;
        SuperNode sn;
        sn.at = i; sn.to = j; sn.len = j - i;
        sn.first = bestP[i]; sn.last = bestP[j - 1];
        sn.early = 0; sn.late = N;
        sn.o = 0; sn.p = 0;
        int id = (int)nodes.size();
        for (int k = i; k < j; ++k) {
            int v = bestP[k];
            own[v] = id;
            sn.early = max(sn.early, lo[v] - (k - i));
            sn.late = min(sn.late, hi[v] - (k - i));
            sn.o += O[v];
            sn.p += PIN[v];
        }
        nodes.push_back(sn);
        i = j;
    }
    const int M = (int)nodes.size();
    if (M < 8) return false;

    // Precedence DAG on super-nodes (bitsets or adjacency lists)
    vector<vector<int>> cSucc(M), cPred(M);
    vector<uint8_t> hasEdge((size_t)M * M, 0);
    for (int u = 0; u < N; ++u) {
        int su = own[u];
        for (int v : succ[u]) {
            int sv_ = own[v];
            if (su != sv_ && !hasEdge[(size_t)su * M + sv_]) {
                hasEdge[(size_t)su * M + sv_] = 1;
                cSucc[su].push_back(sv_);
                cPred[sv_].push_back(su);
            }
        }
    }
    // Transitive closure on super-nodes? Not needed for O(deg) precedence check, fast enough!
    // Precompute junction gain/risk matrix on super-nodes
    vector<double> cG((size_t)(M + 1) * (M + 1), 0.0);
    vector<double> cE((size_t)(M + 1) * (M + 1), 0.0);
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < M; ++j) {
            if (i == j) continue;
            cG[(size_t)i * (M + 1) + j] = sv(nodes[i].last, nodes[j].first);
            cE[(size_t)i * (M + 1) + j] = rv(nodes[i].last, nodes[j].first);
        }
    }
    auto gW = [&](int u, int v) -> double { return cG[(size_t)u * (M + 1) + v]; };
    auto eW = [&](int u, int v) -> double { return cE[(size_t)u * (M + 1) + v]; };

    // Build top-K candidate list per super-node (edge surplus - approximate Smith cost)
    const int K = min(24, M - 1);
    vector<vector<int>> pref(M);
    for (int u = 0; u < M; ++u) {
        vector<pair<double, int>> cands;
        cands.reserve(M);
        for (int v = 0; v < M; ++v) {
            if (u == v || hasEdge[(size_t)v * M + u]) continue;
            // Check window compatibility: u right before v means pos(v) = pos(u) + len(u)
            if (nodes[u].early + nodes[u].len > nodes[v].late || nodes[u].late + nodes[u].len < nodes[v].early) continue;
            double sc = gW(u, v) * invQG - 0.002 * eW(u, v) - 0.55 * bidP[nodes[v].first];
            cands.push_back({sc, v});
        }
        int take = min(K, (int)cands.size());
        if (take > 0) {
            partial_sort(cands.begin(), cands.begin() + take, cands.end(),
                         [](auto& a, auto& b) { return a.first > b.first; });
            pref[u].resize(take);
            for (int k = 0; k < take; ++k) pref[u][k] = cands[k].second;
        }
    }

    // Internal constants (sum of internal gains, risks, costs)
    double curG = bestG, curE = bestE;
    ll curCost = bestCost;
    vector<int> ord(M), pos(M);
    iota(ord.begin(), ord.end(), 0);
    iota(pos.begin(), pos.end(), 0);

    // Prefix sums: PL[k], PO[k], PP[k]
    vector<int> PL(M + 1, 0);
    vector<ll> PO(M + 1, 0), PP(M + 1, 0);
    auto rebuildPref = [&]() {
        PL[0] = 0; PO[0] = 0; PP[0] = 0;
        for (int k = 0; k < M; ++k) {
            int u = ord[k];
            PL[k + 1] = PL[k] + nodes[u].len;
            PO[k + 1] = PO[k] + nodes[u].o;
            PP[k + 1] = PP[k] + nodes[u].p;
        }
    };
    rebuildPref();

    auto winViolAt = [&](int u, int slotPos) -> int {
        if (slotPos < nodes[u].early) return nodes[u].early - slotPos;
        if (slotPos > nodes[u].late) return slotPos - nodes[u].late;
        return 0;
    };
    int curViol = 0;
    for (int k = 0; k < M; ++k) curViol += winViolAt(ord[k], PL[k]);

    double baseF = bestF;
    vector<int> bestOrd = ord;
    bool improved = false;

    auto t0 = chrono::steady_clock::now();
    auto elapsed = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };

    // Temperature schedule: heat UP, then cool down cleanly!
    double T0 = unit * 0.65 * heatMult;
    double Tend = unit * 0.012;
    double invT = 1.0 / T0;
    double pressure = unit * 0.015;
    double price = 1.0;

    // Precedence check for block move [a,b) <-> [b,c) (0 <= a < b < c <= M)
    auto precBlockOK = [&](int a, int b, int c) -> bool {
        if (b - a <= c - b) {
            for (int k = a; k < b; ++k) {
                for (int v : cSucc[ord[k]]) {
                    int pv = pos[v];
                    if (pv >= b && pv < c) return false;
                }
            }
        } else {
            for (int k = b; k < c; ++k) {
                for (int u : cPred[ord[k]]) {
                    int pu = pos[u];
                    if (pu >= a && pu < b) return false;
                }
            }
        }
        return true;
    };

    // Precedence check for non-adjacent swap of two blocks [a,b) and [c,d) where a < b < c < d
    auto precBraidOK = [&](int a, int b, int c, int d) -> bool {
        // [a,b) moves after [b,c) and after [c,d); [c,d) moves before [b,c) and before [a,b)
        for (int k = a; k < b; ++k) {
            for (int v : cSucc[ord[k]]) {
                int pv = pos[v];
                if (pv >= b && pv < d) return false;
            }
        }
        for (int k = c; k < d; ++k) {
            for (int u : cPred[ord[k]]) {
                int pu = pos[u];
                if (pu >= a && pu < c) return false;
            }
        }
        return true;
    };

    vector<int> tmpOrd(M);
    long long iters = 0;
    for (;; ++iters) {
        if ((iters & 511) == 0) {
            double e = elapsed();
            if (e >= durSec) break;
            double frac = e / durSec;
            double T = T0 * pow(Tend / T0, frac);
            invT = 1.0 / T;
            // Ramp window pressure strongly toward the end
            if (frac < 0.88) {
                double u = frac / 0.88;
                pressure = unit * 0.012 * pow(180.0, u * u);
            } else {
                pressure = unit * 20.0; // hard feasibility enforcement at end
            }
            price = (curCost > B) ? 1.8 : 1.0;
        }

        // Move type: 80% candidate-guided block relocation, 20% 2-block swap (braid)
        uint64_t r = rng.next();
        int mtype = ((r & 15) < 3) ? 1 : 0;
        int a, b, c, d;
        double dG, dE;
        ll dC;

        if (mtype == 0) {
            // Propose block move [a,b) <-> [b,c)
            if ((r >> 4) & 3) {
                int u = rng.range(M);
                if (pref[u].empty()) continue;
                int v = pref[u][rng.range((int)pref[u].size())];
                int pu = pos[u], pv = pos[v];
                if (pv == pu || pv == pu + 1) continue;
                int len = 1 + ((r >> 10) & 3 ? 0 : rng.range(min(4, M / 8)));
                bool moveV = ((r >> 12) & 1);
                if (pu < pv) {
                    if (moveV) {
                        a = pu + 1; b = pv; c = min(M, pv + len);
                    } else {
                        a = max(0, pu + 1 - len); b = pu + 1; c = pv;
                    }
                } else {
                    if (moveV) {
                        a = pv; b = min(pu, pv + len); c = pu + 1;
                    } else {
                        a = pv; b = max(pv + 1, pu + 1 - len); c = pu + 1;
                    }
                }
            } else {
                // Random block move
                int len = 1 + rng.range(min(6, M / 6));
                int s0 = rng.range(M - len + 1);
                int dst = rng.range(M - len + 1);
                if (dst == s0) continue;
                if (dst > s0) { a = s0; b = s0 + len; c = dst + len; }
                else { a = dst; b = s0; c = s0 + len; }
            }
            if (!(0 <= a && a < b && b < c && c <= M)) continue;
            // Edge delta for [a,b)[b,c) -> [b,c)[a,b)
            int pre = a ? ord[a - 1] : M;
            int A = ord[a], Bm1 = ord[b - 1], B0 = ord[b], Cm1 = ord[c - 1];
            int nxt = (c < M) ? ord[c] : M;
            dG = gW(pre, B0) + gW(Cm1, A) + gW(Bm1, nxt) - gW(pre, A) - gW(Bm1, B0) - gW(Cm1, nxt);
            dE = eW(pre, B0) + eW(Cm1, A) + eW(Bm1, nxt) - eW(pre, A) - eW(Bm1, B0) - eW(Cm1, nxt);
            dC = (PO[c] - PO[b]) * (PP[b] - PP[a]) - (PP[c] - PP[b]) * (PO[b] - PO[a]);

            double dF = log(max(1e-18, Qsum + curG + dG)) - log(max(1e-18, Qsum + curG))
                      - price * double(dC) * INV_B - 0.002 * dE;
            if (curCost + dC > B && dC > 0 && curCost <= B) dF -= 0.5 * double(curCost + dC - B) * INV_B;

            // Fast screen before window viol + prec
            double coin = -log(max(1e-12, rng.uni())) / invT;
            // Compute exact window viol delta on [a, c)
            int dViol = 0;
            int shift1 = PL[c] - PL[b]; // [a,b) shifts right by shift1
            int shift2 = PL[b] - PL[a]; // [b,c) shifts left by shift2
            for (int k = a; k < b; ++k) {
                int u = ord[k];
                dViol += winViolAt(u, PL[k] + shift1) - winViolAt(u, PL[k]);
            }
            for (int k = b; k < c; ++k) {
                int u = ord[k];
                dViol += winViolAt(u, PL[k] - shift2) - winViolAt(u, PL[k]);
            }
            if (dF - pressure * dViol + coin <= 0.0) continue;
            if (!precBlockOK(a, b, c)) continue;

            // Apply block move
            rotate(ord.begin() + a, ord.begin() + b, ord.begin() + c);
            for (int k = a; k < c; ++k) {
                int u = ord[k];
                pos[u] = k;
                PL[k + 1] = PL[k] + nodes[u].len;
                PO[k + 1] = PO[k] + nodes[u].o;
                PP[k + 1] = PP[k] + nodes[u].p;
            }
            curG += dG; curE += dE; curCost += dC; curViol += dViol;
        } else {
            // 2-block swap [a,b) <-> [c,d) where a < b < c < d
            int u = rng.range(M);
            int v = (!pref[u].empty() && ((r >> 8) & 1)) ? pref[u][rng.range((int)pref[u].size())] : rng.range(M);
            int p1 = pos[u], p2 = pos[v];
            if (p1 > p2) swap(p1, p2);
            if (p2 - p1 < 2) continue;
            int l1 = 1 + rng.range(min(3, p2 - p1 - 1));
            int l2 = 1 + rng.range(min(3, M - p2));
            a = p1; b = p1 + l1; c = p2; d = p2 + l2;
            if (!(0 <= a && a < b && b < c && c < d && d <= M)) continue;

            int preA = a ? ord[a - 1] : M;
            int A = ord[a], Bm1 = ord[b - 1], B0 = ord[b], Cm1 = ord[c - 1];
            int C0 = ord[c], Dm1 = ord[d - 1];
            int nxtD = (d < M) ? ord[d] : M;
            dG = gW(preA, C0) + gW(Dm1, B0) + gW(Cm1, A) + gW(Bm1, nxtD)
               - gW(preA, A) - gW(Bm1, B0) - gW(Cm1, C0) - gW(Dm1, nxtD);
            dE = eW(preA, C0) + eW(Dm1, B0) + eW(Cm1, A) + eW(Bm1, nxtD)
               - eW(preA, A) - eW(Bm1, B0) - eW(Cm1, C0) - eW(Dm1, nxtD);
            ll o1 = PO[b] - PO[a], p1_ = PP[b] - PP[a];
            ll om = PO[c] - PO[b], pm = PP[c] - PP[b];
            ll o2 = PO[d] - PO[c], p2_ = PP[d] - PP[c];
            // Original cross cost among (1, m, 2): o1*(pm+p2) + om*p2
            // New cross cost among (2, m, 1): o2*(pm+p1) + om*p1
            dC = (o2 * (pm + p1_) + om * p1_) - (o1 * (pm + p2_) + om * p2_);

            double dF = log(max(1e-18, Qsum + curG + dG)) - log(max(1e-18, Qsum + curG))
                      - price * double(dC) * INV_B - 0.002 * dE;
            if (curCost + dC > B && dC > 0 && curCost <= B) dF -= 0.5 * double(curCost + dC - B) * INV_B;

            double coin = -log(max(1e-12, rng.uni())) / invT;
            int len1 = PL[b] - PL[a], lenM = PL[c] - PL[b], len2 = PL[d] - PL[c];
            int dViol = 0;
            for (int k = a; k < b; ++k) dViol += winViolAt(ord[k], PL[k] + lenM + len2) - winViolAt(ord[k], PL[k]);
            for (int k = b; k < c; ++k) dViol += winViolAt(ord[k], PL[k] + len2 - len1) - winViolAt(ord[k], PL[k]);
            for (int k = c; k < d; ++k) dViol += winViolAt(ord[k], PL[k] - len1 - lenM) - winViolAt(ord[k], PL[k]);
            if (dF - pressure * dViol + coin <= 0.0) continue;
            if (!precBraidOK(a, b, c, d)) continue;

            // Apply 2-block swap
            int idx = a;
            for (int k = c; k < d; ++k) tmpOrd[idx++] = ord[k];
            for (int k = b; k < c; ++k) tmpOrd[idx++] = ord[k];
            for (int k = a; k < b; ++k) tmpOrd[idx++] = ord[k];
            for (int k = a; k < d; ++k) {
                int u = ord[k] = tmpOrd[k];
                pos[u] = k;
                PL[k + 1] = PL[k] + nodes[u].len;
                PO[k + 1] = PO[k] + nodes[u].o;
                PP[k + 1] = PP[k] + nodes[u].p;
            }
            curG += dG; curE += dE; curCost += dC; curViol += dViol;
        }

        if (curViol == 0 && curCost <= B) {
            double f = log(max(1e-18, Qsum + curG)) - double(curCost) * INV_B - 0.002 * curE;
            if (f > baseF + 1e-12) {
                baseF = f;
                bestOrd = ord;
                improved = true;
            }
        }
    }

    if (improved) {
        vector<int> cand;
        cand.reserve(N);
        for (int id : bestOrd)
            for (int k = nodes[id].at; k < nodes[id].to; ++k)
                cand.push_back(bestP[k]);
        ll nc; double ng, ne, nf;
        if (evalOrder(cand, nc, ng, ne, nf) && nf > bestF + 1e-12) {
            bestP = std::move(cand);
            bestF = nf; bestCost = nc; bestG = ng; bestE = ne;
            return true;
        }
    }
    return false;
}

int main(int argc, char** argv) {
    if (argc < 3) { cerr << "usage: probe_coarse IN OUT [M] [passes] [durPerPass] [heat]\n"; return 1; }
    readInstance(argv[1]);
    vector<int> p(N);
    {
        ifstream in(argv[2]);
        for (int i = 0; i < N; ++i) { in >> p[i]; --p[i]; }
    }
    int targetM = argc > 3 ? atoi(argv[3]) : 130;
    int passes = argc > 4 ? atoi(argv[4]) : 5;
    double dur = argc > 5 ? atof(argv[5]) : 0.07;
    double heat = argc > 6 ? atof(argv[6]) : 1.5;

    ll cost; double G, E, F0;
    if (!evalOrder(p, cost, G, E, F0)) { cerr << "Initial route invalid!\n"; return 1; }
    computeDuals(1.0 / max(1.0, Qsum + G));

    double F = F0;
    RNG rng(20261218);
    int hits = 0;
    for (int pass = 0; pass < passes; ++pass) {
        double noise = (pass == 0) ? 0.15 : 0.75;
        int m_ = targetM + (pass % 3 - 1) * 25;
        if (coarsePass(p, F, cost, G, E, m_, dur, rng, noise, heat)) {
            ++hits;
            computeDuals(1.0 / max(1.0, Qsum + G));
        }
    }
    double dF = F - F0;
    double U = Qsum + 100.0 * (N - 1);
    double pts0 = 100.0 * exp(F0) / U;
    double pts1 = 100.0 * exp(F) / U;
    printf("dF=%+.6e dPts=%+.5f hits=%d F0=%.6f F1=%.6f\n", dF, pts1 - pts0, hits, F0, F);
    return 0;
}
