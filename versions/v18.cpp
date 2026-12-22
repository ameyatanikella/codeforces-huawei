// v18
// Created 2026-12-12 21:44.
// Official score: none recorded.
// Closest earlier version: v17 (v17).
// Differences: changed anneal, propose; added markRuns; changed global values.
//
// Orders N agents to maximise log(quality + link gain) - cost / budget - 0.002 * risk,
// subject to precedence, position windows and the budget.
// Submit versions/compact/v18.cpp, not this readable copy.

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

// Multi-Agent Collaboration Routing solver (v18, history-guided chain rotations).
// Maximises log(Q+G) - Cost/B - 0.002*E subject to precedence DAG, windows [L,R], Cost <= B.
// Components: DAG window propagation, interval-capacity/EDF/Sidney/NN/cycle-cover/joint seeds,
// Frequency-weighted successor sampling, route-aware greedy ranking, annealing with a fading token-cost weight and soft windows,
// Dynasearch (3-opt + swap + adaptive Lagrangian pricing), reheat + Common-Interval DP
// Crossover, bounded-width/chain/fragment/exact-k-reinsertion DPs and local polish.
// The final refinement alternates chain beam search with assignment-bounded reconnection.
// Env: ROUTE_TL, ROUTE_RNG, ROUTE_VERBOSE. Submit solver_v18_submit.cpp.
using namespace std;
using ll = long long;
// ---- utilities
static chrono::steady_clock::time_point T_START;
static clock_t CPU_START;
static bool CPU_BUDGET = false;

#if defined(_WIN32) || defined(MOCK_WIN)
#ifdef _WIN32

// On the judge clock() measures wall time, and the process gets only about 82% of
// the wall clock as CPU. Read the process CPU time from the OS instead.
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
    // Re-read the OS counter every 5 ms. In between, count wall time as CPU time,
    // which can only overestimate. If the counter fails, fall back to wall time.
    static double lastWall = -1.0, lastCPU = 0.0;
    if (wall - lastWall > 0.005) {
        double c = processCPU();
        lastCPU = c >= 0.0 ? c : wall;
        lastWall = wall;
    }
    double cpu = lastCPU + (wall - lastWall);
    // Stop at the CPU target, or at 5.8 s of wall time if the process is starved.
    return max(cpu, wall * (4.55 / 5.8));
}

#else
// Time used so far, in seconds.
static double elapsed() {
    double wall = chrono::duration<double>(chrono::steady_clock::now() - T_START).count();
    if (!CPU_BUDGET) return wall;
    double cpu = double(clock() - CPU_START) / CLOCKS_PER_SEC;
    // Use available CPU time, with a wall-clock stop below five seconds.
    return max(cpu, wall * (4.55 / 4.80));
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

static bool VERBOSE = false;
// ---- input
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

// Reals have 1-3 digits, then optionally '.' and 1-3 digits (statement); returns thousandths exactly.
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

// ---- instance
static int N;
static ll L0, B;
static vector<double> Qv;
static vector<ll> O, PIN, POUT;
static vector<uint32_t> SR;  // flattened N*N: gain in thousandths (bits 0-16) | risk in thousandths << 17
static vector<vector<int>> succ, pred;
static vector<int> lo, hi;  // 0-indexed position windows (propagated)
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

// logq(G + dG) - logq(G); zero divisions using cached invQG = 1/(Qsum + G)
static inline double dlogqFast(double G, double invQG, double dG) {
    if (U == 0) return 0.0;
    if (invQG > 1.0 || Qsum + G + dG < 1.0) return logq(G + dG) - logq(G);
    double x = dG * invQG;
    if (x >= 0.05 || x <= -0.05) return logq(G + dG) - logq(G);
    return x * (1.0 - x * (0.5 - x * (1.0 / 3.0 - x * 0.25)));
}

// min(1, e^z) for Metropolis tests; NaN and z < -20 give 0 (true value below 2.1e-9)
// Branch-free: data-dependent branches here stalled the annealing loop. Same value for every z.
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

// ---- window propagation
// lo[v] >= lo[u]+1 and hi[u] <= hi[v]-1 along edges, plus counting bounds:
// the descendants of u with deadline <= t must fit in (pos(u), t].
static vector<int> topo;
static int ANC_W = 0;
static vector<uint64_t> ANC_BS;

// True if b must come before a.
static inline bool isAnc(int a, int b) {
    return (ANC_BS[(size_t)a * ANC_W + (b >> 6)] >> (b & 63)) & 1ULL;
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
    // descendant / ancestor bitsets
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
        for (int i = N - 1; i >= 0; i--) {  // deadlines, reverse topological
            int u = topo[i];
            vector<int> d = members(desc, u);
            if (d.empty()) continue;
            vector<int> hs;
            for (int v : d) hs.push_back(hi[v]);
            sort(hs.begin(), hs.end());
            int best = hi[u];
            for (size_t k = 0; k < hs.size(); k++) {
                // the k+1 descendants with the smallest deadlines need positions in (pos(u), hs[k]]
                best = min(best, hs[k] - (int)(k + 1));
            }
            if (best < hi[u]) {
                hi[u] = best;
                changed = true;
            }
        }
        for (int i = 0; i < N; i++) {  // release times, topological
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

// ---- EDF feasibility and repair
// Places jobs from position `start` onward by earliest deadline. `placed` marks jobs already
// in positions [0,start). Returns true if every remaining job meets its window.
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

// A slot k can take any currently available job whose deadline is no later
// than the first t with exactly t-k+1 unscheduled jobs due by t. This is the
// only interval-Hall condition tightened by consuming slot k. The propagated
// releases/deadlines increase along precedence arcs, so inverted comparable
// jobs in an interval matching can be exchanged to restore topological order.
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

// ---- edge weights for seeds
static double QG_EST = 1.0;

// Estimated score value of placing b directly after a.
static inline double wEdge(int a, int b) {
    return sv(a, b) - 0.002 * QG_EST * rv(a, b);
}

// Input price per output token. Agents with a high ratio are cheaper to run early.
static double smithRatio(int v) {
    return O[v] == 0 ? 1e18 : (double)PIN[v] / (double)O[v];
}

// ---- Sidney decomposition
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

// Smith list order restricted to `inSet`, respecting precedence inside it.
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
        // available = no remaining predecessors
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
        double lambda = smithRatio(bestV);
        double scale = 1;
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
            vector<char> side = d.sourceSide(s);
            double sp = 0, so = 0;
            int cnt = 0;
            vector<char> C(N, 0);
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

// Against the cheapest unconstrained Smith order, choosing v now incurs a
// known inversion penalty against every remaining higher-ratio job. Charge
// these new inversions once, while choosing the next directed arc.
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
            double a = wEdge(last, v) / QG_EST;
            return a - price * double(loss[v]) / B + 0.04 * rng.uni() / N;
        };
        auto picked = [&](int u) {
            for (int v = 0; v < N; ++v) loss[v] -= extra[u * N + v];
        };
        auto order = listSchedule(value, picked);
        if (validOrder(order)) seeds.push_back({"joint", std::move(order)});
    }
}

// One-based result: match[column] is the assigned row. Sign -1 maximizes.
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

