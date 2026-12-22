// v20 (formerly v21)
// Created 2026-12-14 09:44.
// Official score: 908.962.
// Closest earlier version: v19 (v20).
// Differences: changed Move, WindowPenalty, anneal, applyMove, elapsed, feasibleMove, main, makeCandidates and 2 more; added edgePrices, fillQ, four, fourApply, fourFeas, fourPrec, initBound, initQ and 3 more; removed commonIntervalCrossover, reconnect, targetedPass; changed global values.
//
// Orders N agents to maximise log(quality + link gain) - cost / budget - 0.002 * risk,
// subject to precedence, position windows and the budget.
// Submit versions/compact/v21.cpp, not this readable copy.

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <functional>
#include <limits>
#include <numeric>
#include <queue>
#include <string>
#include <vector>
using namespace std;
using ll = long long;
static chrono::steady_clock::time_point T_START;
static clock_t CPU_START;
static bool CPU_BUDGET = false;

#if defined(_WIN32) || defined(MOCK_WIN)
#ifdef _WIN32
extern "C" __declspec(dllimport) int __stdcall GetProcessTimes(void*, void*, void*, void*, void*);

// CPU time used by this process, in seconds.
static double processCPU() {
    uint64_t c = 0, e = 0, k = 0, u = 0;
    if (!GetProcessTimes((void*)(intptr_t)-1, &c, &e, &k, &u)) return -1.0;
    return (double)(k + u) * 1e-7;
}

#else
#include <sys/resource.h>

// CPU time used by this process, in seconds.
static double processCPU() {
    rusage r;
    if (getrusage(RUSAGE_SELF, &r)) return -1.0;
    return r.ru_utime.tv_sec + r.ru_stime.tv_sec + 1e-6 * (r.ru_utime.tv_usec + r.ru_stime.tv_usec);
}

#endif
// Time used so far, in seconds.
static double elapsed() {
    double wall = chrono::duration<double>(chrono::steady_clock::now() - T_START).count();
    if (!CPU_BUDGET) return wall;
    static double lastWall = -1.0, lastCPU = 0.0;
    if (wall - lastWall > 0.005) {
        double c = processCPU();
        lastCPU = c >= 0.0 ? c : wall;
        lastWall = wall;
    }
    double cpu = lastCPU + (wall - lastWall);
    return max(cpu, wall * (4.75 / 4.92));
}

#else
// Time used so far, in seconds.
static double elapsed() {
    double wall = chrono::duration<double>(chrono::steady_clock::now() - T_START).count();
    if (!CPU_BUDGET) return wall;
    double cpu = double(clock() - CPU_START) / CLOCKS_PER_SEC;
    return max(cpu, wall * (4.75 / 4.92));
}

#endif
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

    double uni() { return (next() >> 11) * (1.0 / 9007199254740992.0); }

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
        double f = 0.1;
        while (IN[IP] >= '0' && IN[IP] <= '9') {
            v += (IN[IP++] - '0') * f;
            f *= 0.1;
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
    return (a < 0 || b < 0) ? 0.0 : (double)(SR[(size_t)a * N + b] & 0x1FFFFu) * 0.001;
}

static inline double rv(int a, int b) {
    return (a < 0 || b < 0) ? 0.0 : (double)(SR[(size_t)a * N + b] >> 17) * 0.001;
}

// Log of total quality plus link gain G.
static inline double logq(double G) {
    return U == 0 ? 0.0 : log(max(Qsum + G, 1e-12));
}

static double INV_B = 1.0;

// Change in logq when the gain changes by dG. Uses a short series for small changes.
static inline double dlogqFast(double G, double invQG, double dG) {
    if (U == 0) return 0.0;
    if (invQG > 1.0 || Qsum + G + dG < 1.0) return logq(G + dG) - logq(G);
    double x = dG * invQG;
    if (x >= 0.05 || x <= -0.05) return logq(G + dG) - logq(G);
    return x * (1.0 - x * (0.5 - x * (1.0 / 3.0 - x * 0.25)));
}

// Quick approximation of exp(z) for the annealing acceptance test.
static inline double fastAccept(double z) {
    double zc = z > -20.0 ? z : -20.0;
    zc = zc < 0.0 ? zc : 0.0;
    int32_t bits = (int32_t)(12102203.0f * (float)zc + 1064986823.0f);
    float r;
    memcpy(&r, &bits, sizeof r);
    double v = z > -20.0 ? (double)r : 0.0;
    return z >= 0.0 ? 1.0 : v;
}

