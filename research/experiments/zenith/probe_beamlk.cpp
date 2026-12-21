// Offline falsification test: Deterministic Beam-LK Ejection-Chain Seam Repairer
// Starting from the worst edges of a FINISHED summit route, run a width-W depth-D
// branching ejection-chain search over 3-opt rotations (both u->w and x->v, block lengths
// 1..6 + coalition lengths, allowing small temporary window violations that must close to 0).
#include <algorithm>
#include <array>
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
vector<uint32_t> SR;
vector<vector<int>> succ, pred;
vector<int> lo, hi;
vector<uint64_t> ANC_BS, DESC_BS;
int AW;

inline double sv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : (double)(SR[(size_t)a * N + b] & 0x1FFFFu) * 0.001; }
inline double rv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : (double)(SR[(size_t)a * N + b] >> 17) * 0.001; }
inline bool isAnc(int a, int b) { return (ANC_BS[(size_t)b * AW + (a >> 6)] >> (a & 63)) & 1ULL; }
inline bool hasInter(int a, int b) {
    const uint64_t *da = &DESC_BS[(size_t)a * AW], *ab = &ANC_BS[(size_t)b * AW];
    for (int w = 0; w < AW; w++) if (da[w] & ab[w]) return true;
    return false;
}
inline bool canBeAdj(int a, int b) {
    return a != b && !isAnc(b, a) && max(lo[a] + 1, lo[b]) <= min(hi[a] + 1, hi[b]) && !hasInter(a, b);
}

struct State {
    vector<int> p, pos;
    vector<ll> PO, PP;
    ll C = 0, Gi = 0, Ei = 0;
    double G = 0, E = 0, invQG = 1.0, F = 0;
    int wtot = 0;
    void init(const vector<int>& perm) {
        p = perm; pos.resize(N); PO.assign(N + 1, 0); PP.assign(N + 1, 0);
        ll ctx = L0; C = 0; Gi = 0; Ei = 0; wtot = 0;
        for (int i = 0; i < N; i++) {
            int u = p[i]; pos[u] = i;
            PO[i + 1] = PO[i] + O[u];
            PP[i + 1] = PP[i] + PIN[u];
            C += PIN[u] * ctx + POUT[u] * O[u];
            ctx += O[u];
            wtot += max({0, lo[u] - i, i - hi[u]});
            if (i + 1 < N) {
                uint32_t v = SR[(size_t)u * N + p[i + 1]];
                Gi += v & 0x1FFFFu; Ei += v >> 17;
            }
        }
        G = Gi * 0.001; E = Ei * 0.001;
        invQG = (Qsum + G >= 1.0) ? 1.0 / (Qsum + G) : 2.0;
        F = log(max(1e-12, Qsum + G)) - (double)C * INV_B - 0.002 * E;
    }
    int at(int k) const { return (k < 0 || k >= N) ? -1 : p[k]; }
    bool validAll() const {
        if (C > B || wtot > 0) return false;
        for (int u = 0; u < N; u++) {
            if (pos[u] < lo[u] || pos[u] > hi[u]) return false;
            for (int v : succ[u]) if (pos[u] >= pos[v]) return false;
        }
        return true;
    }
};

struct Rot { int a, b, c; ll dC; int dGi, dEi; int newCut; };

bool checkPrecRot(const State& s, int a, int b, int c) {
    if (b - a <= c - b + 1) {
        for (int k = a; k < b; k++) for (int v : succ[s.p[k]]) { int q = s.pos[v]; if (q >= b && q <= c) return false; }
    } else {
        for (int k = b; k <= c; k++) for (int u : pred[s.p[k]]) { int q = s.pos[u]; if (q >= a && q < b) return false; }
    }
    return true;
}