// ---- assignment cycle cover + patching
// Max-weight cycle cover on agents + one dummy (index N, which opens the cover into a path),
// then cycles are joined by the globally best 2-exchange until one cycle remains.
static vector<int> cycleCoverPath(double& coverBound) {
    int n = N + 1;
    const double FORBID = -1e7;
    vector<double> w((size_t)n * n, FORBID);
    for (int a = 0; a < N; a++)
        for (int b = 0; b < N; b++) {
            if (a == b || isAnc(a, b)) continue;
            if (max(lo[a], lo[b] - 1) > min(hi[a], hi[b] - 1)) continue;
            w[(size_t)a * n + b] = wEdge(a, b);
        }
    for (int v = 0; v < N; v++) {
        if (lo[v] == 0) w[(size_t)N * n + v] = 0;      // dummy -> v : v is first
        if (hi[v] == N - 1) w[(size_t)v * n + N] = 0;  // v -> dummy : v is last
    }
    auto p = assignment(w, n, -1);
    vector<int> nxt(n);
    for (int j = 1; j <= n; j++) nxt[p[j] - 1] = j - 1;
    coverBound = 0;
    for (int a = 0; a < n; a++) coverBound += w[(size_t)a * n + nxt[a]];
    // joint cycle opening: repeatedly apply the best 2-exchange that merges two cycles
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

// ---- annealing state
struct State {
    vector<int> p, pos;
    vector<ll> PO, PP;  // PO[k] = sum of O over p[0..k-1]; PP likewise for p_in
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
    int type = 0, a = 0, b = 0, c = 0;
    int dGi = 0, dEi = 0;
    ll dC = 0;
};

// block exchange (3-opt): A = [a, b-1], Bk = [b, c]  ->  Bk then A
static inline void deltaBlock(const State& s, Move& m) {
    int a = m.a, b = m.b, c = m.c;
    int pa = s.at(a - 1), x1 = s.p[a], xb = s.p[b - 1], y1 = s.p[b], yc = s.p[c], nc = s.at(c + 1);
    uint32_t o1 = sr(pa, x1), o2 = sr(xb, y1), o3 = sr(yc, nc);
    uint32_t n1 = sr(pa, y1), n2 = sr(yc, x1), n3 = sr(xb, nc);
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

// swap of positions a < c with c - a >= 2
static inline void deltaSwap(const State& s, Move& m) {
    int p1 = m.a, p2 = m.c;
    int x = s.p[p1], y = s.p[p2], a = s.at(p1 - 1), b = s.p[p1 + 1], c = s.p[p2 - 1], d = s.at(p2 + 1);
    uint32_t o1 = sr(a, x), o2 = sr(x, b), o3 = sr(c, y), o4 = sr(y, d);
    uint32_t n1 = sr(a, y), n2 = sr(y, b), n3 = sr(c, x), n4 = sr(x, d);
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

// Candidate arcs bias rotations toward strong directed joins. Both sides of
// the rotation retain their internal arcs, including long profitable chains.
static vector<vector<int>> preferred;
static vector<int> PREF, PREFN;  // flat copy of preferred for propose(): row a at PREF[a * 24]

// Shortlist the most promising successors of each agent.
static void makeCandidates() {
    preferred.assign(N, {});
    for (int a = 0; a < N; ++a) {
        auto& row = preferred[a];
        for (int b = 0; b < N; ++b)
            if (a != b && max(lo[a] + 1, lo[b]) <= min(hi[a] + 1, hi[b])) row.push_back(b);
        int count = min(24, int(row.size()));
        partial_sort(row.begin(), row.begin() + count, row.end(),
                     [&](int x, int y) { return wEdge(a, x) > wEdge(a, y); });
        row.resize(count);
    }
    PREF.assign((size_t)N * 24, 0);
    PREFN.assign(N, 0);
    for (int a = 0; a < N; ++a) {
        PREFN[a] = (int)preferred[a].size();
        copy(preferred[a].begin(), preferred[a].end(), PREF.begin() + (size_t)a * 24);
    }
}

// Sample a successor in proportion to its frequency across the last 16
// search snapshots. Each column holds directed links from one permutation.
// A remembered link is only a proposal. Recheck all constraints on this route.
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
// Compare this route with a single earlier snapshot. Store the length of
// each shared chain in both directions, indexed by agent so the information
// still gives a useful size hint after the chain moves. Occasionally split
// an intact run to allow shorter proposals inside a stable region.
static int forwardRun[505], backwardRun[505];

static void markRuns(const State& s, RNG& rng) {
    int col = rng.range(recent.count), start = 0;
    for (int i = 0; i < N; ++i) {
        if (i + 1 == N || recent.next[s.p[i]][col] != s.p[i + 1] || !rng.range(12)) {
            for (int k = start; k <= i; ++k) {
                forwardRun[s.p[k]] = i - k + 1;
                backwardRun[s.p[k]] = k - start + 1;
            }
            start = i + 1;
        }
    }
}

// The tenth of agents whose outgoing link falls furthest below their best candidate.
static int BADA[505], BADN = 0;
static double BESTV[505];

// Find the weakest links in the current order.
static void refreshBad(const State& s) {
    static pair<double, int> key[505];
    int n = 0;
    for (int k = 0; k + 1 < N; ++k) {
        int a = s.p[k], b = s.p[k + 1];
        double v = sv(a, b) * s.invQG - 0.002 * rv(a, b);
        key[n++] = {v - max(v, BESTV[a]), a};
    }
    BADN = max(1, min(n, N / 10));
    nth_element(key, key + BADN - 1, key + n);
    for (int i = 0; i < BADN; ++i) BADA[i] = key[i].second;
}

// The smaller list only affects score search. Keep broad proposals for budget repair.
static bool propose(const State& s, RNG& rng, Move& m, unsigned shortlist = 0) {
    uint64_t r0 = rng.next();
    uint32_t b0 = (uint32_t)(r0 >> 32), b1 = (uint32_t)r0;
    if (N >= 5 && b0 < (shortlist ? 3650722201u : 2018634629u)) {
        int x = (int)(((uint64_t)b1 * (uint32_t)N) >> 32), y;
        {  // A quarter of directed draws start at a worst-regret agent (branch-free).
            const int xb = s.pos[BADA[((b1 >> 16) * (uint32_t)BADN) >> 16]],
                      msk = -(int)((BADN != 0) & ((b1 & 0xFFFFu) < 16384u));
            x = (xb & msk) | (x & ~msk);
        }
        const int px = s.p[x];
        const uint32_t cs = min(shortlist ? shortlist : 24u, (uint32_t)PREFN[px]);
        uint64_t r1 = rng.next();
        // The first quarter of directed draws uses past links once the
        // history has warmed up. Other draws retain the live greedy ranking.
        if (shortlist && recent.count >= 4 && (r1 >> 32) < 1073741824u) {
            int v = recent.next[px][rng.range(recent.count)];
            if (v < 0) return false;
            y = s.pos[v];
        } else if (!cs || (uint32_t)(r1 >> 32) < 687194767u)
            y = (int)(((uint64_t)(uint32_t)r1 * (uint32_t)N) >> 32);
        else {
            uint32_t k1 = 1u + (uint32_t)(((uint64_t)(uint32_t)r1 * cs) >> 32);
            y = s.pos[PREF[(size_t)px * 24 + rng.range((int)k1)]];
        }
        if (y == x || y == x + 1) return false;
        uint64_t r2 = rng.next();
        // Anchor the new join with a short fragment. Its travel distance is unrestricted.
        int glim = (shortlist || (uint32_t)(r2 >> 32) < 2576980378u) ? min(6, N) : N;
        int gap = 1 + (int)(((uint64_t)(uint32_t)r2 * (uint32_t)glim) >> 32);
        // Branch-free selection of the rotation (side and direction are coin flips).
        const bool lt = x < y, sd = (r2 & 1ULL) != 0;
        // Half the time, try moving the chain starting at the new
        // successor or ending at its predecessor. Keep short random gaps
        // for overlong chains and before the first snapshot comparison.
        int run = sd ? forwardRun[s.p[y]] : backwardRun[px];
        if (shortlist && !(r2 & (1ULL << 47)) && run && run <= 18) gap = run;
        int a1 = sd ? x + 1 : max(0, x - gap + 1), b1 = sd ? y : x + 1,
            c1 = sd ? min(N - 1, y + gap - 1) : y - 1;
        int b2 = sd ? min(x, y + gap) : max(y + 1, x - gap + 1);
        m.type = 0;
        m.a = lt ? a1 : y;
        m.b = lt ? b1 : b2;
        m.c = lt ? c1 : x;
        deltaBlock(s, m);
        return true;
    }
    if (N >= 3 && b1 < 1073741824u) {  // 0.25 of remaining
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
    // Move block [i, i+len-1] forward (fw) or backward past d elements, chosen branch-free.
    const bool fw = (rng.next() & 1ULL) != 0;
    m.type = 0;
    m.a = fw ? i : i - d;
    m.b = fw ? i + len : i;
    m.c = fw ? i + len + d - 1 : i + len - 1;
    if (m.a < 0 || m.b <= m.a || m.c < m.b || m.c >= N) return false;
    deltaBlock(s, m);
    return true;
}

static inline bool feasibleMove(const State& s, const Move& m) {
    return m.type == 0 ? feasibleBlock(s, m) : feasibleSwap(s, m);
}

static inline void applyMove(State& s, const Move& m) {
    if (m.type == 0)
        applyBlock(s, m);
    else
        applySwap(s, m);
    s.cost += m.dC;
    s.Gi += m.dGi;
    s.Ei += m.dEi;
    s.syncGE();
}

// change in the objective; phase 0 = minimise cost only (budget repair), phase 1 = full score
static inline double deltaF(const State& s, const Move& m, int phase, double price = 1.0) {
    if (phase == 0) return -(double)m.dC * INV_B;
    const double v =
        dlogqFast(s.G, s.invQG, (double)m.dGi * 0.001) - price * (double)m.dC * INV_B - (double)m.dEi * 2e-6;
    // Select, not branch: near the budget the sign of dC is a coin flip.
    return (s.cost + m.dC > B && m.dC > 0) ? -numeric_limits<double>::infinity() : v;
}

// Estimate a starting temperature from the typical size of worsening moves.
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

// Budget repair: anneal on cost alone until Cost <= B.
static void budgetPhase(State& s, RNG& rng, double deadline) {
    State cheapest = s;
    double T0 = estimateT0(s, rng, 0), T = T0, invT = 1.0 / T;
    double start = elapsed();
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

// Price each agent's displacement outside its window at its current rate.
// Moves can start infeasible, so charge the change in weighted distance.
// Only positions in the rotated interval or the two swapped endpoints change.
struct WindowPenalty {
    static constexpr int forbidden = 1000000;
    int total = 0;
    int prefix[505] = {};
    // Per position: window, weighted distance and per-position rate.
    int LOK[505], HIK[505], D[505], weight[505];
    int multiplier[505];

    // Penalty units are quarters of one position. Reweight persistent
    // violations, letting a satisfied agent gradually return to its base cost.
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

    // Sum of distances after shifting positions [from, to] by sh, in chunks. Returns false
    // once the move must be rejected: a distance above 8, or a partial sum that already
    // fails the acceptance test (later terms are non-negative, so the final sum would too).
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
        if (m.type) {
            int x = s.p[a], y = s.p[c];
            int u = distance(x, c), v = distance(y, a);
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
        if (m.type) {
            refresh(s, a);
            refresh(s, c);
        } else
            for (int k = a; k <= c; ++k) refresh(s, k);
        if (total)
            for (int k = was ? a : 0; k < N; ++k) prefix[k + 1] = prefix[k] + D[k];
    }
};

// Estimate the value of u -> v relative to the incoming edge that v would lose.
// Favour nearby agents and joins reachable by moving either endpoint. The
// static leader receives a bonus so a good chain can be built across long gaps.
// Keep the immutable candidate pool separate from the live sampling order.
static void rerank(const State& s, int u) {
    int i = s.pos[u], count = 0;
    double key[24], scale = 0.002 + 100.0 * s.invQG;
    int* row = PREF.data() + 24 * u;
    for (int v : preferred[u]) {
        int j = s.pos[v], p = s.at(j - 1);
        double join = sv(u, v) * s.invQG - 0.002 * rv(u, v);
        double lost = sv(p, v) * s.invQG - 0.002 * rv(p, v);
        int dv = WindowPenalty::distance(v, i + (i < j));
        int du = WindowPenalty::distance(u, j - (i < j));
        double penalty = min(0.5, 0.06 * min(du, dv)) + 0.45 * abs(i - j) / N;
        double value = join - 0.52 * lost - scale * penalty;
        if (v == preferred[u].front()) value += 1.2 * scale;
        int k = count++;
        while (k && key[k - 1] < value) {
            key[k] = key[k - 1];
            row[k] = row[k - 1];
            --k;
        }
        key[k] = value;
        row[k] = v;
    }
}

// Moving v from first to last changes its pairwise token costs by
// PIN[v] * sumO - O[v] * sumPIN. Normalize by the budget and average
// the absolute changes. Use a smaller bias if moves are already expensive.
static double initialExtraPrice(const State& s) {
    double sum = 0.0;
    for (int v = 0; v < N; ++v) sum += abs(double(O[v]) * s.PP[N] - double(PIN[v]) * s.PO[N]) * INV_B;
    return clamp(0.003 * N / (sum + 0.1), 0.45, 4.0);
}

// Main simulated annealing search.
static void anneal(State& s, RNG& rng, double deadline, double heat = 1.0) {
    // Start near the scale of one changed arc, independent of huge cost outliers.
    // Retain the original schedule for tiny permutations.
    const bool adapt = N >= 20;
    const bool mainPass = heat > 0.5;
    // Start afresh on the first pass, then carry the history into reheat.
    if (mainPass) recent.count = recent.slot = 0;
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
    // Small or tightly ordered instances keep v6's hard windows and sampling.
    // On sparse DAGs the highest-ranked successors are easier to put in place.
    const unsigned shortlist = N < 100 || arcs >= 3 * N ? 0u : (4 * arcs < N ? 5u : 12u);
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
        // Greedy list scheduling by current rank, with the EDF capacity cut.
        // A feasible incumbent has already been saved on entry to this phase.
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
                if (!iters)
                    for (int a = 0; a < N; ++a) {
                        BESTV[a] = -1e9;
                        for (int c : preferred[a])
                            BESTV[a] = max(BESTV[a], sv(a, c) * s.invQG - 0.002 * rv(a, c));
                    }
                refreshBad(s);
            }
            if (shortlist) {
                if (recent.count >= 4 && !(iters & 8191)) markRuns(s, rng);
                // Each history column gets the highest original-objective
                // sample of its interval. A sample can be temporarily outside
                // a window and is never used as an output candidate here.
                if (mainPass && (iters & 4095) == 0) {
                    double f = s.F();
                    if (f > high) {
                        peak = s;
                        high = f;
                    }
                    if ((iters & 131071) == 0) {
                        recent.save(peak);
                        high = -numeric_limits<double>::infinity();
                    }
                }
                // Amortize sorting across the run. Revisit each row once per sweep.
                if ((iters & 511) == 0) {
                    int u = int((iters >> 8) % N);
                    rerank(s, u);
                    rerank(s, (u + 1) % N);
                }
                // Establish a cheap order early. The final search uses the true
                // objective throughout, as does every comparison in offerBest.
                if (mainPass) price = 1.0 + extra * max(0.0, 1.0 - 1.4 * frac);
            }
            if (soft) {
                double u = frac / 0.85;
                if (u >= 1.0)
                    closeWindows();
                else {
                    // Sample every 256 proposals. Increase the common price
                    // if fewer than 18% of the samples meet every window.
                    if (iters && !win.total) ++feasibleSamples;
                    if (iters && (iters & 8191) == 0) {
                        control = clamp(control * exp(.10 * (.18 - feasibleSamples / 32.0)), .10, 3.0);
                        feasibleSamples = 0;
                        if ((iters & 65535) == 0) win.adjust(s);
                    }
                    pressure = scale * .075 * .25 * control * pow(2.0 / .075, u * u);
                }
            }
            // Count actual moves per proposal, including the effect of feasibility.
            // Keep feedback bounded when very few moves are possible.
            if (adapt && iters && (iters & 8191) == 0) {
                double rate = (accepted - last) / 8192.0;
                // Keep exploring later in the main pass on sparse instances.
                double decay = shortlist && mainPass ? 0.03 : 0.01;
                double target = (shortlist ? 1.2 : 1.0) * (mainPass ? 0.019 : 0.003) * pow(decay, frac);
                double step = clamp(0.055 * log(target / (rate + 1e-5)), -0.06, 0.06);
                adj = clamp(adj + step, -1.8, 1.0);
                last = accepted;
            }
            invT = 1.0 / (T0 * pow(Tend / T0, frac) * exp(adj));
        }
        Move m;
        if (!propose(s, rng, m, shortlist)) continue;
        double d = deltaF(s, m, 1, price);
        if (soft) {
            // At most the whole current penalty in the interval can be removed.
            // Use the same draw for this cheap bound and the actual decision.
            int old = win.before(m);
            double coin = rng.uni();
            if (coin >= fastAccept((d + pressure * old) * invT)) continue;
            auto reject = [&](int x) { return coin >= fastAccept((d - pressure * x) * invT); };
            int diff = win.delta(s, m, old, reject);
            if (diff == WindowPenalty::forbidden || reject(diff)) continue;
            if (!(m.type ? precedenceSwap(s, m) : precedenceBlock(s, m))) continue;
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
    if (VERBOSE) fprintf(stderr, "anneal: iters=%ld accepted=%ld T0=%.3g\n", iters, accepted, T0);
}

// Deterministic first-improvement descent over all short block moves and swaps.
static void polish(State& s, double deadline) {
    vector<int> firstSucc(N), lastPred(N);
    bool improved = true;
    while (improved && elapsed() < deadline) {
        improved = false;
        for (int a = 0; a < N && elapsed() < deadline; a++) {
            for (int len = 1; len <= 3; len++) {
                for (int dir = 0; dir < 2; dir++) {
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
                        double df = deltaF(s, m, 1);
                        if (df > 1e-12 && feasibleMove(s, m)) {
                            applyMove(s, m);
                            improved = true;
                        }
                    }
                }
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

// Neighborhood optimizers use a local model. Recheck the actual nonlinear
// score, integral budget, windows and precedence before keeping any gain.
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

// Contract chains, then forward a beam of partial paths through a directed
// matrix of changes to the incoming link at each chain. A state is the set
// of chains placed and the last chain. Dominance uses a linearized objective.
// Check the original score, budget, precedence and windows before committing.
static void diagram(State& s, RNG& rng, int L, int R, int m, int W, double stop) {
    using U64 = uint64_t;
    m = min(m, R - L);
    if (m < 3 || m > 60 || elapsed() >= stop) return;
    const U64 all = (1ULL << m) - 1;
    auto edge = [&](int i, int j) { return sv(s.at(i), s.at(j)) * s.invQG - .002 * rv(s.at(i), s.at(j)); };
    // Break weaker joins preferentially, retaining different chains each pass.
    pair<double, int> keys[505];
    double amp = (.001 + 38 * s.invQG) * (.075 + .40 * rng.uni());
    for (int i = L + 1; i < R; i++) keys[i - L - 1] = {edge(i - 1, i) + amp * rng.uni(), i};
    if (m < R - L) nth_element(keys, keys + m - 1, keys + R - L - 1);
    // Each chain has an admissible interval for its first position.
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
        for (int j = 0; j < i; j++) cross[i][j] = (double(u.o) * a[j].w - double(a[j].o) * u.w) * INV_B;
    }

    // Placing a later chain i before j adds O_i*PIN_j - O_j*PIN_i to cost.
    // Each additional inversion is counted once, as its later chain is placed.
    struct Node {
        U64 mask;
        double score;
        int at, last, prev;
    };

    vector<Node> layer((m + 1) * W), pool;
    pool.reserve(m * W);
    layer[0] = {0, 0, L, m, -1};
    // At most m*W children enter this temporary open-addressed table.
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
                // Placing i now reverses its order with each unplaced earlier j.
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

// Reconnect variable-length fragments between fixed outside endpoints. The
// assignment gives a bound over arbitrary joins, including disconnected covers.
static bool reconnect(State& s, const vector<int>& cut, double stop, int limit) {
    const int m = int(cut.size()) - 1, n = m + 1;
    const int left = cut.front(), right = cut.back();
    const unsigned all = (1u << m) - 1;
    const double tangent = Qsum + s.G;
    if (tangent < 1 || elapsed() >= stop) return false;

    struct Fragment {
        int len, lo, hi;
        ll tokens, price;
        unsigned need;
    };

    vector<Fragment> unit(m);
    vector<int> owner(N, -1);
    for (int i = 0; i < m; ++i) {
        const int a = cut[i], b = cut[i + 1];
        auto& u = unit[i];
        u = {b - a, left, right - (b - a), s.PO[b] - s.PO[a], s.PP[b] - s.PP[a], 0};
        for (int k = a; k < b; ++k) {
            owner[s.p[k]] = i;
            u.lo = max(u.lo, lo[s.p[k]] - (k - a));
            u.hi = min(u.hi, hi[s.p[k]] - (k - a));
        }
    }
    for (int i = 0; i < m; ++i)
        for (int k = cut[i]; k < cut[i + 1]; ++k)
            for (int x : pred[s.p[k]])
                if (owner[x] >= 0 && owner[x] != i) unit[i].need |= 1u << owner[x];
    for (int k = 0; k < m; ++k)
        for (auto& u : unit)
            if (u.need & (1u << k)) u.need |= unit[k].need;
    const ll inf = 1LL << 58;
    vector<ll> excess(m * m, inf);
    ll saving = 0;
    for (int i = 0; i < m; ++i)
        for (int j = i + 1; j < m; ++j) {
            const auto &a = unit[i], &b = unit[j];
            ll ab = a.tokens * b.price, ba = b.tokens * a.price;
            bool reverse = !(b.need & (1u << i)) && b.lo + b.len <= a.hi;
            ll low = reverse ? min(ab, ba) : ab;  // Incumbent order is feasible.
            saving += ab - low;
            excess[i * m + j] = ab - low;
            if (reverse) excess[j * m + i] = ba - low;
        }
    auto link = [&](int i, int j) {
        int a = s.at(i == m ? left - 1 : cut[i + 1] - 1);
        int b = s.at(j == m ? right : cut[j]);
        return sv(a, b) / tangent - .002 * rv(a, b);
    };
    double offset = double(saving) * INV_B;
    for (int i = 0; i < n; ++i) offset -= link(i, (i + 1) % n);
    vector<double> weight(n * n);
    vector<unsigned> allowed(n);
    double maxAbs = 0;
    auto add = [&](int i, int j, ll charge) {
        double w = link(i, j) - .25 * double(charge) * INV_B;
        weight[i * n + j] = w;
        maxAbs = max(maxAbs, abs(w));
        allowed[i] |= 1u << j;
    };
    for (int i = 0; i < m; ++i) {
        if (unit[i].lo == left && !unit[i].need) add(m, i, 0);
        if (unit[i].hi + unit[i].len == right) add(i, m, 0);
        for (int j = 0; j < m; ++j) {
            if (excess[i * m + j] == inf) continue;
            const auto &a = unit[i], &b = unit[j];
            int l = max(a.lo, b.lo - a.len), r = min(a.hi, b.hi - a.len);
            if (l > r) continue;
            // Charge half to the adjacent pair, and a quarter to every
            // other pair touching either endpoint. Sum in integer quarters.
            ll charge = 2 * excess[i * m + j];
            bool possible = true;
            for (int k = 0; k < m; ++k) {
                if (k == i || k == j) continue;
                ll before = unit[k].lo + unit[k].len <= r ? excess[k * m + i] + excess[k * m + j] : inf;
                ll after = unit[k].hi >= l + a.len + b.len ? excess[i * m + k] + excess[j * m + k] : inf;
                ll side = min(before, after);
                if (side >= inf) {
                    possible = false;
                    break;
                }
                charge += side;
            }
            if (possible) add(i, j, charge);
        }
    }

    struct Cover {
        vector<unsigned> rows;
        vector<int> next;
        double upper;

        bool operator<(const Cover& other) const { return upper < other.upper; }
    };

    priority_queue<Cover> queue;
    double best = s.F(), threshold = 0;
    vector<int> bestOrder;
    int solved = 0;
    const double forbidden = -(2 * n + 1) * (1 + maxAbs);
    const double cushion = 1e-9 * (1 + n * maxAbs + abs(offset));
    vector<double> matrix(n * n);
    auto solve = [&](const vector<unsigned>& rows) {
        if (solved >= limit || elapsed() >= stop) return;
        for (int i = 0; i < n; ++i) {
            if (!rows[i]) return;
            for (int j = 0; j < n; ++j)
                matrix[i * n + j] = (rows[i] & (1u << j)) ? weight[i * n + j] : forbidden;
        }
        ++solved;
        auto match = assignment(matrix, n, -1);
        Cover node{rows, vector<int>(n), offset + cushion};
        for (int j = 0; j < n; ++j) {
            int i = match[j + 1] - 1;
            if (!(rows[i] & (1u << j))) return;
            node.next[i] = j;
            node.upper += weight[i * n + j];
        }
        if (node.upper > threshold) queue.push(std::move(node));
    };
    solve(allowed);
    while (!queue.empty() && queue.top().upper > threshold && elapsed() < stop) {
        auto node = queue.top();
        queue.pop();
        vector<int> branch;
        unsigned placed = 0;
        int prev = m, pos = left;
        bool feasible = true;
        for (int j = node.next[m]; j != m; j = node.next[j]) {
            branch.push_back(prev);
            const auto& u = unit[j];
            if (pos < u.lo || pos > u.hi || (u.need & ~placed)) {
                feasible = false;
                break;  // The full prefix is impossible.
            }
            placed |= 1u << j;
            pos += u.len;
            prev = j;
        }
        if (feasible && placed != all) {
            // Exclude one disconnected cycle. Pick the shortest one.
            branch.clear();
            unsigned rest = all ^ placed;
            while (rest) {
                int start = __builtin_ctz(rest);
                vector<int> cycle;
                for (int i = start;; i = node.next[i]) {
                    cycle.push_back(i);
                    rest ^= 1u << i;
                    if (node.next[i] == start) break;
                }
                if (branch.empty() || cycle.size() < branch.size()) branch = std::move(cycle);
            }
        } else if (feasible) {
            branch.push_back(prev);
            auto order = s.p;
            int at = left;
            for (int i = node.next[m]; i != m; i = node.next[i]) {
                copy_n(s.p.begin() + cut[i], unit[i].len, order.begin() + at);
                at += unit[i].len;
            }
            if (fullCost(order) <= B) {
                double score = scoreF(order);
                if (score > best + 1e-12 && validOrder(order)) {
                    best = score;
                    threshold = best - s.F();
                    bestOrder = std::move(order);
                }
            }
        }
        // Children are disjoint: retain earlier joins in this pattern,
        // then forbid the first changed join.
        for (int i : branch) {
            if (solved >= limit || elapsed() >= stop) break;
            unsigned bit = 1u << node.next[i], old = node.rows[i];
            if (old == bit) continue;
            node.rows[i] = old ^ bit;
            solve(node.rows);
            node.rows[i] = bit;
        }
    }
    if (bestOrder.empty()) return false;
    considerRoute(s, bestOrder);
    return true;
}

// Open both ends of a promising new join. Include neighboring boundaries
// on some passes so that a high-value agent can leave its original fragment.
static void targetedPass(State& s, RNG& rng, const vector<int>& alt, bool tight, double stop) {
    const int m = 10 + rng.range(tight ? 5 : 11);
    int span = min(N, m * (2 + rng.range(tight ? 3 : 6)));
    const bool wide = !tight && rng.range(4) == 0;
    int left = wide ? 0 : rng.range(N - span + 1);
    int right = wide ? N : left + span;
    auto link = [&](int a, int b) { return s.invQG * sv(a, b) - .002 * rv(a, b); };
    double best = 0;
    int first = -1, second = -1;
    for (int t = 0; t < 112; ++t) {
        int i = left + 1 + rng.range(right - left - 1);
        int a = s.p[i - 1], b = -1;
        if (!alt.empty() && t % 7 == 0) b = alt[a];
        if (b < 0 && recent.count && t % 5 == 0) b = recent.next[a][rng.range(recent.count)];
        if (b < 0 && PREFN[a] && (t % 3 != 0 || wide))
            b = PREF[size_t(a) * 24 + rng.range(min(14, PREFN[a]))];
        int j = b < 0 ? left + 1 + rng.range(right - left - 1) : s.pos[b];
        if (j <= left || j >= right || i == j || j == i - 1) continue;
        b = s.p[j];
        if (isAnc(a, b) || max(lo[a], lo[b] - 1) > min(hi[a], hi[b] - 1)) continue;
        double old = .5 * (link(a, s.p[i]) + link(s.p[j - 1], b));
        double gain = (link(a, b) - old) * (.7 + .6 * rng.uni());
        if (gain > best) {
            best = gain;
            first = i;
            second = j;
        }
    }
    if (first < 0) return;
    vector<int> cut{left, first, second};
    for (int k : {first - 1, second + 1})
        if (left < k && k < right && k != first && k != second && rng.range(2)) cut.push_back(k);
    vector<pair<double, int>> keys;
    for (int k = left + 1; k < right; ++k) {
        if (find(cut.begin(), cut.end(), k) != cut.end()) continue;
        int a = s.p[k - 1], b = s.p[k];
        double noise = 30 * s.invQG * rng.uni();
        if (wide && (abs(first - k) <= 8 || abs(second - k) <= 8)) noise -= 24 * s.invQG;
        keys.push_back({link(a, b) + noise, k});
    }
    const int take = min(int(keys.size()), m - int(cut.size()));
    if (take < int(keys.size())) nth_element(keys.begin(), keys.begin() + take, keys.end());
    for (int i = 0; i < take; ++i) cut.push_back(keys[i].second);
    sort(cut.begin(), cut.end());
    cut.push_back(right);
    reconnect(s, cut, stop, 120);
}

// Enhanced Dynasearch: batch disjoint directed 3-opt exchanges AND pairwise swaps
// via 1D DP with one unchanged separating agent so arc and token-cost deltas are
// exactly additive, with adaptive Lagrangian pricing and multi-move budget recovery.
struct ExchScratch {
    vector<int> mark, firstSucc, lastPred, loSlack;
    int tag = 0;
    vector<double> curArc, dp;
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
    double* dp = sc.dp.data();
    for (int a = 0; a < N - 1; ++a) {
        if ((a & 7) == 0 && elapsed() > deadline) return false;
        if (a > 0 && dp[a - 1] > dp[a]) {
            dp[a] = dp[a - 1];
            prev[a] = Step();
        }
        int pa = a ? s.p[a - 1] : dummy, x = s.p[a];
        const double ePaX = edge[(size_t)pa * stride + x];
        // Enhanced Dynasearch: pairwise interchange swap(a, c) in O(1) per pair.
        if (a + 2 < N) {
            int na = s.p[a + 1], cMax = min({N - 1, hi[x], sc.firstSucc[a] - 1});
            double sbase = dp[a] - ePaX - curArc[a];
            for (int c = a + 2; c <= cMax; ++c) {
                int y = s.p[c];
                if (lo[y] > a || sc.lastPred[c] >= a) continue;
                ll om = PO[c] - PO[a + 1], pm = PP[c] - PP[a + 1];
                ll dc = (O[y] - O[x]) * pm + O[y] * PIN[x] + om * PIN[x] - O[x] * PIN[y] - om * PIN[y];
                int pc = s.p[c - 1], nc = jobs[c + 1];
                double value = sbase + edge[(size_t)pa * stride + y] + edge[(size_t)y * stride + na] +
                               edge[(size_t)pc * stride + x] + edge[(size_t)x * stride + nc] - curArc[c - 1] -
                               curArc[c] - (double)dc * costWeight;
                if (value > dp[c + 2] + 1e-13) {
                    dp[c + 2] = value;
                    prev[c + 2] = {a, -1, 1};
                }
            }
        }
        int shift = N;
        // lim = first position at or beyond b holding a successor of a job in [a, b); marks are
        // tagged per row, so this replaces an (N+1)^2 table rebuilt on every pass.
        const int tag = ++sc.tag;
        int lim = N;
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
            int end = min({N, lim, b + shift});
            int lenA = b - a;
            double base = dp[a] + edge[(size_t)pa * stride + y] - ePaX - curArc[b - 1];
            ll ob = PO[b], pb = PP[b], oa = ob - PO[a], wa = pb - PP[a];
            const double* eLast = &edge[(size_t)last * stride];
            for (int c = b; c < end; ++c) {
                if (loSl[c] < lenA) break;
                int z = s.p[c], next = jobs[c + 1];
                ll dc = (PO[c + 1] - ob) * wa - oa * (PP[c + 1] - pb);
                double value =
                    base + edge[(size_t)z * stride + x] + eLast[next] - curArc[c] - (double)dc * costWeight;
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
                } else if (picks[i].m.dC > 0 && picks[i].val > 0) {
                    posIdx.push_back(i);
                }
            }
            sort(posIdx.begin(), posIdx.end(), [&](int i, int j) {
                return picks[i].val / (double)picks[i].m.dC > picks[j].val / (double)picks[j].m.dC;
            });
            for (int i : posIdx) {
                if (curCost + picks[i].m.dC <= B) {
                    chosen.push_back(i);
                    curCost += picks[i].m.dC;
                }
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
    vector<double> base((size_t)n * n), edge;
    vector<double> out(N, -1e50), in(N, -1e50);
    double slope = 1.0 / max(1.0, Qsum + s.G);
    auto buildBase = [&]() {
        fill(out.begin(), out.end(), -1e50);
        fill(in.begin(), in.end(), -1e50);
        slope = 1.0 / max(1.0, Qsum + s.G);
        for (int u = 0; u < N; ++u)
            for (int v = 0; v < N; ++v) {
                double w = slope * sv(u, v) - 0.002 * rv(u, v);
                base[(size_t)u * n + v] = w;
                if (u != v && max(lo[u] + 1, lo[v]) <= min(hi[u] + 1, hi[v])) {
                    out[u] = max(out[u], w);
                    in[v] = max(in[v], w);
                }
            }
    };
    buildBase();
    edge = base;
    double lambda = 0.22 * (100 * slope + 0.002);
    double mu = 0.0;
    ExchScratch sc;
    int rounds = 0, overs = 0;
    for (int round = 0; elapsed() < deadline; ++round) {
        ++rounds;
        bool over = false;
        bool moved = exchangePass(s, edge, 1.0 + mu, deadline, over, sc);
        if (over) {
            ++overs;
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
    if (VERBOSE) fprintf(stderr, "exchange: rounds=%d overs=%d mu=%.3g\n", rounds, overs, mu);
}

// Interleave two chains from a feasible route. At (i,j) the scheduled set,
// position and accumulated token length are known. Only the last chain matters
// for the incoming arc. Every predecessor in the other chain supplies a lower
// bound on its consumed prefix. Nodes outside [left,right) stay fixed.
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
    for (int d = 0; d < 2; ++d) {
        for (int v : chain[d].jobs) {
            int need = 0;
            for (int u : pred[v])
                if (color[u] == 1 - d) need = max(need, rank[u]);
            chain[d].required.push_back(need);
        }
    }
    const int n0 = chain[0].jobs.size(), n1 = chain[1].jobs.size();
    const int stride = 2 * (n1 + 1);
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
            int prev0 = i ? chain[0].jobs[i - 1] : before;
            int prev1 = j ? chain[1].jobs[j - 1] : before;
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

// Reassign separated, equal-length fragments to their positions. Disjoint
// boundaries make gain and risk exactly additive. Linearize the quadratic
// token cost around the current order, then check the true budget and score.
static void assignFragments(State& s, RNG& rng, int len, double costWeight) {
    const int limit = min(48, N / (len + 1));
    if (limit < 3) return;
    vector<int> group(N, -1), starts;
    int offset = rng.range(N);
    int extent = rng.range(3) ? N : min(N, max(30, N / 3));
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
    const int n = starts.size();
    if (n < 3) return;
    const double gainWeight = 1.0 / max(1.0, Qsum + s.G), inf = 1e50;
    auto arc = [&](int a, int b) { return sv(a, b) * gainWeight - 0.002 * rv(a, b); };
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
    vector<int> p = s.p;
    bool changed = false;
    for (int j = 0; j < n; ++j)
        if (match[j + 1] - 1 != j) {
            int a = starts[match[j + 1] - 1];
            copy_n(s.p.begin() + a, len, p.begin() + starts[j]);
            changed = true;
        }
    if (changed) considerRoute(s, p);
}

// Search a bounded-width neighborhood of the whole route. Units are either
// agents or consecutive fragments. Preserve the internal order of each unit.
// A mask records units selected ahead of the first missing unit. The number of
// selected units fixes that first missing index: front = layer - popcount(mask).
// DP maximizes a linearization. Commit the answer only after full rescoring.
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
    const int masks = 1 << (width - 1), span = 2 * width;
    const int cells = masks * span;
    const double impossible = -1e100;
    vector<int> needed(n * width, 0);
    for (int front = 0; front < n; ++front) {
        for (int t = 0; t < width && front + t < n; ++t) {
            const Unit& u = units[front + t];
            for (int h = u.begin; h < u.end; ++h)
                for (int p : pred[s.p[h]]) {
                    int idx = owner[p];
                    if (idx >= front && idx != front + t) needed[front * width + t] |= 1 << (idx - front);
                }
        }
    }
    const double slope = 1.0 / max(1.0, Qsum + s.G);
    // Only pairs at distance <= 2*width can be joined in this neighborhood.
    vector<double> link(n * (4 * width + 1));
    for (int a = 0; a < n; ++a)
        for (int b = max(0, a - 2 * width); b < min(n, a + 2 * width + 1); ++b) {
            int x = s.p[units[a].end - 1], y = s.p[units[b].begin];
            link[a * (4 * width + 1) + 2 * width + b - a] = slope * sv(x, y) - 0.002 * rv(x, y);
        }
    vector<double> dp(cells, impossible), next(cells);
    // The preceding mask and last offset fit in 16 bits for width <= 9.
    vector<unsigned short> back((n + 1) * cells);
    vector<int> count(masks), advance(1 << width);
    for (int m = 1; m < masks; ++m) count[m] = count[m >> 1] + (m & 1);
    for (int m = 1; m < (1 << width); ++m) advance[m] = (m & 1) ? 1 + advance[m >> 1] : 0;
    dp[width - 1] = 0;  // dummy predecessor at index -1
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
                int combined = selected | (1 << t);
                int shift = advance[combined];
                int dest = (combined >> (shift + 1)) * span + width + t - shift;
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

// Exact k-agent global reinsertion DP: extracts K agents R[0..K-1] and finds the globally
// optimal reinsertion across all N positions under exact precedence, windows, and context.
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

// Exact Aligned Common-Interval DP Crossover between two feasible routes p1, p2.
static void commonIntervalCrossover(State& incumbent, const vector<int>& p1, const vector<int>& p2,
                                    double lagMu) {
    if ((int)p1.size() != N || (int)p2.size() != N || p1 == p2) return;
    const double slope = 1.0 / max(1.0, Qsum + incumbent.G);
    auto arc = [&](int u, int v) { return (u < 0 || v < 0) ? 0.0 : (slope * sv(u, v) - 0.002 * rv(u, v)); };
    auto runDir = [&](const vector<int>& A, const vector<int>& Bv, double costWeight) {
        vector<int> posB(N);
        for (int k = 0; k < N; ++k) posB[Bv[k]] = k;
        const double cwB = costWeight * INV_B;
        vector<int> cuts{0};
        for (int k = 0, mx = -1; k < N; ++k) {
            mx = max(mx, posB[A[k]]);
            if (mx == k) cuts.push_back(k + 1);
        }
        int m = (int)cuts.size() - 1;
        if (m >= 2) {
            vector<array<double, 2>> dp(m);
            vector<array<int, 2>> pr(m);
            for (int r = 0; r < m; ++r) {
                int L = cuts[r], R = cuts[r + 1];
                double segVal[2] = {0, 0};
                for (int d = 0; d < 2; ++d) {
                    const auto& S = d ? Bv : A;
                    ll ctx = 0, ic = 0;
                    double ge = 0;
                    for (int k = L; k < R; ++k) {
                        ic += PIN[S[k]] * ctx;
                        ctx += O[S[k]];
                        if (k > L) ge += arc(S[k - 1], S[k]);
                    }
                    segVal[d] = ge - cwB * (double)ic;
                }
                if (r == 0) {
                    dp[0] = {segVal[0], segVal[1]};
                    pr[0] = {0, 0};
                } else {
                    for (int d = 0; d < 2; ++d) {
                        int head = d ? Bv[L] : A[L];
                        double v0 = dp[r - 1][0] + arc(A[L - 1], head),
                               v1 = dp[r - 1][1] + arc(Bv[L - 1], head);
                        if (v1 > v0)
                            dp[r][d] = v1 + segVal[d], pr[r][d] = 1;
                        else
                            dp[r][d] = v0 + segVal[d], pr[r][d] = 0;
                    }
                }
            }
            int d = dp[m - 1][1] > dp[m - 1][0] ? 1 : 0;
            vector<int> child(N);
            for (int r = m - 1; r >= 0; --r) {
                const auto& S = d ? Bv : A;
                copy(S.begin() + cuts[r], S.begin() + cuts[r + 1], child.begin() + cuts[r]);
                d = pr[r][d];
            }
            considerRoute(incumbent, child);
        }
        vector<double> dp(N + 2, 0.0);
        vector<int> prevL(N + 2, -1);
        for (int L = 0; L < N; ++L) {
            if (L > 0 && dp[L - 1] > dp[L]) dp[L] = dp[L - 1], prevL[L] = -1;
            int mn = N, mx2 = -1, beforeA = L ? A[L - 1] : -1;
            bool same = true;
            ll ctx1 = 0, ctx2 = 0, ic1 = 0, ic2 = 0;
            double ge1 = 0, ge2 = 0;
            for (int R = L + 1; R <= N; ++R) {
                int v1 = A[R - 1], v2 = Bv[R - 1], pb = posB[v1];
                mn = min(mn, pb);
                mx2 = max(mx2, pb);
                if (v1 != v2) same = false;
                ic1 += PIN[v1] * ctx1, ctx1 += O[v1];
                ic2 += PIN[v2] * ctx2, ctx2 += O[v2];
                if (R > L + 1) ge1 += arc(A[R - 2], v1), ge2 += arc(Bv[R - 2], v2);
                if (mn == L && mx2 == R - 1 && !same && (R - L < N)) {
                    int afterA = R < N ? A[R] : -1;
                    double dge = (ge2 + arc(beforeA, Bv[L]) + arc(Bv[R - 1], afterA)) -
                                 (ge1 + arc(beforeA, A[L]) + arc(A[R - 1], afterA));
                    double val = dp[L] + dge - cwB * (double)(ic2 - ic1);
                    if (val > dp[R + 1] + 1e-12) dp[R + 1] = val, prevL[R + 1] = L;
                }
            }
        }
        int t = (int)(max_element(dp.begin(), dp.end()) - dp.begin());
        if (dp[t] > 1e-12) {
            vector<int> child = A;
            while (t > 0) {
                if (prevL[t] < 0) {
                    --t;
                    continue;
                }
                copy(Bv.begin() + prevL[t], Bv.begin() + t - 1, child.begin() + prevL[t]);
                t = prevL[t];
            }
            considerRoute(incumbent, child);
        }
    };
    double prices[2] = {1.0, 1.0 + max(0.5, lagMu)};
    for (double pr : prices) runDir(p1, p2, pr), runDir(p2, p1, pr);
}

// The cheapest route to a subset depends only on that subset, since it fixes
// the context length. A single parent per subset suffices for budget repair.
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

// Exhaustive for small N. Prefix cost is monotone. The external time guard
// retains the best complete feasible route if the search is interrupted.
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

// ---- main
int main() {
    T_START = chrono::steady_clock::now();
    CPU_START = clock();
    CPU_BUDGET = getenv("ROUTE_TL") == nullptr;
    const double TL = atof(envs("ROUTE_TL", "4.55"));
    VERBOSE = atoi(envs("ROUTE_VERBOSE", "0")) != 0;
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
    // ---- seeds
    double maxRowS = 0;
    for (int a = 0; a < N; a++) {
        double m = 0;
        for (int b = 0; b < N; b++) m = max(m, sv(a, b));
        maxRowS += m;
    }
    QG_EST = max(1.0, Qsum + 0.7 * maxRowS);
    makeCandidates();
    vector<pair<string, vector<int>>> seeds;
    vector<int> edf = scheduleBy([](int, int v) { return smithRatio(v); });
    if (edf.empty() || !validOrder(edf)) {
        vector<char> none(N, 0);
        edf.clear();
        edfFrom(none, 0, &edf);
    }
    seeds.push_back({"edf", edf});
    if (N > 1) seeds.push_back({"sidney", repairToward(sidneyOrder(min(TL * 0.15, elapsed() + 0.6)))});
    if (N > 1)
        seeds.push_back({"nn", scheduleBy([](int last, int v) {
                             return last < 0 ? 1e-9 * smithRatio(v) : wEdge(last, v);
                         })});
    double coverBound = 0;
    if (N > 1 && N <= 600) seeds.push_back({"cc", repairToward(cycleCoverPath(coverBound))});
    if (N > 10) jointSeeds(seeds, rng, TL * 0.14);
    State cur;
    bool have = false;
    string chosen;
    double bestSeedF = -numeric_limits<double>::infinity();
    ll bestSeedCost = numeric_limits<ll>::max();
    for (auto& [name, p] : seeds) {
        if (!validOrder(p)) {
            if (VERBOSE) fprintf(stderr, "seed %s invalid\n", name.c_str());
            continue;
        }
        ll c = fullCost(p);
        double f = scoreF(p);
        if (VERBOSE) fprintf(stderr, "seed %-7s F=%.6f cost/B=%.4f\n", name.c_str(), f, (double)c / B);
        bool better = !have || (c <= B && (bestSeedCost > B || f > bestSeedF)) ||
                      (c > B && bestSeedCost > B && c < bestSeedCost);
        if (better) {
            cur.init(p);
            have = true;
            chosen = name;
            bestSeedF = f;
            bestSeedCost = c;
        }
    }
    if (!have) {
        if (!validOrder(edf)) return 1;
        cur.init(edf);
        chosen = "edf";
    }
    if (VERBOSE)
        fprintf(stderr, "chosen seed %s; cycle-cover bound (x1/QG) %.3f\n", chosen.c_str(), coverBound);
    offerBest(cur);
    bool exact = N <= 10 && smallSearch(cur, TL * 0.8);
    if (N >= 2 && !exact) {
        vector<int> alternate;
        exactBudget(cur);
        if (cur.cost > B) {
            frontierSearch(cur, rng, 7, 1, 1e10, TL * 0.2);
            for (int pass = 0; pass < 8 && cur.cost > B && elapsed() < TL * 0.18; ++pass)
                mergeChains(cur, rng, 0, N, 1e6);
            for (int restart = 0; cur.cost > B && elapsed() < TL * 0.97; ++restart) {
                State attempt = cur;
                if (restart % 3 == 1) {
                    const auto& p = seeds[rng.range(seeds.size())].second;
                    if (validOrder(p)) attempt.init(p);
                }
                budgetPhase(attempt, rng, min(TL * 0.97, elapsed() + TL * 0.065));
                if (attempt.cost < cur.cost) cur = std::move(attempt);
                if (cur.cost > B) frontierSearch(cur, rng, 7, 1 + rng.range(5), 1e10, TL * 0.97);
            }
        }
        offerBest(cur);
        {
            double lagMu = 0.0;
            anneal(cur, rng, TL * 0.865, 0.7);
            cur = BEST.p.empty() ? cur : BEST;
            exchangeSearch(cur, rng, TL * 0.90, lagMu);
            vector<int> elite1 = BEST.p.empty() ? cur.p : BEST.p;
            State b2 = BEST.p.empty() ? cur : BEST;
            // Give the second pass the incumbent intact for a short reheat.
            anneal(b2, rng, TL * 0.922, 0.28);
            commonIntervalCrossover(cur, elite1, b2.p, lagMu);
            alternate.assign(N, -1);
            for (int k = 1; k < N; ++k) alternate[b2.p[k - 1]] = b2.p[k];
            cur = BEST.p.empty() ? cur : BEST;
            exchangeSearch(cur, rng, TL * 0.945, lagMu);
            cur = BEST.p.empty() ? cur : BEST;
            for (int it = 0; elapsed() < TL * 0.985; ++it) {
                double cw = (lagMu > 0.0 && (it & 1)) ? (1.0 + lagMu) : 1.0;
                int op = it & 3;
                if (op == 0)
                    frontierSearch(cur, rng, 7, 1 + rng.range(5), cw, TL * 0.985);
                else if (op == 1)
                    mergeChains(cur, rng, 0, N, cw);
                else if (op == 2)
                    assignFragments(cur, rng, 1 + rng.range(4), cw);
                else
                    reinsertK(cur, rng, (it & 4) ? 5 : 4, cw, TL * 0.985);
            }
        }
        State s = BEST.p.empty() ? cur : BEST;
        polish(s, TL);
        // Keep the incumbent found by v13. The last pass stops at a local
        // optimum or the deadline, so an early finish leaves time to reorder
        // whole chains. Narrow windows and dense arcs call for shorter chains.
        if (N >= 30 && !BEST.p.empty() && elapsed() < TL * .997) {
            if (VERBOSE) {
                fprintf(stderr, "prior");
                for (int x : BEST.p) fprintf(stderr, " %d", x + 1);
                fprintf(stderr, "\n");
            }
            s = BEST;
            ll slack = 0;
            for (int i = 0; i < N; ++i) slack += hi[i] - lo[i];
            bool tight = M >= N || slack * 2 < ll(N) * N;
            RNG joins(rng.s ^ 0x728d03c71832f4d5ULL);
            int attempts = 0;
            const double prior = s.F();
            for (int pass = 0; elapsed() < TL * .997; ++pass) {
                if (pass % 3 != 0) {
                    ++attempts;
                    targetedPass(s, joins, alternate, tight, TL * .997);
                    continue;
                }
                int m = tight ? 7 + rng.range(7) : 10 + rng.range(9);
                int n = min(N, m * (1 + rng.range(tight ? 3 : 6)));
                int l = rng.range(N - n + 1);
                diagram(s, rng, l, l + n, m, 40, TL * .997);
            }
            if (VERBOSE) fprintf(stderr, "rejoin attempts=%d F_gain=%.9g\n", attempts, s.F() - prior);
        }
    }
    const vector<int>& out = BEST.p.empty() ? cur.p : BEST.p;
    string buf;
    for (int k = 0; k < N; k++) {
        buf += to_string(out[k] + 1);
        buf += k + 1 < N ? ' ' : '\n';
    }
    fputs(buf.c_str(), stdout);
    if (VERBOSE)
        fprintf(stderr, "final F=%.6f cost/B=%.5f points~%.6f time=%.2f\n", BEST_F,
                BEST.p.empty() ? -1.0 : (double)BEST.cost / B, 100.0 * exp(BEST_F) * (U > 0 ? 1.0 / U : 1.0),
                elapsed());
    return 0;
}