// Token cost of a complete order, computed from scratch.
static ll fullCost(const vector<int>& p) {
    ll ctx = L0, c = 0;
    for (int a : p) {
        c += PIN[a] * ctx + POUT[a] * O[a];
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
    G = (double)Gi * 0.001;
    E = (double)Ei * 0.001;
}

// Log score of a complete order. This is the value the solver maximises.
static double scoreF(const vector<int>& p) {
    double G, E;
    fullGE(p, G, E);
    return logq(G) - (double)fullCost(p) / (double)B - 0.002 * E;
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
static void propagateWindows() {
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

static double QG_EST = 1.0;

// Estimated score value of placing b directly after a.
static inline double wEdge(int a, int b) {
    return sv(a, b) - 0.002 * QG_EST * rv(a, b);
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
static vector<int> sidneyOrder(double deadline) {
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
static void jointSeeds(vector<pair<string, vector<int>>>& seeds, RNG& rng, double deadline) {
    vector<ll> extra(N * N), initial(N);
    for (int u = 0; u < N; ++u)
        for (int v = 0; v < N; ++v) {
            ll inversion = max(0LL, O[v] * PIN[u] - O[u] * PIN[v]);
            extra[u * N + v] = inversion;
            initial[v] += inversion;
        }
    const double prices[] = {1, 4, 0.3, 12, 2, 0.75, 0.1, 30, 1.5, 6, 0.5, 1000};
    for (double price : prices) {
        if (elapsed() > deadline) break;
        auto loss = initial;
        auto value = [&](int last, int v) {
            return wEdge(last, v) / QG_EST - price * double(loss[v]) / B + 0.04 * rng.uni() / N;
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
static vector<int> cycleCoverPath(double& coverBound) {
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

// The current order, with prefix sums so that a move can be priced without a full rescan.
struct State {
    vector<int> p, pos;
    vector<ll> PO, PP;
    ll cost = 0, Gi = 0, Ei = 0;
    double G = 0, E = 0, invQG = 1.0;

    void syncGE() {
        G = (double)Gi * 0.001;
        E = (double)Ei * 0.001;
        invQG = (Qsum + G >= 1.0) ? (1.0 / (Qsum + G)) : 2.0;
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

    double F() const { return logq(G) - (double)cost * INV_B - 0.002 * E; }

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
    rotate(s.p.begin() + m.a, s.p.begin() + m.b, s.p.begin() + m.c + 1);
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
static double res[505], bid[505], weight[505][505], alpha, mixPrice, gammaX;
static int depth;
// H(o,p) is the minimum interaction with the freely Smith-sorted remaining jobs.
// In H(u+v)-H(u)-H(v), the self terms of u and v cancel exactly.
static double paid[505][505];

static void initBound() {
    int ix[505];
    iota(ix, ix + N, 0);
    sort(ix, ix + N, [](int a, int b) { return (ll)O[a] * PIN[b] < (ll)O[b] * PIN[a]; });
    ll h[505], A[505] = {}, P[505] = {};
    for (int k = 0; k < N; k++) A[k + 1] = A[k] + O[ix[k]], P[k + 1] = P[k] + PIN[ix[k]];
    auto H = [&](ll o, ll w) {
        int a = 0, b = N;
        while (a < b) {
            int m = (a + b) / 2, u = ix[m];
            if (O[u] * w < o * PIN[u])
                a = m + 1;
            else
                b = m;
        }
        return A[a] * w + o * (P[N] - P[a]);
    };
    for (int i = 0; i < N; i++) h[i] = H(O[i], PIN[i]);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            paid[i][j] = (H(O[i] + O[j], PIN[i] + PIN[j]) - h[i] - h[j] +
                          max(0LL, (ll)O[i] * PIN[j] - (ll)O[j] * PIN[i])) *
                         INV_B;
}

// Estimate a price for each outgoing and incoming link. Used to rank candidates.
static void edgePrices(double t) {
    alpha = .72;
    mixPrice = .55;
    gammaX = .48;
    depth = 4;
    for (int u = 0; u < N; ++u)
        for (int v = 0; v < N; ++v)
            weight[u][v] = canBeAdj(u, v) ? sv(u, v) * t - .002 * rv(u, v) - .3 * paid[u][v] : -1e9;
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
            if (second < -10) second = best < -10 ? 0 : best;
            double& x = pass % 2 ? bid[i] : res[i];
            x = .55 * x + .45 * (mixPrice * second + (1 - mixPrice) * best);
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
    int count = 0, slot = 0;

    void save(const State& s) {
        for (int i = 0; i < N; ++i) next[s.p[i]][slot] = s.at(i + 1);
        slot = (slot + 1) & 15;
        count = min(count + 1, 16);
    }
};

static LinkHistory recent;
static int coalFwd[505], coalBwd[505];

// Split the order into runs of strong links that should move together.
static void updateCoalitions(const State& s, RNG& rng) {
    if (N < 4) return;
    static double ev[505], tmp[505];
    for (int i = 0; i + 1 < N; ++i) {
        int a = s.p[i], b = s.p[i + 1];
        ev[i] = sv(a, b) * s.invQG - 0.002 * rv(a, b);
        tmp[i] = ev[i];
    }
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
        double v = sv(a, b) * s.invQG - 0.002 * rv(a, b);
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

// A four-cut exchange changes X M Y to Y M X. For V(i,j) = (total O, total PIN)
// on [i,j), delta cost is det(V(b,d), V(a,c)). Cross terms inside M cancel.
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

static inline double deltaF(const State& s, const Move& m, int phase, double price = 1.0) {
    if (phase == 0) return -(double)m.dC * INV_B;
    const double v =
        dlogqFast(s.G, s.invQG, (double)m.dGi * 0.001) - price * (double)m.dC * INV_B - (double)m.dEi * 2e-6;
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
    return cnt ? (sum / cnt) / 0.9 : 1e-6;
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
    double T0 = estimateT0(s, rng, 0), T = T0, invT = 1.0 / T, start = elapsed();
    for (long it = 0; s.cost > B; it++) {
        if ((it & 255) == 0) {
            double t = elapsed();
            if (t > deadline) break;
            double frac = (t - start) / max(1e-9, deadline - start);
            T = T0 * pow(1e-4, frac);
            invT = 1.0 / T;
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
    int total = 0, prefix[505] = {}, LOK[505], HIK[505], D[505], weight[505], multiplier[505];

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
        LOK[k] = lo[v];
        HIK[k] = hi[v];
        weight[k] = multiplier[v];
        D[k] = weight[k] * distance(v, k);
    }

    void init(const State& s) {
        for (int k = 0; k < N; ++k) refresh(s, k);
    }

    int before(const Move& m) const { return total ? prefix[m.c + 1] - prefix[m.a] : 0; }

    template <class Reject>
    bool run(int from, int to, int sh, int& diff, Reject& reject) const {
        for (int j0 = from; j0 <= to; j0 += 16) {
            const int j1 = min(to, j0 + 15);
            int mx = 0, sum = 0;
            for (int j = j0; j <= j1; ++j) {
                const int k = j + sh, w = max(0, max(LOK[j] - k, k - HIK[j]));
                mx = max(mx, w);
                sum += w * weight[j];
            }
            if (mx > 8) return false;
            diff += sum;
            if (reject(diff)) return false;
        }
        return true;
    }

    template <class Reject>
    int delta(const State& s, const Move& m, int old, Reject reject) const {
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
        if (!run(a, b - 1, c - b + 1, diff, reject) || !run(b, c, a - b, diff, reject)) return forbidden;
        return diff;
    }

    void update(const State& s, const Move& m, int diff) {
        const int was = total;
        total += diff;
        const int a = m.a, c = m.c;
        if (m.type == 1) {
            refresh(s, a);
            refresh(s, c);
        } else
            for (int k = a; k <= c; ++k) refresh(s, k);
        if (total)
            for (int k = was ? a : 0; k < N; ++k) prefix[k + 1] = prefix[k] + D[k];
    }
};

static void rerank(const State& s, int u) {
    int i = s.pos[u], count = 0;
    double key[24], scale = 0.002 + 100.0 * s.invQG;
    int* row = PREF.data() + 24 * u;
    for (int v : preferred[u]) {
        int j = s.pos[v], p = s.at(j - 1);
        double join = sv(u, v) * s.invQG - 0.002 * rv(u, v), lost = sv(p, v) * s.invQG - 0.002 * rv(p, v);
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
        double penV =
            scale * min(0.5, 0.06 * dv) + clamp(0.65 * double(dCv) * INV_B, -0.5 * scale, 2.0 * scale);
        double penU =
            scale * min(0.5, 0.06 * du) + clamp(0.65 * double(dCu) * INV_B, -0.5 * scale, 2.0 * scale);
        int entry = ((penV <= penU ? 2 : 1) << 16) | v;
        double forgone = p < 0 ? 0 : lost - res[p];
        double value = join - gammaX * forgone - (1 - gammaX) * bid[v] * alpha - min(penV, penU) -
                       scale * (0.25 * abs(i - j) / N);
        if (v == preferred[u].front()) value += .35 * scale;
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
    double sum = 0.0;
    for (int v = 0; v < N; ++v) sum += abs(double(O[v]) * s.PP[N] - double(PIN[v]) * s.PO[N]) * INV_B;
    return clamp(0.003 * N / (sum + 0.1), 0.45, 4.0);
}

// The 32 quantile slots approximate two nested discrete uniform draws.
static int tableQ[505][32], slotsQ[25][32];
static uint32_t junction[505][505];

static void fillQ(int u, unsigned sh) {
    int cs = min(sh, (unsigned)PREFN[u]);
    for (int i = 0; i < 32; ++i) {
        int h = slotsQ[cs][i];
        tableQ[u][i] = cs ? PREF[u * 24 + h] : u;
    }
}

static void initQ(unsigned sh) {
    for (int i = 0; i <= N; ++i) junction[i][N] = junction[N][i] = 0;
    for (int k = 1; k <= 24; ++k) {
        double prob = 0, g = 0;
        int j = 0;
        for (int i = 1; i <= k; ++i) g += 1.0 / i;
        for (int i = 0; i < k; ++i) {
            prob += g / k;
            g -= 1.0 / (i + 1);
            while (j < 32 && (j + .5) < 32 * prob) slotsQ[k][j++] = i;
        }
    }
    for (int u = 0; u < N; ++u) {
        fillQ(u, sh);
        for (int v = 0; v < N; ++v) junction[u][v] = sr(u, v);
    }
}

// Sample the ranked table and recent links using one 64-bit draw. Vary the cut
// behind a target link to move an intact high-scoring chain in either direction.
static inline bool quick(const State& s, RNG& rng, Move& m) {
    uint64_t r = rng.next();
    int u = int((uint64_t(uint32_t(r)) * N) >> 32);
    if ((r & 3) == 0 && BADN) u = BADA[((r >> 16 & 65535) * BADN) >> 16];
    int x = s.pos[u], e = tableQ[u][(r >> 35) & 31];
    int v = e & 65535;
    if (((r >> 48) & 3) == 0 && recent.count >= 4) {
        v = recent.next[u][((r >> 56) * recent.count) >> 8];
        if (v < 0) return false;
        e = v;
    }
    int y = s.pos[v];
    if (y == x || y == x + 1) return false;
    bool left = x < y;
    bool side = ((e >> 16) && ((r >> 40) & 3)) ? bool(e >> 17) : bool(r >> 42 & 1);
    int gap = 1 + int(((r >> 50 & 65535) * 6) >> 14);
    if (((r >> 43) & 7) < 3) gap = side ? coalFwd[v] : coalBwd[u];
    {
        if (side ? (x + int(left) < lo[v] - 8 || x + int(left) > hi[v] + 8)
                 : (y - int(left) < lo[u] - 8 || y - int(left) > hi[u] + 8))
            return false;
    }
    int z = side ? y + gap : x + 1 - gap;
    int a = m.a = left ? min(x + 1, max(0, z)) : y;
    int b = m.b = left ? (side ? y : x + 1) : min(x, max(y + 1, z));
    int c = left ? max(y, min(N, z)) : x + 1;
    m.c = c - 1;
    int i = a ? s.p[a - 1] : N, j = s.p[b - 1], k = s.p[c - 1], A = s.p[a], D = s.p[b],
        C = c == N ? N : s.p[c];
    uint32_t w1 = junction[i][D], w2 = junction[j][C], w3 = junction[k][A];
    uint32_t r1 = junction[i][A], r2 = junction[j][D], r3 = junction[k][C];
    m.dGi = int((w1 & 131071) + (w2 & 131071) + (w3 & 131071)) -
            int((r1 & 131071) + (r2 & 131071) + (r3 & 131071));
    m.dEi = int((w1 >> 17) + (w2 >> 17) + (w3 >> 17)) - int((r1 >> 17) + (r2 >> 17) + (r3 >> 17));
    m.dC = (s.PO[c] - s.PO[b]) * (s.PP[b] - s.PP[a]) - (s.PP[c] - s.PP[b]) * (s.PO[b] - s.PO[a]);
    return true;
}

static State bank[96];
static int records = 0;

// A DP layer is a union of prefixes, with one label for each possible last side.
// Time reversal interchanges output and input price in every ordered pair.
// q=0 places the first unconsumed vertex of A; q=1 does the same for D.
static void twin(State& s, const State& alt, bool rev, double stop, int width, double cw) {
    static double dp[505][505][2];
    static int pre[505][505][2];
    int A[505], D[505], ia[505], ib[505];
    for (int i = 0; i < N; ++i) {
        int j = rev ? N - 1 - i : i;
        A[i] = s.p[j];
        D[i] = alt.p[j];
        ia[A[i]] = ib[D[i]] = i;
    }
    // Row i uses the union of prefixes A[0..i) and D[0..j).
    // Increment the token and size arrays only where the new item is absent from D.
    ll tok[505] = {};
    int cnt[505] = {};
    auto& out = rev ? PIN : O;
    auto& in = rev ? O : PIN;
    int bestI = 0, bestJ = 0, bestK = 0;
    double best = -1e35;
    constexpr double bad = -1e50;
    for (int i = 0; i <= N; i++) {
        for (int j = max(0, i - width); j <= min(N, i + width); ++j) dp[i][j][0] = dp[i][j][1] = bad;
    }
    dp[0][0][0] = 0;
    for (int i = 0; i <= N; ++i) {
        if ((i & 31) == 0 && elapsed() > stop) return;
        int from = max(0, i - width), to = min(N, i + width);
        if (i) {
            int u = A[i - 1], z = ib[u];
            for (int j = 0; j <= z; ++j) tok[j] += out[u], ++cnt[j];
        } else
            for (int j = 0; j < N; ++j) tok[j + 1] = tok[j] + out[D[j]], cnt[j + 1] = j + 1;
        for (int j = from; j <= to; ++j) {
            if (max(dp[i][j][0], dp[i][j][1]) < -1e30) continue;
            int a = i, b = j;
            while (a < N && ib[A[a]] < j) ++a;
            while (b < N && ia[D[b]] < i) ++b;
            int k = cnt[j];
            for (int q = 0; q < 2; q++) {
                double v = dp[i][j][q];
                if (v < -1e30) continue;
                if (k == N) {
                    if (v > best) best = v, bestI = i, bestJ = j, bestK = q;
                    continue;
                }
                int u = q ? D[j - 1] : (i ? A[i - 1] : -1);
                for (int x = 0; x < 2; x++) {
                    int y = x ? D[b] : A[a], hpos = rev ? N - 1 - k : k;
                    if (hpos < lo[y] || hpos > hi[y]) continue;
                    int l = a + (x == 0), h = b + x;
                    if (abs(l - h) > width) continue;
                    auto e = rev ? sr(y, u) : sr(u, y);
                    double t = v + s.invQG * .001 * int(e & 131071) - .000002 * int(e >> 17) -
                               tok[j] * in[y] * (cw * INV_B);
                    if (t > dp[l][h][x]) dp[l][h][x] = t, pre[l][h][x] = i * 1024 + j * 2 + q;
                    if (A[a] == D[b]) break;
                }
            }
        }
    }
    if (best < -1e30) return;
    vector<int> r(N);
    for (int i = bestI, j = bestJ, q = bestK, k = N - 1; k >= 0; --k) {
        r[rev ? N - 1 - k : k] = q ? D[j - 1] : A[i - 1];
        int v = pre[i][j][q];
        i = v >> 10;
        j = v / 2 % 512;
        q = v & 1;
    }
    if (fullCost(r) <= B && scoreF(r) > s.F() && validOrder(r)) s.init(r), offerBest(s);
}

// Anneal once, retaining low-energy snapshots for forward and reverse recombination.
static void anneal(State& s, RNG& rng, double deadline, double heat = 1.0, double mu0 = 0.0) {
    const int local = 1;
    if (heat > .5 && N >= 50) edgePrices(1.0 / max(1.0, Qsum + s.G));
    const double cooldown = 1, stopsoft = .96, CH = .15;
    const int mode = 3, width = 4, bias = 6;
    const double factor = 1, initprice = .15;
    const bool adapt = N >= 20, mainPass = heat > 0.5;
    if (mainPass) {
        recent.count = recent.slot = 0;
        fill_n(coalFwd, N, 1);
        fill_n(coalBwd, N, 1);
    }
    double scale = 0.001 + 38.0 * min(0.01, s.invQG);
    double T0 = adapt ? scale * (mainPass ? 0.38 : 0.135) : heat * estimateT0(s, rng, 1);
    double Tend = adapt ? scale * 0.055 : T0 * 1e-4;
    double invT = 1.0 / T0, adj = 0.0;
    long last = 0;
    double start = elapsed(), invDur = 1.0 / max(1e-9, deadline - start);
    offerBest(s);
    long accepted = 0, iters = 0;
    WindowPenalty win;
    State peak;
    double high = -numeric_limits<double>::infinity();
    int arcs = 0;
    for (const auto& row : succ) arcs += int(row.size());
    const unsigned shortlist = N < 50 ? 0u : (4 * arcs < N ? 5u : 12u);
    const int fq = 12;
    if (shortlist) initQ(shortlist);
    bool soft = mainPass && shortlist && s.cost <= B;
    if (soft) {
        fill_n(win.multiplier, N, 4);
        win.init(s);
    }
    double control = 1.0;
    int feasibleSamples = 0;
    const double extra = (mainPass && shortlist) ? initialExtraPrice(s) : 0.0;
    double pressure = 0.0, price = 1.0;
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
    for (;; iters++) {
        if ((iters & 255) == 0) {
            double t = elapsed();
            if (t > deadline) break;
            double frac = (t - start) * invDur;
            if (N >= 20 && (iters & 16383) == 0) {
                if (!iters || (iters & 131071) == 0)
                    for (int a = 0; a < N; ++a) {
                        BESTV[a] = -1e9;
                        for (int c : preferred[a])
                            BESTV[a] = max(BESTV[a], sv(a, c) * s.invQG - 0.002 * rv(a, c) - gammaX * bid[c]);
                    }
                refreshBad(s);
            }
            if (shortlist) {
                if ((iters & 8191) == 0) updateCoalitions(s, rng);
                if (mainPass && (iters & 4095) == 0) {
                    double f = s.F();
                    if (f > high) {
                        peak = s;
                        high = f;
                    }
                    if ((iters & 131071) == 0) {
                        recent.save(peak);
                        if ((iters & 262143) == 0) bank[records++ % 96] = peak;
                        high = -numeric_limits<double>::infinity();
                    }
                }
                if ((iters & 511) == 0) {
                    int u = int((iters >> 8) % N);
                    rerank(s, u);
                    rerank(s, (u + 1) % N);
                    fillQ(u, shortlist);
                    fillQ((u + 1) % N, shortlist);
                }
                if (mainPass)
                    price = 1.0 + initprice * extra * max(0.0, 1.0 - 1.4 * frac);
                else if (mu0 > 0.0)
                    price = 1.0 + mu0 * max(0.0, 1.0 - 1.2 * frac);
            }
            if (soft) {
                double u = frac / stopsoft;
                if (u >= 1.0)
                    closeWindows();
                else {
                    if (iters && !win.total) ++feasibleSamples;
                    if (iters && (iters & 8191) == 0) {
                        control = clamp(control * exp(.10 * (CH * .18 - feasibleSamples / 32.0)), .04, 4.0);
                        feasibleSamples = 0;
                        if ((iters & 65535) == 0) win.adjust(s);
                    }
                    pressure = scale * .075 * .25 * control * pow(2.0 / .075, u * u);
                }
            }
            if (adapt && iters && (iters & 8191) == 0) {
                double rate = (accepted - last) / 8192.0;
                double decay = shortlist && mainPass ? 0.03 : 0.01;
                double target = factor * (shortlist ? 1.2 : 1.0) * (mainPass ? 0.019 : 0.003) *
                                pow(decay, frac * cooldown);
                double step = clamp(0.055 * log(target / (rate + 1e-5)), -0.06, 0.06);
                adj = clamp(adj + step, -1.8, 1.0);
                last = accepted;
            }
            invT = 1.0 / (T0 * pow(Tend / T0, frac) * exp(adj));
        }
        Move m;
        if (local && shortlist && ((rng.s >> 50) & 15) < (unsigned)local) {
            int a = rng.range(N - 1), w = min(N - a - 1, 4 + rng.range(46));
            m.a = a;
            m.c = a + 1 + rng.range(w);
            m.b = (rng.next() & 1) ? a + 1 + rng.range(min(6, m.c - a)) : m.c - rng.range(min(6, m.c - a));
            deltaBlock(s, m);
        } else if (shortlist && (rng.s >> 60) < (unsigned)mode) {
            if (!four(s, rng, m, width, bias)) continue;
        } else if (shortlist && int((rng.s >> 60)) < mode + fq) {
            if (!quick(s, rng, m)) continue;
        } else if (!propose(s, rng, m, shortlist))
            continue;
        double d = deltaF(s, m, 1, price);
        if (soft) {
            int old = win.before(m);
            double coin = rng.uni();
            if (coin >= fastAccept((d + pressure * old) * invT)) continue;
            auto reject = [&](int x) { return coin >= fastAccept((d - pressure * x) * invT); };
            int diff = win.delta(s, m, old, reject);
            if (diff == WindowPenalty::forbidden || reject(diff)) continue;
            if (!(m.type == 2 ? fourPrec(s, m) : m.type ? precedenceSwap(s, m) : precedenceBlock(s, m)))
                continue;
            applyMove(s, m);
            win.update(s, m, diff);
        } else {
            if (!(d >= 0) && !(rng.uni() < fastAccept(d * invT))) continue;
            if (!feasibleMove(s, m)) continue;
            applyMove(s, m);
        }
        accepted++;
        if (!win.total && (d > 0 || soft || price != 1.0) && s.cost <= B) offerBest(s);
    }
    closeWindows();
    offerBest(s);
    BADN = 0;
}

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

static void diagram(State& s, RNG& rng, int L, int R, int m, int W, double stop, double costWeight = 1.0) {
    using U64 = uint64_t;
    m = min(m, R - L);
    if (m < 3 || m > 60 || elapsed() >= stop) return;
    const U64 all = (1ULL << m) - 1;
    auto edge = [&](int i, int j) { return sv(s.at(i), s.at(j)) * s.invQG - .002 * rv(s.at(i), s.at(j)); };
    pair<double, int> keys[505];
    double amp = (.001 + 38 * s.invQG) * (.075 + .40 * rng.uni());
    for (int i = L + 1; i < R; i++) keys[i - L - 1] = {edge(i - 1, i) + amp * rng.uni(), i};
    if (m < R - L) nth_element(keys, keys + m - 1, keys + R - L - 1);
    int p[61], id[505];
    p[0] = L;
    p[m] = R;
    for (int i = 1; i < m; i++) p[i] = keys[i - 1].second;
    sort(p + 1, p + m);

    struct Unit {
        int n, l, r;
        U64 need;
        ll o, w;
    };

    Unit a[60];
    double arc[61][60], leave[60], cross[60][60];
    const double cwB = costWeight * INV_B;
    for (int i = 0; i < m; i++) {
        int st = p[i], en = p[i + 1];
        Unit& u = a[i];
        u = {en - st, L, R - (en - st), 0, s.PO[en] - s.PO[st], s.PP[en] - s.PP[st]};
        for (int k = st; k < en; k++) {
            int x = s.p[k];
            id[k] = i;
            u.l = max(u.l, lo[x] - (k - st));
            u.r = min(u.r, hi[x] - (k - st));
            for (int y : pred[x])
                if (s.pos[y] >= L && s.pos[y] < st) u.need |= 1ULL << id[s.pos[y]];
        }
        for (int j = 0; j <= m; j++) arc[j][i] = edge(j == m ? L - 1 : p[j + 1] - 1, st) - edge(st - 1, st);
        leave[i] = edge(en - 1, R) - edge(R - 1, R);
        for (int j = 0; j < i; j++) cross[i][j] = (double(u.o) * a[j].w - double(a[j].o) * u.w) * cwB;
    }

    struct Node {
        U64 mask;
        double score;
        int at, last, prev;
    };

    vector<Node> layer((m + 1) * W), pool;
    pool.reserve(m * W);
    layer[0] = {0, 0, L, m, -1};
    int H = 1;
    while (H < 4 * m * W) H *= 2;
    vector<int> tab(H, -1);
    int count = 1;
    for (int h = 0; h < m; h++) {
        if ((h & 3) == 0 && elapsed() >= stop) return;
        pool.clear();
        fill(tab.begin(), tab.end(), -1);
        for (int b = 0; b < count; b++) {
            auto f = layer[h * W + b];
            U64 rest = all ^ f.mask;
            for (U64 t = rest; t; t &= t - 1) {
                int i = __builtin_ctzll(t);
                auto& u = a[i];
                if ((rest & u.need) || f.at < u.l || f.at > u.r) continue;
                double q = f.score + arc[f.last][i];
                for (U64 x = rest & ((1ULL << i) - 1); x; x &= x - 1) q -= cross[i][__builtin_ctzll(x)];
                if (h + 1 == m) q += leave[i];
                Node z{f.mask | (1ULL << i), q, f.at + u.n, i, b};
                U64 k = z.mask * 11995408973635179863ULL + i * 10150724397891781847ULL;
                int slot = (k ^ (k >> 32)) & (H - 1);
                while (tab[slot] >= 0) {
                    Node& old = pool[tab[slot]];
                    if (old.mask == z.mask && old.last == i) {
                        if (q > old.score) old = z;
                        break;
                    }
                    slot = (slot + 1) & (H - 1);
                }
                if (tab[slot] < 0) {
                    tab[slot] = int(pool.size());
                    pool.push_back(z);
                }
            }
        }
        if (pool.empty()) return;
        count = min(W, int(pool.size()));
        auto cmp = [](const Node& x, const Node& y) { return x.score > y.score; };
        if ((int)pool.size() > W) nth_element(pool.begin(), pool.begin() + W, pool.end(), cmp);
        if (h + 1 == m) sort(pool.begin(), pool.begin() + count, cmp);
        copy_n(pool.begin(), count, layer.begin() + (h + 1) * W);
    }
    for (int b = 0; b < count && layer[m * W + b].score > 1e-12; b++) {
        auto path = s.p;
        int k = b;
        for (int h = m; h; h--) {
            auto& z = layer[h * W + k];
            int i = z.last;
            copy(s.p.begin() + p[i], s.p.begin() + p[i + 1], path.begin() + z.at - a[i].n);
            k = z.prev;
        }
        double f = s.F();
        considerRoute(s, path);
        if (s.F() > f) break;
    }
}

struct ExchScratch {
    vector<int> mark, firstSucc, lastPred, loSlack;
    int tag = 0;
    vector<double> curArc, dp, colX;
};

static bool exchangePass(State& s, const vector<double>& edge, double price, double deadline,
                         bool& overBudget, ExchScratch& sc) {
    overBudget = false;
    const int stride = N + 1, dummy = N;
    vector<int> jobs = s.p;
    jobs.push_back(dummy);
    if ((int)sc.mark.size() != N || sc.tag > 2000000000) sc.mark.assign(N, 0), sc.tag = 0;
    int* mk = sc.mark.data();
    sc.firstSucc.assign(N, N);
    sc.lastPred.assign(N, -1);
    sc.loSlack.resize(N);
    sc.curArc.resize(N);
    sc.colX.resize(N);
    for (int i = 0; i < N; ++i) {
        for (int v : succ[s.p[i]]) sc.firstSucc[i] = min(sc.firstSucc[i], s.pos[v]);
        for (int u : pred[s.p[i]]) sc.lastPred[i] = max(sc.lastPred[i], s.pos[u]);
        sc.loSlack[i] = i - lo[s.p[i]];
        sc.curArc[i] = edge[(size_t)s.p[i] * stride + jobs[i + 1]];
    }
    sc.dp.assign(N + 2, 0.0);

    struct Step {
        int a = -1, b = 0;
        char type = 0;
    };

    vector<Step> prev(N + 2);
    const double costWeight = price * INV_B;
    const ll *PO = s.PO.data(), *PP = s.PP.data();
    const int* loSl = sc.loSlack.data();
    const double* curArc = sc.curArc.data();
    double *dp = sc.dp.data(), *colX = sc.colX.data();
    for (int a = 0; a < N - 1; ++a) {
        if ((a & 7) == 0 && elapsed() > deadline) return false;
        if (a > 0 && dp[a - 1] > dp[a]) {
            dp[a] = dp[a - 1];
            prev[a] = Step();
        }
        int pa = a ? s.p[a - 1] : dummy, x = s.p[a];
        const double ePaX = edge[(size_t)pa * stride + x];
        const double* eX = &edge[(size_t)x * stride];
        for (int c = a + 1; c < N; ++c) colX[c] = edge[(size_t)s.p[c] * stride + x];
        if (a + 2 < N) {
            int na = s.p[a + 1], cMax = min({N - 1, hi[x], sc.firstSucc[a] - 1});
            double sbase = dp[a] - ePaX - curArc[a];
            const double* ePa = &edge[(size_t)pa * stride];
            for (int c = a + 2; c <= cMax; ++c) {
                int y = s.p[c];
                if (lo[y] > a || sc.lastPred[c] >= a) continue;
                ll om = PO[c] - PO[a + 1], pm = PP[c] - PP[a + 1];
                ll dc = (O[y] - O[x]) * pm + O[y] * PIN[x] + om * PIN[x] - O[x] * PIN[y] - om * PIN[y];
                double value = sbase + ePa[y] + edge[(size_t)y * stride + na] + colX[c - 1] +
                               eX[jobs[c + 1]] - curArc[c - 1] - curArc[c] - (double)dc * costWeight;
                if (value > dp[c + 2] + 1e-13) {
                    dp[c + 2] = value;
                    prev[c + 2] = {a, -1, 1};
                }
            }
        }
        int shift = N, lim = N;
        const int tag = ++sc.tag;
        for (int b = a + 1; b < N; ++b) {
            int last = s.p[b - 1], y = s.p[b];
            if (lim < b) {
                lim = b;
                while (lim < N && mk[lim] != tag) ++lim;
            }
            for (int v : succ[last]) {
                int q = s.pos[v];
                mk[q] = tag;
                if (q >= b && q < lim) lim = q;
            }
            shift = min(shift, hi[last] - (b - 1));
            if (!shift) break;
            int end = min({N, lim, b + shift}), lenA = b - a;
            double base = dp[a] + edge[(size_t)pa * stride + y] - ePaX - curArc[b - 1];
            ll ob = PO[b], pb = PP[b], oa = ob - PO[a], wa = pb - PP[a];
            const double* eLast = &edge[(size_t)last * stride];
            for (int c = b; c < end; ++c) {
                if (loSl[c] < lenA) break;
                ll dc = (PO[c + 1] - ob) * wa - oa * (PP[c + 1] - pb);
                double value = base + colX[c] + eLast[jobs[c + 1]] - curArc[c] - (double)dc * costWeight;
                if (value > dp[c + 2] + 1e-13) {
                    dp[c + 2] = value;
                    prev[c + 2] = {a, b, 0};
                }
            }
        }
    }
    int t = (int)(max_element(sc.dp.begin(), sc.dp.end()) - sc.dp.begin());
    if (sc.dp[t] < 1e-12) return false;

    struct Pick {
        Move m;
        double val;
    };

    vector<Pick> picks;
    vector<int> out = s.p;
    Move single{};
    double best = 0;
    while (t > 0) {
        if (prev[t].a < 0) {
            --t;
            continue;
        }
        int a = prev[t].a, b = prev[t].b, c = t - 2;
        char tp = prev[t].type;
        Move m{};
        m.type = tp;
        m.a = a;
        m.b = b;
        m.c = c;
        if (tp == 0) {
            rotate(out.begin() + a, out.begin() + b, out.begin() + c + 1);
            deltaBlock(s, m);
        } else {
            swap(out[a], out[c]);
            deltaSwap(s, m);
        }
        picks.push_back({m, sc.dp[t] - sc.dp[a]});
        double f = deltaF(s, m, 1);
        if (f > best) {
            best = f;
            single = m;
        }
        t = a;
    }
    if (fullCost(out) > B) {
        overBudget = true;
        if (picks.size() > 1) {
            vector<int> posIdx, chosen;
            ll curCost = s.cost;
            for (int i = 0; i < (int)picks.size(); ++i) {
                if (picks[i].m.dC <= 0 && picks[i].val > 0) {
                    chosen.push_back(i);
                    curCost += picks[i].m.dC;
                } else if (picks[i].m.dC > 0 && picks[i].val > 0)
                    posIdx.push_back(i);
            }
            sort(posIdx.begin(), posIdx.end(), [&](int i, int j) {
                return picks[i].val / (double)picks[i].m.dC > picks[j].val / (double)picks[j].m.dC;
            });
            for (int i : posIdx)
                if (curCost + picks[i].m.dC <= B) {
                    chosen.push_back(i);
                    curCost += picks[i].m.dC;
                }
            if (!chosen.empty()) {
                vector<int> sub = s.p;
                for (int i : chosen) {
                    const Move& m = picks[i].m;
                    if (m.type == 0)
                        rotate(sub.begin() + m.a, sub.begin() + m.b, sub.begin() + m.c + 1);
                    else
                        swap(sub[m.a], sub[m.c]);
                }
                if (fullCost(sub) <= B) {
                    s.init(sub);
                    offerBest(s);
                    return true;
                }
            }
        }
        if (best <= 1e-12) return false;
        applyMove(s, single);
    } else
        s.init(out);
    offerBest(s);
    return true;
}

static void exchangeSearch(State& s, RNG& rng, double deadline, double& outMu) {
    outMu = 0.0;
    if (s.cost > B) return;
    int n = N + 1;
    vector<double> base((size_t)n * n), edge, out(N, -1e50), in(N, -1e50);
    double slope = 1.0 / max(1.0, Qsum + s.G);
    auto buildBase = [&]() {
        fill(out.begin(), out.end(), -1e50);
        fill(in.begin(), in.end(), -1e50);
        slope = 1.0 / max(1.0, Qsum + s.G);
        for (int u = 0; u < N; ++u)
            for (int v = 0; v < N; ++v) {
                double w = slope * sv(u, v) - 0.002 * rv(u, v);
                base[(size_t)u * n + v] = w;
                if (canBeAdj(u, v)) {
                    out[u] = max(out[u], w);
                    in[v] = max(in[v], w);
                }
            }
    };
    buildBase();
    edge = base;
    double lambda = 0.22 * (100 * slope + 0.002), mu = 0.0;
    ExchScratch sc;
    for (int round = 0; elapsed() < deadline; ++round) {
        bool over = false;
        bool moved = exchangePass(s, edge, 1.0 + mu, deadline, over, sc);
        if (over) {
            mu = min(64.0, max(0.25, mu * 1.8 + 0.25));
            for (int retry = 0; !moved && retry < 2 && elapsed() < deadline; ++retry) {
                bool over2 = false;
                moved = exchangePass(s, edge, 1.0 + mu, deadline, over2, sc);
                if (over2) mu = min(64.0, mu * 2.0 + 0.25);
            }
        } else if (mu > 0.0 && s.cost < (ll)(0.995 * (double)B)) {
            mu *= 0.65;
            if (mu < 0.02) mu = 0.0;
        }
        if (elapsed() >= deadline) break;
        if (!moved || round % 5 == 4) {
            vector<pair<double, int>> utility;
            for (int k = 0; k < N - 1; ++k) {
                int u = s.p[k], v = s.p[k + 1], id = u * n + v;
                double regret = max(0.0, 0.5 * (out[u] + in[v]) - base[id]);
                double penalty = (base[id] - edge[id]) / lambda;
                utility.push_back({(regret + lambda * 0.05) * (0.7 + rng.uni() * 0.6) / (1 + penalty), id});
            }
            int take = min(int(utility.size()), 1 + N / 35);
            partial_sort(utility.begin(), utility.begin() + take, utility.end(),
                         greater<pair<double, int>>());
            for (int i = 0; i < take; ++i) edge[utility[i].second] -= lambda;
        }
        if (round % 40 == 39) {
            if (!BEST.p.empty()) s = BEST;
            buildBase();
            edge = base;
            lambda = 0.22 * (100 * slope + 0.002);
        }
    }
    outMu = mu;
}

// Split a stretch of the order into two chains and re-merge them with dynamic programming.
static void mergeChains(State& s, RNG& rng, int left, int right, double costWeight) {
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
    const double gainWeight = 1.0 / max(1.0, Qsum + s.G);
    auto arc = [&](int u, int v) { return gainWeight * sv(u, v) - 0.002 * rv(u, v); };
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

static void assignFragments(State& s, RNG& rng, int len, double costWeight) {
    const int limit = min(48, N / (len + 1));
    if (limit < 3) return;
    const double gainWeight = 1.0 / max(1.0, Qsum + s.G), inf = 1e50;
    auto arc = [&](int a, int b) { return sv(a, b) * gainWeight - 0.002 * rv(a, b); };
    vector<int> group(N, -1), starts;
    if (rng.range(3) != 0) {
        vector<pair<double, int>> cands;
        cands.reserve(N);
        for (int a = 0; a + len <= N; ++a) {
            double bnd = arc(s.at(a - 1), s.p[a]) + arc(s.p[a + len - 1], s.at(a + len));
            double jitter = (0.001 + 25.0 * s.invQG) * rng.uni();
            cands.push_back({bnd + jitter, a});
        }
        sort(cands.begin(), cands.end());
        for (auto& [sc, a] : cands) {
            if (int(starts.size()) >= limit) break;
            bool ok = true;
            for (int k = max(0, a - 1); k < min(N, a + len + 1); ++k)
                if (group[s.p[k]] >= 0) ok = false;
            for (int k = a; ok && k < a + len; ++k) {
                for (int v : pred[s.p[k]])
                    if (group[v] >= 0) ok = false;
                for (int v : succ[s.p[k]])
                    if (group[v] >= 0) ok = false;
            }
            if (!ok) continue;
            for (int k = a; k < a + len; ++k) group[s.p[k]] = starts.size();
            starts.push_back(a);
        }
    } else {
        int offset = rng.range(N), extent = rng.range(3) ? N : min(N, max(30, N / 3));
        for (int tries = 0; tries < 4 * limit && int(starts.size()) < limit; ++tries) {
            int a = (offset + rng.range(extent)) % N;
            if (a + len > N) continue;
            bool ok = true;
            for (int k = max(0, a - 1); k < min(N, a + len + 1); ++k)
                if (group[s.p[k]] >= 0) ok = false;
            for (int k = a; ok && k < a + len; ++k) {
                for (int v : pred[s.p[k]])
                    if (group[v] >= 0) ok = false;
                for (int v : succ[s.p[k]])
                    if (group[v] >= 0) ok = false;
            }
            if (!ok) continue;
            for (int k = a; k < a + len; ++k) group[s.p[k]] = starts.size();
            starts.push_back(a);
        }
    }
    const int n = starts.size();
    if (n < 3) return;
    vector<double> weight(n * n, inf);
    for (int i = 0; i < n; ++i) {
        int a = starts[i], lower = 0, upper = N - len;
        for (int t = 0; t < len; ++t) {
            int v = s.p[a + t];
            lower = max(lower, lo[v] - t);
            upper = min(upper, hi[v] - t);
            for (int p : pred[v])
                if (group[p] != i) lower = max(lower, s.pos[p] + 1 - t);
            for (int q : succ[v])
                if (group[q] != i) upper = min(upper, s.pos[q] - 1 - t);
        }
        for (int j = 0; j < n; ++j) {
            int b = starts[j];
            if (b < lower || b > upper) continue;
            ll lengths = s.PO[a + len] - s.PO[a], prices = s.PP[a + len] - s.PP[a];
            double cost = double(s.PO[b] * prices + (s.PP[N] - s.PP[b + len]) * lengths) / B;
            weight[i * n + j] =
                costWeight * cost - arc(s.at(b - 1), s.p[a]) - arc(s.p[a + len - 1], s.at(b + len));
        }
    }
    auto match = assignment(weight, n, 1);
    vector<int> p = s.p, movedHead;
    bool changed = false;
    for (int j = 0; j < n; ++j)
        if (match[j + 1] - 1 != j) {
            int a = starts[match[j + 1] - 1];
            copy_n(s.p.begin() + a, len, p.begin() + starts[j]);
            movedHead.push_back(s.p[a]);
            changed = true;
        }
    if (!changed) return;
    considerRoute(s, p);
    if (!movedHead.empty() && validOrder(p)) {
        State cand;
        cand.init(p);
        for (int h : movedHead) {
            int pos = cand.pos[h];
            if (pos + len > N) continue;
            for (int sh : {-2, -1, 1, 2}) {
                int dst = pos + sh;
                if (dst < 0 || dst + len > N) continue;
                Move m{};
                m.type = 0;
                if (sh > 0) {
                    m.a = pos;
                    m.b = pos + len;
                    m.c = dst + len - 1;
                } else {
                    m.a = dst;
                    m.b = pos;
                    m.c = pos + len - 1;
                }
                deltaBlock(cand, m);
                if (deltaF(cand, m, 1) > 1e-12 && feasibleBlock(cand, m)) {
                    applyMove(cand, m);
                    break;
                }
            }
        }
        considerRoute(s, cand.p);
    }
}

// Cut the order into short units and reorder nearby units with dynamic programming.
static void frontierSearch(State& s, RNG& rng, int width, int maxRun, double costWeight, double deadline) {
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
    const double slope = 1.0 / max(1.0, Qsum + s.G);
    vector<double> link(n * (4 * width + 1));
    for (int a = 0; a < n; ++a)
        for (int b = max(0, a - 2 * width); b < min(n, a + 2 * width + 1); ++b) {
            int x = s.p[units[a].end - 1], y = s.p[units[b].begin];
            link[a * (4 * width + 1) + 2 * width + b - a] = slope * sv(x, y) - 0.002 * rv(x, y);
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

static void reinsertK(State& s, RNG& rng, int K, double costWeight, double deadline) {
    if (N <= K + 2 || K < 2 || K > 6 || elapsed() >= deadline) return;
    const double slope = 1.0 / max(1.0, Qsum + s.G);
    auto arc = [&](int u, int v) { return (u < 0 || v < 0) ? 0.0 : (slope * sv(u, v) - 0.002 * rv(u, v)); };
    vector<char> picked(N, 0);
    vector<int> R;
    int seedPos = rng.range(N);
    double worstScore = 1e100;
    for (int t = 0; t < 12; ++t) {
        int k = rng.range(N);
        double sc = arc(s.at(k - 1), s.p[k]) + arc(s.p[k], s.at(k + 1));
        if (sc < worstScore) worstScore = sc, seedPos = k;
    }
    auto add = [&](int v) {
        if (!picked[v] && (int)R.size() < K) picked[v] = 1, R.push_back(v);
    };
    if (rng.range(3) == 0) {
        int blen = min(K, 2 + rng.range(2)), st = min(seedPos, N - blen);
        for (int k = st; k < st + blen; ++k) add(s.p[k]);
    } else
        add(s.p[seedPos]);
    for (int tries = 0; tries < 40 && (int)R.size() < K; ++tries) {
        int base = R[rng.range(R.size())], pick = -1, r = rng.range(4);
        if (r == 0 && !preferred[base].empty()) {
            int cand = preferred[base][rng.range(min(8, (int)preferred[base].size()))];
            pick = rng.range(2) ? cand : s.p[max(0, s.pos[cand] - 1)];
        } else if (r == 1) {
            int k = s.pos[base] + (rng.range(2) ? 1 : -1);
            if (k >= 0 && k < N) pick = s.p[k];
        } else if (r == 2 && (!succ[base].empty() || !pred[base].empty())) {
            const auto& adj =
                (!succ[base].empty() && (pred[base].empty() || rng.range(2))) ? succ[base] : pred[base];
            pick = adj[rng.range(adj.size())];
        } else {
            double ws = 1e100;
            for (int t = 0; t < 4; ++t) {
                int k = rng.range(N);
                if (picked[s.p[k]]) continue;
                double sc = arc(s.at(k - 1), s.p[k]) + arc(s.p[k], s.at(k + 1));
                if (sc < ws) ws = sc, pick = s.p[k];
            }
        }
        if (pick >= 0) add(pick);
    }
    for (int k = 0; k < N && (int)R.size() < K; ++k) add(s.p[k]);
    if ((int)R.size() != K) return;
    const int M = N - K;
    vector<int> Bv;
    Bv.reserve(M);
    for (int v : s.p)
        if (!picked[v]) Bv.push_back(v);
    int minB[6], maxB[6], needR[6];
    for (int j = 0; j < K; ++j) minB[j] = 0, maxB[j] = M, needR[j] = 0;
    vector<uint8_t> bNeedR(M, 0);
    for (int j = 0; j < K; ++j) {
        int rj = R[j];
        for (int i = 0; i < M; ++i) {
            if (isAnc(rj, Bv[i])) minB[j] = max(minB[j], i + 1);
            if (isAnc(Bv[i], rj)) maxB[j] = min(maxB[j], i), bNeedR[i] |= (uint8_t)(1u << j);
        }
        for (int j2 = 0; j2 < K; ++j2)
            if (j != j2 && isAnc(rj, R[j2])) needR[j] |= 1 << j2;
    }
    vector<ll> prefOB(M + 1, L0);
    for (int i = 0; i < M; ++i) prefOB[i + 1] = prefOB[i] + O[Bv[i]];
    const int masks = 1 << K, L = K + 1, stride = masks * L;
    ll sumOR[64];
    int popc[64];
    sumOR[0] = 0;
    popc[0] = 0;
    for (int m = 1; m < masks; ++m) {
        int b = __builtin_ctz(m);
        sumOR[m] = sumOR[m ^ (1 << b)] + O[R[b]];
        popc[m] = popc[m ^ (1 << b)] + 1;
    }
    const double NEG = -1e100, cwB = costWeight * INV_B;
    vector<double> dp(stride, NEG), nxt(stride, NEG);
    vector<uint8_t> par((size_t)(M + 1) * stride, 255);
    dp[K] = 0.0;
    for (int i = 0; i <= M; ++i) {
        if ((i & 31) == 0 && elapsed() >= deadline) return;
        if (i < M) fill(nxt.begin(), nxt.end(), NEG);
        int bi = i < M ? Bv[i] : -1, bPrev = i > 0 ? Bv[i - 1] : -1;
        uint8_t bn = i < M ? bNeedR[i] : 0;
        for (int m = 0; m < masks; ++m) {
            int pos = i + popc[m];
            ll ctx = prefOB[i] + sumOR[m];
            const double* row = &dp[m * L];
            for (int last = 0; last < L; ++last) {
                double val = row[last];
                if (val <= -1e90) continue;
                int prevNode = (last < K) ? R[last] : bPrev;
                for (int j = 0; j < K; ++j) {
                    if ((m & (1 << j)) || (needR[j] & ~m) || i < minB[j] || i > maxB[j]) continue;
                    int rj = R[j];
                    if (pos < lo[rj] || pos > hi[rj]) continue;
                    double nv = val + arc(prevNode, rj) - cwB * (double)(ctx * PIN[rj]);
                    int idx = (m | (1 << j)) * L + j;
                    if (nv > dp[idx]) dp[idx] = nv, par[(size_t)i * stride + idx] = (uint8_t)last;
                }
                if (i < M && !(bn & ~m) && pos >= lo[bi] && pos <= hi[bi]) {
                    double nv = val + arc(prevNode, bi) - cwB * (double)(ctx * PIN[bi]);
                    int idx = m * L + K;
                    if (nv > nxt[idx]) nxt[idx] = nv, par[(size_t)(i + 1) * stride + idx] = (uint8_t)last;
                }
            }
        }
        if (i < M) dp.swap(nxt);
    }
    int bestL = -1;
    double bestV = -1e90;
    for (int last = 0; last < L; ++last)
        if (dp[(masks - 1) * L + last] > bestV) bestV = dp[(masks - 1) * L + last], bestL = last;
    if (bestL < 0) return;
    vector<int> p(N);
    int ci = M, cm = masks - 1, cl = bestL;
    for (int k = N - 1; k >= 0; --k) {
        uint8_t pl = par[(size_t)ci * stride + cm * L + cl];
        if (cl < K)
            p[k] = R[cl], cm ^= (1 << cl);
        else
            p[k] = Bv[--ci];
        cl = pl;
    }
    considerRoute(s, p);
}

// For small inputs, find the cheapest feasible order with a subset DP.
static void exactBudget(State& s) {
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

// For small inputs, search all subsets with a DP on a linearised score.
static void exactBitmaskDP(State& s, double deadline) {
    if (N < 2 || N > 15 || elapsed() >= deadline) return;
    const int size = 1 << N;
    vector<ll> ctx(size, L0);
    for (int m = 1; m < size; ++m) ctx[m] = ctx[m & (m - 1)] + O[__builtin_ctz(m)];
    vector<int> need(N, 0);
    for (int v = 0; v < N; ++v)
        for (int u : pred[v]) need[v] |= 1 << u;
    auto solveLinear = [&](double slope, double price) -> vector<int> {
        const double NEG = -1e100;
        vector<double> dp((size_t)size * N, NEG);
        vector<uint8_t> par((size_t)size * N, 255);
        double cw = price * INV_B;
        for (int v = 0; v < N; ++v)
            if (!need[v] && lo[v] == 0)
                dp[(size_t)(1 << v) * N + v] = -cw * (double)(L0 * PIN[v] + O[v] * POUT[v]);
        for (int m = 1; m < size; ++m) {
            if ((m & 1023) == 0 && elapsed() >= deadline) return {};
            int pos = __builtin_popcount(m);
            if (pos >= N) continue;
            ll c = ctx[m];
            const double* row = &dp[(size_t)m * N];
            for (int bits = ((size - 1) ^ m); bits; bits &= bits - 1) {
                int v = __builtin_ctz(bits);
                if ((need[v] & ~m) || pos < lo[v] || pos > hi[v]) continue;
                double costTerm = cw * (double)(c * PIN[v] + O[v] * POUT[v]), bestV = NEG;
                int bestU = -1;
                for (int ub = m; ub; ub &= ub - 1) {
                    int u = __builtin_ctz(ub);
                    double val = row[u];
                    if (val <= -1e90) continue;
                    double nv = val + slope * sv(u, v) - 0.002 * rv(u, v) - costTerm;
                    if (nv > bestV) {
                        bestV = nv;
                        bestU = u;
                    }
                }
                if (bestU >= 0) {
                    size_t idx = (size_t)(m | (1 << v)) * N + v;
                    if (bestV > dp[idx]) {
                        dp[idx] = bestV;
                        par[idx] = (uint8_t)bestU;
                    }
                }
            }
        }
        int bestLast = -1;
        double bestVal = NEG;
        for (int v = 0; v < N; ++v) {
            double val = dp[(size_t)(size - 1) * N + v];
            if (val > bestVal) {
                bestVal = val;
                bestLast = v;
            }
        }
        if (bestLast < 0) return {};
        vector<int> p(N);
        int m = size - 1, cur = bestLast;
        for (int k = N - 1; k >= 0; --k) {
            p[k] = cur;
            int prev = par[(size_t)m * N + cur];
            m ^= (1 << cur);
            cur = prev;
        }
        return p;
    };
    double price = 1.0;
    for (int iter = 0; iter < 5 && elapsed() < deadline; ++iter) {
        double slope = 1.0 / max(1.0, Qsum + (BEST.p.empty() ? s.G : BEST.G));
        auto p = solveLinear(slope, price);
        if (p.empty()) break;
        ll c = fullCost(p);
        considerRoute(s, p);
        if (c > B)
            price = min(1e6, price * 2.5 + 0.5);
        else if (price > 1.0)
            price = max(1.0, 0.5 * (1.0 + price));
    }
}

// Exhaustive search for very small inputs.
static bool smallSearch(State& s, double deadline) {
    vector<int> order(N), need(N);
    for (int v = 0; v < N; ++v)
        for (int u : pred[v]) need[v] |= 1 << u;
    unsigned visits = 0;
    bool stopped = false;
    auto dfs = [&](auto&& self, int k, int mask, ll ctx, ll cost, double g, double e) -> void {
        if ((++visits & 4095) == 0 && elapsed() >= deadline) stopped = true;
        if (stopped || cost > B) return;
        if (k == N) {
            double f = logq(g) - double(cost) / B - 0.002 * e;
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

// State [i][j] covers exactly the original prefix of length i and ends in p[j-1].
// Each label already pays for the internal arcs, but not the outgoing boundary.
// Edges to labels in later layers keep one job, rotate two blocks, or exchange two
// blocks across a fixed middle. Touching exchanges share one scored boundary.
static bool stitch(State& s, double stop, int K, double price, const vector<double>& e) {
    static double dp[505][505], row[505];
    static short need[505][505];

    struct Back {
        short i, j, c;
    };

    static Back back[505][505];
    int p[505], jbest[505], left[505], right[505], prior[505];
    for (int i = 0; i < N; ++i) {
        int x = s.p[i];
        p[i] = x;
        left[i] = i - lo[x];
        right[i] = hi[x] - i;
        int m = -1;
        for (int a = i; a >= max(0, i - K + 1); --a) {
            for (int y : pred[s.p[a]])
                if (s.pos[y] < a) m = max(m, s.pos[y]);
            // Need the largest external predecessor at start a (internal ones must drop).
            if (m >= a) {
                m = -1;
                for (int q = a; q <= i; ++q)
                    for (int y : pred[s.p[q]])
                        if (s.pos[y] < a) m = max(m, s.pos[y]);
            }
            need[a][i + 1] = m;
        }
        fill_n(dp[i + 1], i + 2, -1e50);
        prior[i] = i ? s.p[i - 1] : N;
    }
    prior[N] = s.p[N - 1];
    int n = N + 1;
    const int span = N;
    auto arc = [&](int j, int k) { return e[prior[j] * n + p[k]]; };
    p[N] = N;
    double f[505] = {};
    for (int i = 0; i < N; ++i) f[i + 1] = f[i] + arc(i, i);
    dp[0][0] = 0;
    int mark[505] = {};
    double cost = price * INV_B;
    for (int a = 0; a < N; ++a) {
        if ((a & 7) == 0 && elapsed() > stop) return false;
        int hit = N, can = N;
        int upto = min(N - 1, a + span);
        for (int k = a; k <= upto; k++) row[k] = -1e49;
        // Merge proposals with the same prefix and next job.
        for (int j = a; j >= 0; --j)
            if (dp[a][j] > -1e30) {
                double v = dp[a][j];
                for (int k = a; k <= upto; ++k) {
                    double x = v + arc(j, k);
                    if (x > row[k]) row[k] = x, jbest[k] = j;
                }
            }
        dp[a + 1][a + 1] = row[a];
        back[a + 1][a + 1] = {(short)a, (short)jbest[a], -1};
        for (int b = a + 1; b <= upto; ++b) {
            int l = b - a;
            can = min(can, right[b - 1]);
            if (!can) break;
            if (hit < b) {
                hit = b;
                while (hit < N && mark[hit] != a + 1) ++hit;
            }
            for (int v : succ[p[b - 1]]) {
                int q = s.pos[v];
                mark[q] = a + 1;
                if (q >= b) hit = min(hit, q);
            }
            int z = min(hit, b + can);
            double v = row[b] + f[b] - f[a + 1];
            ll o = s.PO[b] - s.PO[a], w = s.PP[b] - s.PP[a];
            for (int d = b + 1; d <= z; ++d) {
                if (left[d - 1] < l) break;
                ll dc = (s.PO[d] - s.PO[b]) * w - (s.PP[d] - s.PP[b]) * o;
                double t = v + f[d] - f[b + 1] + arc(d, a) - cost * dc;
                if (t > dp[d][b]) dp[d][b] = t, back[d][b] = {(short)a, (short)jbest[b], (short)b};
            }
            if (l > K) continue;
            int down = N, up = N;
            for (int c = b + 1; c < z && c <= upto; ++c) {
                down = min(down, left[c - 1]);
                up = min(up, right[c - 1]);
                int mn = max(1, l - down), mx = min({K, l + up, z - c});
                if (mn > mx || left[c] < c - a || need[c][c + 1] >= a) continue;
                double g = row[c] + f[b] - f[a + 1] + f[c] - f[b + 1] + arc(c, a) - f[c + 1];
                ll o1 = s.PO[c] - s.PO[a], p1 = s.PP[c] - s.PP[a];
                for (int d = c + 1; d <= c + mx; ++d) {
                    if (left[d - 1] < c - a) break;
                    if (d < c + mn) continue;
                    if (need[c][d] >= a) break;
                    ll dc = (s.PO[d] - s.PO[b]) * p1 - (s.PP[d] - s.PP[b]) * o1;
                    double t = g + f[d] + arc(d, b) - cost * dc;
                    if (t > dp[d][b]) dp[d][b] = t, back[d][b] = {(short)a, (short)jbest[c], (short)c};
                }
            }
        }
    }
    int j = max_element(dp[N], dp[N] + n) - dp[N];
    if (dp[N][j] < f[N] + 1e-12) return false;
    vector<int> r = s.p;
    for (int d = N; d;) {
        auto [a, x, c] = back[d][j];
        if (c >= 0) {
            auto t = copy(p + c, p + d, r.begin() + a);
            t = copy(p + j, p + c, t);
            copy(p + a, p + j, t);
        }
        j = x;
        d = a;
    }
    if (!validOrder(r)) return false;
    if (fullCost(r) > B) return false;
    s.init(r);
    offerBest(s);
    return true;
}

// Standalone C++20, one instance per process.
int main() {
    T_START = chrono::steady_clock::now();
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
    U = Qsum + 100.0 * (N - 1);
    INV_B = 1.0 / (double)B;
    propagateWindows();
    double maxRowS = 0;
    for (int a = 0; a < N; a++) {
        double m = 0;
        for (int b = 0; b < N; b++) m = max(m, sv(a, b));
        maxRowS += m;
    }
    QG_EST = max(1.0, Qsum + 0.7 * maxRowS);
    initBound();
    edgePrices(1.0 / QG_EST);
    makeCandidates();
    vector<pair<string, vector<int>>> seeds;
    vector<int> edf = scheduleBy([](int, int v) { return smithRatio(v); });
    if (edf.empty() || !validOrder(edf)) {
        vector<char> none(N, 0);
        edf.clear();
        edfFrom(none, 0, &edf);
    }
    seeds.push_back({"edf", edf});
    if (N > 1) seeds.push_back({"sidney", repairToward(sidneyOrder(min(TL * 0.14, elapsed() + 0.55)))});
    if (N > 1)
        seeds.push_back({"nn", scheduleBy([](int last, int v) {
                             return last < 0 ? 1e-9 * smithRatio(v) : wEdge(last, v);
                         })});
    double coverBound = 0;
    if (N > 1 && N <= 600) seeds.push_back({"cc", repairToward(cycleCoverPath(coverBound))});
    if (N > 10) jointSeeds(seeds, rng, TL * 0.13);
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
    bool exact = N <= 10 && smallSearch(cur, TL * 0.8);
    if (N >= 2 && !exact) {
        exactBudget(cur);
        if (N <= 15) exactBitmaskDP(cur, min(TL * 0.30, elapsed() + 0.6));
        if (cur.cost > B) {
            frontierSearch(cur, rng, 7, 1, 1e10, TL * 0.2);
            for (int pass = 0; pass < 8 && cur.cost > B && elapsed() < TL * 0.18; ++pass)
                mergeChains(cur, rng, 0, N, 1e6);
            for (int restart = 0; cur.cost > B && elapsed() < TL * 0.96; ++restart) {
                State attempt = cur;
                if (restart % 3 == 1) {
                    const auto& p = seeds[rng.range(seeds.size())].second;
                    if (validOrder(p)) attempt.init(p);
                }
                budgetPhase(attempt, rng, min(TL * 0.96, elapsed() + TL * 0.065));
                if (attempt.cost < cur.cost) cur = std::move(attempt);
                if (cur.cost > B) frontierSearch(cur, rng, 7, 1 + rng.range(5), 1e10, TL * 0.96);
            }
        }
        offerBest(cur);
        double lagMu = 0.0;
        {
            anneal(cur, rng, TL * .910, .7);
            if (N >= 50 && !BEST.p.empty()) {
                State z = BEST;
                for (int i = 0; i < 2 * min(96, records) && elapsed() < TL * .955; ++i)
                    twin(z, bank[(records - 1 - i / 2) % 96], i & 1, TL * .955, 72, 1);
            }
            if (!BEST.p.empty()) {
                cur = BEST;
                if (N >= 30 && elapsed() < TL * .964) {
                    int n = N + 1;
                    vector<double> e(n * n);
                    for (int i = 0; i < N; ++i)
                        for (int j = 0; j < N; ++j) e[i * n + j] = sv(i, j) * cur.invQG - .002 * rv(i, j);
                    for (int k = 0; k < 4 && elapsed() < TL * .966; k++)
                        if (!stitch(cur, TL * .966, k ? 3 : 7, 1.0, e)) break;
                }
                cur = BEST;
                exchangeSearch(cur, rng, TL * .977, lagMu);
                cur = BEST;
                for (int it = 0; elapsed() < TL * .994; it++) {
                    double cw = (lagMu > 0 && (it & 1)) ? 1 + lagMu : 1;
                    int op = it % 5;
                    if (op == 0)
                        frontierSearch(cur, rng, 7, 1 + rng.range(5), cw, TL * .994);
                    else if (op == 1)
                        mergeChains(cur, rng, 0, N, cw);
                    else if (op == 2)
                        assignFragments(cur, rng, 1 + rng.range(4), cw);
                    else if (op == 3)
                        reinsertK(cur, rng, N <= 250 ? 6 : 5, cw, TL * .994);
                    else {
                        int m = min(N, 8 + rng.range(11)), n = min(N, m * (1 + rng.range(5)));
                        int l = rng.range(N - n + 1);
                        diagram(cur, rng, l, l + n, m, 64, TL * .994, cw);
                    }
                }
                cur = BEST;
                polish(cur, TL);
            }
        }
    }
    const vector<int>& out = BEST.p.empty() ? cur.p : BEST.p;
    string buf;
    for (int k = 0; k < N; k++) {
        buf += to_string(out[k] + 1);
        buf += k + 1 < N ? ' ' : '\n';
    }
    fputs(buf.c_str(), stdout);
    return 0;
}
