// v455 (formerly pathlk80)
// Created 2026-12-21 09:18.
// Official score: 914.064 on G++23.
// Closest earlier version: v446 (pathlk72).
// Differences: changed Circuit, anneal, chainStep; added Impact.
//
// Orders N agents to maximise log(quality + link gain) - cost / budget - 0.002 * risk,
// subject to precedence, position windows and the budget.
// Submit versions/compact/pathlk80.cpp, not this readable copy.

#include <bits/stdc++.h>

#pragma GCC optimize("O1")
#define HX _Pragma("GCC optimize(\"O3\")")
#define LX _Pragma("GCC optimize(\"O1\")")
#define CW __attribute__((__optimize__("O1"), __noinline__))
using namespace std;
using ll = long long;
using CK = chrono::steady_clock;
CK::time_point T_START;
clock_t CPU_START;
bool CPU_BUDGET;

#ifdef _WIN32
extern "C" __declspec(dllimport) int __stdcall GetProcessTimes(void*, void*, void*, void*, void*);

#endif
// Time used so far, in seconds.
static double elapsed() {
    double w = chrono::duration<double>(CK::now() - T_START).count();
    if (!CPU_BUDGET) return w;

#ifdef _WIN32
    static double t = -1, p = 0, u = 0;
    if (w - t > .005) {
        uint64_t a = 0, b = 0, c = 0, d = 0;
        p = GetProcessTimes((void*)(intptr_t)-1, &a, &b, &c, &d) ? (c + d) * 1e-7 : w;
        t = w;
    }
    u = max(u, p + (w - t));
    return max(u, .5 * w);

#else
    return max(double(clock() - CPU_START) / CLOCKS_PER_SEC, w * (4.75 / 4.82));

#endif
}

// Small xorshift random number generator.
struct RNG {
    uint64_t s;

    explicit RNG(uint64_t x) : s(x ? x : 88172645463325252ULL) {}

    uint64_t next() {
        s ^= s << 13;
        s ^= s >> 7;
        s ^= s << 17;
        return s;
    }

    double uni() { return (next() >> 11) * (1. / 9007199254740992.); }

    int range(int n) { return (int)(((next() >> 32) * (uint64_t)(uint32_t)n) >> 32); }
};

// Read an environment variable, or fall back to a default.
static const char* envs(const char* k, const char* d) {
    const char* v = getenv(k);
    return v ? v : d;
}

static vector<char> IN;
static size_t IP = 0;

// Load all of stdin into the buffer IN.
static void readAll() {
    IN.resize(1 << 22);
    size_t len = 0;
    for (;;) {
        if (len == IN.size()) IN.resize(IN.size() * 2);
        size_t r = fread(IN.data() + len, 1, IN.size() - len, stdin);
        if (r == 0) break;
        len += r;
    }
    IN.resize(len);
    IN.push_back(0);
}

static void skipWs() {
    while (IN[IP] && (IN[IP] == ' ' || IN[IP] == '\n' || IN[IP] == '\r' || IN[IP] == '\t' || IN[IP] == '\v' ||
                      IN[IP] == '\f'))
        IP++;
}

static ll readInt() {
    skipWs();
    ll v = 0;
    while (IN[IP] >= '0' && IN[IP] <= '9') v = v * 10 + (IN[IP++] - '0');
    return v;
}

// Read a decimal number as an integer count of thousandths.
static uint32_t readMilli() {
    skipWs();
    uint32_t v = 0;
    while (IN[IP] >= '0' && IN[IP] <= '9') v = v * 10 + (uint32_t)(IN[IP++] - '0');
    v *= 1000;
    if (IN[IP] == '.') {
        IP++;
        uint32_t scale = 100;
        while (IN[IP] >= '0' && IN[IP] <= '9') {
            v += scale * (uint32_t)(IN[IP++] - '0');
            scale /= 10;
        }
    }
    return v;
}

static double readReal() {
    skipWs();
    double v = 0;
    while (IN[IP] >= '0' && IN[IP] <= '9') v = v * 10 + (IN[IP++] - '0');
    if (IN[IP] == '.') {
        IP++;
        double f = .1;
        while (IN[IP] >= '0' && IN[IP] <= '9') {
            v += (IN[IP++] - '0') * f;
            f *= .1;
        }
    }
    return v;
}

static int N;
static ll L0, B;
static vector<double> Qv;
static vector<ll> O, PIN, POUT;
static vector<uint32_t> SR;
static vector<vector<int>> succ, pred;
static vector<int> lo, hi;
static double Qsum, U;

static inline uint32_t sr(int a, int b) {
    return (a < 0 || b < 0) ? 0u : SR[(size_t)a * N + b];
}

static inline double sv(int a, int b) {
    return (a < 0 || b < 0) ? .0 : (double)(SR[(size_t)a * N + b] & 0x1FFFFu) * .001;
}

static inline double rv(int a, int b) {
    return (a < 0 || b < 0) ? .0 : (double)(SR[(size_t)a * N + b] >> 17) * .001;
}

// Log of total quality plus link gain G.
static inline double logq(double G) {
    return U == 0 ? .0 : log(max(Qsum + G, 1e-12));
}

static double INV_B = 1.;

// Change in logq when the gain changes by dG. Uses a short series for small changes.
static inline double dlogqFast(double G, double invQG, double dG) {
    if (U == 0) return .0;
    if (invQG > 1. || Qsum + G + dG < 1.) return logq(G + dG) - logq(G);
    double x = dG * invQG;
    if (x >= .05 || x <= -.05) return logq(G + dG) - logq(G);
    return x * (1. - x * (.5 - x * (1. / 3. - x * .25)));
}

// Quick approximation of exp(z) for the annealing acceptance test.
static inline double fastAccept(double z) {
    double zc = z > -20. ? z : -20.;
    zc = zc < .0 ? zc : .0;
    int32_t bits = (int32_t)(12102203.0f * (float)zc + 1064986823.0f);
    float r;
    memcpy(&r, &bits, sizeof r);
    double v = z > -20. ? (double)r : .0;
    return z >= .0 ? 1. : v;
}

static bool mirrored;
static ll anchorCost;

// Token cost of a complete order, computed from scratch.
static ll fullCost(const vector<int>& p) {
    ll ctx = 0, c = anchorCost;
    for (int a : p) {
        c += PIN[a] * ctx;
        ctx += O[a];
    }
    return c;
}

static void fullGEi(const vector<int>& p, ll& Gi, ll& Ei) {
    Gi = Ei = 0;
    for (int k = 0; k + 1 < N; k++) {
        uint32_t v = SR[(size_t)p[k] * N + p[k + 1]];
        Gi += v & 0x1FFFFu;
        Ei += v >> 17;
    }
}

// Total gain and risk over all neighbouring pairs of an order.
static void fullGE(const vector<int>& p, double& G, double& E) {
    ll Gi, Ei;
    fullGEi(p, Gi, Ei);
    G = (double)Gi * .001;
    E = (double)Ei * .001;
}

// Log score of a complete order. This is the value the solver maximises.
static double scoreF(const vector<int>& p) {
    double G, E;
    fullGE(p, G, E);
    return logq(G) - (double)fullCost(p) / (double)B - .002 * E;
}

// Check that p is a permutation that respects position windows and precedence.
static bool validOrder(const vector<int>& p) {
    if ((int)p.size() != N) return false;
    vector<int> pos(N, -1);
    for (int k = 0; k < N; k++) {
        if (p[k] < 0 || p[k] >= N || pos[p[k]] != -1) return false;
        pos[p[k]] = k;
    }
    for (int u = 0; u < N; u++) {
        if (pos[u] < lo[u] || pos[u] > hi[u]) return false;
        for (int v : succ[u])
            if (pos[u] >= pos[v]) return false;
    }
    return true;
}

struct Data {
    int o, p;
    int16_t e, l;
};

static Data data0[505];
static vector<int> topo;
static int ANC_W = 0;
static vector<uint64_t> ANC_BS, DESC_BS;

// True if b must come before a.
static inline bool isAnc(int a, int b) {
    return (ANC_BS[(size_t)a * ANC_W + (b >> 6)] >> (b & 63)) & 1ULL;
}

static inline bool hasInter(int a, int b) {
    const uint64_t *da = &DESC_BS[(size_t)a * ANC_W], *ab = &ANC_BS[(size_t)b * ANC_W];
    for (int w = 0; w < ANC_W; ++w)
        if (da[w] & ab[w]) return true;
    return false;
}

// True if b may be placed directly after a.
static inline bool canBeAdj(int a, int b) {
    return a != b && !isAnc(a, b) && max(lo[a] + 1, lo[b]) <= min(hi[a] + 1, hi[b]) && !hasInter(a, b);
}

// Sort the precedence graph, then tighten each agent's allowed positions [lo, hi].
CW static void propagateWindows() {
    vector<int> indeg(N, 0);
    for (int u = 0; u < N; u++)
        for (int v : succ[u]) indeg[v]++;
    topo.clear();
    vector<int> st;
    for (int u = 0; u < N; u++)
        if (!indeg[u]) st.push_back(u);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        topo.push_back(u);
        for (int v : succ[u])
            if (--indeg[v] == 0) st.push_back(v);
    }
    int W = (N + 63) / 64;
    ANC_W = W;
    vector<uint64_t> desc((size_t)N * W, 0), anc((size_t)N * W, 0);
    for (int i = N - 1; i >= 0; i--) {
        int u = topo[i];
        for (int v : succ[u]) {
            desc[(size_t)u * W + v / 64] |= 1ULL << (v % 64);
            for (int w = 0; w < W; w++) desc[(size_t)u * W + w] |= desc[(size_t)v * W + w];
        }
    }
    for (int i = 0; i < N; i++) {
        int v = topo[i];
        for (int u : pred[v]) {
            anc[(size_t)v * W + u / 64] |= 1ULL << (u % 64);
            for (int w = 0; w < W; w++) anc[(size_t)v * W + w] |= anc[(size_t)u * W + w];
        }
    }
    ANC_BS = anc;
    DESC_BS = desc;
    auto members = [&](const vector<uint64_t>& bs, int u) {
        vector<int> out;
        for (int w = 0; w < W; w++) {
            uint64_t x = bs[(size_t)u * W + w];
            while (x) {
                int b = __builtin_ctzll(x);
                out.push_back(w * 64 + b);
                x &= x - 1;
            }
        }
        return out;
    };
    for (int round = 0; round < 4; round++) {
        bool changed = false;
        for (int i = N - 1; i >= 0; i--) {
            int u = topo[i];
            vector<int> d = members(desc, u);
            if (d.empty()) continue;
            vector<int> hs;
            for (int v : d) hs.push_back(hi[v]);
            sort(hs.begin(), hs.end());
            int best = hi[u];
            for (size_t k = 0; k < hs.size(); k++) best = min(best, hs[k] - (int)(k + 1));
            if (best < hi[u]) {
                hi[u] = best;
                changed = true;
            }
        }
        for (int i = 0; i < N; i++) {
            int v = topo[i];
            vector<int> a = members(anc, v);
            if (a.empty()) continue;
            vector<int> ls;
            for (int u : a) ls.push_back(lo[u]);
            sort(ls.rbegin(), ls.rend());
            int best = lo[v];
            for (size_t k = 0; k < ls.size(); k++) best = max(best, ls[k] + (int)(k + 1));
            if (best > lo[v]) {
                lo[v] = best;
                changed = true;
            }
        }
        if (!changed) break;
    }
}