int deltaWinRot(const State& s, int a, int b, int c, int maxV) {
    int shA = c - b + 1, shB = a - b;
    int diff = 0;
    for (int k = a; k < b; k++) {
        int u = s.p[k];
        int oldD = max({0, lo[u] - k, k - hi[u]});
        int np = k + shA;
        int newD = max({0, lo[u] - np, np - hi[u]});
        if (newD > maxV) return 1e9;
        diff += newD - oldD;
    }
    for (int k = b; k <= c; k++) {
        int u = s.p[k];
        int oldD = max({0, lo[u] - k, k - hi[u]});
        int np = k + shB;
        int newD = max({0, lo[u] - np, np - hi[u]});
        if (newD > maxV) return 1e9;
        diff += newD - oldD;
    }
    return diff;
}

State applyRot(const State& s, const Rot& r, int dw) {
    State ns = s;
    rotate(ns.p.begin() + r.a, ns.p.begin() + r.b, ns.p.begin() + r.c + 1);
    for (int k = r.a; k <= r.c; k++) {
        int u = ns.p[k]; ns.pos[u] = k;
        ns.PO[k + 1] = ns.PO[k] + O[u];
        ns.PP[k + 1] = ns.PP[k] + PIN[u];
    }
    ns.C += r.dC; ns.Gi += r.dGi; ns.Ei += r.dEi; ns.wtot += dw;
    ns.G = ns.Gi * 0.001; ns.E = ns.Ei * 0.001;
    ns.invQG = (Qsum + ns.G >= 1.0) ? 1.0 / (Qsum + ns.G) : 2.0;
    ns.F = log(max(1e-12, Qsum + ns.G)) - (double)ns.C * INV_B - 0.002 * ns.E;
    return ns;
}

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    ifstream in(argv[1]), out(argv[2]);
    in >> N >> L0 >> B; INV_B = 1.0 / (double)B;
    Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N); Qsum = 0;
    for (int i = 0; i < N; i++) { in >> Qv[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Qv[i]; }
    SR.assign((size_t)N * N, 0);
    for (size_t i = 0; i < (size_t)N * N; i++) { double x; in >> x; SR[i] = (uint32_t)llround(x * 1000.0); }
    for (size_t i = 0; i < (size_t)N * N; i++) { double x; in >> x; SR[i] |= ((uint32_t)llround(x * 1000.0)) << 17; }
    in >> M; succ.assign(N, {}); pred.assign(N, {});
    for (int e = 0; e < M; e++) { int u, v; in >> u >> v; --u; --v; succ[u].push_back(v); pred[v].push_back(u); }
    lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; --lo[i]; --hi[i]; }

    // Transitive closure
    vector<int> indeg(N, 0), topo, st;
    for (int u = 0; u < N; u++) for (int v : succ[u]) indeg[v]++;
    for (int u = 0; u < N; u++) if (!indeg[u]) st.push_back(u);
    while (!st.empty()) { int u = st.back(); st.pop_back(); topo.push_back(u); for (int v : succ[u]) if (--indeg[v] == 0) st.push_back(v); }
    AW = (N + 63) / 64; ANC_BS.assign((size_t)N * AW, 0); DESC_BS.assign((size_t)N * AW, 0);
    for (int i = N - 1; i >= 0; i--) {
        int u = topo[i];
        for (int v : succ[u]) {
            DESC_BS[(size_t)u * AW + (v >> 6)] |= 1ULL << (v & 63);
            for (int w = 0; w < AW; w++) DESC_BS[(size_t)u * AW + w] |= DESC_BS[(size_t)v * AW + w];
        }
    }
    for (int i = 0; i < N; i++) {
        int v = topo[i];
        for (int u : pred[v]) {
            ANC_BS[(size_t)v * AW + (u >> 6)] |= 1ULL << (u & 63);
            for (int w = 0; w < AW; w++) ANC_BS[(size_t)v * AW + w] |= ANC_BS[(size_t)u * AW + w];
        }
    }

    vector<int> perm(N);
    for (int i = 0; i < N; i++) { out >> perm[i]; --perm[i]; }
    State cur; cur.init(perm);
    double startF = cur.F;

    // Build top-16 outgoing and top-16 incoming candidate lists using current slope + duals
    double slope = cur.invQG;
    vector<double> res(N, 0), bid(N, 0);
    vector<vector<double>> W(N, vector<double>(N, -1e9));
    for (int u = 0; u < N; u++) for (int v = 0; v < N; v++) if (canBeAdj(u, v)) W[u][v] = sv(u, v) * slope - 0.002 * rv(u, v);
    for (int pass = 0; pass < 6; pass++) {
        for (int i = 0; i < N; i++) {
            double b1 = -1e6, b2 = -1e6;
            for (int j = 0; j < N; j++) {
                double q = (pass & 1) ? (W[j][i] - res[j]) : (W[i][j] - bid[j]);
                if (q > b1) { b2 = b1; b1 = q; } else if (q > b2) b2 = q;
            }
            if (b2 < -10) b2 = b1 < -10 ? 0 : b1;
            double& x = (pass & 1) ? bid[i] : res[i];
            x = 0.5 * x + 0.5 * (0.55 * b2 + 0.45 * b1);
        }
    }
    vector<vector<int>> outCand(N), inCand(N);
    for (int u = 0; u < N; u++) {
        vector<pair<double, int>> oc, ic;
        for (int v = 0; v < N; v++) {
            if (W[u][v] > -1e6) oc.push_back({W[u][v] - 0.72 * bid[v], v});
            if (W[v][u] > -1e6) ic.push_back({W[v][u] - 0.72 * res[v], v});
        }
        sort(oc.rbegin(), oc.rend()); sort(ic.rbegin(), ic.rend());
        for (int k = 0; k < min(12, (int)oc.size()); k++) outCand[u].push_back(oc[k].second);
        for (int k = 0; k < min(12, (int)ic.size()); k++) inCand[u].push_back(ic[k].second);
    }

    auto weakVal = [&](const State& s, int cut) {
        if (cut <= 0 || cut >= N) return 0.0;
        int x = s.p[cut - 1], y = s.p[cut];
        return (res[x] + bid[y]) - (sv(x, y) * s.invQG - 0.002 * rv(x, y));
    };

    auto t0 = chrono::steady_clock::now();
    int impr = 0;
    double scale = 0.001 + 38.0 * min(0.01, cur.invQG);
    double wPress = scale * 0.25;

    // Multi-pass Beam-LK starting from worst 35 cuts!
    for (int pass = 0; pass < 3; pass++) {
        if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > 0.35) break;
        bool improvedPass = false;
        vector<pair<double, int>> seams;
        for (int g = 1; g < N; g++) seams.push_back({-weakVal(cur, g), g});
        sort(seams.begin(), seams.end());

        int nSeams = min((int)seams.size(), 35);
        for (int si = 0; si < nSeams; si++) {
            if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > 0.35) break;
            int g0 = seams[si].second;
            struct Node { State s; int openCut; double score; };
            vector<Node> beam;
            beam.push_back({cur, g0, cur.F});
            bool found = false;
            constexpr int BEAM_W = 8, MAX_D = 5;

            for (int depth = 0; depth < MAX_D && !beam.empty() && !found; depth++) {
                vector<Node> nextBeam;
                int maxV = (depth + 1 == MAX_D) ? 0 : 4;
                for (const auto& nd : beam) {
                    const State& s = nd.s;
                    int g = nd.openCut;
                    if (g <= 0 || g >= N) continue;
                    int u = s.p[g - 1], v = s.p[g];
                    // Try outCand[u] and inCand[v]
                    int nO = (int)outCand[u].size(), nI = (int)inCand[v].size();
                    for (int dir = 0; dir < 2 && !found; dir++) {
                        const auto& cl = dir ? inCand[v] : outCand[u];
                        for (int ci = 0; ci < (int)cl.size() && !found; ci++) {
                            int target = cl[ci];
                            int i = dir ? (s.pos[target] + 1) : g;
                            int j = dir ? g : s.pos[target];
                            if (i == j || i == j + 1) continue;
                            int a0 = min(i, j), b0 = max(i, j);
                            // Try block lengths 1..5
                            for (int gap = 1; gap <= 5 && !found; gap++) {
                                int ks[2] = { i > j ? max(a0 + 1, b0 - gap) : max(0, a0 - gap),
                                              i > j ? min(b0 - 1, a0 + gap) : min(N, b0 + gap) };
                                for (int side = 0; side < 2; side++) {
                                    int k = ks[side];
                                    if (k == a0 || k == b0) continue;
                                    int L = min(a0, k), D = max(b0, k), Ccut = a0 + b0 + k - L - D;
                                    int c = D - 1;
                                    ll dC = (s.PO[c + 1] - s.PO[Ccut]) * (s.PP[Ccut] - s.PP[L])
                                          - (s.PP[c + 1] - s.PP[Ccut]) * (s.PO[Ccut] - s.PO[L]);
                                    if (s.C + dC > B && dC > 0) continue;
                                    int pa = s.at(L - 1), x1 = s.p[L], xb = s.p[Ccut - 1], y1 = s.p[Ccut], yc = s.p[c], nc = s.at(c + 1);
                                    auto sr0 = [&](int x, int y) { return (x < 0 || y < 0) ? 0u : SR[(size_t)x * N + y]; };
                                    uint32_t o1 = sr0(pa, x1), o2 = sr0(xb, y1), o3 = sr0(yc, nc);
                                    uint32_t n1 = sr0(pa, y1), n2 = sr0(yc, x1), n3 = sr0(xb, nc);
                                    const uint32_t MK = 0x1FFFFu;
                                    int dGi = int((n1 & MK) + (n2 & MK) + (n3 & MK)) - int((o1 & MK) + (o2 & MK) + (o3 & MK));
                                    int dEi = int((n1 >> 17) + (n2 >> 17) + (n3 >> 17)) - int((o1 >> 17) + (o2 >> 17) + (o3 >> 17));
                                    double dF_approx = dGi * 0.001 * s.invQG - dEi * 2e-6 - (double)dC * INV_B;
                                    double newF_approx = s.F + dF_approx;
                                    // Bound check before window/prec
                                    if (newF_approx < cur.F - 2.2 * scale) continue;
                                    int dw = deltaWinRot(s, L, Ccut, c, maxV);
                                    if (dw > 1e8) continue;
                                    if (!checkPrecRot(s, L, Ccut, c)) continue;
                                    Rot rot{L, Ccut, c, dC, dGi, dEi, 0};
                                    State ns = applyRot(s, rot, dw);
                                    if (ns.wtot == 0 && ns.C <= B && ns.F > cur.F + 1e-12) {
                                        if (ns.validAll()) {
                                            cur = std::move(ns);
                                            impr++; found = true; improvedPass = true;
                                            break;
                                        }
                                    }
                                    // Pick weakest of the 3 new cuts to open next
                                    int cuts[3] = {L, L + c + 1 - Ccut, c + 1};
                                    int bestCut = -1; double bestWeak = -1e9;
                                    for (int cc : cuts) if (cc > 0 && cc < N) {
                                        double wv = weakVal(ns, cc);
                                        if (wv > bestWeak) { bestWeak = wv; bestCut = cc; }
                                    }
                                    double sc = ns.F - wPress * ns.wtot + min(0.8 * scale, 0.85 * max(0.0, bestWeak));
                                    nextBeam.push_back({std::move(ns), bestCut, sc});
                                }
                            }
                        }
                    }
                }
                if (found) break;
                sort(nextBeam.begin(), nextBeam.end(), [](const Node& a, const Node& b) { return a.score > b.score; });
                // Deduplicate by (C, Gi, Ei)
                beam.clear();
                for (auto& nd : nextBeam) {
                    bool dup = false;
                    for (const auto& ex : beam) if (ex.s.C == nd.s.C && ex.s.Gi == nd.s.Gi && ex.s.Ei == nd.s.Ei) { dup = true; break; }
                    if (!dup) {
                        beam.push_back(std::move(nd));
                        if ((int)beam.size() >= BEAM_W) break;
                    }
                }
            }
            if (found) break; // restart seam ranking on improved route!
        }
        if (!improvedPass) break;
    }
    printf("%s impr=%d dF=%+.2fe-4\n", argv[2], impr, (cur.F - startF) * 1e4);
}