// Fill positions from start onward, earliest deadline first. Returns false if that fails.
static bool edfFrom(const vector<char>& placed, int start, vector<int>* out = nullptr) {
    vector<int> indeg(N, 0);
    for (int u = 0; u < N; u++)
        if (!placed[u])
            for (int v : succ[u]) indeg[v]++;
    vector<vector<int>> bucket(N + 1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> ready;
    auto release = [&](int v, int k) {
        if (lo[v] <= k)
            ready.push({hi[v], v});
        else
            bucket[lo[v]].push_back(v);
    };
    for (int u = 0; u < N; u++)
        if (!placed[u] && indeg[u] == 0) release(u, start);
    for (int k = start; k < N; k++) {
        for (int v : bucket[k]) ready.push({hi[v], v});
        bucket[k].clear();
        if (ready.empty()) return false;
        auto [h, v] = ready.top();
        ready.pop();
        if (h < k) return false;
        if (out) out->push_back(v);
        for (int w : succ[v])
            if (--indeg[w] == 0) release(w, k + 1);
    }
    return true;
}

// Build an order greedily by priority, without letting any deadline become impossible.
template <class Priority, class OnPick>
static vector<int> listSchedule(Priority priority, OnPick onPick) {
    vector<int> incoming(N), due(N), order;
    vector<char> placed(N);
    for (int v = 0; v < N; ++v) {
        incoming[v] = pred[v].size();
        ++due[hi[v]];
    }
    for (int k = 0; k < N; ++k) {
        int count = 0, cut = k;
        for (; cut < N; ++cut) {
            count += due[cut];
            if (count >= cut - k + 1) break;
        }
        int best = -1, last = k ? order.back() : -1;
        double value = -numeric_limits<double>::infinity();
        for (int v = 0; v < N; ++v) {
            if (placed[v] || incoming[v] || lo[v] > k || hi[v] > cut || hi[v] < k) continue;
            double x = priority(last, v);
            if (x > value) {
                best = v;
                value = x;
            }
        }
        if (best < 0) return {};
        order.push_back(best);
        placed[best] = 1;
        --due[hi[best]];
        for (int v : succ[best]) --incoming[v];
        onPick(best);
    }
    return order;
}

// Build a feasible order greedily from a priority function.
static vector<int> scheduleBy(const function<double(int, int)>& priority) {
    return listSchedule(priority, [](int) {});
}

// Find a feasible order that stays close to the desired one.
static vector<int> repairToward(const vector<int>& desired) {
    vector<int> rank(N);
    for (int k = 0; k < N; k++) rank[desired[k]] = k;
    return scheduleBy([&](int, int v) { return -(double)rank[v]; });
}

static double QG_EST = 1.;

// Estimated score value of placing b directly after a.
static inline double wEdge(int a, int b) {
    return sv(a, b) - .002 * QG_EST * rv(a, b);
}

// Input price per output token. Agents with a high ratio are cheaper to run early.
static double smithRatio(int v) {
    return O[v] == 0 ? 1e18 : (double)PIN[v] / (double)O[v];
}

// Maximum flow / minimum cut (Dinic's algorithm).
struct Dinic {
    struct E {
        int to;
        double cap;
        int rev;
    };

    vector<vector<E>> g;
    vector<int> lvl, it;

    explicit Dinic(int n) : g(n), lvl(n), it(n) {}

    void add(int a, int b, double c) {
        g[a].push_back({b, c, (int)g[b].size()});
        g[b].push_back({a, 0, (int)g[a].size() - 1});
    }

    bool bfs(int s, int t) {
        fill(lvl.begin(), lvl.end(), -1);
        lvl[s] = 0;
        vector<int> q{s};
        for (size_t i = 0; i < q.size(); i++)
            for (auto& e : g[q[i]])
                if (e.cap > 1e-12 && lvl[e.to] < 0) {
                    lvl[e.to] = lvl[q[i]] + 1;
                    q.push_back(e.to);
                }
        return lvl[t] >= 0;
    }

    double dfs(int v, int t, double f) {
        if (v == t) return f;
        for (int& i = it[v]; i < (int)g[v].size(); i++) {
            E& e = g[v][i];
            if (e.cap > 1e-12 && lvl[e.to] == lvl[v] + 1) {
                double d = dfs(e.to, t, min(f, e.cap));
                if (d > 1e-12) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }

    double flow(int s, int t) {
        double f = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (double d = dfs(s, t, 1e300)) f += d;
        }
        return f;
    }

    vector<char> sourceSide(int s) {
        vector<char> seen(g.size(), 0);
        vector<int> q{s};
        seen[s] = 1;
        for (size_t i = 0; i < q.size(); i++)
            for (auto& e : g[q[i]])
                if (e.cap > 1e-12 && !seen[e.to]) {
                    seen[e.to] = 1;
                    q.push_back(e.to);
                }
        return seen;
    }
};

// Order a subset by Smith ratio while respecting precedence.
static vector<int> smithWithin(const vector<char>& inSet) {
    vector<int> left(N, 0);
    for (int v = 0; v < N; v++)
        if (inSet[v])
            for (int u : pred[v])
                if (inSet[u]) left[v]++;
    priority_queue<pair<double, int>> pq;
    for (int v = 0; v < N; v++)
        if (inSet[v] && !left[v]) pq.push({smithRatio(v), -v});
    vector<int> out;
    while (!pq.empty()) {
        int v = -pq.top().second;
        pq.pop();
        out.push_back(v);
        for (int w : succ[v])
            if (inSet[w] && --left[w] == 0) pq.push({smithRatio(w), -w});
    }
    return out;
}

// Low-cost seed order: repeatedly split off the best-ratio group with a minimum cut.
CW static vector<int> sidneyOrder(double deadline) {
    vector<char> rem(N, 1);
    int remCount = N;
    vector<int> out;
    while (remCount > 0 && elapsed() < deadline) {
        vector<int> avail;
        for (int v = 0; v < N; v++)
            if (rem[v]) {
                bool ok = true;
                for (int u : pred[v])
                    if (rem[u]) {
                        ok = false;
                        break;
                    }
                if (ok) avail.push_back(v);
            }
        int zero = -1;
        for (int v : avail)
            if (O[v] == 0) {
                zero = v;
                break;
            }
        if (zero >= 0) {
            out.push_back(zero);
            rem[zero] = 0;
            remCount--;
            continue;
        }
        int bestV = avail[0];
        for (int v : avail)
            if (smithRatio(v) > smithRatio(bestV)) bestV = v;
        vector<char> A(N, 0);
        A[bestV] = 1;
        double lambda = smithRatio(bestV), scale = 1;
        for (int v = 0; v < N; v++)
            if (rem[v]) scale += PIN[v] + lambda * O[v];
        for (int iter = 0; iter < 40; iter++) {
            int s = N, t = N + 1;
            Dinic d(N + 2);
            double pos = 0;
            for (int v = 0; v < N; v++)
                if (rem[v]) {
                    double w = PIN[v] - lambda * O[v];
                    if (w > 0) {
                        d.add(s, v, w);
                        pos += w;
                    } else if (w < 0)
                        d.add(v, t, -w);
                    for (int u : pred[v])
                        if (rem[u]) d.add(v, u, 1e300);
                }
            double f = d.flow(s, t);
            if (pos - f <= 1e-9 * scale) break;
            vector<char> side = d.sourceSide(s), C(N, 0);
            double sp = 0, so = 0;
            int cnt = 0;
            for (int v = 0; v < N; v++)
                if (rem[v] && side[v]) {
                    C[v] = 1;
                    sp += PIN[v];
                    so += O[v];
                    cnt++;
                }
            if (!cnt || so <= 0) break;
            double nl = sp / so;
            if (nl <= lambda * (1 + 1e-12)) break;
            lambda = nl;
            A = C;
        }
        vector<int> part = smithWithin(A);
        for (int v : part) {
            out.push_back(v);
            rem[v] = 0;
            remCount--;
        }
    }
    if (remCount > 0)
        for (int v : smithWithin(rem)) out.push_back(v);
    return out;
}

// Greedy seed orders that trade link value against token cost at several prices.
CW static void jointSeeds(vector<pair<string, vector<int>>>& seeds, RNG& rng, double deadline) {
    vector<ll> extra(N * N), initial(N);
    for (int u = 0; u < N; ++u)
        for (int v = 0; v < N; ++v) {
            ll inversion = max(0LL, O[v] * PIN[u] - O[u] * PIN[v]);
            extra[u * N + v] = inversion;
            initial[v] += inversion;
        }
    const double prices[] = {1, 4, .3, 12, 2, .75, .1, 30, 1.5, 6, .5, 1000};
    for (double price : prices) {
        if (elapsed() > deadline) break;
        auto loss = initial;
        auto value = [&](int last, int v) {
            return wEdge(last, v) / QG_EST - price * double(loss[v]) / B + .04 * rng.uni() / N;
        };
        auto picked = [&](int u) {
            for (int v = 0; v < N; ++v) loss[v] -= extra[u * N + v];
        };
        auto order = listSchedule(value, picked);
        if (validOrder(order)) seeds.push_back({"joint", std::move(order)});
    }
}

// Hungarian algorithm for the assignment problem.
static vector<int> assignment(const vector<double>& w, int n, double sign) {
    const double INF = numeric_limits<double>::infinity();
    vector<double> u(n + 1, 0), v(n + 1, 0), minv(n + 1);
    vector<int> p(n + 1, 0), way(n + 1, 0);
    vector<char> used(n + 1);
    for (int i = 1; i <= n; i++) {
        p[0] = i;
        int j0 = 0;
        fill(minv.begin(), minv.end(), INF);
        fill(used.begin(), used.end(), 0);
        do {
            used[j0] = 1;
            int i0 = p[j0], j1 = 0;
            double delta = INF;
            const double* row = &w[(size_t)(i0 - 1) * n];
            for (int j = 1; j <= n; j++)
                if (!used[j]) {
                    double cur = sign * row[j - 1] - u[i0] - v[j];
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
            for (int j = 0; j <= n; j++)
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else
                    minv[j] -= delta;
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    return p;
}

// Seed order from the assignment relaxation: find cycles, then join them into one path.
CW static vector<int> cycleCoverPath(double& coverBound) {
    int n = N + 1;
    const double FORBID = -1e7;
    vector<double> w((size_t)n * n, FORBID);
    for (int a = 0; a < N; a++)
        for (int b = 0; b < N; b++) {
            if (!canBeAdj(a, b)) continue;
            w[(size_t)a * n + b] = wEdge(a, b);
        }
    for (int v = 0; v < N; v++) {
        if (lo[v] == 0) w[(size_t)N * n + v] = 0;
        if (hi[v] == N - 1) w[(size_t)v * n + N] = 0;
    }
    auto p = assignment(w, n, -1);
    vector<int> nxt(n);
    for (int j = 1; j <= n; j++) nxt[p[j] - 1] = j - 1;
    coverBound = 0;
    for (int a = 0; a < n; a++) coverBound += w[(size_t)a * n + nxt[a]];
    vector<int> cyc(n, -1);
    auto label = [&]() {
        fill(cyc.begin(), cyc.end(), -1);
        int c = 0;
        for (int s = 0; s < n; s++)
            if (cyc[s] < 0) {
                int x = s;
                while (cyc[x] < 0) {
                    cyc[x] = c;
                    x = nxt[x];
                }
                c++;
            }
        return c;
    };
    int ncyc = label();
    while (ncyc > 1) {
        double best = -numeric_limits<double>::infinity();
        int ba = -1, bb = -1;
        for (int a = 0; a < n; a++) {
            double wa = w[(size_t)a * n + nxt[a]];
            for (int b = a + 1; b < n; b++)
                if (cyc[a] != cyc[b]) {
                    double g = w[(size_t)a * n + nxt[b]] + w[(size_t)b * n + nxt[a]] - wa -
                               w[(size_t)b * n + nxt[b]];
                    if (g > best) {
                        best = g;
                        ba = a;
                        bb = b;
                    }
                }
        }
        swap(nxt[ba], nxt[bb]);
        ncyc = label();
    }
    vector<int> path;
    for (int x = nxt[N]; x != N; x = nxt[x]) path.push_back(x);
    return path;
}

HX
// The current order, with prefix sums so that a move can be priced without a full rescan.
struct State {
    vector<int> p, pos;
    vector<ll> PO, PP;
    ll cost = 0, Gi = 0, Ei = 0;
    double G = 0, E = 0, invQG = 1.;

    void syncGE() {
        G = (double)Gi * .001;
        E = (double)Ei * .001;
        invQG = (Qsum + G >= 1.) ? (1. / (Qsum + G)) : 2.;
    }

    void init(const vector<int>& perm) {
        p = perm;
        pos.assign(N, 0);
        PO.assign(N + 1, 0);
        PP.assign(N + 1, 0);
        rebuild(0, N - 1);
        cost = fullCost(p);
        fullGEi(p, Gi, Ei);
        syncGE();
    }

    void rebuild(int a, int c) {
        for (int k = a; k <= c; k++) {
            pos[p[k]] = k;
            PO[k + 1] = PO[k] + O[p[k]];
            PP[k + 1] = PP[k] + PIN[p[k]];
        }
    }

    double F() const { return logq(G) - (double)cost * INV_B - .002 * E; }

    int at(int k) const { return (k < 0 || k >= N) ? -1 : p[k]; }
};

// A candidate change to the order and its effect on cost, gain and risk.
struct Move {
    int type = 0, a = 0, b = 0, c = 0, dGi = 0, dEi = 0, j = 0;
    ll dC = 0;
};

// Price the exchange of two neighbouring blocks, [a, b) and [b, c].
static inline void deltaBlock(const State& s, Move& m) {
    int a = m.a, b = m.b, c = m.c;
    int pa = s.at(a - 1), x1 = s.p[a], xb = s.p[b - 1], y1 = s.p[b], yc = s.p[c], nc = s.at(c + 1);
    uint32_t o1 = sr(pa, x1), o2 = sr(xb, y1), o3 = sr(yc, nc), n1 = sr(pa, y1), n2 = sr(yc, x1),
             n3 = sr(xb, nc);
    const uint32_t M = 0x1FFFFu;
    m.dGi = int((n1 & M) + (n2 & M) + (n3 & M)) - int((o1 & M) + (o2 & M) + (o3 & M));
    m.dEi = int((n1 >> 17) + (n2 >> 17) + (n3 >> 17)) - int((o1 >> 17) + (o2 >> 17) + (o3 >> 17));
    ll OA = s.PO[b] - s.PO[a], PA = s.PP[b] - s.PP[a], OB = s.PO[c + 1] - s.PO[b], PB = s.PP[c + 1] - s.PP[b];
    m.dC = OB * PA - OA * PB;
}

static inline bool precedenceBlock(const State& s, const Move& m) {
    int a = m.a, b = m.b, c = m.c, lenA = b - a, lenB = c - b + 1;
    if (lenA <= lenB) {
        for (int k = a; k < b; k++)
            for (int y : succ[s.p[k]]) {
                int q = s.pos[y];
                if (q >= b && q <= c) return false;
            }
    } else {
        for (int k = b; k <= c; k++)
            for (int x : pred[s.p[k]]) {
                int q = s.pos[x];
                if (q >= a && q < b) return false;
            }
    }
    return true;
}

// Check position windows and precedence for a block exchange.
static inline bool feasibleBlock(const State& s, const Move& m) {
    int a = m.a, b = m.b, c = m.c, lenA = b - a, lenB = c - b + 1;
    for (int k = a; k < b; k++)
        if (k + lenB > hi[s.p[k]]) return false;
    for (int k = b; k <= c; k++)
        if (k - lenA < lo[s.p[k]]) return false;
    return precedenceBlock(s, m);
}

static inline void applyBlock(State& s, const Move& m) {
    int *p = s.p.data() + m.a, x = m.b - m.a, y = m.c + 1 - m.b, t[505];
    if (x < y) {
        memcpy(t, p, sizeof(int) * x);
        memmove(p, p + x, sizeof(int) * y);
        memcpy(p + y, t, sizeof(int) * x);
    } else {
        memcpy(t, p + x, sizeof(int) * y);
        memmove(p + y, p, sizeof(int) * x);
        memcpy(p, t, sizeof(int) * y);
    }
    s.rebuild(m.a, m.c);
}

// Price a swap of the agents at positions a and c.
static inline void deltaSwap(const State& s, Move& m) {
    int p1 = m.a, p2 = m.c;
    int x = s.p[p1], y = s.p[p2], a = s.at(p1 - 1), b = s.p[p1 + 1], c = s.p[p2 - 1], d = s.at(p2 + 1);
    uint32_t o1 = sr(a, x), o2 = sr(x, b), o3 = sr(c, y), o4 = sr(y, d), n1 = sr(a, y), n2 = sr(y, b),
             n3 = sr(c, x), n4 = sr(x, d);
    const uint32_t M = 0x1FFFFu;
    m.dGi = int((n1 & M) + (n2 & M) + (n3 & M) + (n4 & M)) - int((o1 & M) + (o2 & M) + (o3 & M) + (o4 & M));
    m.dEi = int((n1 >> 17) + (n2 >> 17) + (n3 >> 17) + (n4 >> 17)) -
            int((o1 >> 17) + (o2 >> 17) + (o3 >> 17) + (o4 >> 17));
    ll OM = s.PO[p2] - s.PO[p1 + 1], PM = s.PP[p2] - s.PP[p1 + 1];
    m.dC = (O[y] - O[x]) * PM + O[y] * PIN[x] + OM * PIN[x] - O[x] * PIN[y] - OM * PIN[y];
}

static inline bool precedenceSwap(const State& s, const Move& m) {
    int p1 = m.a, p2 = m.c, x = s.p[p1], y = s.p[p2];
    for (int z : succ[x]) {
        int q = s.pos[z];
        if (q > p1 && q <= p2) return false;
    }
    for (int z : pred[y]) {
        int q = s.pos[z];
        if (q >= p1 && q < p2) return false;
    }
    return true;
}

// Check position windows and precedence for a swap.
static inline bool feasibleSwap(const State& s, const Move& m) {
    int p1 = m.a, p2 = m.c, x = s.p[p1], y = s.p[p2];
    if (hi[x] < p2 || lo[y] > p1) return false;
    return precedenceSwap(s, m);
}

static inline void applySwap(State& s, const Move& m) {
    swap(s.p[m.a], s.p[m.c]);
    s.rebuild(m.a, m.c);
}

static inline int pickDist(RNG& rng) {
    if (N <= 1) return 1;
    uint64_t r = rng.next();
    uint32_t hi32 = (uint32_t)(r >> 32), lo32 = (uint32_t)r;
    int lim = (lo32 < 3435973837u) ? min(N - 1, 12) : (N - 1);
    return 1 + (int)(((uint64_t)hi32 * (uint32_t)lim) >> 32);
}

static vector<vector<int>> preferred;
static vector<int> PREF, PREFN;
// Approximate loss if each outgoing or incoming link has to take its next-best alternative.
static double res[505], bid[505], weight[505][505], alpha, bPrice, gammaX;
static int depth;
// Cheapest possible change in the interactions incident on u at a given slot.
// A forced predecessor is already left of u. Sort the savings of the others.
// The sum for two adjacent slots is convex too. It guides proposals only.
static double tax[505][505], toll;
static ll prof[505][505];
static int lowP[505], highP[505];

static void slotPrices() {
    for (int u = 0; u < N; u++) {
        int l = 0, n = 0;
        ll a[505];
        for (int v = 0; v < N; v++)
            if (u != v) {
                if (isAnc(u, v) || hi[v] <= lo[u])
                    ++l;
                else if (!isAnc(v, u) && lo[v] < hi[u])
                    a[n++] = O[v] * PIN[u] - O[u] * PIN[v];
            }
        sort(a, a + n);
        ll* p = prof[u];
        p[l] = 0;
        for (int k = 0; k < n; ++k) p[l + k + 1] = p[l + k] + a[k];
        int x = lowP[u] = max(l, lo[u]), y = highP[u] = min(l + n, hi[u]);
        ll base = *min_element(p + x, p + y + 1);
        for (int k = x; k <= y; k++) p[k] -= base;
    }
    for (int u = 0; u < N; u++)
        for (int v = 0; v < N; v++) {
            int l = max(lowP[u], lowP[v] - 1), r = min(highP[u], highP[v] - 1);
            if (l > r) {
                tax[u][v] = 1e5;
                continue;
            }
            auto f = [&](int k) { return prof[u][k] + prof[v][k + 1]; };
            while (l < r) {
                int m = (l + r) / 2;
                if (f(m + 1) < f(m))
                    l = m + 1;
                else
                    r = m;
            }
            tax[u][v] = INV_B * f(l);
        }
}

// Estimate a price for each outgoing and incoming link. Used to rank candidates.
static void edgePrices(double t) {
    alpha = .72;
    bPrice = .55;
    gammaX = .48;
    depth = 4;
    for (int u = 0; u < N; ++u)
        for (int v = 0; v < N; ++v)
            weight[u][v] = canBeAdj(u, v) ? sv(u, v) * t - .002 * rv(u, v) - toll * tax[u][v] : -1e9;
    for (int pass = 0; pass < depth; ++pass) {
        for (int i = 0; i < N; ++i) {
            double best = -1e6, second = best;
            for (int j = 0; j < N; ++j) {
                double q = pass % 2 ? weight[j][i] - res[j] : weight[i][j] - bid[j];
                if (q > best)
                    second = best, best = q;
                else if (q > second)
                    second = q;
            }
            if (best < -10) best = 0;
            if (second < -10) second = best;
            double& x = pass % 2 ? bid[i] : res[i];
            x = .55 * x + .45 * (bPrice * second + (1 - bPrice) * best);
        }
    }
}

static void alternatives(const State& s) {
    for (int pass = 0; pass < 2; ++pass) {
        for (int i = 0; i < N; ++i) {
            double best = -1e6;
            for (int j = 0; j < N; ++j) {
                if (s.pos[pass % 2 ? i : j] == 1 + s.pos[pass % 2 ? j : i]) continue;
                double q = pass % 2 ? weight[j][i] - res[j] : weight[i][j] - bid[j];
                best = max(q, best);
            }
            if (best < -10) continue;
            double& x = pass % 2 ? bid[i] : res[i];
            x = (x + best) * .5;
        }
    }
}

// Shortlist the most promising successors of each agent.
static void makeCandidates() {
    preferred.assign(N, {});
    for (int a = 0; a < N; ++a) {
        auto& row = preferred[a];
        for (int b = 0; b < N; ++b)
            if (canBeAdj(a, b)) row.push_back(b);
        int count = min(24, int(row.size()));
        partial_sort(row.begin(), row.begin() + count, row.end(), [&](int x, int y) {
            return weight[a][x] - alpha * bid[x] > weight[a][y] - alpha * bid[y];
        });
        row.resize(count);
    }
    PREF.assign((size_t)N * 24, 0);
    PREFN.assign(N, 0);
    for (int a = 0; a < N; ++a) {
        PREFN[a] = (int)preferred[a].size();
        copy(preferred[a].begin(), preferred[a].end(), PREF.begin() + (size_t)a * 24);
    }
}

// Successor links taken from recent good orders.
struct LinkHistory {
    int next[505][16];
    unsigned char pool[505][16][16], options[505][16];

    void indexRows() {
        for (int i = 0; i < N; i++)
            for (int j = 0; j < count; j++) {
                int n = 0;
                for (int k = 0; k < count; k++)
                    if (next[i][k] >= 0 && next[i][k] != next[i][j]) pool[i][j][n++] = k;
                options[i][j] = n;
            }
    }

    int alternative(int i, int j, unsigned seed) {
        int n = options[i][j];
        return n ? pool[i][j][(seed * n) >> 8] : j;
    }

    int count = 0, slot = 0;

    void save(const State& s) {
        for (int i = 0; i < N; ++i) next[s.p[i]][slot] = s.at(i + 1);
        slot = (slot + 1) & 15;
        count = min(count + 1, 16);
        indexRows();
    }
};

static LinkHistory recent;
static int coalFwd[505], coalBwd[505];
static int trust[505], active[505], na;
static int rare, activeP;
static double conf, prior;

// Split the order into runs of strong links that should move together.
static void updateCoalitions(const State& s, RNG& rng) {
    if (N < 4) return;
    static double ev[505], tmp[505];
    for (int i = 0; i + 1 < N; ++i) {
        int a = s.p[i], b = s.p[i + 1];
        ev[i] = sv(a, b) * s.invQG - .002 * rv(a, b);
        int freq = 0;
        for (int j = 0; j < recent.count; j++) freq += recent.next[a][j] == b;
        trust[a] = freq;
        ev[i] += conf * (.001 + 40 * s.invQG) * freq / 16.;
        tmp[i] = ev[i];
    }
    na = 0;
    trust[s.p.back()] = 0;
    for (int j = 0; j < N; j++)
        if (trust[j] < rare) active[na++] = j;
    int qidx = ((N - 1) * 58) / 100;
    nth_element(tmp, tmp + qidx, tmp + (N - 1));
    double thr = tmp[qidx];
    int start = 0;
    for (int i = 0; i < N; ++i) {
        if (i + 1 == N || ev[i] < thr || i - start + 1 >= 16 || !rng.range(16)) {
            for (int k = start; k <= i; ++k) {
                coalFwd[s.p[k]] = i - k + 1;
                coalBwd[s.p[k]] = k - start + 1;
            }
            start = i + 1;
        }
    }
}

static int BADA[505], BADN = 0;
static double BESTV[505];

// Find the weakest links in the current order.
static void refreshBad(const State& s) {
    static pair<double, int> key[505];
    int n = 0;
    for (int k = 0; k + 1 < N; ++k) {
        int a = s.p[k], b = s.p[k + 1];
        double v = sv(a, b) * s.invQG - .002 * rv(a, b);
        key[n++] = {v - max(v, BESTV[a]) - gammaX * bid[b], a};
    }
    BADN = max(1, min(n, N / 10));
    nth_element(key, key + BADN - 1, key + n);
    for (int i = 0; i < BADN; ++i) BADA[i] = key[i].second;
}

// Draw a random candidate move.
static bool propose(const State& s, RNG& rng, Move& m, unsigned shortlist = 0) {
    uint64_t r0 = rng.next();
    uint32_t b0 = (uint32_t)(r0 >> 32), b1 = (uint32_t)r0;
    if (N >= 5 && b0 < (shortlist ? 3650722201u : 2018634629u)) {
        int x = (int)(((uint64_t)b1 * (uint32_t)N) >> 32), y;
        {
            const int xb = s.pos[BADA[((b1 >> 16) * (uint32_t)BADN) >> 16]],
                      msk = -(int)((BADN != 0) & ((b1 & 0xFFFFu) < 16384u));
            x = (xb & msk) | (x & ~msk);
        }
        const int px = s.p[x];
        const uint32_t cs = min(shortlist ? shortlist : 24u, (uint32_t)PREFN[px]);
        uint64_t r1 = rng.next();
        int prefDir = 0;
        if (shortlist && recent.count >= 4 && (r1 >> 32) < 1073741824u) {
            int v = recent.next[px][rng.range(recent.count)];
            if (v < 0) return false;
            y = s.pos[v];
        } else if (!cs || (uint32_t)(r1 >> 32) < 687194767u)
            y = (int)(((uint64_t)(uint32_t)r1 * (uint32_t)N) >> 32);
        else {
            uint32_t k1 = 1u + (uint32_t)(((uint64_t)(uint32_t)r1 * cs) >> 32);
            int entry = PREF[(size_t)px * 24 + rng.range((int)k1)];
            y = s.pos[entry & 0xFFFF];
            prefDir = entry >> 16;
        }
        if (y == x || y == x + 1) return false;
        uint64_t r2 = rng.next();
        int glim = (shortlist || (uint32_t)(r2 >> 32) < 2576980378u) ? min(6, N) : N;
        int gap = 1 + (int)(((uint64_t)(uint32_t)r2 * (uint32_t)glim) >> 32);
        const bool lt = x < y;
        bool sd = (r2 & 1ULL) != 0;
        if (prefDir && ((r2 >> 40) & 3ULL)) sd = (prefDir == 2);
        if (shortlist && ((r2 >> 42) & 7ULL) < 3ULL) {
            int clen = sd ? coalFwd[s.p[y]] : coalBwd[px];
            gap = clen;
        }
        int a1 = sd ? x + 1 : max(0, x - gap + 1), b1p = sd ? y : x + 1,
            c1 = sd ? min(N - 1, y + gap - 1) : y - 1;
        int b2 = sd ? min(x, y + gap) : max(y + 1, x - gap + 1);
        m.type = 0;
        m.a = lt ? a1 : y;
        m.b = lt ? b1p : b2;
        m.c = lt ? c1 : x;
        deltaBlock(s, m);
        return true;
    }
    if (N >= 3 && b1 < 1073741824u) {
        int p1 = rng.range(N), d = 1 + pickDist(rng), p2 = p1 + d;
        if (p2 >= N) return false;
        m.type = 1;
        m.a = p1;
        m.c = p2;
        m.b = -1;
        deltaSwap(s, m);
        return true;
    }
    uint32_t rl = (uint32_t)(rng.next() >> 32);
    int len = 1 + (rl >= 2362232013u) + (rl >= 3435973837u);
    if (rl >= 3951369912u) len = 4 + rng.range(5);
    int d = pickDist(rng), i = rng.range(N);
    const bool fw = (rng.next() & 1ULL) != 0;
    m.type = 0;
    m.a = fw ? i : i - d;
    m.b = fw ? i + len : i;
    m.c = fw ? i + len + d - 1 : i + len - 1;
    if (m.a < 0 || m.b <= m.a || m.c < m.b || m.c >= N) return false;
    deltaBlock(s, m);
    return true;
}

static inline bool four(const State& s, RNG& rng, Move& m, int width, int bias) {
    uint64_t r = rng.next();
    int x = rng.range(N), y;
    if ((r & 7) < 2 && BADN) x = s.pos[BADA[rng.range(BADN)]];
    int u = s.p[x];
    if ((r & 24) && PREFN[u])
        y = s.pos[PREF[24 * u + rng.range(1 + rng.range(min(12, PREFN[u])))] & 65535];
    else if ((r & 32) && recent.count >= 4) {
        int v = recent.next[u][rng.range(recent.count)];
        if (v < 0) return false;
        y = s.pos[v];
    } else
        y = rng.range(N);
    if (y == x || y == x + 1) return false;
    int a = min(x + 1, y), c = max(x + 1, y);
    int p = 1 + rng.range(width), q = 1 + rng.range(width);
    if ((r & 192) == 0) p = coalFwd[s.p[y]], q = coalBwd[u];
    if (((r >> 12) & 15) < (unsigned)bias) q = p;
    int b, d;
    if (r & 512) {
        b = a;
        d = c;
        a -= p;
        c -= q;
    } else
        b = a + p, d = c + q;
    if (a < 0 || b >= c || d > N) return false;
    m.type = 2;
    m.a = a;
    m.b = b;
    m.c = d - 1;
    m.j = c;
    // Two crossed pairs of cuts, including the sentinel endpoints.
    auto cross = [&](int i, int j) {
        int x = s.at(i - 1), y = s.at(j - 1), v = s.at(i), w = s.at(j);
        uint32_t l = sr(x, v), h = sr(y, w), t = sr(x, w), z = sr(y, v);
        m.dGi += int((t & 131071) + (z & 131071)) - int((l & 131071) + (h & 131071));
        m.dEi += int((t >> 17) + (z >> 17)) - int((l >> 17) + (h >> 17));
    };
    cross(a, c);
    cross(b, d);
    m.dC = (s.PO[d] - s.PO[b]) * (s.PP[c] - s.PP[a]) - (s.PP[d] - s.PP[b]) * (s.PO[c] - s.PO[a]);
    return true;
}

static inline bool fourPrec(const State& s, const Move& m) {
    int a = m.a, b = m.b, c = m.j, d = m.c + 1;
    for (int k = a; k < b; k++)
        for (int v : succ[s.p[k]])
            if (s.pos[v] >= b && s.pos[v] < d) return false;
    for (int k = c; k < d; k++)
        for (int v : pred[s.p[k]])
            if (s.pos[v] >= b && s.pos[v] < c) return false;
    return true;
}

static inline bool fourFeas(const State& s, const Move& m) {
    int a = m.a, b = m.b, c = m.j, d = m.c + 1;
    for (int k = a; k < b; k++)
        if (k + d - b > hi[s.p[k]]) return false;
    for (int k = c; k < d; k++)
        if (k + a - c < lo[s.p[k]]) return false;
    int step = d - c - (b - a);
    if (step)
        for (int k = b; k < c; k++)
            if (k + step < lo[s.p[k]] || k + step > hi[s.p[k]]) return false;
    return fourPrec(s, m);
}

static void fourApply(State& s, const Move& m) {
    int a = m.a, b = m.b, c = m.j, d = m.c + 1;
    int temp[505];
    auto p = s.p.data();
    copy(p + a, p + b, temp);
    copy(p + c, p + d, temp + (b - a));
    memmove(p + a + (d - c), p + b, (c - b) * sizeof(int));
    copy(temp, temp + (b - a), p + d - (b - a));
    copy(temp + (b - a), temp + (b - a) + (d - c), p + a);
    s.rebuild(a, d - 1);
}

static inline bool feasibleMove(const State& s, const Move& m) {
    return m.type == 2 ? fourFeas(s, m) : m.type == 0 ? feasibleBlock(s, m) : feasibleSwap(s, m);
}

static inline void applyMove(State& s, const Move& m) {
    if (m.type == 2)
        fourApply(s, m);
    else if (m.type == 0)
        applyBlock(s, m);
    else
        applySwap(s, m);
    s.cost += m.dC;
    s.Gi += m.dGi;
    s.Ei += m.dEi;
    s.syncGE();
}

static inline double deltaF(const State& s, const Move& m, int phase, double price = 1.) {
    if (phase == 0) return -(double)m.dC * INV_B;
    const double v =
        dlogqFast(s.G, s.invQG, (double)m.dGi * .001) - price * (double)m.dC * INV_B - (double)m.dEi * 2e-6;
    return (s.cost + m.dC > B && m.dC > 0) ? -numeric_limits<double>::infinity() : v;
}

// Choose a starting temperature from the average loss of sampled bad moves.
static double estimateT0(const State& s, RNG& rng, int phase) {
    double sum = 0;
    int cnt = 0;
    for (int it = 0; it < 4000 && cnt < 600; it++) {
        Move m;
        if (!propose(s, rng, m)) continue;
        double d = deltaF(s, m, phase);
        if (d < 0 && isfinite(d)) {
            sum += -d;
            cnt++;
        }
    }
    return cnt ? (sum / cnt) / .9 : 1e-6;
}

static State BEST;
static double BEST_F = -numeric_limits<double>::infinity();

// Record the order if it is within budget and beats the best so far.
static void offerBest(const State& s) {
    if (s.cost > B) return;
    double f = s.F();
    if (f > BEST_F) {
        BEST_F = f;
        BEST = s;
    }
}

// Anneal on cost alone until the order fits the budget.
static void budgetPhase(State& s, RNG& rng, double deadline) {
    State cheapest = s;
    double T0 = estimateT0(s, rng, 0), T = T0, invT = 1. / T, start = elapsed();
    for (long it = 0; s.cost > B; it++) {
        if ((it & 255) == 0) {
            double t = elapsed();
            if (t > deadline) break;
            double frac = (t - start) / max(1e-9, deadline - start);
            T = T0 * pow(1e-4, frac);
            invT = 1. / T;
        }
        Move m;
        if (!propose(s, rng, m)) continue;
        double d = deltaF(s, m, 0);
        if (d < 0 && rng.uni() >= fastAccept(d * invT)) continue;
        if (!feasibleMove(s, m)) continue;
        applyMove(s, m);
        if (s.cost < cheapest.cost) cheapest = s;
    }
    s = std::move(cheapest);
}

// Soft charges for agents placed outside their position windows during the search.
struct WindowPenalty {
    static constexpr int forbidden = 1000000;
    bool freeAll = false;
    int total = 0, prefix[505] = {}, D[505], multiplier[505];
    alignas(32) int16_t LOK[528]{}, HIK[528]{}, weight[528]{};

    void adjust(const State& s) {
        for (int k = 0; k < N; ++k) {
            int& w = multiplier[s.p[k]];
            w = clamp(w + (D[k] ? 2 : -1), 4, 20);
        }
        init(s);
        for (int k = 0; k < N; ++k) prefix[k + 1] = prefix[k] + D[k];
        total = prefix[N];
    }

    static int distance(int v, int k) { return max({0, lo[v] - k, k - hi[v]}); }

    void refresh(const State& s, int k) {
        int v = s.p[k];
        LOK[k] = lo[v] - k;
        HIK[k] = k - hi[v];
        weight[k] = multiplier[v];
        D[k] = weight[k] * distance(v, k);
    }

    void init(const State& s) {
        for (int k = 0; k < N; ++k) refresh(s, k);
    }

    int before(const Move& m) const { return total ? prefix[m.c + 1] - prefix[m.a] : 0; }

    // The long part of a rotation is usually shifted only one to four
    // slots. Check eight positions in signed 16-bit lanes. First check
    // the upper bound on displacement, then the weighted charge. When
    // no debt is incurred there is no need for a horizontal sum.
    using V = short __attribute__((__vector_size__(16)));

    template <class Reject>
    bool run(int from, int to, int sh, int& diff, Reject& reject) const {
        if (from > to) return true;
        int i = from;
        static const V id = {0, 1, 2, 3, 4, 5, 6, 7};
        V sum{}, zero{};
        auto load = [](const int16_t* p) {
            V v;
            memcpy(&v, p, sizeof v);
            return v;
        };
        for (; i <= to; i += 8) {
            V x = load(LOK + i) - short(sh), y = load(HIK + i) + short(sh);
            V d = x > y ? x : y;
            d = d > zero ? d : zero;
            if (i + 7 > to) d &= id <= short(to - i);
            V stop = d > short(8);
            if (__builtin_memcmp(&stop, &zero, sizeof stop)) return false;
            sum += d * load(weight + i);
        }
        diff += sum[0] + sum[1] + sum[2] + sum[3] + sum[4] + sum[5] + sum[6] + sum[7];
        return !reject(diff);
    }

    template <class Reject>
    int delta(const State& s, const Move& m, int old, Reject reject) const {
        if (freeAll) return 0;
        const int a = m.a, b = m.b, c = m.c;
        if (m.type == 2) {
            int j = m.j, d = c + 1, z = -old;
            if (!run(a, b - 1, d - b, z, reject) || !run(j, c, a - j, z, reject) ||
                !run(b, j - 1, d - j - b + a, z, reject))
                return forbidden;
            return z;
        }
        if (m.type) {
            int x = s.p[a], y = s.p[c], u = distance(x, c), v = distance(y, a);
            if (max(u, v) > 8) return forbidden;
            return weight[a] * u + weight[c] * v - D[a] - D[c];
        }
        int diff = -old;
        if (HIK[a] + c - b + 1 > 8 || LOK[b] + b - a > 8) return forbidden;
        if (!run(a, b - 1, c - b + 1, diff, reject) || !run(b, c, a - b, diff, reject)) return forbidden;
        return diff;
    }

    void update(const State& s, const Move& m, int diff) {
        if (freeAll) return;
        const int was = total;
        total += diff;
        const int a = m.a, c = m.c;
        if (m.type == 1) {
            refresh(s, a);
            refresh(s, c);
        } else
            for (int k = a; k <= c; ++k) refresh(s, k);
        // Only the changed interval requires a serial prefix calculation.
        // Every later prefix differs from its old value by exactly diff.
        if (total) {
            for (int k = was ? a : 0; k <= (was ? c : N - 1); ++k) prefix[k + 1] = prefix[k] + D[k];
            if (was && diff)
                for (int k = c + 2; k <= N; k++) prefix[k] += diff;
        }
    }
};

static double rent;
// Reprice outgoing arcs using scarcity, displacement and edge survival.
static const double blend = .253, alive = 1.29, valuePrice = 1.16;
static const double drop = 2.4;

static void rerank(const State& s, int u) {
    int i = s.pos[u], count = 0;
    double r = 1. / (.001 + 38 * min(.01, s.invQG));
    double key[24], scale = .002 + 100. * s.invQG;
    int* row = PREF.data() + 24 * u;
    for (int v : preferred[u]) {
        int j = s.pos[v], p = s.at(j - 1);
        double join = sv(u, v) * s.invQG - .002 * rv(u, v), lost = sv(p, v) * s.invQG - .002 * rv(p, v);
        int dv = WindowPenalty::distance(v, i + (i < j)), du = WindowPenalty::distance(u, j - (i < j));
        ll dCv, dCu;
        if (i < j) {
            ll om = s.PO[j] - s.PO[i + 1], pm = s.PP[j] - s.PP[i + 1];
            dCv = O[v] * pm - PIN[v] * om;
            dCu = om * PIN[u] - pm * O[u];
        } else {
            ll om1 = s.PO[i + 1] - s.PO[j + 1], pm1 = s.PP[i + 1] - s.PP[j + 1], om2 = s.PO[i] - s.PO[j],
               pm2 = s.PP[i] - s.PP[j];
            dCv = om1 * PIN[v] - pm1 * O[v];
            dCu = O[u] * pm2 - PIN[u] * om2;
        }
        double penV = scale * min(.5, .06 * dv) + clamp(.65 * double(dCv) * INV_B, -.5 * scale, 2. * scale);
        double penU = scale * min(.5, .06 * du) + clamp(.65 * double(dCu) * INV_B, -.5 * scale, 2. * scale);
        int entry = ((penV <= penU ? 2 : 1) << 16) | v;
        double forgone = p < 0 ? 0 : lost - res[p];
        double value = join - rent * tax[u][v] - gammaX * forgone - (1 - gammaX) * bid[v] * alpha -
                       min(penV, penU) - scale * (.25 * abs(i - j) / N);
        if (p >= 0) value -= prior * scale * (trust[p] / 16.);
        if (v == preferred[u].front()) value += .35 * scale;
        double z = join * r, reg = z - (bid[v] + res[u]) * r, di = abs(i + 1 - j), fee = r * tax[u][v];
        double pu = dCu * (r * INV_B), pv = dCv * (r * INV_B);
        double place = clamp(min(pu + .1 * du, pv + .1 * dv), -1., 3.);
        double win = .29 * min(8., .2 * min(du, dv)) - .74 * min(1., .2 * du) - .54 * min(1., .2 * dv);
        double fresh = 1.9 * z + 3.02 * reg - 1.16 * max(0., reg) - 1.18 * forgone * r - 1.37 * min(1., fee);
        fresh +=
            win - .4 * min(5., di / 60) + .41 * (di < 12) - .16 * (i > j) + .51 * (v == preferred[u].front());
        fresh -= alive * (p >= 0 ? trust[p] / 16. : 0.);
        fresh -= valuePrice * (.39 * clamp(pu, -1., 3.) + .25 * clamp(pv, -1., 3.) -
                               .24 * clamp(min(pu, pv), -1., 2.) + .71 * place + .51 * clamp(place, 0., 2.));
        value = (1. - blend) * value * (r * 4.9) + blend * fresh - drop * (i + 1 == j);
        int k = count++;
        while (k && key[k - 1] < value) {
            key[k] = key[k - 1];
            row[k] = row[k - 1];
            --k;
        }
        key[k] = value;
        row[k] = entry;
    }
}

static double initialExtraPrice(const State& s) {
    double sum = .0;
    for (int v = 0; v < N; ++v) sum += abs(double(O[v]) * s.PP[N] - double(PIN[v]) * s.PO[N]) * INV_B;
    return clamp(.003 * N / (sum + .1), .45, 4.);
}

static int tableQ[505][32], slotsQ[25][32];
// A sum of three gains fits in 19 bits. Three risks fit in 12 bits.
static uint32_t junction[505][505];

static void fillQ(int u, unsigned sh) {
    int cs = min(sh, (unsigned)PREFN[u]);
    for (int i = 0; i < 32; ++i) {
        int h = slotsQ[cs][i];
        tableQ[u][i] = cs ? PREF[u * 24 + h] : u;
    }
}

static void initQ(unsigned sh) {
    for (int i = 0; i <= N; i++) junction[i][N] = junction[N][i] = 0;
    for (int k = 1; k <= 24; ++k) {
        double prob = 0, g = 0;
        int j = 0;
        for (int i = 1; i <= k; ++i) g += 1. / i;
        for (int i = 0; i < k; ++i) {
            prob += g / k;
            g -= 1. / (i + 1);
            while (j < 32 && (j + .5) < 32 * prob) slotsQ[k][j++] = i;
        }
    }
    for (int u = 0; u < N; ++u) {
        fillQ(u, sh);
        for (int v = 0; v < N; ++v) junction[u][v] = (sr(u, v) & 131071) + ((sr(u, v) >> 17) << 19);
    }
}

static int oldP = 2, GAP = 6, coalP = 3;

static inline bool quick(const State& s, RNG& rng, Move& m) {
    uint64_t r = rng.next();
    int u = int((uint64_t(uint32_t(r)) * N) >> 32);
    if (int(r >> 56 & 15) < activeP && na)
        u = active[((r >> 16 & 65535) * na) >> 16];
    else if ((r & 3) == 0 && BADN)
        u = BADA[((r >> 16 & 65535) * BADN) >> 16];
    int id = 0, x = s.pos[u], e = tableQ[u][(r >> 35) & 31];
    int v = e & 65535;
    if (int((r >> 47) & 7) < oldP && recent.count >= 4) {
        id = ((r >> 56) * recent.count) >> 8;
        v = recent.next[u][id];
        if (v < 0 || s.at(x + 1) == v) {
            id = recent.alternative(u, id, (r >> 4) & 255);
            v = recent.next[u][id];
            if (v < 0) return false;
        }
        e = v;
    }
    int y = s.pos[v];
    if (y == x || y == x + 1) return false;
    bool left = x < y;
    bool side = ((e >> 16) && ((r >> 40) & 3)) ? bool(e >> 17) : bool(r >> 42 & 1);
    int gap = 1 + int(((r >> 50 & 65535) * GAP) >> 14);
    if (int((r >> 43) & 7) < coalP) gap = side ? coalFwd[v] : coalBwd[u];
    {
        if (side ? (x + int(left) < lo[v] - 8 || x + int(left) > hi[v] + 8)
                 : (y - int(left) < lo[u] - 8 || y - int(left) > hi[u] + 8))
            return false;
    }
    // Retain as much of the agreeing path as the move can carry.
    if (!(e >> 16) && oldP > int(r >> 47 & 7) && recent.count >= 4) {
        int ref = id;
        gap = 1;
        if (side) {
            while (y + gap < N && recent.next[s.p[y + gap - 1]][ref] == s.p[y + gap]) ++gap;
        } else {
            while (x >= gap && recent.next[s.p[x - gap]][ref] == s.p[x + 1 - gap]) ++gap;
        }
    }
    int z = side ? y + gap : x + 1 - gap;
    int a = m.a = left ? min(x + 1, max(0, z)) : y;
    int b = m.b = left ? (side ? y : x + 1) : min(x, max(y + 1, z));
    int c = left ? max(y, min(N, z)) : x + 1;
    m.c = c - 1;
    int i = a ? s.p[a - 1] : N, j = s.p[b - 1], k = s.p[c - 1], A = s.p[a], D = s.p[b],
        C = c == N ? N : s.p[c];
    uint32_t g = junction[i][D] + junction[j][C] + junction[k][A],
             h = junction[i][A] + junction[j][D] + junction[k][C];
    m.dGi = int(g & 524287) - int(h & 524287);
    m.dEi = int(g >> 19) - int(h >> 19);
    m.dC = (s.PO[c] - s.PO[b]) * (s.PP[b] - s.PP[a]) - (s.PP[c] - s.PP[b]) * (s.PO[b] - s.PO[a]);
    return true;
}

// A pair of cuts gets a score without choosing the lengths yet. Search
// forward and backward for an interleaving pair that restores connectivity.
static int crossed[505][6], xc[505], scan;
static double term, edgeScale;
static int16_t merit[505][505];

static inline int crossVal(const State& s, int a, int c) {
    int u = s.p[a - 1], v = s.p[c - 1], x = s.p[a], y = s.p[c];
    return merit[u][y] + merit[v][x] - merit[u][x] - merit[v][y];
}

static void pairCuts(const State& s, int u) {
    int a = s.pos[u] + 1, n = 0, k[6];
    if (a < N)
        for (int z = 0; z < PREFN[u]; z++) {
            int b = s.pos[PREF[24 * u + z] & 65535];
            int d = abs(b - a);
            if (!b || d < 2) continue;
            int v = s.p[b - 1], x = s.p[a], y = s.p[b];
            int A = WindowPenalty::distance(x, b) + WindowPenalty::distance(y, a);
            int B = WindowPenalty::distance(u, b - 1) + WindowPenalty::distance(v, a - 1);
            int g = crossVal(s, a, b) - int(term * 28000 * (double(d) / N + .16 * min(9, min(A, B))));
            if (n >= 6 && g <= k[5]) continue;
            int t = min(n, 5);
            while (t && k[t - 1] < g) k[t] = k[t - 1], crossed[u][t] = crossed[u][t - 1], --t;
            k[t] = g;
            crossed[u][t] = y;
            n = min(6, n + 1);
        }
    xc[u] = n;
}

static inline bool braid(const State& s, RNG& r, Move& m, int width, int bias) {
    int u = r.range(N), x = s.pos[u] + 1;
    if (!xc[u] || x >= N) return false;
    int y = s.pos[crossed[u][r.range(1 + r.range(xc[u]))]];
    if (x > y) swap(x, y);
    if (!x || x + 1 >= y) return false;
    int a = 0, b = 0, c = 0, d = 0;
    double best = -1e99;
    for (int j = 0; j < scan; j++) {
        uint64_t w = r.next();
        int i = 1 + int(((w >> 32) * width) >> 32);
        int k = (w & 15) < (unsigned)bias ? i : 1 + int(((w >> 8 & 65535) * width) >> 16);
        int A = x - (w & 16 ? i : 0), C = y - (w & 16 ? k : 0), B = A + i, D = C + k;
        if (!A || A < 0 || B >= C || D >= N) continue;
        int f = w & 16 ? crossVal(s, A, C) : crossVal(s, B, D);
        ll cost = (s.PO[D] - s.PO[B]) * (s.PP[C] - s.PP[A]) - (s.PP[D] - s.PP[B]) * (s.PO[C] - s.PO[A]);
        double q = f - cost * edgeScale;
        if (q > best) best = q, a = A, b = B, c = C, d = D, m.dC = cost;
    }
    if (!a) return false;
    m.type = 2;
    m.a = a;
    m.b = b;
    m.c = d - 1;
    m.j = c;
    auto add = [&](int i, int j) {
        int x = s.p[i - 1], y = s.p[j - 1], v = s.p[i], w = s.p[j];
        uint32_t l = sr(x, v), h = sr(y, w), t = sr(x, w), z = sr(y, v);
        m.dGi += int((t & 131071) + (z & 131071)) - int((l & 131071) + (h & 131071));
        m.dEi += int((t >> 17) + (z >> 17)) - int((l >> 17) + (h >> 17));
    };
    add(a, c);
    add(b, d);
    return true;
}

// Rotating three cuts i -> j -> k -> i. Once i and j are fixed, the
// cost change for every valid k is the same linear form on prefix sums.
static double coins[4096];
static int multiK, nShift;

static inline bool fan(const State& s, RNG& r, Move& m, double invT, double price, double slack,
                       double& carry) {
    uint64_t a = r.next(), b = r.next();
    int u = int((uint64_t(uint32_t(a)) * N) >> 32);
    if (int(a >> 56 & 15) < activeP && na)
        u = active[((a >> 16 & 65535) * na) >> 16];
    else if (!(a & 3) && BADN)
        u = BADA[((a >> 16 & 65535) * BADN) >> 16];
    int i = s.pos[u] + 1, e = tableQ[u][a >> 35 & 31], v = e & 65535;
    if (int(a >> 46 & 7) < oldP && recent.count >= 4) {
        v = recent.next[u][(a >> 56) * recent.count >> 8];
        if (v < 0) return false;
        e = v;
    }
    int j = s.pos[v];
    if (i == j || i - 1 == j) return false;
    bool side = e >> 16 && (a >> 40 & 3) ? bool(e >> 17) : bool(a >> 42 & 1);
    if (side ? WindowPenalty::distance(v, i - (i > j)) > 8 : WindowPenalty::distance(u, j - (i <= j)) > 8)
        return false;
    int x = i == N ? N : s.p[i], y = !j ? N : s.p[j - 1];
    ll q = s.PO[j] - s.PO[i], p = s.PP[j] - s.PP[i];
    double P = INV_B * price * p, Q = INV_B * price * q;
    int gap =
        int(a >> 43 & 7) < coalP ? (side ? coalFwd[v] : coalBwd[u]) : 1 + int(((a >> 50) * nShift) >> 14);
    int mn = i < j ? (side ? j + 1 : 0) : j + 1, mx = i < j ? (side ? N : i - 1) : i - 1;
    if (mn > mx) return false;
    int k = side ? min(mx, j + gap) : max(mn, i - gap);
    uint32_t l = junction[u][v], h = junction[u][x] + junction[y][v];
    const double scale = s.invQG * .001;
    double th = 1 / invT, best = 0;
    int kept = -1;
    for (int t = 0; t < multiK; t++) {
        int w = k + (side ? t : -t);
        if (w > mx || w < mn) w = side ? mn + t - 1 : mx - t + 1;
        if (w < mn || w > mx) break;
        int o = w ? s.p[w - 1] : N, d = w < N ? s.p[w] : N;
        uint32_t ge = l + junction[y][d] + junction[o][x], old = h + junction[o][d];
        int dg = int(ge & 524287) - int(old & 524287), dr = int(ge >> 19) - int(old >> 19);
        double coin = coins[b & 4095] * th;
        double z = slack + dg * scale - dr * 2e-6 - (s.PO[w] - s.PO[i]) * P + (s.PP[w] - s.PP[i]) * Q + coin;
        if (z > best) {
            best = z;
            carry = coin;
            kept = w;
            m.dGi = dg;
            m.dEi = dr;
            break;
        }
        b >>= 12;
    }
    if (kept < 0) return false;
    k = kept;
    m.a = min({i, j, k});
    m.c = max({i, j, k}) - 1;
    m.b = i + j + k - m.a - m.c - 1;
    m.dC = (s.PO[k] - s.PO[i]) * p - (s.PP[k] - s.PP[i]) * q;
    return true;
}

// For an attempted exchange X Y, move X to the right, appending its
// descendants in Y in their original order. Or pull Y and its prerequisites
// left. The complement of a filter is an ideal, so no edge is inverted.
static int maxBlock, extendC;

static bool lift(State& s, const Move& m, WindowPenalty& w, double coin, double price, double pressure,
                 RNG& r) {
    int a = m.a, b = m.b, c = m.c + 1;
    bool right = b - a < c - b;
    if (min(b - a, c - b) > 4 || c - a < 3) return false;
    uint64_t keep[8] = {};
    auto& row = right ? DESC_BS : ANC_BS;
    auto add = [&](int v) {
        auto* p = &row[ANC_W * v];
        for (int z = 0; z < ANC_W; z++) keep[z] |= p[z];
    };
    int l = right ? b : a, h = right ? c : b;
    for (int k = right ? a : b; k < (right ? b : c); k++) add(s.p[k]);
    int p[505], t[505], n = 0, f = 0;
    bool spread = extendC && r.range(16) < extendC;
    int prev = -1;
    for (int d = 0; d < h - l; d++) {
        int k = right ? l + d : h - d - 1, x = s.p[k];
        bool force = keep[x >> 6] >> (x & 63) & 1;
        if (!force && spread && k == prev) {
            force = true;
            add(x);
        }
        if (force) {
            if (n >= maxBlock) return false;
            t[n++] = x;
            if (spread && ((right ? coalFwd[x] : coalBwd[x]) > 1)) prev = k + (right ? 1 : -1);
        } else
            p[a + f++] = x;
    }
    if (!n || !f) return false;
    if (right) {
        copy(s.p.begin() + a, s.p.begin() + b, p + a + f);
        copy(t, t + n, p + c - n);
    } else {
        reverse(p + a, p + a + f);
        copy_backward(p + a, p + a + f, p + c);
        reverse_copy(t, t + n, p + a);
        copy(s.p.begin() + b, s.p.begin() + c, p + a + n);
    }
    int dg = 0, de = 0, delta = -w.before(m), u = s.at(a - 1), v = u;
    ll po = s.PO[a], dc = 0;
    for (int i = a; i <= c; i++) {
        int x = i == c ? s.at(c) : p[i], y = s.at(i);
        uint32_t j = sr(u, x), k = sr(v, y);
        dg += int(j & 131071) - int(k & 131071);
        de += int(j >> 17) - int(k >> 17);
        u = x;
        v = y;
        if (i == c) break;
        int d = WindowPenalty::distance(x, i);
        if (d > 8) return false;
        delta += d * w.multiplier[x];
        dc += (po - s.PO[s.pos[x]]) * PIN[x];
        po += O[x];
    }
    if (s.cost + dc > B || dg * .001 * s.invQG - de * 2e-6 - price * dc * INV_B + coin <= pressure * delta)
        return false;
    copy(p + a, p + c, s.p.begin() + a);
    s.rebuild(a, c - 1);
    s.cost += dc;
    s.Gi += dg;
    s.Ei += de;
    s.syncGE();
    w.update(s, m, delta);
    return true;
}

// Given a directed block, rank each admissible insertion gap using two new
// links, the lost link and the affine cost line of the block's two totals.
static double shock[65536], therm, baseNoise;
static int lenG, keepG;

static bool heatBath(const State& s, RNG& r, Move& m, double invT, double price, double pressure,
                     double& carry) {
    int a = (BADN && r.range(4) == 0) ? (s.pos[BADA[r.range(BADN)]] + 1) % N : r.range(N);
    int len = min(N - a, r.range(16) < keepG ? coalFwd[s.p[a]] : 1 + r.range(lenG));
    int b = a + len, x = s.p[a], y = s.p[b - 1], lo0 = 0, hi0 = N - len;
    for (int i = a; i < b; i++) {
        int u = s.p[i];
        lo0 = max(lo0, lo[u] - i + a);
        hi0 = min(hi0, hi[u] - i + a);
        for (int v : pred[u])
            if (s.pos[v] < a) lo0 = max(lo0, s.pos[v] + 1);
        for (int v : succ[u])
            if (s.pos[v] >= b) hi0 = min(hi0, s.pos[v] - len);
    }
    if (lo0 > hi0) return false;
    int l = s.at(a - 1), h = s.at(b);
    auto value = [&](int i, int j) {
        uint32_t z = sr(i, j);
        return int(z & 131071) * s.invQG * .001 - int(z >> 17) * 2.e-6;
    };
    double alpha = price * INV_B * (s.PP[b] - s.PP[a]), beta0 = price * INV_B * (s.PO[b] - s.PO[a]);
    double c0 = value(l, x) + value(y, h) - value(l, h) - alpha * s.PO[a] + beta0 * s.PP[a];
    unsigned mask = r.next() & 65535;
    double T = therm / invT, ss = 0;
    int pos = -1;
    double best = c0 + T * baseNoise * shock[r.next() & 65535] - min(2.e-3, pressure * 8);
    for (int k = lo0; k <= hi0 + len; k++) {
        if ((k >= a && k <= b) || (k < a ? k : k - len) < lo0 || (k < a ? k : k - len) > hi0) continue;
        int i = s.at(k - 1), j = s.at(k);
        double z = value(i, x) + value(y, j) - value(i, j) - alpha * s.PO[k] + beta0 * s.PP[k];
        double nx = shock[(mask + k) & 65535] * T;
        if (z + nx > best) best = z + nx, pos = k, ss = nx;
    }
    if (pos < 0) return false;
    m.a = min(a, pos);
    m.c = max(b, pos) - 1;
    m.b = pos < a ? a : b;
    deltaBlock(s, m);
    carry = max(0., ss);
    return true;
}

// Rank the incoming alternatives by their contribution after charging the
// price of the origin. The current order supplies the outgoing alternatives.
static int invK, invQ[505][12], nr[505];

static void prepareIncoming() {
    for (int v = 0; v < N; v++) {
        int n = 0;
        double rank[12];
        for (int u = 0; u < N; u++) {
            if (weight[u][v] < -1e6) continue;
            double x = weight[u][v] - alpha * res[u];
            int t = min(11, n);
            if (n == 12 && x <= rank[11]) continue;
            while (t && x > rank[t - 1]) rank[t] = rank[t - 1], invQ[v][t] = invQ[v][t - 1], t--;
            rank[t] = x;
            invQ[v][t] = u;
            n = min(12, n + 1);
        }
        nr[v] = n;
    }
}

// Each recursion level applies one rotation and opens its weakest new
// link. A branch that still owes part of the original loss may continue
// through the best admissible extension. Only one descendant is explored
// per depth. Failure applies the inverse rotations in reverse order.
static int layers;
static double origin, extension, recovery;
static double weightR, limitR, pruneR, scal;
static array<ll, 3> oldKey[24];
static int prevDepth;
// Store the last failed attempt to use the new join from the end of
// the right block to the start of the left block. The key survives a
// shift of the whole interval. The value changes proposal ranking only.
static int tick, timeoutR;
static double caution;
static int dead[505][505];
static int nextK, stepK;

static inline void turn(State& s, WindowPenalty& w, const Move& m, int diff) {
    if (w.freeAll) {
        applyMove(s, m);
        return;
    }
    int *p = s.p.data() + m.a, x = m.b - m.a, y = m.c + 1 - m.b, t[505];
    if (x < y) {
        memcpy(t, p, sizeof(int) * x);
        memmove(p, p + x, sizeof(int) * y);
        memcpy(p + y, t, sizeof(int) * x);
    } else {
        memcpy(t, p + x, sizeof(int) * y);
        memmove(p + y, p, sizeof(int) * x);
        memcpy(p, t, sizeof(int) * y);
    }
    int was = w.total;
    w.total += diff;
    int start = was ? w.prefix[m.a] : 0;
    ll o = s.PO[m.a], r = s.PP[m.a];
    for (int k = m.a; k <= m.c; k++) {
        int v = s.p[k];
        auto& z = data0[v];
        s.pos[v] = k;
        s.PO[k + 1] = o += z.o;
        s.PP[k + 1] = r += z.p;
        int l = w.LOK[k] = z.e - k, h = w.HIK[k] = k - z.l, b = w.weight[k] = w.multiplier[v];
        w.D[k] = b * max(0, max(l, h));
        w.prefix[k + 1] = start += w.D[k];
    }
    if (w.total) {
        if (!was) fill(w.prefix + 1, w.prefix + m.a + 1, 0);
        if (!was)
            fill(w.prefix + m.c + 2, w.prefix + N + 1, start);
        else if (diff)
            for (int k = m.c + 2; k <= N; k++) w.prefix[k] += diff;
    }
    s.cost += m.dC;
    s.Gi += m.dGi;
    s.Ei += m.dEi;
    s.syncGE();
}

struct Chronicle {
    int parent[505][16], slot = 0;
    bool active = false;

    void index() {
        for (int u = 0; u < N; u++) fill_n(parent[u], 16, -1);
        for (int u = 0; u < N; u++)
            for (int t = 0; t < recent.count; t++) {
                int v = recent.next[u][t];
                if (v >= 0) parent[v][t] = u;
            }
    }

    struct Trio {
        int i, j, k;
    };

    int moves(const State& s, int g, Trio* dest, int opt) {
        if (!active || recent.count < 4) return 0;
        const int u = s.p[g - 1], v = s.p[g];
        int m = 0, l = 0, r = 0, old[4], out[4], t = slot;
        auto send = [&](int i, int j, int k) {
            if (i < j ? (k < i || k > j) : (k > j && k < i)) dest[m++] = {i, j, k};
        };
        if (++slot >= recent.count) slot = 0;
        auto add = [&](int i, int j, int t) {
            int a = s.p[i - 1], b = s.p[j];
            int h = i - 1, k = j + 1;
            h = max(0, i - coalBwd[a]), k = min(N, j + coalFwd[b]);
            send(i, j, k);
            send(i, j, h);
        };
        constexpr int each = 2;
        for (int z = 0; z < recent.count; z++) {
            t = (t + 1 == recent.count ? 0 : t + 1);
            int a = parent[v][t], b = recent.next[u][t];
            if (a == u || b == v) continue;
            int i = a == -1 ? -1 : s.pos[a] + 1, j = b == -1 ? -1 : s.pos[b];
            if (i == -1 && j == -1) continue;
            bool p = l < each && a != -1 && i != g + 1, q = r < each && b != -1 && j + 1 != g;
            for (int x = 0; x < l; x++)
                if (old[x] == a) p = false;
            for (int x = 0; x < r; x++)
                if (out[x] == b) q = false;
            if ((p || q) && a != -1 && b != -1 && i != g + 1 && j + 1 != g) send(g, j, i);
            if (p) {
                old[l++] = a;
                add(i, g, t);
            }
            if (q) {
                out[r++] = b;
                add(g, j, t);
            }
            if (l >= each && r >= each) break;
        }
        return m;
    }
} chronicle;

// Detect short return cycles by endpoint totals. The record changes acceptance
// only. A collision can never make an illegal move valid.
struct Tide {
    int at = 2048, full[32768];

    int index(ll c, ll g, ll e) const {
        uint64_t t = c * 0x9e3779b97f4a7c15ULL + g * 0x8790f6a1bc12b059ULL + e * 0xd6e8feb86659fd93ULL;
        return t >> 49;
    }

    bool avoid(const State& s, const Move& m, double gain) const {
        return at - full[index(s.cost + m.dC, s.Gi + m.dGi, s.Ei + m.dEi)] <= 32;
    }

    void record(const State& s) { full[index(s.cost, s.Gi, s.Ei)] = ++at; }
} tide;

// Track the installed transitions at each level of the open chain.
static int tails[24][3], heads[24][3];

// A poor transition can move through the route as an unresolved link.
// A smooth cap on its loss applies only to the walk. The stored incumbent
// and all costs, gains, risks and feasibility checks use the original data.
struct Relief {
    double strength = 0, hurdle = 0, slope, unit, limit, base = 0;
    float rebate[505][505];

    void init() { strength = 0; }

    void update(const State& s, double frac) {
        slope = .001 * s.invQG;
        unit = .001 + 38 * min(.01, s.invQG);
        double loss[505];
        auto risk = [&](int u, int v) {
            unsigned e = junction[u][v];
            return res[u] + bid[v] - (e & 524287) * slope + (e >> 19) * .000002;
        };
        for (int k = 0; k < N - 1; k++) loss[k] = risk(s.p[k], s.p[k + 1]);
        int x = N - 1 - max(1, N / 32);
        nth_element(loss, loss + x, loss + N - 1);
        double h = loss[x] + .035 * unit;
        if (!base)
            base = h;
        else
            base += .22 * (h - base);
        hurdle = max(.03 * unit, base);
        strength = .855;
        strength *= clamp(.958 - frac, 0., .16) * 6.25;
        limit = .70 * unit;
        for (int u = 0; u < N; u++)
            for (int v = 0; v < N; v++)
                rebate[u][v] = float(strength * clamp(risk(u, v) - hurdle, 0., limit));
    }

    inline double local(int x, int y, int z, int A, int B, int C) const {
        return rebate[x][B] + rebate[y][C] + rebate[z][A] - rebate[x][A] - rebate[y][B] - rebate[z][C];
    }

    inline double add(const State& s, const Move& m) const {
        if (!strength || m.type) return 0.;
        int a = m.a, b = m.b, c = m.c;
        return local(a ? s.p[a - 1] : N, s.p[b - 1], s.p[c], s.p[a], s.p[b], c + 1 < N ? s.p[c + 1] : N);
    }
} relief;

// Remember how a weak adjacency was repaired in an accepted chain.
// A reply specifies both desired endpoint links. Their previous positions
// may have changed, so reconstruct the three cuts in the live route.
struct Reply {
    struct Way {
        short a, b;
        int when;
    };

    struct Ring {
        Way way[2];
    };

    Ring mem[505][505];

    struct Trial {
        short i, j, x, y;
    };

    // Called before applying a rotation that contains this gap.
    Trial record(const State& s, const Move& m, int g) {
        int l = m.a, c = m.b, h = m.c + 1;
        int before = g == l ? h : g == c ? l : c, after = g == l ? c : g == c ? h : l;
        int a = s.p[g - 1], b = s.p[g], x = s.at(before - 1), y = s.at(after);
        return {(short)a, (short)b, (short)x, (short)y};
    }

    void write(Trial u) {
        if (mirrored) swap(u.i, u.j), swap(u.x, u.y);
        auto& h = mem[u.i][u.j];
        int n = 2;
        int k = 0;
        while (k < n - 1 && (h.way[k].a != u.x || h.way[k].b != u.y)) k++;
        for (; k; k--) h.way[k] = h.way[k - 1];
        h.way[0] = {u.x, u.y, tide.at};
    }

    int entries(const State& s, int g, Chronicle::Trio* opt, int tc) {
        int a = s.p[g - 1], b = s.p[g];
        auto& h = mirrored ? mem[b][a] : mem[a][b];
        int n = 2;
        for (int v = 0; v < n; v++) {
            auto q = h.way[v];
            if (!q.when) break;
            int x = q.a, y = q.b;
            if (mirrored) swap(x, y);
            int i = x < 0 ? 0 : s.pos[x] + 1, j = y < 0 ? N : s.pos[y];
            if (i == g || j == g) continue;
            auto add = [&](int p, int q, int k) {
                if (p == q || p == q + 1 || p < 1 || q >= N || k < 0 || k > N || tc >= 60) return;
                if (p < q ? (p < k && k < q) : (k <= q || k >= p)) return;
                if (k == q || k == p) return;
                opt[tc++] = {p, q, k};
            };
            if (j < N)
                add(g, j, i);
            else if (i > 0)
                add(i, g, j);
        }
        return tc;
    }
} reply;

// A rejected continuation can recur when only distant edges have
// changed. Avoid searching it again for a smaller allowance.
// This table affects which changes to try, never their legality or score.
struct Memo {
    struct Cell {
        unsigned key;
        int when;
        float room;
    } saved[65536];

    unsigned mark(const State& s, const Move& m) {
        unsigned x = s.p[m.a] * 509 + s.p[m.b], y = s.p[m.c] * 509 + s.p[m.b - 1];
        unsigned z = (s.at(m.a - 1) + 1) * 509 + s.at(m.c + 1) + 1;
        return x * 0x9137bc35u + y * 0x9e3779b9u + z * 0xa92d143du;
    }
} memo;

static int extraSteps;

// Move two disjoint variable-length strings as a single directed exchange.
// Adjacent sources split around the open cut, or distant sources meet at it.
// Neither a single delivery nor a single pickup must be an admissible route.
struct TwoStrings {
    double phase = 0;

    struct Transfer {
        int a, A, b, B0, i, j, na, nb, x, y, pay;
        Move m;
        double score;

        int where(int old) const {
            if (a <= old && old < A) return x + (old - a);
            if (b <= old && old < B0) return y + (old - b);
            return old - na * (old >= A) - nb * (old >= B0) + na * (old >= i) + nb * (old >= j);
        }

        bool quote(const State& s, const WindowPenalty& w, double price, double pressure, double room,
                   double best, bool verify) {
            na = A - a;
            nb = B0 - b;
            x = i - na * (i >= A) - nb * (i >= B0) + nb * (j < i);
            y = j - na * (j >= A) - nb * (j >= B0) + na * (i <= j);
            auto& O0 = s.PO;
            auto& P = s.PP;
            ll ox = O0[A] - O0[a], oy = O0[B0] - O0[b], px = P[A] - P[a], py = P[B0] - P[b];
            // Transport across the common backbone. Each pair of mobile agents
            // must still be charged exactly once if the two strings cross.
            auto change = [&](int u, int v, ll o, ll p) {
                return (O0[v] - O0[u] - ox * ((v >= A) - (u >= A)) - oy * ((v >= B0) - (u >= B0))) * p -
                       (P[v] - P[u] - px * ((v >= A) - (u >= A)) - py * ((v >= B0) - (u >= B0))) * o;
            };
            m.dC = change(a, i, ox, px) + change(b, j, oy, py) + ((a < b) - (i <= j)) * (oy * px - ox * py);
            int dg = 0, de = 0;
            double credit = 0.;
            auto link = [&](int k, int l, int f) {
                if (k < 0 || l >= N) return;
                int u = s.p[k], v = s.p[l];
                unsigned z = junction[u][v];
                dg += f * int(z & 524287);
                de += f * int(z >> 19);
                if (relief.strength) credit += f * relief.rebate[u][v];
            };
            auto enter = [&](int a, int b) { link(a, b, 1); };
            auto leave = [&](int a, int b) { link(a, b, -1); };
            if (A == b) {
                leave(a - 1, a);
                leave(A - 1, b);
                leave(B0 - 1, B0);
                enter(a - 1, B0);
            } else {
                leave(a - 1, a);
                leave(A - 1, A);
                leave(b - 1, b);
                leave(B0 - 1, B0);
                enter(a - 1, A);
                enter(b - 1, B0);
            }
            leave(i - 1, i);
            enter(i - 1, a);
            enter(B0 - 1, j);
            if (i == j)
                enter(A - 1, b);
            else
                leave(j - 1, j), enter(j - 1, b), enter(A - 1, i);
            m.a = min({a, b, i, j});
            m.c = max({A, B0, i, j}) - 1;
            m.b = A;
            m.dGi = dg;
            m.dEi = de;
            score = room + deltaF(s, m, 1, price) + credit;
            int n = -w.before(m);
            if (!verify && (score <= best + pressure * n || tide.avoid(s, m, score))) return false;
            auto mobile = [&](int l, int r) {
                for (int k = l; k < r; k++) {
                    int u = s.p[k], p = where(k);
                    int d = w.distance(u, p);
                    if (d > 8) return false;
                    n += d * w.multiplier[u];
                    for (int v : pred[u])
                        if (where(s.pos[v]) >= p) return false;
                    for (int v : succ[u])
                        if (where(s.pos[v]) <= p) return false;
                }
                return true;
            };
            if (!mobile(a, A) || !mobile(b, B0)) return false;
            if (!w.freeAll) {
                auto stop = [](int) { return false; };
                for (int k = m.a; k <= m.c;) {
                    if (k == a) {
                        k = A;
                        continue;
                    }
                    if (k == b) {
                        k = B0;
                        continue;
                    }
                    int r = m.c + 1;
                    if (k < a) r = min(r, a);
                    if (k < b) r = min(r, b);
                    if (k < i) r = min(r, i);
                    if (k < j) r = min(r, j);
                    if (!w.run(k, r - 1, where(k) - k, n, stop)) return false;
                    k = r;
                }
            }
            pay = n;
            score -= pressure * n;
            return true;
        }

        void rebuild(const State& s, int* p) const {
            for (int k = m.a; k <= m.c; k++) p[where(k)] = s.p[k];
        }
    };

    bool search(State& s, WindowPenalty& w, int g, double room, double price, double pressure, int depth) {
        if (phase > .71) return false;
        int u = s.p[g - 1], v = s.p[g];
        int span = 2;
        int width = min(nr[v], span), length = min(PREFN[u], span);
        Transfer chosen{}, trial{};
        double top = 0;
        for (int turn = 0; turn < 2; turn++) {
            bool join = turn == 1;
            if (turn && top > 0) break;
            for (int ix = 0; ix < width; ix++) {
                int I = s.pos[invQ[v][ix]] + 1;
                for (int jx = 0; jx < length; jx++) {
                    int J = s.pos[PREF[u * 24 + jx] & 65535];
                    if (I == J || I == g || J == g) continue;
                    {
                        int ka = 1, kb = 1;
                        int a = join ? J : g - ka, b = join ? I - kb : g, A = a + ka, D = b + kb,
                            i = join ? g : J, j = join ? g : I;
                        if (a < 0 || b < 0 || A > N || D > N) continue;
                        if (join && A >= b && D >= a) continue;
                        auto inside = [&](int q) { return a <= q && q <= A || b <= q && q <= D; };
                        if (inside(i) || inside(j)) continue;
                        trial.a = a;
                        trial.A = A;
                        trial.b = b;
                        trial.B0 = D;
                        trial.i = i;
                        trial.j = j;
                        bool ok = trial.quote(s, w, price, pressure, room, top, false);
                        if (!ok || trial.score <= top || tide.avoid(s, trial.m, trial.score)) continue;
                        auto& m = trial.m;
                        array<ll, 3> key{s.cost + m.dC, s.Gi + m.dGi, s.Ei + m.dEi};
                        int h = depth;
                        while (h <= prevDepth && oldKey[h] != key) ++h;
                        if (h <= prevDepth) continue;
                        top = trial.score;
                        chosen = trial;
                    }
                }
            }
        }
        if (top <= 0) return false;
        auto& m = chosen.m;
        int path[505];
        chosen.rebuild(s, path);
        copy(path + m.a, path + m.c + 1, s.p.begin() + m.a);
        s.rebuild(m.a, m.c);
        s.cost += m.dC;
        s.Gi += m.dGi;
        s.Ei += m.dEi;
        s.syncGE();
        w.update(s, m, chosen.pay);
        return true;
    }
} two;

// Keep the recent failed and successful attempts as a sparse incidence
// graph. A local search can start at an unresolved exchange and follow
// edges to the other links that have competed with it.
struct Impact {
    static constexpr int mode = 2;

    struct Hit {
        short peer, head;
    };

    Hit adj[505][8];
    int count[505] = {}, latest[256] = {}, n = 0;

    void push(int a, int b, int c) {
        if (a < 0 || b < 0 || c < 0) return;
        int& z = count[a];
        if (z && adj[a][(z - 1) & 7].peer == b) return;
        adj[a][z++ & 7] = {(short)b, (short)c};
    }

    void track(const State& s, const Move& m) {
        int a = s.at(m.a - 1), b = s.p[m.b - 1], c = s.p[m.c];
        if (a < 0 || m.c + 1 == N) return;
        latest[n++ & 255] = a;
        push(a, b, s.p[m.b]);
        push(b, c, s.p[m.c + 1]);
        push(c, a, s.p[m.a]);
        if (mode & 2) {
            push(a, c, s.p[m.c + 1]);
            push(b, a, s.p[m.a]);
            push(c, b, s.p[m.b]);
        }
    }

    Hit sample(int u, RNG& r) {
        if (!count[u]) return {-1, -1};
        return adj[u][(count[u] - 1 - r.range(min(count[u], 8))) & 7];
    }
} impact;

static bool retried;
static constexpr int scene = 5;

static bool chainStep(State& s, WindowPenalty& w, const Move& m, double room, double price, double pressure,
                      int depth) {
    if (depth == prevDepth) retried = false, extraSteps = 8;
    unsigned index = memo.mark(s, m);
    auto& cell = memo.saved[index >> 16];
    float budget = room;
    if (cell.when && cell.key == index && tide.at - cell.when < 4800 && room <= cell.room + .024 * scal)
        return false;
    int old = w.before(m);
    oldKey[depth] = {s.cost, s.Gi, s.Ei};
    auto no = [](int) { return false; };
    int v = w.delta(s, m, old, no);
    if (v == w.forbidden) return false;
    turn(s, w, m, v);
    room -= v * pressure;
    int cuts[3] = {m.a, m.a + m.c + 1 - m.b, m.c + 1};
    int g = -1;
    double low = 1e5;
    auto inspect = [&](int k) {
        if (k <= 0 || k >= N) return;
        int x = s.p[k - 1], y = s.p[k];
        uint32_t e = junction[x][y];
        double z = (e & 524287) * .001 * s.invQG - .002 * ((e >> 19) * .001) - res[x] - bid[y];
        if (z < low) g = k, low = z;
    };
    for (int t = 0; t < 3; t++) {
        int k = cuts[t];
        inspect(k);
        tails[depth][t] = s.at(k - 1);
        heads[depth][t] = s.at(k);
    }
    for (int k = depth + 1; k <= prevDepth; k++)
        for (int j = 0; j < 3; j++) {
            int x = tails[k][j];
            if (x >= 0 && s.at(s.pos[x] + 1) == heads[k][j]) inspect(s.pos[x] + 1);
        }
    if (g > 0) {
        int u = s.p[g - 1], v = s.p[g];
        int limit = min(PREFN[u], stepK);
        int n = min(invK, nr[v]);
        // Request u -> successor or predecessor -> v. The third cut
        // lies between the chosen cuts for a backward arc and outside
        // them for a forward arc. Vary its distance from either end.
        // room contains the one draw. No extra draw is made at depth.
        // A cap on continuation credit bounds the raw loss worth inspecting.
        double best = depth ? -extension : 0., remain = 0;
        double bound = depth ? -extension - limitR * scal : 0.;
        double ceiling = depth ? pruneR * scal : 0.;
        Move more, backup;
        int arg1 = N, arg2 = N;
        const bool branch = depth && !retried;
        double second = best, credit = 0.;
        int span = limit + n;
        int trials = span ? nextK : 0;
        int z0 = 0, len = 1;
        int a0 = s.p[g - 1], b0 = s.p[g];
        uint32_t old = junction[a0][b0];
        Chronicle::Trio options[64];
        int tc = chronicle.moves(s, g, options, scene);
        tc = reply.entries(s, g, options, tc);
        for (int t = -tc; t < trials; t += t < 0 ? 1 : 2) {
            int z = limit == n ? (z0 >> 1) + ((z0 & 1) ? limit : 0) : z0;
            int i = g, j = g;
            if (z < limit)
                j = s.pos[PREF[u * 24 + z] & 65535];
            else
                i = s.pos[invQ[v][z - limit]] + 1;
            int gap = len;
            if (++z0 == span) z0 = 0, ++len;
            if (t < 0) i = options[~t].i, j = options[~t].j, z0 = 0, len = 1;
            if (i == j || i == j + 1) continue;
            int a = min(i, j), b = max(i, j);
            int xi = i == g ? a0 : s.p[i - 1],
                yi = i == g   ? b0
                     : i == N ? N
                              : s.p[i],
                xj = j == g ? a0
                     : j    ? s.p[j - 1]
                            : N,
                yj = j == g ? b0 : s.p[j];
            uint32_t one = junction[xi][yj], two = old + (i == g ? junction[xj][yj] : junction[xi][yi]);
            ll po = s.PO[i], pp = s.PP[i], O2 = s.PO[j] - po, P2 = s.PP[j] - pp;
            int k0 = i > j ? max(a + 1, b - gap) : max(0, a - gap),
                k1 = i > j ? min(b - 1, a + gap) : min(N, b + gap);
            for (int side = 0; side < (t < 0 ? 1 : 2); side++) {
                int k = t < 0 ? options[~t].k : side ? k1 : k0;
                if (k == a || k == b) continue;
                Move h;
                int L = h.a = min(a, k), D = max(b, k), C = h.b = a + b + k - L - D;
                h.c = D - 1;
                if (L == m.a && D - 1 == m.c && C == cuts[1]) continue;
                if (!w.freeAll && (w.HIK[L] + D - C > 8 || w.LOK[C] + C - L > 8)) continue;
                int xk = k ? s.p[k - 1] : N, yk = k < N ? s.p[k] : N;
                uint32_t A = one + junction[xj][yk] + junction[xk][yi], Z = two + junction[xk][yk];
                h.dGi = int(A & 524287) - int(Z & 524287);
                h.dEi = int(A >> 19) - int(Z >> 19);
                h.dC = (s.PO[k] - po) * P2 - (s.PP[k] - pp) * O2;
                // Concavity bounds the log gain from above. Screen before the
                // more expensive window, budget and precedence checks.
                double rem = room + h.dGi * .001 * s.invQG - .000002 * h.dEi - h.dC * price * INV_B;
                int d = w.before(h);
                double bonus = 0;
                if (relief.strength) {
                    if (rem + pressure * d + .72 * scal <= bound) continue;
                    rem += bonus = relief.local(xi, xj, xk, yi, yj, yk);
                }
                if (rem + pressure * d <= bound) continue;
                int p = w.delta(s, h, d, [&](int z) { return rem <= pressure * z + bound; });
                if (p == w.forbidden || rem <= pressure * p + bound) continue;
                double val = room + deltaF(s, h, 1, price) + bonus;
                double gain = val - pressure * p;
                if (gain <= bound) continue;
                // Equal triples can be distinct routes. Pruning here is heuristic.
                array<ll, 3> key{s.cost + h.dC, s.Gi + h.dGi, s.Ei + h.dEi};
                int ix = depth;
                while (ix <= prevDepth && oldKey[ix] != key) ix++;
                if (ix <= prevDepth) continue;
                if (gain > 0) {
                    if (tide.avoid(s, h, gain) || !precedenceBlock(s, h)) continue;
                    // Complete the exchange first. Re-open the weakest surviving edge
                    // only for an improving continuation. The original Metropolis draw
                    // is spent. The window charge of this move is already accounted for.
                    auto trial = reply.record(s, h, g);
                    if (depth && extraSteps) {
                        --extraSteps;
                        if (chainStep(s, w, h, p * pressure, price, pressure, depth - 1)) {
                            reply.write(trial);
                            return true;
                        }
                    }
                    reply.write(trial);
                    turn(s, w, h, p);
                    return true;
                }
                // Treat one transition as provisional. Compare it with the price
                // of freeing both endpoints. This credit orders partial routes only.
                {
                    auto weak = [&](int x, int y) {
                        if (x == N || y == N) return 0.;
                        double q = res[x] + bid[y];
                        uint32_t e = junction[x][y];
                        return q - (e & 524287) * .001 * s.invQG + .002 * ((e >> 19) * .001);
                    };
                    double opt = max({weak(xi, yj), weak(xj, yk), weak(xk, yi)});
                    gain += min(ceiling, weightR * opt);
                    if (gain <= (branch ? second : best)) continue;
                    int x = s.p[L], y = s.p[D - 1];
                    if (tick - dead[x][y] < timeoutR) gain -= caution * scal;
                    if (gain <= (branch ? second : best) || !precedenceBlock(s, h)) continue;
                    // Pass the uncredited score down. If the next step fails,
                    // the inverse rotation will undo all of these changes.
                    if (gain > best) {
                        if (branch) backup = more, second = best, credit = remain;
                        best = gain;
                        more = h;
                        remain = val;
                        arg1 = x;
                        arg2 = y;
                    } else if (h.a != more.a || h.b != more.b || h.c != more.c) {
                        backup = h;
                        second = gain;
                        credit = val;
                    }
                    bound = max(bound, (branch ? second : best) - ceiling);
                }
            }
        }
        if (more.b) {
            if ((impact.mode & 4) && !(index & 3)) impact.track(s, more);
            Reply::Trial way = reply.record(s, more, g);
            if (chainStep(s, w, more, remain, price, pressure, depth - 1)) {
                reply.write(way);
                return true;
            }
            dead[arg1][arg2] = tick;
            if (backup.b && !retried) {
                retried = true;
                Reply::Trial way = reply.record(s, backup, g);
                if (chainStep(s, w, backup, credit, price, pressure, depth - 1)) {
                    reply.write(way);
                    return true;
                }
            }
        }
        if (depth && two.search(s, w, g, room, price, pressure, depth)) return true;
    }
    Move inv;
    inv.a = m.a;
    inv.c = m.c;
    inv.b = cuts[1];
    inv.dC = -m.dC;
    inv.dGi = -m.dGi;
    inv.dEi = -m.dEi;
    turn(s, w, inv, -v);
    if (impact.mode && !(impact.mode & 4) && (depth == prevDepth || (impact.mode & 8)) &&
        !(index & (impact.mode & 16 ? 0 : 7)))
        impact.track(s, m);
    cell = {index, tide.at, budget};
    return false;
}

// Track connections that persist across evenly spaced snapshots.
struct Survival {
    int seen = 0, n[505], last[505];

    void update(const State& s) {
        ++seen;
        for (int k = 0; k < N; k++) {
            int u = s.p[k], v = s.at(k + 1);
            if (n[u] && last[u] == v)
                n[u]++;
            else
                n[u] = 1, last[u] = v;
        }
    }

    double strength(int a, int b) const {
        return n[a] && last[a] == b ? min(1., double(n[a]) / max(seen, 1)) : 0.;
    }
} memory0;

// A trellis of order ideals seen at different times along one trajectory.
// Store only candidate prefix membership at each cardinality. A new arc
// is admitted if it grows one such ideal into another by exactly one job.
struct Trellis {
    using U64 = uint64_t;
    static constexpr int M = 3841, H = 8192, K = 12288, J = 4096;

    struct Arc {
        short v, prev;
    };

    struct Front {
        int tail, next;
        double score;
    };

    struct Set {
        U64 key;
        int head;
        ll tokens;
        U64 sig;
    };

    struct Map {
        Set cells[M + 1];
        int count = 0;
        int row[H] = {};
        int16_t first[4][J], next[4][M + 1];

        void init() {
            count = 0;
            memset(row, 0, sizeof(row));
            memset(first, 0, sizeof first);
        }

        int slot(U64 x) {
            unsigned g = (x * 0x9e3779b97f4a7c15ull) >> (64 - 13);
            while (row[g] && cells[row[g]].key != x) g = (g + 1) & (H - 1);
            return g;
        }

        int add(U64 x, U64 sig = 0) {
            int& i = row[slot(x)];
            if (!i) {
                i = ++count;
                cells[i] = {x, -1, 0, sig};
                for (int b = 0; b < 4; b++) {
                    auto& w = first[b][(sig >> (b * 12)) & (J - 1)];
                    next[b][i] = w;
                    w = i;
                }
            }
            return i;
        }
    } tables[2];

    Front line[2][K];
    Arc choice[505][K];
    int16_t p[M][505];
    U64 key[512], bits[M], tag[505], trace[M];
    // For a one-element difference, one of four hashes is invariant.
    // Its bucket generates all possible arrivals for that element's
    // group. The full signature checks them before the DP relaxation.
    int n = 0;
    int size = 3840;
    double start = .283, next = start;

    Trellis() {
        RNG r(93979);
        for (int z = 0; z < 512; z++) {
            key[z] = (r.next() & ~511ull) | z;
            if (z < 505) tag[z] = r.next() & ~(U64(J - 1) << ((z & 3) * 12));
        }
    }

    void save(const State& s, double frac) {
        if (frac < next || n >= size || n >= M - 1) return;
        copy_n(s.p.data(), N, p[n++]);
        next += (.985 - start) / size;
    }

    void solve(State& s, double stop, int offset = 0, double price = 1.) {
        copy_n(s.p.data(), N, p[n]);
        int r = n + 1 - offset;
        fill_n(bits, r, 0);
        fill_n(trace, r, 0);
        Map *x = tables, *y = tables + 1;
        Front *u = line[0], *v = line[1];
        x->init();
        x->cells[x->add(0)].head = 0;
        u[0] = {N, -1, 0};
        double slope = s.invQG * .001;
        double best = 1e-12;
        int end = -1, idx = -1;
        double carry = 0;
        auto w = [&](int a, int b) {
            uint32_t h = junction[a][b];
            return (h & 524287) * slope - (h >> 19) * .000002;
        };
        int by[M];
        for (int k = 0; k < N; k++) {
            if (!(k & 3) && elapsed() > stop) break;
            y->init();
            for (int j = 0; j < r; j++) {
                int v = p[j + offset][k];
                bits[j] ^= key[v];
                trace[j] ^= tag[v];
                by[j] = y->add(bits[j], trace[j]);
            }
            int q = 0;
            int ref = s.p[k], prior = k ? s.p[k - 1] : N;
            carry += w(prior, ref) - s.PO[k] * PIN[ref] * INV_B * price;
            for (int h = 1; h <= x->count; h++) {
                Set& from = x->cells[h];
                if (from.head < 0) continue;
                for (int b = 0; b < 4; b++)
                    for (int t = y->first[b][(from.sig >> (12 * b)) & (J - 1)]; t; t = y->next[b][t]) {
                        U64 diff = from.key ^ y->cells[t].key;
                        int z = diff & 511;
                        if ((z & 3) != b || z >= N || diff != key[z] || lo[z] > k || hi[z] < k) continue;
                        double val = -1e30;
                        int arg = 0;
                        for (int i = from.head; i >= 0; i = u[i].next) {
                            double f = u[i].score + w(u[i].tail, z);
                            if (f > val) val = f, arg = i;
                        }
                        val -= from.tokens * PIN[z] * INV_B * price;
                        Set& to = y->cells[t];
                        to.tokens = from.tokens + O[z];
                        if (q >= K) continue;
                        choice[k][q] = {(short)z, (short)arg};
                        v[q] = {z, to.head, val};
                        to.head = q;
                        if (t == by[r - 1]) {
                            int last = k + 1 < N ? s.p[k + 1] : N;
                            double f = val - carry + w(z, last) - w(ref, last);
                            if (f > best) best = f, end = k, idx = q;
                        }
                        ++q;
                    }
            }
            if (!q) break;
            swap(u, v);
            swap(x, y);
        }
        if (end < 0) return;
        auto ans = s.p;
        for (int k = end; k >= 0; k--) {
            auto a = choice[k][idx];
            idx = a.prev;
            ans[k] = a.v;
        }
        if (validOrder(ans) && scoreF(ans) > s.F() + 1e-12) {
            if (fullCost(ans) <= B)
                s.init(ans), offerBest(s);
            else if (price < 2.5 && elapsed() < stop)
                solve(s, stop, offset, price == 1. ? 1.5 : 2.5);
        }
    }
};

static Trellis net;

// Collect order ideals during a single walk. Measure both accepted
// transitions and the number of distinct changed successors per batch.
// A sample tracks novelty among actual successor changes. The one-way
// transition expands the neighborhood when turnover ceases to add options.
struct Flow {
    uint64_t known[505][8] = {};
    int16_t prev[505] = {}, place[505] = {};
    int periods = 0;
    double turn = 1., nov = 1., response = 1., switched = -1.;

    void observe(const State& s, double fraction) {
        int dif = 0, add = 0, dist = 0;
        for (int k = 0; k < N; k++) {
            int u = s.p[k], v = k == N - 1 ? N : s.p[k + 1];
            uint64_t &row = known[u][v / 64], h = 1ULL << (v & 63);
            dif += v != prev[u];
            add += !(row & h);
            row |= h;
            dist += min(12, abs(place[u] - k));
            place[u] = k;
            prev[u] = v;
        }
        if (++periods == 1) return;
        double z = dif + .03 * N;
        turn += .2 * (double(dif) / N - turn);
        nov += .2 * (add / z - nov);
        double movement = clamp(dist / (9. * z) - (1.23 - .46 * fraction), -.55, .55);
        response = exp(.5625 * movement);
        double detect = nov;
        if (switched < 0 && fraction < origin && fraction >= .18 && detect < .07) {
            switched = fraction;
            origin = fraction;
        }
    }
} flow;

// Enumerate the two boundaries of a new join at a fixed slot h.
// A B | C D  ->  B A | D C. The bill, precedences and window charges
// on opposite sides are independent. Only the new central join couples
// the two rotations. Use an upper bound for the concave quality term.
struct Pivot {
    int mode = 1, extent = 12, outer = 5;
    int every = 2048, bias = 5;
    double heat = .35, start = .28;

    struct Option {
        ll cost;
        double key;
        int cut, gain, risk, diff;
    };

    struct List {
        Option a[16];
        int n, edge;

        void put(Option q) {
            int j = n++;
            while (j && a[j - 1].key < q.key) a[j] = a[j - 1], --j;
            a[j] = q;
        }
    };

    struct Pick {
        Move m;
        int mid = 0, diff = 0;
        double value = 0, key = 0;
    };

    static double jitter(double amp, unsigned seed, int u, int v) {
        return amp * shock[((seed ^ unsigned(u * 509 + v)) * 0x9e3779b9u) >> 16];
    }

    bool choose(const State& s, const WindowPenalty& w, int h, double price, double pressure, double coin,
                double scatter, unsigned seed, Pick& ans) {
        List left[41], right[41];
        int sizes[2] = {};
        const double slope = s.invQG * .001;
        const bool clean = Qsum + s.G >= 1.;
        const int f = s.p[h - 1], t = s.p[h];
        unsigned base = junction[f][t];
        for (int side = 0; side < 2; side++) {
            int n = side ? N - h : h;
            auto groups = side ? right : left;
            for (int shift = 0; shift <= min(n - 1, extent); shift++) {
                int i = side ? h + shift : h - shift;
                int u = side ? s.p[i] : s.p[i - 1];
                if (WindowPenalty::distance(u, h - 1 + side) > 8 || (!shift && mode == 2)) continue;
                auto& q = groups[sizes[side]];
                q.n = 0;
                q.edge = u;
                if (!shift)
                    q.put({0, 0, h, 0, 0, 0});
                else
                    for (int len = 1; len <= min(n - shift, outer); len++) {
                        int c = side ? i + len : i - len;
                        Move m;
                        m.a = side ? h : c;
                        m.b = i;
                        m.c = (side ? c : h) - 1;
                        if (!precedenceBlock(s, m)) break;
                        int diff = w.delta(s, m, w.before(m), [](int) { return false; });
                        if (diff == w.forbidden) continue;
                        int p = c ? s.p[c - 1] : N, d = c < N ? s.p[c] : N;
                        unsigned old = junction[p][d] + junction[s.p[i - 1]][s.p[i]];
                        unsigned fresh = side ? junction[p][t] + junction[s.p[i - 1]][d]
                                              : junction[p][s.p[i]] + junction[f][d];
                        int g = int(fresh & 524287) - int(old & 524287),
                            r = int(fresh >> 19) - int(old >> 19);
                        ll money = (s.PO[m.c + 1] - s.PO[i]) * (s.PP[i] - s.PP[m.a]) -
                                   (s.PP[m.c + 1] - s.PP[i]) * (s.PO[i] - s.PO[m.a]);
                        q.put({money, g * slope - r * .000002 - money * price * INV_B - diff * pressure, c, g,
                               r, diff});
                    }
                if (q.n) ++sizes[side];
            }
        }
        for (int a = 0; a < sizes[0]; a++)
            for (int b = 0; b < sizes[1]; b++) {
                auto& x = left[a];
                auto& y = right[b];
                int u = x.edge, v = y.edge;
                if ((u == f && v == t) || (mode == 3 && u != f && v != t)) continue;
                unsigned e = junction[u][v];
                int g = int(e & 524287) - int(base & 524287), r = int(e >> 19) - int(base >> 19);
                double center = g * slope - r * .000002 + coin;
                double noise = jitter(scatter, seed, u, v);
                double cutoff = max(0., ans.key - noise) - center - 1.e-12;
                for (int i = 0; i < x.n; i++) {
                    auto& l = x.a[i];
                    if (clean && l.key + y.a[0].key < cutoff) break;
                    for (int j = 0; j < y.n; j++) {
                        auto& z = y.a[j];
                        if (clean && l.key + z.key < cutoff) break;
                        Move m;
                        m.a = l.cut;
                        m.c = z.cut - 1;
                        m.b = s.pos[u] + 1;
                        m.j = s.pos[v];
                        m.dGi = g + l.gain + z.gain;
                        m.dEi = r + l.risk + z.risk;
                        m.dC = l.cost + z.cost;
                        int diff = l.diff + z.diff;
                        double d = deltaF(s, m, 1, price) - pressure * diff;
                        if (d + coin <= 0) continue;
                        double total = d + coin + noise;
                        if (total > ans.key)
                            ans = {m, h, diff, d, total}, cutoff = max(0., ans.key - noise) - center - 1.e-12;
                    }
                }
            }
        return ans.mid != 0;
    }

    static void apply(State& s, WindowPenalty& w, const Pick& ans) {
        auto& m = ans.m;
        int h = ans.mid;
        auto b = s.p.begin();
        if (m.b < h) rotate(b + m.a, b + m.b, b + h);
        if (m.j > h) rotate(b + h, b + m.j, b + m.c + 1);
        s.rebuild(m.a, m.c);
        s.cost += m.dC;
        s.Gi += m.dGi;
        s.Ei += m.dEi;
        s.syncGE();
        w.update(s, m, ans.diff);
    }

    bool drive(State& s, WindowPenalty& w, RNG& r, double invT, double price, double pressure) {
        int h = 1 + r.range(N - 1);
        if (BADN && r.range(8) < bias) h = min(N - 1, s.pos[BADA[r.range(BADN)]] + 1);
        Pick a;
        unsigned seed = r.next();
        if (!choose(s, w, h, price, pressure, coins[seed & 4095] / invT, heat / invT, seed, a)) return false;
        apply(s, w, a);
        if (!w.total) offerBest(s);
        return true;
    }
};

// Reversing the route interchanges the two factors of every ordered
// token product. The fixed bill is paid once in either orientation.
static void refreshValues(const State& s) {
    for (int a = 0; a < N; ++a) {
        BESTV[a] = -1e9;
        for (int c : preferred[a])
            BESTV[a] = max(BESTV[a], sv(a, c) * s.invQG - .002 * rv(a, c) - gammaX * bid[c]);
    }
}

static void mirror(State& s, WindowPenalty& w, unsigned shortlist) {
    mirrored = !mirrored;
    swap(O, PIN);
    swap(pred, succ);
    swap(ANC_BS, DESC_BS);
    reverse(topo.begin(), topo.end());
    for (int i = 0; i < N; i++) {
        int l = lo[i];
        lo[i] = N - 1 - hi[i];
        hi[i] = N - 1 - l;
        data0[i] = {int(O[i]), int(PIN[i]), int16_t(lo[i]), int16_t(hi[i])};
        swap(res[i], bid[i]);
        xc[i] = 0;
        for (int j = 0; j < i; j++) {
            swap(SR[i * N + j], SR[j * N + i]);
            swap(merit[i][j], merit[j][i]);
            swap(tax[i][j], tax[j][i]);
            swap(weight[i][j], weight[j][i]);
            swap(dead[i][j], dead[j][i]);
        }
    }
    for (int t = 0; t < recent.count; t++) {
        int a[505];
        fill_n(a, N, -1);
        for (int u = 0; u < N; u++) {
            int v = recent.next[u][t];
            if (v >= 0) a[v] = u;
        }
        for (int u = 0; u < N; u++) recent.next[u][t] = a[u];
    }
    recent.indexRows();
    auto flip = [&](State& x) {
        reverse(x.p.begin(), x.p.end());
        x.rebuild(0, N - 1);
    };
    swap(coalFwd, coalBwd);
    if (memory0.seen) {
        Survival tmp{};
        tmp.seen = memory0.seen;
        fill_n(tmp.last, N, -1);
        for (int a = 0; a < N; a++) {
            int b = memory0.last[a];
            if (b >= 0) tmp.last[b] = a, tmp.n[b] = memory0.n[a];
        }
        memory0 = tmp;
    }
    if (flow.periods) {
        int old[505];
        fill_n(old, N, N);
        for (int a = 0; a < N; a++) {
            old[flow.prev[a]] = a;
            flow.place[a] = N - 1 - flow.place[a];
        }
        copy_n(old, N, flow.prev);
        for (int a = 0; a < N; a++) {
            flow.known[a][N / 64] &= ~(1ULL << (N % 64));
            for (int b = 0; b < a; b++) {
                auto& x = flow.known[a][b / 64];
                auto& y = flow.known[b][a / 64];
                if (((x >> (b % 64)) ^ (y >> (a % 64))) & 1) x ^= 1ULL << (b % 64), y ^= 1ULL << (a % 64);
            }
        }
    }
    flip(s);
    flip(BEST);
    w.init(s);
    for (int k = 0; k < N; k++) w.prefix[k + 1] = w.prefix[k] + w.D[k];
    for (int i = 0; i < net.n; i++) reverse(net.p[i], net.p[i] + N);
    // Reconstruct the opportunity list in the new orientation. Estimate
    // the direct placement bill at either end and the obstruction by
    // nearby predecessors and successors before truncating the lists.
    int lower[505], upper[505];
    for (int u = 0; u < N; u++) {
        int a = lo[u], b = hi[u];
        for (int v : pred[u]) a = max(a, s.pos[v] + 1);
        for (int v : succ[u]) b = min(b, s.pos[v] - 1);
        lower[u] = a;
        upper[u] = b;
    }
    const double local = .47, dis = .65, cost = .72;
    for (int u = 0; u < N; u++)
        for (int v = 0; v < N; v++)
            if (weight[u][v] > -100.) {
                int i = s.pos[u], j = s.pos[v];
                auto penalty = [&](int a, int k, int d) {
                    int pos = k - (d < k);
                    double charge = double((s.PO[k] - s.PO[d]) * PIN[a] - (s.PP[k] - s.PP[d]) * O[a]) * INV_B;
                    int gap = max(0, max(lower[a] - pos, pos - upper[a]));
                    return cost * clamp(charge, -.4 * scal, 2. * scal) + dis * scal * min(1., .24 * gap);
                };
                double fee = min(penalty(u, j, i), penalty(v, i + 1, j));
                weight[u][v] = sv(u, v) * s.invQG - .002 * rv(u, v) - .075 * tax[u][v] -
                               local * (fee + scal * .55 * abs(i - j) / N);
            }
    alternatives(s);
    makeCandidates();
    initQ(shortlist);
    prepareIncoming();
    refreshValues(s);
    refreshBad(s);
}

// Take a candidate arc and carry both supporting blocks towards an
// interior meeting point. Moving the meeting point changes a prefix
// bill and two exposed endpoints, making a full gap scan inexpensive.
static constexpr int archEvery = 32, archLen = 5;
static constexpr double archStart = .29, archHeat = 1.3;

static bool arch(State& s, WindowPenalty& w, RNG& r, double invT, double price, double pressure) {
    int u = r.range(N);
    if (BADN && r.range(3) == 0) u = BADA[r.range(BADN)];
    int v = tableQ[u][r.range(32)] & 65535;
    if (r.range(3) == 0 && nr[u]) {
        v = u;
        u = invQ[v][r.range(min(nr[v], 5))];
    }
    int b = s.pos[u] + 1, c = s.pos[v];
    if (b + 2 > c) return false;
    int l = min(b, 1 + r.range(archLen)), q = min(N - c, 1 + r.range(archLen));
    if (r.range(2)) l = coalBwd[u];
    if (r.range(2)) q = coalFwd[v];
    int a = b - l, d = c + q;
    if (a < 0 || d > N) return false;
    int lo0 = max({b + 1, lo[u] - 4, lo[v] - 5}), hi0 = min({c - 1, hi[u] + 6, hi[v] + 5});
    if (hi0 < lo0) return false;
    ll L = s.PO[b] - s.PO[a], R = s.PO[d] - s.PO[c], P = s.PP[b] - s.PP[a], Q = s.PP[d] - s.PP[c];
    int x = s.p[a], y = s.p[d - 1], i = a ? s.p[a - 1] : N, j = d == N ? N : s.p[d], f = s.p[b],
        t = s.p[c - 1];
    unsigned add = junction[i][f] + junction[t][j] + junction[u][v];
    unsigned sub = junction[i][x] + junction[u][f] + junction[t][v] + junction[y][j];
    double temp = archHeat / invT;
    double best = 0;
    Pivot::Pick ans;
    for (int h = lo0; h <= hi0; h++) {
        int k = s.p[h - 1], z = s.p[h];
        unsigned A = add + junction[k][x] + junction[y][z], B0 = sub + junction[k][z];
        Move m;
        m.a = a;
        m.b = b;
        m.j = c;
        m.c = d - 1;
        m.dGi = int(A & 524287) - int(B0 & 524287);
        m.dEi = int(A >> 19) - int(B0 >> 19);
        m.dC = (s.PO[h] - s.PO[b]) * P - (s.PP[h] - s.PP[b]) * L + (s.PP[c] - s.PP[h]) * R -
               (s.PO[c] - s.PO[h]) * Q;
        double credit = coins[r.next() & 4095] * temp;
        double raw = m.dGi * s.invQG * .001 - m.dEi * 2.e-6 - m.dC * price * INV_B + credit;
        if (raw + pressure * w.before(m) <= best) continue;
        Move p = m, p2 = m;
        p.c = h - 1;
        p2.a = h;
        p2.b = c;
        auto no = [](int) { return false; };
        int left = w.delta(s, p, w.before(p), no);
        if (left == w.forbidden) continue;
        int right = w.delta(s, p2, w.before(p2), no);
        if (right == w.forbidden) continue;
        double diff = deltaF(s, m, 1, price) + credit - pressure * (left + right);
        if (diff <= best || !precedenceBlock(s, p) || !precedenceBlock(s, p2)) continue;
        best = diff;
        ans = {m, h, left + right, diff, diff};
    }
    if (!ans.mid) return false;
    Pivot::apply(s, w, ans);
    if (!w.total) offerBest(s);
    return true;
}

struct Drift {
    short lag[32][505];
    int at = 0;
    double ema = -1;

    // Compare one batch with a longer period. A route that cycles
    // among the same few links has low sustained displacement even
    // when the number of changes in each batch is large.
    double observe(const State& s, int n, double goal, int changed, double target, double alpha) {
        int different = 0, index = at++ % n;
        for (int i = 0; i < N; i++) {
            int u = s.p[i], v = s.at(i + 1);
            different += lag[index][u] != v;
            lag[index][u] = v;
        }
        if (at <= n) return 1.;
        double ratio = (different + .05 * N) / (changed + .05 * N);
        double ref = (N * (1. - exp(-target * 8192 * n * .46 / N)) + .05 * N) / (goal + .05 * N);
        double rel = clamp(ratio / ref, .35, 2.5);
        if (ema < 0) ema = rel;
        ema += .17 * (rel - ema);
        return pow(ema, alpha);
    }
} drift;

struct Purse {
    double c[505], p[505], bas[505], bb[505];

    void fresh() {
        copy_n(res, N, bas);
        copy_n(bid, N, bb);
        copy_n(res, N, c);
        copy_n(bid, N, p);
    }

    void reset() {
        copy_n(bas, N, res);
        copy_n(bb, N, bid);
    }

    void sample(const State& s) {
        double step = .05;
        double blend = .92;
        double damp = .1;
        for (int i = 1; i < N; i++) {
            int u = s.p[i - 1], v = s.p[i];
            unsigned q = junction[u][v];
            double signal = (q & 524287) * .001 * s.invQG - (q >> 19) * .000002;
            double err = signal - c[u] - p[v];
            double d = step * clamp(err, -scal, scal);
            double r = .5;
            c[u] += r * d + damp * step * (bas[u] - c[u]);
            p[v] += (1. - r) * d + damp * step * (bb[v] - p[v]);
        }
        double y = 0;
        for (int i = 0; i < N; i++) {
            res[i] = bas[i] + blend * (c[i] - bas[i]) + y * .5;
            bid[i] = bb[i] + blend * (p[i] - bb[i]) + y * .5;
        }
    }
} purse;

// Learned on randomized legal and constrained instances. Rank repairs
// compactly, then adjust the cutoff to track a fraction of the opportunities
// offered by the standard screening rule. The search still uses the true bill.
struct Filter {
    double boundary = -.9926;

    bool select(const State& s, const Move& m, double raw, double coin, double frac, double invT,
                double price, double bump, bool paid, const WindowPenalty& w, double pressure) {
        if (raw + coin < bump - 1.78 * scal) return false;
        auto loss = [&](int i, int j) {
            if (i < 0 || j == N) return 0.;
            int x = s.p[i], y = s.p[j];
            unsigned q = junction[x][y];
            return (res[x] + bid[y] - (q & 524287) * .001 * s.invQG + (q >> 19) * .000002) / scal;
        };
        int a = m.a, b = m.b, c = m.c + 1;
        double d0 = loss(a - 1, b), d1 = loss(b - 1, c), d2 = loss(c - 1, a);
        double h = max({d0, d1, d2}), g = d0 + d1 + d2 - h - min({d0, d1, d2});
        double q = (raw + coin) / scal;
        double key = (.37025) * (1.) + (.1487) * (frac) + (1.2146) * (1. / (invT * scal)) +
                     (.09235) * (min(1., coin / scal)) + (.4611) * (min(2., q)) + (.2091) * (h) +
                     (-.895) * (g) + (-.2493) * (clamp(m.dC * price * INV_B / scal, -1., 1.)) +
                     (-.46725) * (double(frac >= origin));
        double p0 = loss(a - 1, a), p1 = loss(b - 1, b), p2 = loss(c - 1, c);
        key += (1.4348) * (max({p0, p1, p2}));
        key -= (.273175) + .9926;
        bool accept = key >= boundary;
        boundary = clamp(boundary + .0022 * (accept - (.72 * (.45 + frac)) * paid), -6., 2.);
        return accept;
    }
} filter0;

// One contiguous string travels outside the visible permutation. Replacing
// a different length string changes the size of the visible route. Count
// internal transitions in both pieces, and charge only the visible bill.
struct Shuttle {
    int p[505], at[505], m, locked[505] = {}, epoch = 0;
    ll A[505] = {}, H[505] = {};

    struct Block {
        int v[9], n = 0;
        ll o = 0, h = 0, c = 0;

        void add(int u) {
            v[n++] = u;
            c += o * PIN[u];
            o += O[u];
            h += PIN[u];
        }
    } x;

    struct Sum {
        int g = 0, e = 0;
        ll bill = 0;
        double gift = 0;
    } t;

    int node(int a) const { return a < 0 || a >= m ? N : p[a]; }

    void index() {
        for (int i = 0; i < m; i++) {
            int u = p[i];
            at[u] = i;
            A[i + 1] = A[i] + O[u];
            H[i + 1] = H[i] + PIN[u];
        }
        for (int i = 0; i < x.n; i++) at[x.v[i]] = -1;
    }

    Sum propose(int a, int b, const Block& y) const {
        int u = node(a - 1), v = node(b);
        auto arcs = [&](const Block& r) {
            return r.n ? junction[u][r.v[0]] + junction[r.v[r.n - 1]][v] : junction[u][v];
        };
        auto rebate = [&](const Block& r) {
            auto& z = relief.rebate;
            return r.n ? z[u][r.v[0]] + z[r.v[r.n - 1]][v] : z[u][v];
        };
        unsigned l = arcs(x), r = arcs(y);
        return {t.g + int(l & 524287) - int(r & 524287), t.e + int(l >> 19) - int(r >> 19),
                t.bill + x.c - y.c + (x.h - y.h) * A[a] + (x.o - y.o) * (H[m] - H[b]),
                t.gift + (relief.strength ? rebate(x) - rebate(y) : 0.)};
    }

    void replace(int a, int b, const Block& y, const Sum& v) {
        memmove(p + a + x.n, p + b, (m - b) * sizeof(int));
        for (int i = 0; i < x.n; i++) locked[p[a + i] = x.v[i]] = epoch;
        m += x.n - y.n;
        x = y;
        t = v;
        index();
    }

    bool run(State& s, WindowPenalty& w, RNG& r, double invT, double price, double pressure) {
        ++epoch;
        int root = BADN && r.range(2) ? s.pos[BADA[r.range(BADN)]] : r.range(N);
        int span = 4;
        m = N;
        x = Block{};
        t = {0, 0, s.cost, 0.};
        copy_n(s.p.data(), N, p);
        copy_n(s.PO.data(), N + 1, A);
        copy_n(s.PP.data(), N + 1, H);
        // The cut that joins the two exposed neighbours must be promising.
        int slot = 0;
        Sum score;
        Block first;
        double high = -1e12;
        for (int j = 0; j < 4; j++) {
            int len = 1 + r.range(span), a = clamp(root + 1 - len + r.range(len), 0, N - len);
            Block y;
            for (int i = 0; i < len; i++) y.add(p[a + i]);
            Sum v = propose(a, a + len, y);
            double value = .001 * s.invQG * v.g - .000002 * v.e + v.gift + res[p[a + len - 1]] + bid[p[a]] +
                           .3 * r.uni() / invT;
            if (value > high) high = value, first = y, score = v, slot = a;
        }
        replace(slot, slot + first.n, first, score);
        double coin = coins[r.next() & 4095] / invT;
        for (int depth = 0; depth < 16; depth++) {
            int low = 0, high = m, f = x.v[0], l = x.v[x.n - 1];
            for (int i = 0; i < x.n; i++) {
                int u = x.v[i];
                for (int a : pred[u]) low = max(low, at[a] + 1);
                for (int b : succ[u])
                    if (at[b] >= 0) high = min(high, at[b]);
            }
            if (low > high + span) return false;
            int best = -1, finish = -1, pay = 0;
            double value = -1.e12, opt = 0;
            Sum step, end;
            Block out;
            int reach = 5;
            auto attempt = [&](int anchor, int back) {
                Block y;
                for (int n = 0; n <= span; n++) {
                    int a = anchor - back * n, b = a + n;
                    if (a < 0 || b > m) break;
                    if (n) {
                        int u = p[back ? a : b - 1];
                        if (locked[u] == epoch) break;
                        if (back) {
                            y = Block{};
                            for (int q = a; q < b; q++) y.add(p[q]);
                        } else
                            y.add(u);
                    }
                    if (a > high || b < low || (!depth && !n)) continue;
                    Sum v = propose(a, b, y);
                    double edge = .001 * s.invQG * v.g - .000002 * v.e + v.gift + coin;
                    if (!n) {
                        double gain = dlogqFast(s.G, s.invQG, .001 * v.g) - .000002 * v.e + v.gift + coin -
                                      (v.bill - s.cost) * INV_B * price;
                        if (gain + w.total * pressure <= opt ||
                            tide.at - tide.full[tide.index(v.bill, s.Gi + v.g, s.Ei + v.e)] <= 32)
                            continue;
                        int d = 0;
                        if (!w.freeAll) {
                            for (int i = 0; i < N; i++) {
                                int u = i < a ? p[i] : i < a + x.n ? x.v[i - a] : p[i - x.n];
                                int h = w.distance(u, i);
                                if (h > 8) {
                                    d = w.forbidden;
                                    break;
                                }
                                d += w.multiplier[u] * h;
                            }
                        }
                        gain -= pressure * (d - w.total);
                        if (d != w.forbidden && gain > opt) opt = gain, finish = a, end = v, pay = d;
                        continue;
                    }
                    double d = 0;
                    if (!w.freeAll)
                        for (int i = 0; i < x.n; i++) {
                            int u = x.v[i], off = a + i;
                            d += w.multiplier[u] * max({0, lo[u] - off - n, off - hi[u]});
                        }
                    // Project putting Y either before or after X. Use the better bill
                    // while estimating the value of its missing links by dual prices.
                    ll bill = t.bill + x.c + A[a] * x.h + (H[m] - H[b]) * x.o + min(x.o * y.h, y.o * x.h);
                    double key =
                        edge + res[y.v[n - 1]] + bid[y.v[0]] - price * INV_B * (bill - s.cost) - pressure * d;
                    if (key < -.54 * scal) continue;
                    key += .26 * r.uni() / invT;
                    if (key > value) best = a, out = y, value = key, step = v;
                }
            };
            attempt(slot, 0);
            if (low <= high) attempt(low, 0), attempt(high, 1);
            for (int i = 0; i < min(reach, PREFN[l]); i++) {
                int a = at[PREF[l * 24 + i] & 65535];
                if (a >= 0) attempt(a, 1);
            }
            for (int i = 0; i < min(reach, nr[f]); i++) {
                int b = at[invQ[f][i]];
                if (b >= 0) attempt(b + 1, 0);
            }
            if (finish >= 0) {
                replace(finish, finish, Block{}, end);
                copy_n(p, N, s.p.data());
                s.Gi += end.g;
                s.Ei += end.e;
                s.cost = end.bill;
                s.syncGE();
                s.rebuild(0, N - 1);
                Move h;
                h.c = N - 1;
                w.update(s, h, pay - w.total);
                tide.record(s);
                if (!w.total) offerBest(s);
                return true;
            }
            if (best < 0) return false;
            slot = best + x.n;
            replace(best, best + out.n, out, step);
        }
        return false;
    }

    int batch(State& s, WindowPenalty& w, RNG& r, double frac, double invT, double price, double pressure) {
        if (frac < .065 || frac > .958) return 0;
        return run(s, w, r, invT, price, pressure);
    }
} shuttle;

// Alternate between a desired outgoing arc and its installed predecessor
// to find cuts competing for the same jobs. Launch a short, independent
// walk from this connected set. Its chains can cross the boundary. Return
// the best complete schedule from the excursion to the main walk.
struct Circuit {
    static constexpr int plan = 8;
    int at[505], visits = 0, n = 0, tails[505];
    State keep;
    WindowPenalty tab;

    void insert(int u) {
        if (u >= 0 && at[u] != visits) at[u] = visits, tails[n++] = u;
    }

    void gather(const State& s, RNG& r) {
        ++visits;
        n = 0;
        if (impact.n && !(impact.mode & 32))
            insert(impact.latest[(impact.n - 1 - r.range(min(256, impact.n))) & 255]);
        else
            insert(BADN ? BADA[r.range(BADN)] : r.range(N));
        int span = min(N, impact.mode & 64 ? 10 : impact.mode & 128 ? 52 : 20);
        for (int t = 0; n < span && t < n; t++) {
            int u = tails[t], a = s.pos[u], v = s.at(a + 1);
            {
                insert(v);
                insert(s.at(a - 1));
            }
            if (impact.mode && !(impact.mode & 256))
                for (int j = 0; j < 4; j++) {
                    auto h = impact.sample(u, r);
                    if (h.peer >= 0) {
                        insert(h.peer);
                        insert(s.at(s.pos[h.head] - 1));
                    }
                }
            for (int j = 0; j < ((impact.mode & 512) ? 1 : 3); j++) {
                if (PREFN[u]) {
                    int y = PREF[24 * u + r.range(min(6, PREFN[u]))] & 65535;
                    insert(s.at(s.pos[y] - 1));
                }
                if (v >= 0 && nr[v]) insert(invQ[v][r.range(min(nr[v], 6))]);
            }
            if (recent.count) {
                int y = recent.next[u][r.range(recent.count)];
                if (y >= 0) insert(s.at(s.pos[y] - 1));
            }
        }
    }

    bool propose(const State& s, RNG& r, Move& m) {
        int u = tails[r.range(n)], i = s.pos[u] + 1, j;
        if (i < N && nr[s.p[i]] && r.range(2)) {
            int v = s.p[i];
            j = i;
            i = s.pos[invQ[v][r.range(min(nr[v], 7))]] + 1;
        } else {
            int v = tableQ[u][r.range(32)] & 65535;
            if (recent.count && r.range(6) == 0) v = recent.next[u][r.range(recent.count)];
            if (v < 0) return false;
            j = s.pos[v];
        }
        if (i == j || i == j + 1) return false;
        bool side = r.range(2);
        int len = r.range(2) ? 1 : r.range(2) ? 1 + r.range(5) : side ? coalFwd[s.p[j]] : coalBwd[s.p[i - 1]];
        if (i < j) {
            m.a = side ? i : max(0, i - len);
            m.b = side ? j : i;
            m.c = (side ? min(j + len, N) : j) - 1;
        } else {
            m.a = j;
            m.b = side ? min(i - 1, j + len) : max(j + 1, i - len);
            m.c = i - 1;
        }
        if (m.b == m.a || m.b > m.c) return false;
        deltaBlock(s, m);
        return true;
    }

    int run(State& s, WindowPenalty& w, RNG& r, double invT, double price, double pressure, double deadline) {
        gather(s, r);
        int rounds = impact.mode & 2048 ? 512 : impact.mode & 4096 ? 2048 : 1024;
        int moved = 0, chosen = 0;
        keep = s;
        tab = w;
        auto merit = [&]() { return s.F() - pressure * w.total - (price - 1.) * s.cost * INV_B; };
        double top = merit();
        double old = extension;
        {
            for (int k = 0; k < rounds; ++k) {
                if (!(k & 255) && elapsed() > deadline) break;
                double t = (impact.mode & 131072 ? 2.65 : impact.mode & 262144 ? 1.27 : 1.78) / invT;
                t *= max(.12, 1. - double(k) / rounds);
                Move m;
                if (!propose(s, r, m)) continue;
                int before = w.before(m);
                double delta = deltaF(s, m, 1, price);
                double room = delta + coins[r.next() & 4095] * t;
                room += relief.add(s, m);
                if (room + before * pressure <= -.28 * scal || !precedenceBlock(s, m)) continue;
                int d = w.delta(s, m, before, [](int) { return false; });
                if (d == w.forbidden) continue;
                if (room > d * pressure) {
                    if (tide.avoid(s, m, room - pressure * d)) continue;
                    turn(s, w, m, d);
                } else {
                    extension = t * recovery;
                    prevDepth = layers;
                    if (!chainStep(s, w, m, room, price, pressure, prevDepth)) continue;
                }
                ++moved;
                tide.record(s);
                if (!w.total) offerBest(s);
                double q = merit();
                if (q > top) {
                    keep = s;
                    tab = w;
                    chosen = moved;
                    top = q;
                }
            }
        }
        s = keep;
        w = tab;
        extension = old;
        if (chosen) {
            tide.record(s);
        }
        return !!chosen;
    }
} circuit;

// Main simulated annealing search.
static void anneal(State& s, RNG& rng, double deadline, double heat = 1., double mu0 = .0) {
    if (heat > .5 && N >= 50) edgePrices(1. / max(1., Qsum + s.G));
    purse.fresh();
    relief.init();
    double adjustAt = .12;
    const double curve = .11, cooldown = 1, stopsoft = .982, CH = .059, fade = .058;
    const int mode = 1, width = 4, bias = 6;
    const double factor = 1.82, initprice = .35, pEnd = .747;
    scan = 2;
    term = .6;
    double qq = 1. / QG_EST;
    edgeScale = 29000 / (qq * 100 + .002);
    for (int i = 0; i < N; ++i) {
        xc[i] = 0;
        for (int j = 0; j < N; ++j) merit[i][j] = int(edgeScale * (qq * sv(i, j) - .002 * rv(i, j)));
    }
    edgeScale *= INV_B;
    const double live = .874, kept = 1.4, rho = .27, lambda = .05;
    double ema = -1;
    int hist[505];
    for (int i = 0; i < N; i++) hist[s.p[i]] = s.at(i + 1);
    int chance = 8;
    const int GRate = 256;
    therm = 1.18;
    baseNoise = 1;
    lenG = 7;
    keepG = 5;
    if (N >= 50)
        for (double& d : shock) {
            double u = (rng.range(1048576) + .5) / 1048576.;
            d = -log(-log(u));
        }
    weightR = .82;
    limitR = .34;
    pruneR = .7;
    scal = .001 + 38 * min(.01, s.invQG);
    layers = 12;
    recovery = 1.63;
    nextK = 30;
    stepK = 5;
    origin = .039;
    const double grantW = .76, gateW = 1, radiusW = 1.5;
    const int freq = 8;
    caution = .30;
    timeoutR = 3;
    const double lose = 2.52;
    invK = stepK;
    if (invK && N >= 50) prepareIncoming();
    double fraction = 0;
    const double ramp = lose * 1.875, pivot = .018;
    const int liftR = 7;
    maxBlock = 4;
    extendC = 6;
    multiK = 4;
    nShift = GAP;
    for (int i = 0; i < 4096; i++) coins[i] = -log((i + .5) / 4096.);
    rare = 13;
    activeP = 4;
    oldP = 2;
    GAP = 6;
    coalP = 6;
    conf = 1.5;
    prior = .06;
    rent = .05;
    const bool adapt = N >= 20, mainPass = heat > .5;
    if (mainPass) {
        recent.count = recent.slot = 0;
        fill_n(coalFwd, N, 1);
        fill_n(coalBwd, N, 1);
    }
    double scale = .001 + 38. * min(.01, s.invQG);
    double T0 = adapt ? scale * (mainPass ? .38 : .135) : heat * estimateT0(s, rng, 1);
    double Tend = adapt ? scale * .055 : T0 * 1e-4;
    double invT = 1. / T0, adj = .0;
    long last = 0;
    double start = elapsed(), invDur = 1. / max(1e-9, deadline - start);
    offerBest(s);
    long accepted = 0, iters = 0;
    WindowPenalty win;
    State peak;
    double high = -numeric_limits<double>::infinity();
    int arcs = 0;
    for (const auto& row : succ) arcs += int(row.size());
    const unsigned shortlist = N < 50 ? 0u : (4 * arcs < N ? 6 : 13);
    const int fq = 15 - mode;
    if (shortlist) initQ(shortlist);
    bool soft = mainPass && shortlist && s.cost <= B;
    if (soft) {
        fill_n(win.multiplier, N, 4);
        win.init(s);
        win.freeAll = true;
        for (int u = 0; u < N; u++)
            if (lo[u] || hi[u] != N - 1) win.freeAll = false;
    }
    double control = 1.;
    int feasibleSamples = 0;
    const double extra = (mainPass && shortlist) ? initialExtraPrice(s) : .0;
    double pressure = .0, price = 1.;
    auto closeWindows = [&]() {
        soft = false;
        if (!win.total) return;
        auto p = repairToward(s.p);
        if (validOrder(p) && fullCost(p) <= B)
            s.init(p);
        else
            s = BEST;
        win.total = 0;
        offerBest(s);
    };
    // Try the most recent prefix sets while the walk can still build on a gain.
    int stamp0 = 0, mid0 = 0, late0 = 0;
    double nextMerge = .625;
    // Reorient the walk at intervals, carrying earlier prefix routes along.
    double reflect = .385;
    constexpr double sens = .92, goalTune = 1.1, startLag = .28;
    constexpr int tau = 15;
    RNG localChain(rng.s ^ 0xd6b88aa9476ULL);
    static Pivot dual;
    RNG pivotRng(rng.s ^ 0xabb195c18ULL);
    RNG grow(rng.s ^ 0xc0371793ULL);
    for (;; iters++) {
        if ((iters & 255) == 0) {
            double t = elapsed();
            tick = 1 + timeoutR + int(iters >> 10);
            if (t > deadline) break;
            double frac = (t - start) * invDur;
            fraction = frac;
            two.phase = frac;
            layers = frac < .44 ? 12 : 12;
            chance = frac < .42 ? 10 : 11;
            oldP = 3 + (frac < .45 ? -1 : 1) * 1;
            if (soft && frac >= reflect && frac < .956 && !(iters & 16383)) {
                reflect += .25;
                adjustAt = frac;
                purse.reset();
                mirror(s, win, shortlist);
                chronicle.index();
                purse.fresh();
                high = -1e20;
                auto invert = [](auto row) {
                    int prev[505];
                    fill_n(prev, N, -1);
                    for (int i = 0; i < N; i++)
                        if (row[i] >= 0) prev[row[i]] = i;
                    copy_n(prev, N, row);
                };
                invert(hist);
                for (int k = 0; k < min(tau, drift.at); k++) invert(drift.lag[k]);
            }
            if (soft && frac >= adjustAt) {
                adjustAt = frac + .052;
                if (frac >= .12 && frac < .959)
                    relief.update(s, frac);
                else
                    relief.strength = 0.;
            }
            if (soft && !(iters & 2047)) {
                accepted += shuttle.batch(s, win, grow, frac, invT, price, pressure);
            }
            if (soft && frac > .12 && frac < .958 && !(iters & (impact.mode & 1048576 ? 4095 : 16383)))
                accepted += circuit.run(s, win, localChain, invT, price, pressure, deadline);
            if (soft && frac >= archStart && !(iters & (archEvery - 1)))
                for (int j = 0; j < max(1, 256 / archEvery); j++)
                    accepted += arch(s, win, rng, invT, price, pressure);
            if (soft && dual.mode && frac >= dual.start && frac < .982 && !(iters & (dual.every - 1)) &&
                dual.drive(s, win, pivotRng, invT, price, pressure))
                ++accepted;
            if (mainPass && shortlist && frac >= .08 + memory0.seen * .15) memory0.update(s);
            if (mainPass && shortlist && !(iters & 16383)) flow.observe(s, frac);
            if (mainPass && shortlist) {
                if (!net.n && frac >= net.next) {
                    purse.reset();
                    edgePrices(s.invQG);
                    alternatives(s);
                    makeCandidates();
                    initQ(shortlist);
                    prepareIncoming();
                    purse.fresh();
                }
                net.save(s, frac);
            }
            if (mainPass && shortlist && frac >= nextMerge && frac < .975 && !BEST.p.empty()) {
                nextMerge += .085;
                State b = BEST;
                double f = BEST_F;
                net.solve(b, deadline, max(0, net.n - 960));
                // Keep any better legal answer. Only restart from it if it
                // also beats the current walk under the current search prices.
                if (BEST_F > f + 1e-12 &&
                    BEST_F - s.F() + pressure * win.total > (price - 1) * (BEST.cost - s.cost) * INV_B) {
                    s = BEST;
                    if (soft) {
                        // The incumbent is legal. No prefix charge survives this replacement.
                        win.total = 0;
                        win.init(s);
                    }
                }
            }
            if (N >= 20 && (iters & 16383) == 0) {
                if (!iters || (iters & 131071) == 0) refreshValues(s);
                refreshBad(s);
            }
            if (shortlist) {
                if (frac >= .03) {
                    if (!(iters & 4095)) purse.sample(s);
                }
                if ((iters & 8191) == 0) updateCoalitions(s, rng);
                if (mainPass && (iters & 4095) == 0) {
                    double f = s.F();
                    if (f > high) {
                        peak = s;
                        high = f;
                    }
                    if ((iters & (chronicle.active ? 32767 : 131071)) == 0) {
                        // Use three rates for the archive. Older links persist across many updates.
                        if (chronicle.active && recent.count == 16) {
                            if (!(stamp0 % 8))
                                recent.slot = 12 + late0++ % 4;
                            else if (!(stamp0 % 2))
                                recent.slot = 6 + mid0++ % 6;
                            else
                                recent.slot = stamp0 / 2 % 6;
                        }
                        stamp0++;
                        recent.save(peak);
                        chronicle.index();
                        high = -numeric_limits<double>::infinity();
                    }
                }
                if ((iters & 511) == 0) {
                    int u = int((iters >> 8) % N);
                    rerank(s, u);
                    rerank(s, (u + 1) % N);
                    pairCuts(s, u);
                    pairCuts(s, (u + 1) % N);
                    fillQ(u, shortlist);
                    fillQ((u + 1) % N, shortlist);
                }
                if (mainPass)
                    price = 1. + initprice * extra * max(.0, 1. - frac / pEnd);
                else if (mu0 > .0)
                    price = 1. + mu0 * max(.0, 1. - 1.2 * frac);
            }
            if (soft) {
                double u = frac / stopsoft;
                if (u >= 1.)
                    closeWindows();
                else {
                    if (iters && !win.total) ++feasibleSamples;
                    if (iters && (iters & 8191) == 0) {
                        control = clamp(control * exp(.10 * (CH * .18 - feasibleSamples / 32.)), .04, 4.);
                        feasibleSamples = 0;
                        if (!win.freeAll && (iters & 65535) == 0) win.adjust(s);
                    }
                    pressure = scale * .075 * .25 * control * pow(2. / .075, u * u);
                }
            }
            if (adapt && iters && (iters & 8191) == 0) {
                double rate = (accepted - last) / 8192.;
                double decay = shortlist && mainPass ? fade : .01;
                double target = factor * (shortlist ? 1.2 : 1.) * (mainPass ? .019 : .003) *
                                pow(decay, frac * (1 + curve * (1 - frac)) * cooldown);
                int changes = 0;
                for (int i = 0; i < N; i++) {
                    int &h = hist[s.p[i]], v = s.at(i + 1);
                    changes += h != v;
                    h = v;
                }
                double goal = N * (1 - exp(-kept * target * 8192 / N));
                double ratio = changes / (goal + .02);
                if (mainPass && shortlist) {
                    ratio *= flow.response;
                    if (frac >= startLag)
                        ratio *= goalTune * drift.observe(s, tau, goal, changes, target, sens);
                }
                if (ema < 0) ema = ratio;
                ema += (ratio - ema) * rho;
                double step =
                    clamp(-lambda * log(.025 + live * ema + (1 - live) * rate / (target + 1e-6)), -.06, .06);
                adj = clamp(adj + step, -1.8, 1.);
                last = accepted;
            }
            invT = 1. / (T0 * pow(Tend / T0, frac) * exp(adj));
        }
        extension = recovery / invT;
        Move m;
        double carry = -1;
        if (shortlist && iters % GRate == 0) {
            if (!heatBath(s, rng, m, invT, price, soft ? pressure : 0, carry)) continue;
        } else if (shortlist && (rng.s >> 60) < (unsigned)mode) {
            if (!((rng.s & 7) ? braid(s, rng, m, width, bias) : four(s, rng, m, width, bias))) continue;
        } else if (shortlist && int((rng.s >> 60)) < mode + fq) {
            if ((int)(rng.s >> 48 & 15) < chance) {
                if (!fan(s, rng, m, invT, price, pressure * min(10, win.total), carry)) continue;
            } else if (!quick(s, rng, m))
                continue;
        } else if (!propose(s, rng, m, shortlist))
            continue;
        double d = deltaF(s, m, 1, price);
        if (soft) {
            d += relief.add(s, m);
            int old = win.before(m);
            double coin = carry >= 0 ? carry : coins[rng.next() & 4095] / invT;
            // The widening gate controls work only. Passing a pair still
            // requires the original draw over the complete chain and penalties.
            auto rescue = [&](double bump) {
                if (m.type || fraction < pivot) return;
                double grant = coin * (lose + fraction * fraction * ramp);
                // A single poor link can dominate the first move. Screen the
                // retained part against a dual estimate. Neither this estimate
                // nor the extra screening allowance enters the acceptance test.
                if (fraction >= origin + .01 && d + grant <= bump && int((rng.s >> 34) & 15) < freq) {
                    if (d + grant + radiusW * scal <= bump && d + coin + 1.78 * scal <= bump) return;
                    auto loss = [&](int a, int b) {
                        if (a < 0 || b >= N) return 0.;
                        int x = s.p[a], y = s.p[b];
                        uint32_t e = junction[x][y];
                        return res[x] + bid[y] - (e & 524287) * .001 * s.invQG + (e >> 19) * .000002;
                    };
                    double opt = max({loss(m.a - 1, m.b), loss(m.c, m.a), loss(m.b - 1, m.c + 1)});
                    grant = gateW * grant + grantW * opt;
                }
                if (filter0.select(s, m, d, coin, fraction, invT, price, bump, d + grant > bump, win,
                                   pressure) &&
                    precedenceBlock(s, m)) {
                    prevDepth = fraction >= origin ? layers : 0;
                    if (chainStep(s, win, m, d + coin, price, pressure, prevDepth)) {
                        tide.record(s);
                        ++accepted;
                        if (!win.total) offerBest(s);
                    }
                }
            };
            if (d + coin + pressure * old <= 0) {
                rescue(0);
                continue;
            }
            auto reject = [&](int x) { return d + coin <= pressure * x; };
            int diff = win.delta(s, m, old, reject);
            if (diff == WindowPenalty::forbidden || reject(diff)) {
                if (!m.type && fraction >= pivot) {
                    int z0 = s.p[m.a], z1 = s.p[m.b];
                    int pay = win.freeAll ? 0
                                          : win.weight[m.a] * win.distance(z0, m.a + m.c + 1 - m.b) +
                                                win.weight[m.b] * win.distance(z1, m.a);
                    rescue(pressure * (pay - old));
                }
                continue;
            }
            if (tide.avoid(s, m, d + coin - pressure * diff)) continue;
            if (!(m.type == 2 ? fourPrec(s, m) : m.type ? precedenceSwap(s, m) : precedenceBlock(s, m))) {
                if (!m.type && int(rng.s >> 50 & 15) < liftR && lift(s, m, win, coin, price, pressure, rng)) {
                    accepted++;
                    if (!win.total) offerBest(s);
                }
                continue;
            }
            if (!m.type) {
                turn(s, win, m, diff);
            } else {
                applyMove(s, m);
                win.update(s, m, diff);
            }
            tide.record(s);
        } else {
            if (d < 0 && d + (carry >= 0 ? carry : coins[rng.next() & 4095] / invT) <= 0) continue;
            if (!feasibleMove(s, m)) continue;
            applyMove(s, m);
        }
        accepted++;
        if (!win.total && (d > 0 || soft || price != 1.) && s.cost <= B) offerBest(s);
    }
    purse.reset();
    closeWindows();
    offerBest(s);
    BADN = 0;
}

// A beam over arbitrary ordered prefixes of up to 126 variable-size pieces.
// For reverse sweeps, reverse the piece list, transpose the connections,
// and exchange output tokens and input price in the pair bill.
static uint16_t netEdgeFreq[505][505];
static int netEdgeTotal = 0;

static void buildNetEdges() {
    if (!net.n) {
        netEdgeTotal = 0;
        return;
    }
    for (int i = 0; i < N; ++i) memset(netEdgeFreq[i], 0, sizeof(uint16_t) * N);
    for (int r = 0; r < net.n; ++r) {
        const int16_t* row = net.p[r];
        for (int k = 0; k + 1 < N; ++k) netEdgeFreq[row[k]][row[k + 1]]++;
    }
    netEdgeTotal = net.n;
}

static inline double netStrength(int a, int b) {
    if (a < 0 || b < 0 || a >= N || b >= N || !netEdgeTotal) return .0;
    return min(1., double(netEdgeFreq[a][b]) / netEdgeTotal);
}

LX
struct Band {
    using U64 = uint64_t;

    struct Mask {
        U64 a, b;

        Mask operator&(Mask x) const { return {a & x.a, b & x.b}; }

        Mask operator|(Mask x) const { return {a | x.a, b | x.b}; }

        void mark(int k) { (k < 64 ? a : b) |= 1ULL << (k & 63); }

        void del(int k) { (k < 64 ? a : b) &= ~(1ULL << (k & 63)); }

        int first() const { return a ? __builtin_ctzll(a) : 64 + __builtin_ctzll(b); }

        int pop() {
            if (a) {
                int i = __builtin_ctzll(a);
                a &= a - 1;
                return i;
            }
            int i = __builtin_ctzll(b) + 64;
            b &= b - 1;
            return i;
        }

        bool has(int k) const { return ((k < 64 ? a : b) >> (k & 63)) & 1; }

        int count() const { return __builtin_popcountll(a) + __builtin_popcountll(b); }

        operator bool() const { return a || b; }
    };

    static Mask prefix(int i) {
        return {i < 64 ? (1ULL << i) - 1 : ~0ULL, i <= 64 ? 0ULL : (1ULL << (i - 64)) - 1};
    }

    static constexpr int M = 128, H = 1 << 16, W = 1024, K = 24;

    struct Job {
        int at, to, early, late, from, last, len, deadline;
        ll o, p;
        Mask pred, pref;
    };

    struct Line {
        Mask rem, due;
        int tm, last;
        unsigned hash;
        double value;
    };

    struct Ed {
        double raw, f;
        unsigned code;
        int src;
        short job;
    };

    struct Back {
        short father, job;
    };

    int width = 244, degree = 15, span = 112, cap = 6;
    double costPrice = 1.;
    double fee = .188, noise = .044, alpha0 = .24, disp = .12;
    int cutbin[W * (K + 8)];
    double margin = .11, bins = 126;
    double noise0[4096];
    double wobble = .1, mix = 1.37, chance = .81, grip = 1;
    int brk[505] = {};
    int tries = 5, land = 2;
    double breadth = 1.04, capRange = .6, wide = 1.4;

    pair<int, int> select(const State& s, RNG& rng) {
        int n = min({N, 126, span / 2 + rng.range(span)});
        if (rng.uni() >= chance) {
            int start = rng.range(N - n + 1);
            if (rng.range(5) == 0) start = rng.range(2) ? 0 : N - n;
            fill_n(brk, N, 1);
            return {start, start + n};
        }
        int count = min(land, (n + 10) / 11);
        double unit = .001 + 38 * min(.01, s.invQG), cash[505], val[505];
        int ranking[505], center[2];
        int left = N, right = 0;
        for (int i = 1; i < N; i++) {
            int a = s.p[i - 1], b = s.p[i];
            double ev = sv(a, b) * s.invQG - .002 * rv(a, b);
            cash[i] = (ev - grip * (res[a] + bid[b])) / unit +
                      mix * (netEdgeTotal ? netStrength(a, b) : memory0.strength(a, b));
            ranking[i - 1] = i;
        }
        cash[0] = .5;
        // Center on a pair of expensive junctions that can be bridged.
        double g = 1.e6;
        int first = rng.range(N), second = rng.range(N);
        for (int r = 0; r < tries; r++) {
            int i = 1 + rng.range(N - 1), a = s.p[i - 1];
            int num = min(PREFN[a], 14);
            if (!num) continue;
            int u = preferred[a][rng.range(num)];
            int j = s.pos[u];
            if (!j || abs(j - i) < n / 6 || abs(j - i) > capRange * N) continue;
            double b = cash[i] + cash[j] + (res[a] + bid[u] - sv(a, u) * s.invQG + .002 * rv(a, u)) / unit;
            if (b < g) first = i, second = j, g = b;
        }
        center[0] = first;
        center[1] = second;
        double fuzz = wobble * (.5 + rng.uni());
        double w = wide * min(N, max(n, int(n * (1 + rng.uni()))));
        for (int i = 1; i < N; ++i) {
            int d = N;
            for (int j = 0; j < count; j++) d = min(d, abs(i - center[j]));
            double z = (d * count - .42 * n) / w;
            double near = z;
            val[i] = near + breadth * cash[i] - fuzz * shock[rng.next() & 65535];
            brk[i - 1] = 0;
        }
        nth_element(ranking, ranking + n - 1, ranking + N - 1, [&](int a, int b) { return val[a] < val[b]; });
        for (int k = 0; k < n - 1; k++) {
            int i = ranking[k];
            left = min(i, left);
            right = max(i, right);
            brk[i - 1] = 1;
        }
        left = max(0, left - 1);
        right = min(N, right + 1);
        if (left < n / 6) left = 0;
        if (N - right < n / 6) right = N;
        return {left, right};
    }

    int generation = 0, tab[H] = {}, loc[H], own[505], dueOrder[M], units;
    unsigned key[M];
    double value[M][M], share[M], prior[M], slope, unit;
    ll po[M], pp[M];
    int pi[M];
    Job job[M];
    Ed pool[W * (K + 8)];
    Line front[W], after[W];
    Back route[M][W];

    Band() {
        RNG gen(212733);
        for (auto& x : key) x = gen.next();
    }

    double w(int a, int b) const {
        uint32_t e = junction[a][b];
        return (e & 524287) * slope - (e >> 19) * .000002;
    }

    void prepare(const State& s, RNG& rng, int l, int r, bool rev) {
        unit = .001 + 38 * min(.01, s.invQG);
        slope = s.invQG * .001;
        int m = 0;
        fill_n(own, N, -1);
        for (int i = l; i < r;) {
            int j = i + 1;
            while (j < r && !brk[j - 1]) ++j;
            Job& z = job[m++];
            z.at = i;
            z.to = j;
            i = j;
        }
        units = m;
        if (rev) reverse(job, job + m);
        po[0] = pp[0] = pi[0] = 0;
        for (int i = 0; i < m; i++) {
            auto& z = job[i];
            int a = z.at, b = z.to;
            int low = 0, high = N;
            for (int k = a; k < b; k++) {
                int u = s.p[k];
                own[u] = i;
                low = max(low, lo[u] - k + a);
                high = min(high, hi[u] - k + a);
            }
            z.len = b - a;
            z.early = rev ? r - high - z.len : low - l;
            z.late = rev ? r - low - z.len : high - l;
            z.o = s.PO[b] - s.PO[a];
            z.p = s.PP[b] - s.PP[a];
            if (rev) swap(z.o, z.p);
            z.from = s.p[rev ? b - 1 : a];
            z.last = s.p[rev ? a : b - 1];
            po[i + 1] = po[i] + z.o;
            pp[i + 1] = pp[i] + z.p;
            pi[i + 1] = pi[i] + z.len;
            dueOrder[i] = i;
        }
        sort(dueOrder, dueOrder + m, [&](int i, int j) { return job[i].late < job[j].late; });
        for (int i = 0; i < m; i++) job[dueOrder[i]].deadline = i;
        int before = l ? s.p[l - 1] : N, next = r < N ? s.p[r] : N;
        job[m].last = rev ? next : before;
        job[m].from = rev ? before : next;
        auto arc = [&](int a, int b) { return rev ? w(b, a) : w(a, b); };
        for (int a = 0; a <= m; a++) {
            int u = job[a].last, b = a == m ? 0 : a + 1, v = job[b].from;
            double z = arc(u, v);
            prior[b] = z;
            share[a] = (u == N || v == N)
                           ? z * .5
                           : ((1 - alpha0) * .5 * (z + (rev ? bid[u] - res[v] : res[u] - bid[v])) +
                              alpha0 * (rev ? bid[u] : res[u]));
        }
        for (int i = 0; i <= m; i++) {
            Job& d = job[i];
            d.pref = {};
            d.pred = {};
            if (i < m)
                for (int k = d.at; k < d.to; k++) {
                    int v = s.p[k];
                    for (int a : (rev ? succ[v] : pred[v]))
                        if (own[a] >= 0 && own[a] != i) d.pred.mark(own[a]);
                }
            double rank[K];
            int nn = 0, ind[K];
            int k = i == m ? 0 : i + 1;
            for (int j = 0; j <= m; j++) {
                double delta = arc(d.last, job[j].from) - prior[j] + share[j ? j - 1 : m] - share[i];
                value[i][j] = delta / unit;
                if (netEdgeTotal && j != m && j != i && j != k) {
                    double ns = rev ? netStrength(job[j].from, d.last) : netStrength(d.last, job[j].from);
                    if (ns > .01) delta += .12 * unit * ns;
                }
                if (j == m || j == i || j == k) continue;
                double z = delta - disp * unit *
                                       (.014 * abs(pi[k] - pi[j]) +
                                        .2 * min(4, max({0, job[j].early - pi[k], pi[k] - job[j].late})));
                if (nn == degree && rank[nn - 1] >= z) continue;
                int t = min(nn, degree - 1);
                while (t && rank[t - 1] < z) rank[t] = rank[t - 1], ind[t] = ind[t - 1], --t;
                rank[t] = z;
                ind[t] = j;
                nn = min(nn + 1, degree);
            }
            for (int j = 0; j < nn; j++) d.pref.mark(ind[j]);
        }
    }

    void scan(State& s, RNG& rng, int l, int r, bool rev, double stop) {
        prepare(s, rng, l, r, rev);
        int m = units;
        Line *x = front, *y = after;
        x[0] = {prefix(m), prefix(m), 0, m, 0, 0};
        int n = 1, best = -1, ix = 0;
        double high = 1.e-12, low = -1.;
        int owner = 0, id0 = -1;
        double ev = fee * unit * (.4 + 1.2 * rng.uni()), eta = noise * unit * 1.7 * rng.uni();
        double inv = costPrice * INV_B / unit;
        ev /= unit;
        eta /= unit;
        for (int i = 0; i < 4096; i++) noise0[i] = eta * shock[rng.next() & 65535];
        for (int k = 0; k < m && n; k++) {
            if (!(k & 3) && elapsed() > stop) break;
            int num = 0;
            generation++;
            int counts[256] = {};
            double floor = low - margin;
            Mask suffix = {~prefix(k + 1).a & prefix(m).a, ~prefix(k + 1).b & prefix(m).b};
            for (int j = 0; j < n; j++) {
                auto& t = x[j];
                Mask a = t.rem;
                int w = dueOrder[t.due.first()], expires = job[w].late, at = t.tm;
                if (expires < at) continue;
                int v = t.last;
                Mask heads = {a.a & ~(a.a << 1), a.b & ~((a.b << 1) | (a.a >> 63))};
                int gaps = heads.count();
                Mask choices = (heads | job[v].pref) & a;
                int base = heads.first();
                if (base + 1 < m && a.has(base + 1)) choices.mark(base + 1);
                if (expires == at) choices = {}, choices.mark(w);
                while (choices) {
                    int i = choices.pop();
                    auto& z = job[i];
                    if (z.early > at || z.late < at || (i != w && expires < at + z.len) || (z.pred & a))
                        continue;
                    int g = gaps + int(i && a.has(i - 1)) + int(a.has(i + 1)) - 1;
                    if (g > cap) continue;
                    // Unplaced positions smaller than i form disjoint runs.
                    ll C = 0;
                    if (i != base) {
                        Mask b = a & prefix(i);
                        while (b) {
                            int u = b.first();
                            int e;
                            if (u < 64) {
                                U64 bits = (~b.a) & (~0ULL << u);
                                if (bits) {
                                    e = __builtin_ctzll(bits);
                                    b.a &= (~0ULL << e);
                                } else {
                                    e = 64;
                                    b.a = 0;
                                }
                            } else {
                                U64 bits = (~b.b) & (~0ULL << (u - 64));
                                e = 64 + __builtin_ctzll(bits);
                                b.b &= (~0ULL << (e - 64));
                            }
                            C += (pp[e] - pp[u]) * z.o - (po[e] - po[u]) * z.p;
                        }
                    }
                    // A return to the reference suffix completes a legal candidate
                    // even if this label would miss the next beam cutoff.
                    double d = t.value + value[v][i] - C * inv;
                    Mask tail = a;
                    tail.del(i);
                    if (tail.a == suffix.a && tail.b == suffix.b) {
                        double cost = d + value[i][k + 1];
                        if (cost > high) high = cost, best = k, owner = j, id0 = i;
                    }
                    unsigned h = t.hash ^ key[i];
                    int b = (h + key[i] * 13585u) >> 16;
                    double fit = d - ev * g + noise0[rng.next() & 4095];
                    if (fit < floor && n > width / 2 && h != 0) continue;
                    int e;
                    if (tab[b] == generation && pool[loc[b]].code == h && pool[loc[b]].job == i) {
                        e = loc[b];
                        if (d <= pool[e].raw) continue;
                        counts[cutbin[e]]--;
                    } else
                        tab[b] = generation, loc[b] = e = num++;
                    int bin = 84 + int(clamp((fit - low) * bins, -84., 171.));
                    counts[bin]++;
                    cutbin[e] = bin;
                    pool[e] = {d, fit, h, j, (short)i};
                }
            }
            // Reduce the label set by approximate score quantiles. Bounds and
            // hash matches affect pruning only. Replay the actual cut sequence.
            int cap = width, minbin = 255;
            while (minbin > 0 && cap > counts[minbin]) cap -= counts[minbin--];
            if (num >= width)
                low += (minbin - 84) / bins;
            else
                low = max(-2.5, low - .2);
            n = 0;
            for (int a = 0; a < num && n < width; a++) {
                int b = cutbin[a];
                if (b < minbin || (b == minbin && --cap < 0)) continue;
                int j = n++;
                auto& c = pool[a];
                int i = c.job;
                auto& z = job[i];
                auto& t = y[j];
                t = x[c.src];
                route[k][j] = {(short)c.src, (short)i};
                t.value = c.raw;
                t.rem.del(i);
                t.due.del(z.deadline);
                t.tm += z.len;
                t.last = i;
                t.hash = c.code;
            }
            swap(x, y);
        }
        if (best >= 0) {
            int ids[M];
            ids[best] = id0;
            ix = owner;
            for (int k = best - 1; k >= 0; k--) {
                auto z = route[k][ix];
                ids[k] = z.job;
                ix = z.father;
            }
            auto p = s.p;
            int a = rev ? r - pi[best + 1] : l;
            for (int k = 0; k <= best; k++) {
                auto& z = job[ids[rev ? best - k : k]];
                for (int j = z.at; j < z.to; j++) p[a++] = s.p[j];
            }
            if (!validOrder(p)) return;
            if (fullCost(p) > B)
                costPrice = min(32., costPrice * 1.35);
            else {
                costPrice = max(1., costPrice * .91);
                if (scoreF(p) > s.F() + 1.e-12) s.init(p), offerBest(s);
            }
        }
    }

    void apply(State& s, RNG& rng, double stop) {
        while (elapsed() < stop) {
            auto [l, r] = select(s, rng);
            int a = r - l;
            scan(s, rng, l, l + a, rng.range(2), stop);
        }
    }
};

// Final hill climb with short block moves and swaps.
static void polish(State& s, double deadline) {
    vector<int> firstSucc(N), lastPred(N);
    bool improved = true;
    while (improved && elapsed() < deadline) {
        improved = false;
        for (int a = 0; a < N && elapsed() < deadline; a++)
            for (int len = 1; len <= 4; len++)
                for (int dir = 0; dir < 2; dir++)
                    for (int d = 1; d < N; d++) {
                        Move m;
                        m.type = 0;
                        if (dir == 0) {
                            m.a = a;
                            m.b = a + len;
                            m.c = m.b + d - 1;
                        } else {
                            m.b = a;
                            m.c = a + len - 1;
                            m.a = a - d;
                        }
                        if (m.a < 0 || m.c >= N || m.b > m.c) break;
                        deltaBlock(s, m);
                        if (deltaF(s, m, 1) > 1e-12 && feasibleMove(s, m)) {
                            applyMove(s, m);
                            improved = true;
                        }
                    }
        if (elapsed() >= deadline) break;
        for (int i = 0; i < N; ++i) {
            int fs = N, lp = -1;
            for (int v : succ[s.p[i]]) fs = min(fs, s.pos[v]);
            for (int u : pred[s.p[i]]) lp = max(lp, s.pos[u]);
            firstSucc[i] = fs;
            lastPred[i] = lp;
        }
        for (int a = 0; a + 2 < N && elapsed() < deadline; ++a) {
            int x = s.p[a], cMax = min({N - 1, hi[x], firstSucc[a] - 1});
            for (int c = a + 2; c <= cMax; ++c) {
                int y = s.p[c];
                if (lo[y] > a || lastPred[c] >= a) continue;
                Move m{};
                m.type = 1;
                m.a = a;
                m.b = -1;
                m.c = c;
                deltaSwap(s, m);
                if (deltaF(s, m, 1) > 1e-12 && feasibleSwap(s, m)) {
                    applyMove(s, m);
                    improved = true;
                    break;
                }
            }
        }
    }
    offerBest(s);
}

// Replace the incumbent if the given order is valid and better.
static void considerRoute(State& incumbent, const vector<int>& order) {
    State candidate;
    candidate.init(order);
    bool improves = incumbent.cost > B ? candidate.cost < incumbent.cost
                                       : candidate.cost <= B && candidate.F() > incumbent.F() + 1e-12;
    if (improves && validOrder(order)) {
        incumbent = std::move(candidate);
        offerBest(incumbent);
    }
}

// Split a stretch of the order into two chains and re-merge them with dynamic programming.
CW static void mergeChains(State& s, RNG& rng, int left, int right, double costWeight) {
    struct Chain {
        vector<int> jobs, required;
        vector<ll> tokens{0};
    } chain[2];

    vector<int> color(N, -1), rank(N, 0);
    int side = 0;
    const int run = 1 + rng.range(6);
    for (int k = left; k < right;) {
        int stop = min(right, k + 1 + rng.range(run));
        for (; k < stop; ++k) {
            int v = s.p[k];
            Chain& c = chain[side];
            color[v] = side;
            c.jobs.push_back(v);
            rank[v] = int(c.jobs.size());
            c.tokens.push_back(c.tokens.back() + O[v]);
        }
        side ^= 1;
    }
    if (chain[1].jobs.empty()) return;
    for (int d = 0; d < 2; ++d)
        for (int v : chain[d].jobs) {
            int need = 0;
            for (int u : pred[v])
                if (color[u] == 1 - d) need = max(need, rank[u]);
            chain[d].required.push_back(need);
        }
    const int n0 = chain[0].jobs.size(), n1 = chain[1].jobs.size(), stride = 2 * (n1 + 1);
    const double impossible = -1e100;
    vector<double> dp((n0 + 1) * stride, impossible);
    vector<unsigned char> parent(dp.size(), 0);
    const int before = s.at(left - 1), after = s.at(right);
    const double gainWeight = 1. / max(1., Qsum + s.G);
    auto arc = [&](int u, int v) { return gainWeight * sv(u, v) - .002 * rv(u, v); };
    dp[0] = dp[1] = 0;
    for (int i = 0; i <= n0; ++i)
        for (int j = 0; j <= n1; ++j) {
            int offset = i * stride + 2 * j, k = left + i + j;
            if (dp[offset] == impossible && dp[offset + 1] == impossible) continue;
            int prev0 = i ? chain[0].jobs[i - 1] : before, prev1 = j ? chain[1].jobs[j - 1] : before;
            ll ctx = L0 + s.PO[left] + chain[0].tokens[i] + chain[1].tokens[j];
            for (int d = 0; d < 2; ++d) {
                int h = d ? j : i, other = d ? i : j;
                const Chain& c = chain[d];
                if (h == int(c.jobs.size()) || c.required[h] > other) continue;
                int v = c.jobs[h];
                if (k < lo[v] || k > hi[v]) continue;
                double f0 = dp[offset] + arc(prev0, v), f1 = dp[offset + 1] + arc(prev1, v);
                int dest = d ? offset + 3 : offset + stride;
                dp[dest] = max(f0, f1) - costWeight * double(ctx * PIN[v]) / B;
                parent[dest] = f1 > f0;
            }
        }
    int i = n0, j = n1, off = i * stride + 2 * j;
    int d = dp[off + 1] + arc(chain[1].jobs.back(), after) > dp[off] + arc(chain[0].jobs.back(), after);
    vector<int> p = s.p;
    for (int k = right - 1; k >= left; --k) {
        int prev = parent[i * stride + 2 * j + d];
        p[k] = d ? chain[1].jobs[--j] : chain[0].jobs[--i];
        d = prev;
    }
    considerRoute(s, p);
}

// Cut the order into short units and reorder nearby units with dynamic programming.
CW static void frontierSearch(State& s, RNG& rng, int width, int maxRun, double costWeight, double deadline) {
    struct Unit {
        int begin, end, earliest, latest;
        ll tokens, price;
    };

    vector<Unit> units;
    vector<int> owner(N);
    for (int a = 0; a < N;) {
        int b = min(N, a + 1 + rng.range(maxRun));
        Unit u{a, b, 0, N, s.PO[b] - s.PO[a], s.PP[b] - s.PP[a]};
        for (int h = a; h < b; ++h) {
            int v = s.p[h];
            owner[v] = units.size();
            u.earliest = max(u.earliest, lo[v] - (h - a));
            u.latest = min(u.latest, hi[v] - (h - a));
        }
        units.push_back(u);
        a = b;
    }
    const int n = units.size();
    width = min(width, n);
    const int masks = 1 << (width - 1), span = 2 * width, cells = masks * span;
    const double impossible = -1e100;
    vector<int> needed(n * width, 0);
    for (int front = 0; front < n; ++front)
        for (int t = 0; t < width && front + t < n; ++t) {
            const Unit& u = units[front + t];
            for (int h = u.begin; h < u.end; ++h)
                for (int p : pred[s.p[h]]) {
                    int idx = owner[p];
                    if (idx >= front && idx != front + t) needed[front * width + t] |= 1 << (idx - front);
                }
        }
    const double slope = 1. / max(1., Qsum + s.G);
    vector<double> link(n * (4 * width + 1));
    for (int a = 0; a < n; ++a)
        for (int b = max(0, a - 2 * width); b < min(n, a + 2 * width + 1); ++b) {
            int x = s.p[units[a].end - 1], y = s.p[units[b].begin];
            link[a * (4 * width + 1) + 2 * width + b - a] = slope * sv(x, y) - .002 * rv(x, y);
        }
    vector<double> dp(cells, impossible), next(cells);
    vector<unsigned short> back((n + 1) * cells);
    vector<int> count(masks), advance(1 << width);
    for (int m = 1; m < masks; ++m) count[m] = count[m >> 1] + (m & 1);
    for (int m = 1; m < (1 << width); ++m) advance[m] = (m & 1) ? 1 + advance[m >> 1] : 0;
    dp[width - 1] = 0;
    for (int layer = 0; layer < n; ++layer) {
        if ((layer & 7) == 0 && elapsed() >= deadline) return;
        fill(next.begin(), next.end(), impossible);
        for (int m = 0; m < masks; ++m) {
            int front = layer - count[m];
            if (front < 0 || front >= n) continue;
            int selected = m << 1;
            if (n - front < width && (selected >> (n - front))) continue;
            int pos = units[front].begin;
            ll ctx = L0 + s.PO[pos];
            for (int bits = selected; bits; bits &= bits - 1) {
                const auto& u = units[front + __builtin_ctz(bits)];
                pos += u.end - u.begin;
                ctx += u.tokens;
            }
            int available = ((1 << min(width, n - front)) - 1) & ~selected;
            for (; available; available &= available - 1) {
                int t = __builtin_ctz(available), b = front + t;
                if ((needed[front * width + t] & ~selected) || pos < units[b].earliest ||
                    pos > units[b].latest)
                    continue;
                int combined = selected | (1 << t), shift = advance[combined],
                    dest = (combined >> (shift + 1)) * span + width + t - shift;
                double best = impossible;
                int prior = 0;
                for (int z = 0; z < span; ++z) {
                    double val = dp[m * span + z];
                    if (val == impossible) continue;
                    int a = front + z - width;
                    if (a >= 0) val += link[a * (4 * width + 1) + 2 * width + b - a];
                    if (val > best) {
                        best = val;
                        prior = m * span + z;
                    }
                }
                if (best == impossible) continue;
                best -= costWeight * double(ctx * units[b].price) / B;
                if (best > next[dest]) {
                    next[dest] = best;
                    back[(layer + 1) * cells + dest] = prior;
                }
            }
        }
        dp.swap(next);
    }
    int z = max_element(dp.begin(), dp.begin() + span) - dp.begin();
    if (dp[z] == impossible) return;
    vector<int> p(N);
    int end = N;
    for (int layer = n; layer > 0; --layer) {
        int front = layer - count[z / span], idx = front + z % span - width;
        const auto& u = units[idx];
        end -= u.end - u.begin;
        copy(s.p.begin() + u.begin, s.p.begin() + u.end, p.begin() + end);
        z = back[layer * cells + z];
    }
    considerRoute(s, p);
}

// For small inputs, find the cheapest feasible order with a subset DP.
CW static void exactBudget(State& s) {
    if (N > 18 || s.cost <= B) return;
    const int size = 1 << N;
    vector<ll> ctx(size, L0), best(size, B + 1);
    vector<unsigned char> parent(size);
    vector<int> need(N, 0);
    for (int v = 0; v < N; ++v)
        for (int p : pred[v]) need[v] |= 1 << p;
    best[0] = 0;
    for (int mask = 0; mask < size; ++mask) {
        if (mask) ctx[mask] = ctx[mask & (mask - 1)] + O[__builtin_ctz(mask)];
        if (best[mask] > B) continue;
        int pos = __builtin_popcount(mask);
        for (int left = (size - 1) ^ mask; left; left &= left - 1) {
            int v = __builtin_ctz(left);
            if ((need[v] & ~mask) || pos < lo[v] || pos > hi[v]) continue;
            ll cost = best[mask] + ctx[mask] * PIN[v] + O[v] * POUT[v];
            int dest = mask | (1 << v);
            if (cost < best[dest]) {
                best[dest] = cost;
                parent[dest] = v;
            }
        }
    }
    if (best.back() <= B) {
        vector<int> p(N);
        int mask = size - 1;
        for (int k = N - 1; k >= 0; --k) {
            p[k] = parent[mask];
            mask ^= 1 << p[k];
        }
        s.init(p);
        offerBest(s);
    }
}

// Exhaustive search for very small inputs.
CW static bool smallSearch(State& s, double deadline) {
    vector<int> order(N), need(N);
    for (int v = 0; v < N; ++v)
        for (int u : pred[v]) need[v] |= 1 << u;
    unsigned visits = 0;
    bool stopped = false;
    auto dfs = [&](auto&& self, int k, int mask, ll ctx, ll cost, double g, double e) -> void {
        if ((++visits & 4095) == 0 && elapsed() >= deadline) stopped = true;
        if (stopped || cost > B) return;
        if (k == N) {
            double f = logq(g) - double(cost) / B - .002 * e;
            if (f > BEST_F) {
                s.init(order);
                offerBest(s);
            }
            return;
        }
        for (int v = 0; v < N; ++v)
            if (!(mask & (1 << v)) && hi[v] < k) return;
        for (int v = 0; v < N; ++v) {
            if ((mask & (1 << v)) || (need[v] & ~mask) || lo[v] > k) continue;
            int last = k ? order[k - 1] : -1;
            order[k] = v;
            self(self, k + 1, mask | (1 << v), ctx + O[v], cost + PIN[v] * ctx + POUT[v] * O[v],
                 g + sv(last, v), e + rv(last, v));
        }
    };
    dfs(dfs, 0, 0, L0, 0, 0, 0);
    return !stopped;
}

// Multi-Agent Collaboration Routing v38. One instance per process.
CW static void exactWindowDP(State& s, double deadline) {
    if (N <= 10 || elapsed() >= deadline) return;
    vector<vector<int>> C(N + 1);
    vector<ll> forcedO(N + 1, L0);
    int maxC = 0;
    for (int k = 0; k <= N; ++k) {
        for (int v = 0; v < N; ++v) {
            if (hi[v] < k)
                forcedO[k] += O[v];
            else if (lo[v] < k && hi[v] >= k)
                C[k].push_back(v);
        }
        maxC = max(maxC, (int)C[k].size());
        if (maxC > 20) return;
    }
    vector<vector<int>> bitOf(N + 1, vector<int>(N, -1));
    for (int k = 0; k <= N; ++k)
        for (int b = 0; b < (int)C[k].size(); ++b) bitOf[k][C[k][b]] = b;
    auto solveLinear = [&](double slope, double price) -> vector<int> {
        struct St {
            uint32_t mask;
            int16_t last;
            double val;
            int parent;
        };
        vector<vector<pair<int16_t, int16_t>>> trace(N + 1);
        vector<vector<St>> lay(2);
        lay[0].push_back({0u, -1, .0, -1});
        constexpr int HSIZE = 1 << 20, MAX_ST = 24000;
        vector<uint64_t> hkey(HSIZE, ~0ULL);
        vector<int> hval(HSIZE, -1), touched;
        touched.reserve(16384);
        for (int k = 0; k < N; ++k) {
            if ((k & 7) == 0 && elapsed() >= deadline) return {};
            int mustBitMask = 0, mustFresh = -1;
            vector<int> elig;
            for (int v = 0; v < N; ++v)
                if (lo[v] <= k && hi[v] >= k) {
                    elig.push_back(v);
                    if (hi[v] == k) {
                        if (bitOf[k][v] >= 0)
                            mustBitMask |= 1 << bitOf[k][v];
                        else
                            mustFresh = v;
                    }
                }
            int szK = (int)C[k].size(), nextBit[22];
            for (int b = 0; b < szK; ++b) nextBit[b] = bitOf[k + 1][C[k][b]];
            struct EI {
                int v, ob, nb;
                uint32_t preq;
            };
            vector<EI> einf;
            for (int v : elig) {
                bool blk = false;
                uint32_t preq = 0;
                for (int u : pred[v]) {
                    if (hi[u] < k) continue;
                    int bu = bitOf[k][u];
                    if (bu >= 0)
                        preq |= 1u << bu;
                    else {
                        blk = true;
                        break;
                    }
                }
                if (!blk) einf.push_back({v, bitOf[k][v], bitOf[k + 1][v], preq});
            }
            auto& curL = lay[k & 1];
            auto& nxtL = lay[!(k & 1)];
            nxtL.clear();
            for (int pos : touched) {
                hkey[pos] = ~0ULL;
                hval[pos] = -1;
            }
            touched.clear();
            for (int si = 0; si < (int)curL.size(); ++si) {
                const St& st = curL[si];
                uint32_t missM = (uint32_t)mustBitMask & ~st.mask;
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
                        if (mustFresh >= 0) {
                            if (v != mustFresh) continue;
                        } else if (ei.ob < 0 || !((missM >> ei.ob) & 1u))
                            continue;
                    }
                    if ((ei.preq & ~st.mask) != 0) continue;
                    uint32_t nm = proj | (ei.nb >= 0 ? (1u << ei.nb) : 0u);
                    double lk = st.last >= 0 ? (slope * sv(st.last, v) - .002 * rv(st.last, v)) : .0;
                    double nv = st.val + lk - price * double(ctx * PIN[v] + O[v] * POUT[v]) * INV_B;
                    uint64_t key = ((uint64_t)nm << 10) | (uint64_t)(v + 1);
                    int h = int((key * 0x9e3779b97f4a7c15ULL) >> (64 - 20));
                    while (hkey[h] != ~0ULL && hkey[h] != key) h = (h + 1) & (HSIZE - 1);
                    if (hkey[h] == ~0ULL) {
                        hkey[h] = key;
                        hval[h] = (int)nxtL.size();
                        touched.push_back(h);
                        nxtL.push_back({nm, (int16_t)v, nv, si});
                    } else {
                        int ix = hval[h];
                        if (nv > nxtL[ix].val) {
                            nxtL[ix].val = nv;
                            nxtL[ix].parent = si;
                        }
                    }
                }
            }
            if (nxtL.empty()) return {};
            if (nxtL.size() > MAX_ST) {
                nth_element(nxtL.begin(), nxtL.begin() + MAX_ST, nxtL.end(),
                            [](const St& a, const St& b) { return a.val > b.val; });
                nxtL.resize(MAX_ST);
            }
            trace[k + 1].reserve(nxtL.size());
            for (auto& v : nxtL) trace[k + 1].emplace_back(v.last, v.parent);
        }
        auto& fin = lay[N & 1];
        if (fin.empty()) return {};
        int bi = 0;
        for (int i = 1; i < (int)fin.size(); ++i)
            if (fin[i].val > fin[bi].val) bi = i;
        vector<int> ord(N);
        int ci = bi;
        for (int k = N; k >= 1; --k) {
            ord[k - 1] = trace[k][ci].first;
            ci = trace[k][ci].second;
        }
        return ord;
    };
    double price = 1.;
    for (int it = 0; it < 5 && elapsed() < deadline; ++it) {
        double slope = 1. / max(1., Qsum + (BEST.p.empty() ? s.G : BEST.G));
        auto p = solveLinear(slope, price);
        if (p.empty()) break;
        ll c = fullCost(p);
        double prevBest = BEST_F;
        considerRoute(s, p);
        if (c > B)
            price = min(1e6, price * 2.5 + .5);
        else if (price > 1.)
            price = max(1., .5 * (1. + price));
        else if (it >= 1 && fabs(BEST_F - prevBest) < 1e-12)
            break;
    }
}

// Read the input, build seed orders, meet the budget, search, then print the best order.
int main() {
    T_START = CK::now();
    CPU_START = clock();
    CPU_BUDGET = getenv("ROUTE_TL") == nullptr;
    const double TL = atof(envs("ROUTE_TL", "4.75"));
    RNG rng(strtoull(envs("ROUTE_RNG", "12345"), nullptr, 10) * 2654435761ULL + 1);
    readAll();
    N = (int)readInt();
    L0 = readInt();
    B = readInt();
    Qv.resize(N);
    O.resize(N);
    PIN.resize(N);
    POUT.resize(N);
    Qsum = 0;
    for (int i = 0; i < N; i++) {
        Qv[i] = readReal();
        O[i] = readInt();
        PIN[i] = readInt();
        POUT[i] = readInt();
        Qsum += Qv[i];
        anchorCost += PIN[i] * L0 + O[i] * POUT[i];
    }
    SR.assign((size_t)N * N, 0);
    for (size_t i = 0; i < (size_t)N * N; i++) SR[i] = min(readMilli(), 100000u);
    for (size_t i = 0; i < (size_t)N * N; i++) SR[i] |= min(readMilli(), 1000u) << 17;
    int M = (int)readInt();
    succ.assign(N, {});
    pred.assign(N, {});
    for (int e = 0; e < M; e++) {
        int u = (int)readInt() - 1, v = (int)readInt() - 1;
        succ[u].push_back(v);
        pred[v].push_back(u);
    }
    lo.resize(N);
    hi.resize(N);
    for (int i = 0; i < N; i++) {
        lo[i] = (int)readInt() - 1;
        hi[i] = (int)readInt() - 1;
    }
    U = Qsum + 100. * (N - 1);
    INV_B = 1. / (double)B;
    propagateWindows();
    for (int i = 0; i < N; i++) data0[i] = {int(O[i]), int(PIN[i]), int16_t(lo[i]), int16_t(hi[i])};
    double maxRowS = 0;
    for (int a = 0; a < N; a++) {
        double m = 0;
        for (int b = 0; b < N; b++) m = max(m, sv(a, b));
        maxRowS += m;
    }
    QG_EST = max(1., Qsum + .7 * maxRowS);
    toll = .15;
    slotPrices();
    edgePrices(1. / QG_EST);
    makeCandidates();
    vector<pair<string, vector<int>>> seeds;
    vector<int> edf = scheduleBy([](int, int v) { return smithRatio(v); });
    if (edf.empty() || !validOrder(edf)) {
        vector<char> none(N, 0);
        edf.clear();
        edfFrom(none, 0, &edf);
    }
    seeds.push_back({"edf", edf});
    if (N > 1) seeds.push_back({"sidney", repairToward(sidneyOrder(min(TL * .14, elapsed() + .55)))});
    if (N > 1)
        seeds.push_back({"nn", scheduleBy([](int last, int v) {
                             return last < 0 ? 1e-9 * smithRatio(v) : wEdge(last, v);
                         })});
    double coverBound = 0;
    if (N > 1 && N <= 600) seeds.push_back({"cc", repairToward(cycleCoverPath(coverBound))});
    if (N > 10) jointSeeds(seeds, rng, TL * .13);
    State cur;
    bool have = false;
    double bestSeedF = -numeric_limits<double>::infinity();
    ll bestSeedCost = numeric_limits<ll>::max();
    for (auto& [name, p] : seeds) {
        if (!validOrder(p)) continue;
        ll c = fullCost(p);
        double f = scoreF(p);
        bool better = !have || (c <= B && (bestSeedCost > B || f > bestSeedF)) ||
                      (c > B && bestSeedCost > B && c < bestSeedCost);
        if (better) {
            cur.init(p);
            have = true;
            bestSeedF = f;
            bestSeedCost = c;
        }
    }
    if (!have) {
        if (!validOrder(edf)) return 1;
        cur.init(edf);
    }
    offerBest(cur);
    bool exact = N <= 10 && smallSearch(cur, TL * .8);
    if (N >= 2 && !exact) {
        exactBudget(cur);
        exactWindowDP(cur, min(TL * .25, elapsed() + .45));
        if (cur.cost > B) {
            frontierSearch(cur, rng, 7, 1, 1e10, TL * .2);
            for (int pass = 0; pass < 8 && cur.cost > B && elapsed() < TL * .18; ++pass)
                mergeChains(cur, rng, 0, N, 1e6);
            for (int restart = 0; cur.cost > B && elapsed() < TL * .96; ++restart) {
                State attempt = cur;
                if (restart % 3 == 1) {
                    const auto& p = seeds[rng.range(seeds.size())].second;
                    if (validOrder(p)) attempt.init(p);
                }
                budgetPhase(attempt, rng, min(TL * .96, elapsed() + TL * .065));
                if (attempt.cost < cur.cost) cur = std::move(attempt);
                if (cur.cost > B) frontierSearch(cur, rng, 7, 1 + rng.range(5), 1e10, TL * .96);
            }
        }
        offerBest(cur);
        {
            int mobility = 0;
            for (int i = 0; i < N; ++i) mobility += hi[i] - lo[i];
            chronicle.active = mobility > .26 * N * N && M < 2 * N;
            double cutoff = N >= 150 && mobility > .22 * N * N && M < 3 * N ? .91 : .82;
            anneal(cur, rng, TL * (N < 50 ? .962 : cutoff), .7);
            cur = BEST.p.empty() ? cur : BEST;
            if (N >= 50 && !BEST.p.empty()) {
                double tm = elapsed();
                if (net.n) net.solve(cur, min(TL * .945, tm + TL * .05));
                buildNetEdges();
                double preBF = BEST_F;
                static Band w;
                w.apply(cur, rng, TL * .98);
                if (net.n && BEST_F > preBF + 1e-12 && elapsed() < TL * .990) {
                    cur = BEST;
                    net.solve(cur, min(TL * .992, elapsed() + TL * .015), max(0, net.n - 960));
                }
            }
        }
        State s = BEST.p.empty() ? cur : BEST;
        polish(s, TL * .994);
        if (!BEST.p.empty() && elapsed() < TL) {
            s = BEST;
            polish(s, TL);
        }
    }
    const vector<int>& out =
        (!BEST.p.empty() && validOrder(BEST.p) && fullCost(BEST.p) <= B) ? BEST.p : cur.p;
    string buf;
    for (int k = 0; k < N; k++) {
        buf += to_string(out[mirrored ? N - 1 - k : k] + 1);
        buf += k + 1 < N ? ' ' : '\n';
    }
    fputs(buf.c_str(), stdout);
    return 0;
}
