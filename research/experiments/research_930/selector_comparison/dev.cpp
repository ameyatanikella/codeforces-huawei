// Multi-Agent Collaboration Routing: constrained ordering solver.
//
// Maximises log Points = log(Q+G) - Cost/B - 0.002 E  over permutations that
// respect precedence edges, position windows and the budget Cost <= B.
//
// Search components:
//   * window propagation through the precedence DAG (deadline modification)
//   * interval-capacity list scheduling, with EDF fallback
//   * seeds: Smith-ratio list, Sidney decomposition (max-ratio closures via min cut),
//            greedy nearest neighbour on edge weights, and an assignment-relaxation
//            cycle cover joined by globally best patching ("joint cycle opening")
//   * annealing with O(1) deltas: block exchanges (Or-opt) and long-range swaps
//   * exact small-instance enumeration and subset-DP budget repair
//   * candidate-directed moves, fragment assignment, two-chain interleaving,
//     and bounded-width dynamic programming on contiguous fragments
//   * dynamic programming over compatible directed three-edge exchanges
//   * optional replica-exchange (parallel tempering) instead of a single cooling run
//
// v3.1 (speed on the Windows judge; search logic unchanged from v3):
//   1. acceptance tests use fastAccept(): reject outright below -20, else Schraudolph's exp
//   2. a move's change in log(Q+G) uses ln(1+x) ~ x - x^2/2 + x^3/3 - x^4/4 for |x| < 0.05;
//      every absolute score (incumbent, seeds) still uses the exact log
//   3. RNG::range uses Lemire's multiply-shift instead of a 64-bit modulo
//   4. 1/B and 1/T are precomputed; no divisions in the move loop
//   5. S and R are stored exactly in thousandths, packed as S (17 bits) | R << 17 in one uint32
//
// Environment (all optional; defaults are the submission settings):
//   ROUTE_TL     wall-clock seconds override (default 4.55 CPU seconds, 4.80 wall cap)
//   ROUTE_SEED   all | edf | sidney | nn | cc (all also uses joint gain/cost seeds)
//   ROUTE_MODE   anneal | temper | none             (default anneal)
//   ROUTE_BLOCK  1 = block moves + swaps, 0 = single-element moves only (default 1)
//   ROUTE_RNG    random seed (default fixed)
//   ROUTE_VERBOSE 1 = diagnostics on stderr
#include <algorithm>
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

// ---------------------------------------------------------------- utilities
static chrono::steady_clock::time_point T_START;
static clock_t CPU_START;
static bool CPU_BUDGET = false;
static double elapsed() {
    double wall = chrono::duration<double>(chrono::steady_clock::now() - T_START).count();
    if (!CPU_BUDGET)
        return wall;
    double cpu = double(clock() - CPU_START) / CLOCKS_PER_SEC;
    // Use available judge CPU time, with a wall-clock stop below five seconds.
    return max(cpu, wall * (4.55 / 4.80));
}

struct RNG {
    uint64_t s;
    explicit RNG(uint64_t x) : s(x ? x : 88172645463325252ULL) {}
    uint64_t next() {
        s ^= s << 13;
        s ^= s >> 7;
        s ^= s << 17;
        return s;
    }
    double uni() {
        return (next() >> 11) * (1.0 / 9007199254740992.0);
    }
    int range(int n) {
        return (int)(((next() >> 32) * (uint64_t)(uint32_t)n) >> 32);
    }
};

static const char *envs(const char *k, const char *d) {
    const char *v = getenv(k);
    return v ? v : d;
}
static bool VERBOSE = false;

// ---------------------------------------------------------------- input
static vector<char> IN;
static size_t IP = 0;
static void readAll() {
    IN.resize(1 << 22);
    size_t len = 0;
    for (;;) {
        if (len == IN.size())
            IN.resize(IN.size() * 2);
        size_t r = fread(IN.data() + len, 1, IN.size() - len, stdin);
        if (r == 0)
            break;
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
    while (IN[IP] >= '0' && IN[IP] <= '9')
        v = v * 10 + (IN[IP++] - '0');
    return v;
}
// Reals have 1-3 digits, then optionally '.' and 1-3 digits (statement); returns thousandths exactly.
static uint32_t readMilli() {
    skipWs();
    uint32_t v = 0;
    while (IN[IP] >= '0' && IN[IP] <= '9')
        v = v * 10 + (uint32_t)(IN[IP++] - '0');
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
    while (IN[IP] >= '0' && IN[IP] <= '9')
        v = v * 10 + (IN[IP++] - '0');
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

// ---------------------------------------------------------------- instance
static int N;
static ll L0, B;
static vector<double> Qv;
static vector<ll> O, PIN, POUT;
static vector<uint32_t> SR; // flattened N*N: gain in thousandths (bits 0-16) | risk in thousandths << 17
static vector<vector<int>> succ, pred;
static vector<int> lo, hi; // 0-indexed position windows (propagated)
static double Qsum, U;

static inline double sv(int a, int b) {
    return (a < 0 || b < 0) ? 0.0 : (double)(SR[(size_t)a * N + b] & 0x1FFFFu) * 0.001;
}
static inline double rv(int a, int b) {
    return (a < 0 || b < 0) ? 0.0 : (double)(SR[(size_t)a * N + b] >> 17) * 0.001;
}
static inline double logq(double G) {
    return U == 0 ? 0.0 : log(max(Qsum + G, 1e-12));
}
static double INV_B = 1.0;
// logq(G + dG) - logq(G); series for small relative changes, exact otherwise
static inline double dlogq(double G, double dG) {
    if (U == 0)
        return 0.0;
    double base = Qsum + G;
    if (base < 1.0 || base + dG < 1.0)
        return logq(G + dG) - logq(G);
    double x = dG / base;
    if (x >= 0.05 || x <= -0.05)
        return logq(G + dG) - logq(G);
    return x * (1.0 - x * (0.5 - x * (1.0 / 3.0 - x * 0.25)));
}
// min(1, e^z) for Metropolis tests; NaN and z < -20 give 0 (true value below 2.1e-9)
static inline double fastAccept(double z) {
    if (!(z > -20.0))
        return 0.0;
    if (z >= 0.0)
        return 1.0;
    int32_t bits = (int32_t)(12102203.0f * (float)z + 1064986823.0f);
    float r;
    memcpy(&r, &bits, sizeof r);
    return (double)r;
}

static ll fullCost(const vector<int> &p) {
    ll ctx = L0, c = 0;
    for (int a : p) {
        c += PIN[a] * ctx + POUT[a] * O[a];
        ctx += O[a];
    }
    return c;
}
static void fullGE(const vector<int> &p, double &G, double &E) {
    G = E = 0;
    for (int k = 0; k + 1 < N; k++) {
        G += sv(p[k], p[k + 1]);
        E += rv(p[k], p[k + 1]);
    }
}
static double scoreF(const vector<int> &p) {
    double G, E;
    fullGE(p, G, E);
    return logq(G) - (double)fullCost(p) / (double)B - 0.002 * E;
}
static bool validOrder(const vector<int> &p) {
    if ((int)p.size() != N)
        return false;
    vector<int> pos(N, -1);
    for (int k = 0; k < N; k++) {
        if (p[k] < 0 || p[k] >= N || pos[p[k]] != -1)
            return false;
        pos[p[k]] = k;
    }
    for (int u = 0; u < N; u++) {
        if (pos[u] < lo[u] || pos[u] > hi[u])
            return false;
        for (int v : succ[u])
            if (pos[u] >= pos[v])
                return false;
    }
    return true;
}

// ---------------------------------------------------------------- window propagation
// lo[v] >= lo[u]+1 and hi[u] <= hi[v]-1 along edges, plus counting bounds:
// the descendants of u with deadline <= t must fit in (pos(u), t].
static vector<int> topo;
static void propagateWindows() {
    vector<int> indeg(N, 0);
    for (int u = 0; u < N; u++)
        for (int v : succ[u])
            indeg[v]++;
    topo.clear();
    vector<int> st;
    for (int u = 0; u < N; u++)
        if (!indeg[u])
            st.push_back(u);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        topo.push_back(u);
        for (int v : succ[u])
            if (--indeg[v] == 0)
                st.push_back(v);
    }
    // descendant / ancestor bitsets
    int W = (N + 63) / 64;
    vector<uint64_t> desc((size_t)N * W, 0), anc((size_t)N * W, 0);
    for (int i = N - 1; i >= 0; i--) {
        int u = topo[i];
        for (int v : succ[u]) {
            desc[(size_t)u * W + v / 64] |= 1ULL << (v % 64);
            for (int w = 0; w < W; w++)
                desc[(size_t)u * W + w] |= desc[(size_t)v * W + w];
        }
    }
    for (int i = 0; i < N; i++) {
        int v = topo[i];
        for (int u : pred[v]) {
            anc[(size_t)v * W + u / 64] |= 1ULL << (u % 64);
            for (int w = 0; w < W; w++)
                anc[(size_t)v * W + w] |= anc[(size_t)u * W + w];
        }
    }
    auto members = [&](const vector<uint64_t> &bs, int u) {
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
        for (int i = N - 1; i >= 0; i--) { // deadlines, reverse topological
            int u = topo[i];
            vector<int> d = members(desc, u);
            if (d.empty())
                continue;
            vector<int> hs;
            for (int v : d)
                hs.push_back(hi[v]);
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
        for (int i = 0; i < N; i++) { // release times, topological
            int v = topo[i];
            vector<int> a = members(anc, v);
            if (a.empty())
                continue;
            vector<int> ls;
            for (int u : a)
                ls.push_back(lo[u]);
            sort(ls.rbegin(), ls.rend());
            int best = lo[v];
            for (size_t k = 0; k < ls.size(); k++)
                best = max(best, ls[k] + (int)(k + 1));
            if (best > lo[v]) {
                lo[v] = best;
                changed = true;
            }
        }
        if (!changed)
            break;
    }
}

// ---------------------------------------------------------------- EDF feasibility and repair
// Places jobs from position `start` onward by earliest deadline. `placed` marks jobs already
// in positions [0,start). Returns true if every remaining job meets its window.
static bool edfFrom(const vector<char> &placed, int start, vector<int> *out = nullptr) {
    vector<int> indeg(N, 0);
    for (int u = 0; u < N; u++)
        if (!placed[u])
            for (int v : succ[u])
                indeg[v]++;
    vector<vector<int>> bucket(N + 1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> ready;
    auto release = [&](int v, int k) {
        if (lo[v] <= k)
            ready.push({hi[v], v});
        else
            bucket[lo[v]].push_back(v);
    };
    for (int u = 0; u < N; u++)
        if (!placed[u] && indeg[u] == 0)
            release(u, start);
    for (int k = start; k < N; k++) {
        for (int v : bucket[k])
            ready.push({hi[v], v});
        bucket[k].clear();
        if (ready.empty())
            return false;
        auto [h, v] = ready.top();
        ready.pop();
        if (h < k)
            return false;
        if (out)
            out->push_back(v);
        for (int w : succ[v])
            if (--indeg[w] == 0)
                release(w, k + 1);
    }
    return true;
}

// A slot k can take any currently available job whose deadline is no later
// than the first t with exactly t-k+1 unscheduled jobs due by t. This is the
// only interval-Hall condition tightened by consuming slot k. The propagated
// releases/deadlines increase along precedence arcs, so inverted comparable
// jobs in an interval matching can be exchanged to restore topological order.
template <class Priority, class OnPick> static vector<int> listSchedule(Priority priority, OnPick onPick) {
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
            if (count >= cut - k + 1)
                break;
        }
        int best = -1, last = k ? order.back() : -1;
        double value = -numeric_limits<double>::infinity();
        for (int v = 0; v < N; ++v) {
            if (placed[v] || incoming[v] || lo[v] > k || hi[v] > cut || hi[v] < k)
                continue;
            double x = priority(last, v);
            if (x > value) {
                best = v;
                value = x;
            }
        }
        if (best < 0)
            return {};
        order.push_back(best);
        placed[best] = 1;
        --due[hi[best]];
        for (int v : succ[best])
            --incoming[v];
        onPick(best);
    }
    return order;
}
static vector<int> scheduleBy(const function<double(int, int)> &priority) {
    return listSchedule(priority, [](int) {});
}
static vector<int> repairToward(const vector<int> &desired) {
    vector<int> rank(N);
    for (int k = 0; k < N; k++)
        rank[desired[k]] = k;
    return scheduleBy([&](int, int v) { return -(double)rank[v]; });
}

// ---------------------------------------------------------------- edge weights for seeds
static double QG_EST = 1.0;
static inline double wEdge(int a, int b) {
    return sv(a, b) - 0.002 * QG_EST * rv(a, b);
}
static double smithRatio(int v) {
    return O[v] == 0 ? 1e18 : (double)PIN[v] / (double)O[v];
}

// ---------------------------------------------------------------- Sidney decomposition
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
            for (auto &e : g[q[i]])
                if (e.cap > 1e-12 && lvl[e.to] < 0) {
                    lvl[e.to] = lvl[q[i]] + 1;
                    q.push_back(e.to);
                }
        return lvl[t] >= 0;
    }
    double dfs(int v, int t, double f) {
        if (v == t)
            return f;
        for (int &i = it[v]; i < (int)g[v].size(); i++) {
            E &e = g[v][i];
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
            while (double d = dfs(s, t, 1e300))
                f += d;
        }
        return f;
    }
    vector<char> sourceSide(int s) {
        vector<char> seen(g.size(), 0);
        vector<int> q{s};
        seen[s] = 1;
        for (size_t i = 0; i < q.size(); i++)
            for (auto &e : g[q[i]])
                if (e.cap > 1e-12 && !seen[e.to]) {
                    seen[e.to] = 1;
                    q.push_back(e.to);
                }
        return seen;
    }
};

// Smith list order restricted to `inSet`, respecting precedence inside it.
static vector<int> smithWithin(const vector<char> &inSet) {
    vector<int> left(N, 0);
    for (int v = 0; v < N; v++)
        if (inSet[v])
            for (int u : pred[v])
                if (inSet[u])
                    left[v]++;
    priority_queue<pair<double, int>> pq;
    for (int v = 0; v < N; v++)
        if (inSet[v] && !left[v])
            pq.push({smithRatio(v), -v});
    vector<int> out;
    while (!pq.empty()) {
        int v = -pq.top().second;
        pq.pop();
        out.push_back(v);
        for (int w : succ[v])
            if (inSet[w] && --left[w] == 0)
                pq.push({smithRatio(w), -w});
    }
    return out;
}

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
                if (ok)
                    avail.push_back(v);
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
            if (smithRatio(v) > smithRatio(bestV))
                bestV = v;
        vector<char> A(N, 0);
        A[bestV] = 1;
        double lambda = smithRatio(bestV);
        double scale = 1;
        for (int v = 0; v < N; v++)
            if (rem[v])
                scale += PIN[v] + lambda * O[v];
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
                        if (rem[u])
                            d.add(v, u, 1e300);
                }
            double f = d.flow(s, t);
            if (pos - f <= 1e-9 * scale)
                break;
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
            if (!cnt || so <= 0)
                break;
            double nl = sp / so;
            if (nl <= lambda * (1 + 1e-12))
                break;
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
        for (int v : smithWithin(rem))
            out.push_back(v);
    return out;
}

// Against the cheapest unconstrained Smith order, choosing v now incurs a
// known inversion penalty against every remaining higher-ratio job. Charge
// these new inversions once, while choosing the next directed arc.
static void jointSeeds(vector<pair<string, vector<int>>> &seeds, RNG &rng, double deadline) {
    vector<ll> extra(N * N), initial(N);
    for (int u = 0; u < N; ++u)
        for (int v = 0; v < N; ++v) {
            ll inversion = max(0LL, O[v] * PIN[u] - O[u] * PIN[v]);
            extra[u * N + v] = inversion;
            initial[v] += inversion;
        }
    const double prices[] = {1, 4, 0.3, 12, 2, 0.75, 0.1, 30, 1.5, 6, 0.5, 1000};
    for (double price : prices) {
        if (elapsed() > deadline)
            break;
        auto loss = initial;
        auto value = [&](int last, int v) {
            double a = wEdge(last, v) / QG_EST;
            return a - price * double(loss[v]) / B + 0.04 * rng.uni() / N;
        };
        auto picked = [&](int u) {
            for (int v = 0; v < N; ++v)
                loss[v] -= extra[u * N + v];
        };
        auto order = listSchedule(value, picked);
        if (validOrder(order))
            seeds.push_back({"joint", std::move(order)});
    }
}

// One-based result: match[column] is the assigned row. Sign -1 maximizes.
static vector<int> assignment(const vector<double> &w, int n, double sign) {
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
            const double *row = &w[(size_t)(i0 - 1) * n];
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

// ---------------------------------------------------------------- assignment cycle cover + patching
// Max-weight cycle cover on agents + one dummy (index N, which opens the cover into a path),
// then cycles are joined by the globally best 2-exchange until one cycle remains.
static vector<int> cycleCoverPath(double &coverBound) {
    int n = N + 1;
    const double FORBID = -1e7;
    vector<double> w((size_t)n * n, FORBID);
    // ancestor test for forbidding j -> i adjacency when j must come after i... we forbid a->b if b is an
    // ancestor of a
    vector<vector<char>> isAnc(N, vector<char>(N, 0));
    for (int i = 0; i < N; i++) {
        int v = topo[i];
        for (int u : pred[v]) {
            isAnc[v][u] = 1;
            for (int x = 0; x < N; x++)
                if (isAnc[u][x])
                    isAnc[v][x] = 1;
        }
    }
    for (int a = 0; a < N; a++)
        for (int b = 0; b < N; b++) {
            if (a == b || isAnc[a][b])
                continue;
            if (max(lo[a], lo[b] - 1) > min(hi[a], hi[b] - 1))
                continue;
            w[(size_t)a * n + b] = wEdge(a, b);
        }
    for (int v = 0; v < N; v++) {
        if (lo[v] == 0)
            w[(size_t)N * n + v] = 0; // dummy -> v : v is first
        if (hi[v] == N - 1)
            w[(size_t)v * n + N] = 0; // v -> dummy : v is last
    }
    auto p = assignment(w, n, -1);
    vector<int> nxt(n);
    for (int j = 1; j <= n; j++)
        nxt[p[j] - 1] = j - 1;
    coverBound = 0;
    for (int a = 0; a < n; a++)
        coverBound += w[(size_t)a * n + nxt[a]];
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
                    double g =
                        w[(size_t)a * n + nxt[b]] + w[(size_t)b * n + nxt[a]] - wa - w[(size_t)b * n + nxt[b]];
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
    for (int x = nxt[N]; x != N; x = nxt[x])
        path.push_back(x);
    return path;
}

// ---------------------------------------------------------------- annealing state
struct State {
    vector<int> p, pos;
    vector<ll> PO, PP; // PO[k] = sum of O over p[0..k-1]; PP likewise for p_in
    ll cost = 0;
    double G = 0, E = 0;
    void init(const vector<int> &perm) {
        p = perm;
        pos.assign(N, 0);
        PO.assign(N + 1, 0);
        PP.assign(N + 1, 0);
        rebuild(0, N - 1);
        cost = fullCost(p);
        fullGE(p, G, E);
    }
    void rebuild(int a, int c) {
        for (int k = a; k <= c; k++) {
            pos[p[k]] = k;
            PO[k + 1] = PO[k] + O[p[k]];
            PP[k + 1] = PP[k] + PIN[p[k]];
        }
    }
    double F() const {
        return logq(G) - (double)cost / (double)B - 0.002 * E;
    }
    int at(int k) const {
        return (k < 0 || k >= N) ? -1 : p[k];
    }
};

struct Move {
    int type, a, b, c;
    double dG, dE;
    ll dC;
};

// block exchange: A = [a, b-1], Bk = [b, c]  ->  Bk then A
static inline void deltaBlock(const State &s, Move &m) {
    int a = m.a, b = m.b, c = m.c;
    int pa = s.at(a - 1), x1 = s.p[a], xb = s.p[b - 1], y1 = s.p[b], yc = s.p[c], nc = s.at(c + 1);
    m.dG = -sv(pa, x1) - sv(xb, y1) - sv(yc, nc) + sv(pa, y1) + sv(yc, x1) + sv(xb, nc);
    m.dE = -rv(pa, x1) - rv(xb, y1) - rv(yc, nc) + rv(pa, y1) + rv(yc, x1) + rv(xb, nc);
    ll OA = s.PO[b] - s.PO[a], PA = s.PP[b] - s.PP[a], OB = s.PO[c + 1] - s.PO[b], PB = s.PP[c + 1] - s.PP[b];
    m.dC = OB * PA - OA * PB;
}
static inline bool feasibleBlock(const State &s, const Move &m) {
    int a = m.a, b = m.b, c = m.c, lenA = b - a, lenB = c - b + 1;
    for (int k = a; k < b; k++)
        if (k + lenB > hi[s.p[k]])
            return false;
    for (int k = b; k <= c; k++)
        if (k - lenA < lo[s.p[k]])
            return false;
    if (lenA <= lenB) {
        for (int k = a; k < b; k++)
            for (int y : succ[s.p[k]]) {
                int q = s.pos[y];
                if (q >= b && q <= c)
                    return false;
            }
    } else {
        for (int k = b; k <= c; k++)
            for (int x : pred[s.p[k]]) {
                int q = s.pos[x];
                if (q >= a && q < b)
                    return false;
            }
    }
    return true;
}
static inline void applyBlock(State &s, const Move &m) {
    rotate(s.p.begin() + m.a, s.p.begin() + m.b, s.p.begin() + m.c + 1);
    s.rebuild(m.a, m.c);
}
// swap of positions a < c with c - a >= 2
static inline void deltaSwap(const State &s, Move &m) {
    int p1 = m.a, p2 = m.c;
    int x = s.p[p1], y = s.p[p2], a = s.at(p1 - 1), b = s.p[p1 + 1], c = s.p[p2 - 1], d = s.at(p2 + 1);
    m.dG = -sv(a, x) - sv(x, b) - sv(c, y) - sv(y, d) + sv(a, y) + sv(y, b) + sv(c, x) + sv(x, d);
    m.dE = -rv(a, x) - rv(x, b) - rv(c, y) - rv(y, d) + rv(a, y) + rv(y, b) + rv(c, x) + rv(x, d);
    ll OM = s.PO[p2] - s.PO[p1 + 1], PM = s.PP[p2] - s.PP[p1 + 1];
    m.dC = (O[y] - O[x]) * PM + O[y] * PIN[x] + OM * PIN[x] - O[x] * PIN[y] - OM * PIN[y];
}
static inline bool feasibleSwap(const State &s, const Move &m) {
    int p1 = m.a, p2 = m.c, x = s.p[p1], y = s.p[p2];
    if (hi[x] < p2 || lo[y] > p1)
        return false;
    for (int z : succ[x]) {
        int q = s.pos[z];
        if (q > p1 && q <= p2)
            return false;
    }
    for (int z : pred[y]) {
        int q = s.pos[z];
        if (q >= p1 && q < p2)
            return false;
    }
    return true;
}
static inline void applySwap(State &s, const Move &m) {
    swap(s.p[m.a], s.p[m.c]);
    s.rebuild(m.a, m.c);
}

static bool BLOCK_MOVES = true;
static int pickDist(RNG &rng) {
    if (N <= 1)
        return 1;
    if (rng.uni() < 0.8)
        return 1 + rng.range(min(N - 1, 12));
    return 1 + rng.range(N - 1);
}
// Candidate arcs bias rotations toward strong directed joins. Both sides of
// the rotation retain their internal arcs, including long profitable chains.
static vector<vector<int>> preferred;
static void makeCandidates() {
    preferred.assign(N, {});
    for (int a = 0; a < N; ++a) {
        auto &row = preferred[a];
        for (int b = 0; b < N; ++b)
            if (a != b && max(lo[a] + 1, lo[b]) <= min(hi[a] + 1, hi[b]))
                row.push_back(b);
        int count = min(24, int(row.size()));
        partial_sort(row.begin(), row.begin() + count, row.end(),
                     [&](int x, int y) { return wEdge(a, x) > wEdge(a, y); });
        row.resize(count);
    }
}
static bool propose(const State &s, RNG &rng, Move &m) {
    if (BLOCK_MOVES && N >= 5 && rng.uni() < 0.47) {
        int x = rng.range(N), y;
        const auto &cand = preferred[s.p[x]];
        if (cand.empty() || rng.uni() < 0.16)
            y = rng.range(N);
        else
            y = s.pos[cand[rng.range(1 + rng.range(int(cand.size())))]];
        if (y == x || y == x + 1)
            return false;
        int gap = 1 + rng.range(rng.uni() < 0.6 ? min(6, N) : N);
        m.type = 0;
        if (x < y) {
            if (rng.range(2)) {
                m.a = x + 1;
                m.b = y;
                m.c = min(N - 1, y + gap - 1);
            } else {
                m.a = max(0, x - gap + 1);
                m.b = x + 1;
                m.c = y - 1;
            }
        } else {
            m.a = y;
            m.c = x;
            m.b = rng.range(2) ? min(x, y + gap) : max(y + 1, x - gap + 1);
        }
        deltaBlock(s, m);
        return true;
    }
    if (BLOCK_MOVES && N >= 3 && rng.uni() < 0.25) {
        int p1 = rng.range(N), d = 1 + pickDist(rng), p2 = p1 + d;
        if (p2 >= N)
            return false;
        m.type = 1;
        m.a = p1;
        m.c = p2;
        m.b = -1;
        deltaSwap(s, m);
        return true;
    }
    int len = 1;
    if (BLOCK_MOVES) {
        double r = rng.uni();
        len = r < 0.55 ? 1 : r < 0.8 ? 2 : r < 0.92 ? 3 : 4 + rng.range(5);
    }
    int d = pickDist(rng), i = rng.range(N);
    m.type = 0;
    if (rng.uni() < 0.5) { // move block [i, i+len-1] forward past d elements
        m.a = i;
        m.b = i + len;
        m.c = m.b + d - 1;
    } else { // move block [i, i+len-1] backward past d elements
        m.b = i;
        m.c = i + len - 1;
        m.a = i - d;
    }
    if (m.a < 0 || m.b <= m.a || m.c < m.b || m.c >= N)
        return false;
    deltaBlock(s, m);
    return true;
}
static inline bool feasibleMove(const State &s, const Move &m) {
    return m.type == 0 ? feasibleBlock(s, m) : feasibleSwap(s, m);
}
static inline void applyMove(State &s, const Move &m) {
    if (m.type == 0)
        applyBlock(s, m);
    else
        applySwap(s, m);
    s.cost += m.dC;
    s.G += m.dG;
    s.E += m.dE;
}
// change in the objective; phase 0 = minimise cost only (budget repair), phase 1 = full score
static double V32_MU = -1, V32_MUARG = atof(envs("V32_MU", "-1")), V32_GATE = atof(envs("V32_GATE", "0"));
static int V32_SUB = atoi(envs("V32_SUB", "0"));
static long SUBC=0,SUBW=0;
static inline double deltaF(const State &s, const Move &m, int phase) {
    if (phase == 0)
        return -(double)m.dC * INV_B;
    // never cross the budget upward; if still over budget, only cost-reducing moves may pass
    if (V32_MU < 0) { if (s.cost + m.dC > B && m.dC > 0) return -numeric_limits<double>::infinity(); }
    else if (s.cost + m.dC > B || s.cost > B)
        return dlogq(s.G, m.dG) - (double)m.dC * INV_B - 0.002 * m.dE - V32_MU * (max(0.0, double(s.cost + m.dC - B) * INV_B) - max(0.0, double(s.cost - B) * INV_B));
    return dlogq(s.G, m.dG) - (double)m.dC * INV_B - 0.002 * m.dE;
}

// Estimate a starting temperature from the typical size of worsening moves.
static double estimateT0(const State &s, RNG &rng, int phase) {
    double sum = 0;
    int cnt = 0;
    for (int it = 0; it < 4000 && cnt < 600; it++) {
        Move m;
        if (!propose(s, rng, m))
            continue;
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
static void offerBest(const State &s) {
    if (s.cost > B)
        return;
    double f = s.F();
    if (f > BEST_F) {
        BEST_F = f;
        BEST = s;
    }
}

// Budget repair: anneal on cost alone until Cost <= B.
static void budgetPhase(State &s, RNG &rng, double deadline) {
    State cheapest = s;
    double T0 = estimateT0(s, rng, 0), T = T0, invT = 1.0 / T;
    double start = elapsed();
    for (long it = 0; s.cost > B; it++) {
        if ((it & 255) == 0) {
            double t = elapsed();
            if (t > deadline)
                break;
            double frac = (t - start) / max(1e-9, deadline - start);
            T = T0 * pow(1e-4, frac);
            invT = 1.0 / T;
        }
        Move m;
        if (!propose(s, rng, m))
            continue;
        double d = deltaF(s, m, 0);
        if (d < 0 && rng.uni() >= fastAccept(d * invT))
            continue;
        if (!feasibleMove(s, m))
            continue;
        applyMove(s, m);
        if (s.cost < cheapest.cost)
            cheapest = s;
    }
    s = std::move(cheapest);
}

static void anneal(State &s, RNG &rng, double deadline, double heat = 1.0) {
    double T0 = heat * estimateT0(s, rng, 1), Tend = T0 * 1e-4, T = T0, invT = 1.0 / T;
    double start = elapsed();
    offerBest(s);
    long accepted = 0, iters = 0;
    for (;; iters++) {
        if ((iters & 255) == 0) {
            double t = elapsed();
            if (t > deadline)
                break;
            double frac = (t - start) / max(1e-9, deadline - start);
            T = T0 * pow(Tend / T0, frac);
            invT = 1.0 / T;
        }
        Move m;
        if (!propose(s, rng, m))
            continue;
        double d = deltaF(s, m, 1);
        if (!(d >= 0) && !(rng.uni() < fastAccept(d * invT)))
            continue;
        if (!feasibleMove(s, m))
            continue;
        applyMove(s, m);
        accepted++;
        if (d > 0 && s.F() > BEST_F)
            offerBest(s);
    }
    offerBest(s);
    if (VERBOSE)
        fprintf(stderr, "anneal: iters=%ld accepted=%ld T0=%.3g\n", iters, accepted, T0);
}

// Replica exchange: K replicas on a fixed geometric ladder, neighbour swaps by Metropolis.
static void temper(const State &s0, RNG &rng, double deadline) {
    const int K = 8;
    vector<State> rep(K, s0);
    double T0 = estimateT0(s0, rng, 1), Tend = T0 * 1e-4;
    vector<double> Tk(K);
    for (int k = 0; k < K; k++)
        Tk[k] = T0 * pow(Tend / T0, (double)k / (K - 1));
    vector<double> invTk(K);
    for (int k = 0; k < K; k++)
        invTk[k] = 1.0 / Tk[k];
    offerBest(s0);
    long sweeps = 0, swapsAcc = 0;
    double coolStart = 0.85 * (deadline - elapsed()) + elapsed();
    while (elapsed() < coolStart) {
        for (int k = 0; k < K; k++) {
            State &s = rep[k];
            for (int it = 0; it < 2000; it++) {
                Move m;
                if (!propose(s, rng, m))
                    continue;
                double d = deltaF(s, m, 1);
                if (!(d >= 0) && !(rng.uni() < fastAccept(d * invTk[k])))
                    continue;
                if (!feasibleMove(s, m))
                    continue;
                applyMove(s, m);
                if (d > 0 && s.F() > BEST_F)
                    offerBest(s);
            }
        }
        for (int k = (sweeps & 1); k + 1 < K; k += 2) {
            double a = (1.0 / Tk[k] - 1.0 / Tk[k + 1]) * (rep[k + 1].F() - rep[k].F());
            if (a >= 0 || rng.uni() < fastAccept(a)) {
                swap(rep[k], rep[k + 1]);
                swapsAcc++;
            }
        }
        sweeps++;
    }
    // finish: cool the best state found so far quickly
    State s = BEST.p.empty() ? rep[K - 1] : BEST;
    double T = Tk[K - 1], invT = 1.0 / T;
    for (long it = 0;; it++) {
        if ((it & 255) == 0 && elapsed() > deadline)
            break;
        Move m;
        if (!propose(s, rng, m))
            continue;
        double d = deltaF(s, m, 1);
        if (!(d >= 0) && !(rng.uni() < fastAccept(d * invT)))
            continue;
        if (!feasibleMove(s, m))
            continue;
        applyMove(s, m);
        if (d > 0 && s.F() > BEST_F)
            offerBest(s);
    }
    if (VERBOSE)
        fprintf(stderr, "temper: sweeps=%ld swaps=%ld T0=%.3g\n", sweeps, swapsAcc, T0);
}

// Deterministic first-improvement descent over all short block moves and swaps.
static void polish(State &s, double deadline) {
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
                        if (m.a < 0 || m.c >= N || m.b > m.c)
                            break;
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
    }
    offerBest(s);
}

// Neighborhood optimizers use a local model. Recheck the actual nonlinear
// score, integral budget, windows and precedence before keeping any gain.
static void considerRoute(State &incumbent, const vector<int> &order) {
    State candidate;
    candidate.init(order);
    bool improves = incumbent.cost > B ? candidate.cost < incumbent.cost
                                       : candidate.cost <= B && candidate.F() > incumbent.F() + 1e-12;
    if (improves && validOrder(order)) {
        incumbent = std::move(candidate);
        offerBest(incumbent);
    }
}

// Batch directed three-edge exchanges. For each [a,c] try every split b
// that preserves the windows and precedence. A one-dimensional DP selects
// the best collection of disjoint exchanges with one unchanged separating
// agent, so their arc deltas and token-cost deltas are additive.
static bool exchangePass(State &s, const vector<double> &edge, double price, double deadline) {
    const int stride = N + 1, dummy = N;
    vector<int> limit(stride * stride, N), jobs = s.p;
    jobs.push_back(dummy);
    // limit[a,b] is the first successor at or beyond b of any job in [a,b).
    for (int a = N - 1; a >= 0; --a) {
        int *row = &limit[a * stride];
        for (int v : succ[s.p[a]])
            row[s.pos[v]] = s.pos[v];
        for (int b = N - 1; b > a; --b)
            row[b] = min(row[b], row[b + 1]);
        for (int b = a + 1; b <= N; ++b)
            row[b] = min(row[b], limit[(a + 1) * stride + b]);
    }
    vector<double> dp(N + 2, 0);
    struct Step {
        int a = -1, b = 0;
    };
    vector<Step> prev(N + 2);
    const double costWeight = price / B;
    for (int a = 0; a < N - 1; ++a) {
        if ((a & 7) == 0 && elapsed() > deadline)
            return false;
        if (a > 0 && dp[a - 1] > dp[a]) {
            dp[a] = dp[a - 1];
            prev[a] = Step();
        }
        int pa = a ? s.p[a - 1] : dummy, x = s.p[a];
        int shift = N;
        for (int b = a + 1; b < N; ++b) {
            int last = s.p[b - 1], y = s.p[b];
            shift = min(shift, hi[last] - (b - 1));
            if (!shift)
                break;
            int end = min({N, limit[a * stride + b], b + shift});
            double base = dp[a] + edge[pa * stride + y] - edge[pa * stride + x] - edge[last * stride + y];
            ll oa = s.PO[b] - s.PO[a], wa = s.PP[b] - s.PP[a];
            for (int c = b; c < end; ++c) {
                int z = s.p[c], next = jobs[c + 1];
                if (c - lo[z] < b - a)
                    break;
                ll dc = (s.PO[c + 1] - s.PO[b]) * wa - oa * (s.PP[c + 1] - s.PP[b]);
                if (s.cost + dc > B)
                    continue;
                double value = base + edge[z * stride + x] + edge[last * stride + next] -
                               edge[z * stride + next] - dc * costWeight;
                if (value > dp[c + 2] + 1e-13) {
                    dp[c + 2] = value;
                    prev[c + 2] = {a, b};
                }
            }
        }
    }
    int t = max_element(dp.begin(), dp.end()) - dp.begin();
    if (dp[t] < 1e-12)
        return false;
    vector<int> out = s.p;
    Move single{};
    double best = 0;
    while (t > 0) {
        if (prev[t].a < 0) {
            --t;
            continue;
        }
        int a = prev[t].a, b = prev[t].b, c = t - 2;
        rotate(out.begin() + a, out.begin() + b, out.begin() + c + 1);
        Move m{};
        m.a = a;
        m.b = b;
        m.c = c;
        deltaBlock(s, m);
        double f = deltaF(s, m, 1);
        if (f > best) {
            best = f;
            single = m;
        }
        t = a;
    }
    if (fullCost(out) > B) {
        if (best <= 1e-12)
            return false;
        applyMove(s, single);
    } else
        s.init(out);
    offerBest(s);
    return true;
}
static void exchangeSearch(State &s, RNG &rng, double deadline) {
    if (s.cost > B)
        return;
    int n = N + 1;
    vector<double> base(n * n), edge;
    vector<double> out(N, -1e50), in(N, -1e50);
    double slope = 1.0 / max(1.0, Qsum + s.G);
    for (int u = 0; u < N; ++u)
        for (int v = 0; v < N; ++v) {
            double w = slope * sv(u, v) - 0.002 * rv(u, v);
            base[u * n + v] = w;
            if (u != v && max(lo[u] + 1, lo[v]) <= min(hi[u] + 1, hi[v])) {
                out[u] = max(out[u], w);
                in[v] = max(in[v], w);
            }
        }
    edge = base;
    double lambda = 0.22 * (100 * slope + 0.002);
    for (int round = 0; elapsed() < deadline; ++round) {
        bool moved = exchangePass(s, edge, 1, deadline);
        if (elapsed() >= deadline)
            break;
        if (!moved || round % 5 == 4) {
            vector<pair<double, int>> utility;
            for (int k = 0; k < N - 1; ++k) {
                int u = s.p[k], v = s.p[k + 1], id = u * n + v;
                double regret = max(0.0, 0.5 * (out[u] + in[v]) - base[id]);
                double penalty = (base[id] - edge[id]) / lambda;
                utility.push_back({(regret + lambda * 0.05) * (0.7 + rng.uni() * 0.6) / (1 + penalty), id});
            }
            int take = min(int(utility.size()), 1 + N / 35);
            partial_sort(utility.begin(), utility.begin() + take, utility.end(), greater<pair<double, int>>());
            for (int i = 0; i < take; ++i)
                edge[utility[i].second] -= lambda;
        }
        if (round % 40 == 39) {
            edge = base;
            s = BEST;
        }
    }
}

// Interleave two chains from a feasible route. At (i,j) the scheduled set,
// position and accumulated token length are known. Only the last chain matters
// for the incoming arc. Every predecessor in the other chain supplies a lower
// bound on its consumed prefix. Nodes outside [left,right) stay fixed.
static void mergeChains(State &s, RNG &rng, int left, int right, double costWeight) {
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
            Chain &c = chain[side];
            color[v] = side;
            c.jobs.push_back(v);
            rank[v] = int(c.jobs.size());
            c.tokens.push_back(c.tokens.back() + O[v]);
        }
        side ^= 1;
    }
    if (chain[1].jobs.empty())
        return;
    for (int d = 0; d < 2; ++d) {
        for (int v : chain[d].jobs) {
            int need = 0;
            for (int u : pred[v])
                if (color[u] == 1 - d)
                    need = max(need, rank[u]);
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
            if (dp[offset] == impossible && dp[offset + 1] == impossible)
                continue;
            int prev0 = i ? chain[0].jobs[i - 1] : before;
            int prev1 = j ? chain[1].jobs[j - 1] : before;
            ll ctx = L0 + s.PO[left] + chain[0].tokens[i] + chain[1].tokens[j];
            for (int d = 0; d < 2; ++d) {
                int h = d ? j : i, other = d ? i : j;
                const Chain &c = chain[d];
                if (h == int(c.jobs.size()) || c.required[h] > other)
                    continue;
                int v = c.jobs[h];
                if (k < lo[v] || k > hi[v])
                    continue;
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
static void assignFragments(State &s, RNG &rng, int len, double costWeight) {
    const int limit = min(48, N / (len + 1));
    if (limit < 3)
        return;
    vector<int> group(N, -1), starts;
    int offset = rng.range(N);
    int extent = rng.range(3) ? N : min(N, max(30, N / 3));
    for (int tries = 0; tries < 4 * limit && int(starts.size()) < limit; ++tries) {
        int a = (offset + rng.range(extent)) % N;
        if (a + len > N)
            continue;
        bool ok = true;
        for (int k = max(0, a - 1); k < min(N, a + len + 1); ++k)
            if (group[s.p[k]] >= 0)
                ok = false;
        for (int k = a; ok && k < a + len; ++k) {
            for (int v : pred[s.p[k]])
                if (group[v] >= 0)
                    ok = false;
            for (int v : succ[s.p[k]])
                if (group[v] >= 0)
                    ok = false;
        }
        if (!ok)
            continue;
        for (int k = a; k < a + len; ++k)
            group[s.p[k]] = starts.size();
        starts.push_back(a);
    }
    const int n = starts.size();
    if (n < 3)
        return;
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
                if (group[p] != i)
                    lower = max(lower, s.pos[p] + 1 - t);
            for (int q : succ[v])
                if (group[q] != i)
                    upper = min(upper, s.pos[q] - 1 - t);
        }
        for (int j = 0; j < n; ++j) {
            int b = starts[j];
            if (b < lower || b > upper)
                continue;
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
    if (changed)
        considerRoute(s, p);
}

// Search a bounded-width neighborhood of the whole route. Units are either
// agents or consecutive fragments. Preserve the internal order of each unit.
// A mask records units selected ahead of the first missing unit. The number of
// selected units fixes that first missing index: front = layer - popcount(mask).
// DP maximizes a linearization. Commit the answer only after full rescoring.
// Exact-cost subset repair: permute k separated equal-length fragments among their slots,
// keeping up to `cap` nondominated (cost, gain, risk) labels per subset mask.
static bool subsetSlots(State &s, const vector<int> &slots, int len, int cap, double deadline) {
    int k = slots.size(), sz = 1 << k;
    if (k < 2 || k > 14) return false;
    vector<int> owner(N, -1), req(k), allow(k);
    vector<ll> tok(k), price(k), inside(k), gapPrice(k), gapInside(k), fixedPrefix(k);
    vector<double> dg(k * k), de(k * k);
    for (int i = 0; i < k; ++i) for (int t = 0; t < len; ++t) owner[s.p[slots[i] + t]] = i;
    for (int i = 0; i < k; ++i) {
        int low = 0, high = N - len; ll ctx = 0;
        for (int t = 0; t < len; ++t) {
            int v = s.p[slots[i] + t];
            low = max(low, lo[v] - t); high = min(high, hi[v] - t);
            inside[i] += ctx * PIN[v] + POUT[v] * O[v]; ctx += O[v]; price[i] += PIN[v];
            for (int u : pred[v]) {
                int q = owner[u];
                if (q < 0) low = max(low, s.pos[u] + 1 - t);
                else if (q != i) req[i] |= 1 << q;
            }
            for (int u : succ[v]) if (owner[u] < 0) high = min(high, s.pos[u] - 1 - t);
        }
        tok[i] = ctx;
        for (int j = 0; j < k; ++j) if (slots[j] >= low && slots[j] <= high) allow[j] |= 1 << i;
    }
    ll prefixCost = 0, ctx = L0;
    for (int t = 0; t < slots[0]; ++t) { int v = s.p[t]; prefixCost += ctx * PIN[v] + POUT[v] * O[v]; ctx += O[v]; }
    ll prefixTok = ctx;
    for (int j = 0; j < k; ++j) {
        int end = j + 1 < k ? slots[j + 1] : N; ll t2 = 0;
        for (int t = slots[j] + len; t < end; ++t) { int v = s.p[t]; gapInside[j] += t2 * PIN[v] + POUT[v] * O[v]; t2 += O[v]; gapPrice[j] += PIN[v]; }
        if (j + 1 < k) fixedPrefix[j + 1] = fixedPrefix[j] + t2;
        int before = s.at(slots[j] - 1), after = s.at(slots[j] + len);
        double oldG = sv(before, s.p[slots[j]]) + sv(s.p[slots[j] + len - 1], after);
        double oldE = rv(before, s.p[slots[j]]) + rv(s.p[slots[j] + len - 1], after);
        for (int i = 0; i < k; ++i) {
            dg[j * k + i] = sv(before, s.p[slots[i]]) + sv(s.p[slots[i] + len - 1], after) - oldG;
            de[j * k + i] = rv(before, s.p[slots[i]]) + rv(s.p[slots[i] + len - 1], after) - oldE;
        }
    }
    vector<ll> sumTok(sz);
    for (int m = 1; m < sz; ++m) sumTok[m] = sumTok[m & (m - 1)] + tok[__builtin_ctz((unsigned)m)];
    struct Lab { ll c; double g, e; uint64_t path; };
    vector<vector<Lab>> dp(sz);
    dp[0].push_back({prefixCost, 0, 0, 0});
    const double slope = 1.0 / max(1.0, Qsum + s.G);
    auto rank = [&](const Lab &a) { return a.g * slope - a.c * INV_B - .002 * a.e; };
    auto dom = [](const Lab &a, const Lab &b) { return a.c <= b.c && a.g >= b.g - 1e-10 && a.e <= b.e + 1e-10; };
    for (int m = 0; m < sz - 1; ++m) {
        if ((m & 63) == 0 && elapsed() > deadline) return false;
        if (dp[m].empty()) continue;
        int j = __builtin_popcount((unsigned)m);
        ll c0 = prefixTok + fixedPrefix[j] + sumTok[m];
        for (int avail = allow[j] & ~m; avail; avail &= avail - 1) {
            int i = __builtin_ctz((unsigned)avail);
            if (req[i] & ~m) continue;
            ll add = c0 * price[i] + inside[i] + (c0 + tok[i]) * gapPrice[j] + gapInside[j];
            auto &dest = dp[m | (1 << i)];
            for (const auto &a : dp[m]) {
                Lab b{a.c + add, a.g + dg[j * k + i], a.e + de[j * k + i], a.path | (uint64_t(i) << (4 * j))};
                if (b.c > B) continue;
                bool dominated = false;
                for (const auto &x : dest) if (dom(x, b)) { dominated = true; break; }
                if (dominated) continue;
                dest.erase(remove_if(dest.begin(), dest.end(), [&](const Lab &x) { return dom(b, x); }), dest.end());
                dest.push_back(b);
                if (cap > 0 && int(dest.size()) > cap) {
                    int cheap = min_element(dest.begin(), dest.end(), [](const Lab &x, const Lab &y) { return x.c < y.c; }) - dest.begin();
                    int worst = -1;
                    for (int z = 0; z < int(dest.size()); ++z)
                        if (z != cheap && (worst < 0 || rank(dest[z]) < rank(dest[worst]))) worst = z;
                    dest.erase(dest.begin() + worst);
                }
            }
        }
    }
    ++SUBC;
    double f = s.F(); const Lab *best = nullptr;
    for (const auto &a : dp.back()) {
        double val = logq(s.G + a.g) - a.c * INV_B - .002 * (s.E + a.e);
        if (val > f + 1e-12) { f = val; best = &a; }
    }
    if (!best) return false;
    vector<int> order = s.p;
    for (int j = 0; j < k; ++j) { int i = (best->path >> (4 * j)) & 15; copy_n(s.p.begin() + slots[i], len, order.begin() + slots[j]); }
    ++SUBW;
    considerRoute(s, order); // exact rescoring and validity check
    return true;
}
// Related-group selection: grow a set of single agents whose directed insertion at a chosen slot looks good.
static void subsetRepair(State &s, RNG &rng, int k, double deadline) {
    vector<int> slots; vector<char> used(N, 0);
    double slope = 1.0 / max(1.0, Qsum + s.G);
    auto add = [&](int x) { slots.push_back(x); for (int h = max(0, x - 1); h <= min(N - 1, x + 1); ++h) used[h] = 1; };
    auto val = [&](int v, int a, int b, int j) {
        return slope * (sv(a, v) + sv(v, b)) - .002 * (rv(a, v) + rv(v, b)) - double(s.PO[j] * PIN[v] + (s.PP[N] - s.PP[j + 1]) * O[v]) * INV_B;
    };
    add(rng.range(N));
    for (int t = 0; t < 4 * k && int(slots.size()) < k; ++t) {
        int j = slots[rng.range(slots.size())];
        vector<pair<double, int>> cand;
        int before = s.at(j - 1), after = s.at(j + 1);
        for (int a = 0; a < N; ++a) if (!used[a]) {
            int v = s.p[a];
            if (j < lo[v] || j > hi[v]) continue;
            cand.push_back({val(v, before, after, j) - val(v, s.at(a - 1), s.at(a + 1), a), a});
        }
        if (cand.empty()) { int a = rng.range(N); if (!used[a]) add(a); continue; }
        int top = min(6, int(cand.size()));
        partial_sort(cand.begin(), cand.begin() + top, cand.end(), greater<pair<double, int>>());
        add(cand[rng.range(1 + rng.range(top))].second);
    }
    sort(slots.begin(), slots.end());
    subsetSlots(s, slots, 1, 6, deadline);
}

static void frontierSearch(State &s, RNG &rng, int width, int maxRun, double costWeight, double deadline) {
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
            const Unit &u = units[front + t];
            for (int h = u.begin; h < u.end; ++h)
                for (int p : pred[s.p[h]]) {
                    int idx = owner[p];
                    if (idx >= front && idx != front + t)
                        needed[front * width + t] |= 1 << (idx - front);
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
    for (int m = 1; m < masks; ++m)
        count[m] = count[m >> 1] + (m & 1);
    for (int m = 1; m < (1 << width); ++m)
        advance[m] = (m & 1) ? 1 + advance[m >> 1] : 0;
    dp[width - 1] = 0; // dummy predecessor at index -1
    for (int layer = 0; layer < n; ++layer) {
        if ((layer & 7) == 0 && elapsed() >= deadline)
            return;
        fill(next.begin(), next.end(), impossible);
        for (int m = 0; m < masks; ++m) {
            int front = layer - count[m];
            if (front < 0 || front >= n)
                continue;
            int selected = m << 1;
            if (n - front < width && (selected >> (n - front)))
                continue;
            int pos = units[front].begin;
            ll ctx = L0 + s.PO[pos];
            for (int bits = selected; bits; bits &= bits - 1) {
                const auto &u = units[front + __builtin_ctz(bits)];
                pos += u.end - u.begin;
                ctx += u.tokens;
            }
            int available = ((1 << min(width, n - front)) - 1) & ~selected;
            for (; available; available &= available - 1) {
                int t = __builtin_ctz(available), b = front + t;
                if ((needed[front * width + t] & ~selected) || pos < units[b].earliest || pos > units[b].latest)
                    continue;
                int combined = selected | (1 << t);
                int shift = advance[combined];
                int dest = (combined >> (shift + 1)) * span + width + t - shift;
                double best = impossible;
                int prior = 0;
                for (int z = 0; z < span; ++z) {
                    double val = dp[m * span + z];
                    if (val == impossible)
                        continue;
                    int a = front + z - width;
                    if (a >= 0)
                        val += link[a * (4 * width + 1) + 2 * width + b - a];
                    if (val > best) {
                        best = val;
                        prior = m * span + z;
                    }
                }
                if (best == impossible)
                    continue;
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
    if (dp[z] == impossible)
        return;
    vector<int> p(N);
    int end = N;
    for (int layer = n; layer > 0; --layer) {
        int front = layer - count[z / span], idx = front + z % span - width;
        const auto &u = units[idx];
        end -= u.end - u.begin;
        copy(s.p.begin() + u.begin, s.p.begin() + u.end, p.begin() + end);
        z = back[layer * cells + z];
    }
    considerRoute(s, p);
}

// The cheapest route to a subset depends only on that subset, since it fixes
// the context length. A single parent per subset suffices for budget repair.
static void exactBudget(State &s) {
    if (N > 18 || s.cost <= B)
        return;
    const int size = 1 << N;
    vector<ll> ctx(size, L0), best(size, B + 1);
    vector<unsigned char> parent(size);
    vector<int> need(N, 0);
    for (int v = 0; v < N; ++v)
        for (int p : pred[v])
            need[v] |= 1 << p;
    best[0] = 0;
    for (int mask = 0; mask < size; ++mask) {
        if (mask)
            ctx[mask] = ctx[mask & (mask - 1)] + O[__builtin_ctz(mask)];
        if (best[mask] > B)
            continue;
        int pos = __builtin_popcount(mask);
        for (int left = (size - 1) ^ mask; left; left &= left - 1) {
            int v = __builtin_ctz(left);
            if ((need[v] & ~mask) || pos < lo[v] || pos > hi[v])
                continue;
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
static bool smallSearch(State &s, double deadline) {
    vector<int> order(N), need(N);
    for (int v = 0; v < N; ++v)
        for (int u : pred[v])
            need[v] |= 1 << u;
    unsigned visits = 0;
    bool stopped = false;
    auto dfs = [&](auto &&self, int k, int mask, ll ctx, ll cost, double g, double e) -> void {
        if ((++visits & 4095) == 0 && elapsed() >= deadline)
            stopped = true;
        if (stopped || cost > B)
            return;
        if (k == N) {
            double f = logq(g) - double(cost) / B - 0.002 * e;
            if (f > BEST_F) {
                s.init(order);
                offerBest(s);
            }
            return;
        }
        for (int v = 0; v < N; ++v)
            if (!(mask & (1 << v)) && hi[v] < k)
                return;
        for (int v = 0; v < N; ++v) {
            if ((mask & (1 << v)) || (need[v] & ~mask) || lo[v] > k)
                continue;
            int last = k ? order[k - 1] : -1;
            order[k] = v;
            self(self, k + 1, mask | (1 << v), ctx + O[v], cost + PIN[v] * ctx + POUT[v] * O[v],
                 g + sv(last, v), e + rv(last, v));
        }
    };
    dfs(dfs, 0, 0, L0, 0, 0, 0);
    return !stopped;
}

// ---------------------------------------------------------------- main
int main() {
    T_START = chrono::steady_clock::now();
    CPU_START = clock();
    CPU_BUDGET = getenv("ROUTE_TL") == nullptr;
    const double TL = atof(envs("ROUTE_TL", "4.55"));
    const string seedMode = envs("ROUTE_SEED", "all"), mode = envs("ROUTE_MODE", "anneal");
    BLOCK_MOVES = atoi(envs("ROUTE_BLOCK", "1")) != 0;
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
    for (size_t i = 0; i < (size_t)N * N; i++)
        SR[i] = min(readMilli(), 100000u);
    for (size_t i = 0; i < (size_t)N * N; i++)
        SR[i] |= min(readMilli(), 1000u) << 17;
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
        for (int b = 0; b < N; b++)
            m = max(m, sv(a, b));
        maxRowS += m;
    }
    QG_EST = max(1.0, Qsum + 0.7 * maxRowS);

    makeCandidates();
    vector<pair<string, vector<int>>> seeds;
    auto want = [&](const string &name) { return seedMode == "all" || seedMode == name; };
    vector<int> edf = scheduleBy([](int, int v) { return smithRatio(v); });
    if (edf.empty() || !validOrder(edf)) { // plain EDF as a last resort
        vector<char> none(N, 0);
        edf.clear();
        edfFrom(none, 0, &edf);
    }
    seeds.push_back({"edf", edf});
    if (want("sidney") && N > 1)
        seeds.push_back({"sidney", repairToward(sidneyOrder(min(TL * 0.15, elapsed() + 0.6)))});
    if (want("nn") && N > 1)
        seeds.push_back({"nn", scheduleBy([](int last, int v) {
                             return last < 0 ? 1e-9 * smithRatio(v) : wEdge(last, v);
                         })});
    double coverBound = 0;
    if (want("cc") && N > 1 && N <= 600)
        seeds.push_back({"cc", repairToward(cycleCoverPath(coverBound))});

    if (seedMode == "all" && N > 10)
        jointSeeds(seeds, rng, TL * 0.14);

    State cur;
    bool have = false;
    string chosen;
    double bestSeedF = -numeric_limits<double>::infinity();
    ll bestSeedCost = numeric_limits<ll>::max();
    for (auto &[name, p] : seeds) {
        if (seedMode != "all" && name != seedMode)
            continue;
        if (!validOrder(p)) {
            if (VERBOSE)
                fprintf(stderr, "seed %s invalid\n", name.c_str());
            continue;
        }
        ll c = fullCost(p);
        double f = scoreF(p);
        if (VERBOSE)
            fprintf(stderr, "seed %-7s F=%.6f cost/B=%.4f\n", name.c_str(), f, (double)c / B);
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
        if (!validOrder(edf))
            return 1;
        cur.init(edf);
        chosen = "edf";
    }
    if (VERBOSE)
        fprintf(stderr, "chosen seed %s; cycle-cover bound (x1/QG) %.3f\n", chosen.c_str(), coverBound);

    offerBest(cur);
    bool exact = N <= 10 && smallSearch(cur, TL * 0.8);
    if (N >= 2 && !exact) {
        exactBudget(cur);
        if (cur.cost > B) {
            frontierSearch(cur, rng, 7, 1, 1e10, TL * 0.2);
            for (int pass = 0; pass < 8 && cur.cost > B && elapsed() < TL * 0.18; ++pass)
                mergeChains(cur, rng, 0, N, 1e6);
            for (int restart = 0; cur.cost > B && elapsed() < TL * 0.97; ++restart) {
                State attempt = cur;
                if (restart % 3 == 1) {
                    const auto &p = seeds[rng.range(seeds.size())].second;
                    if (validOrder(p))
                        attempt.init(p);
                }
                budgetPhase(attempt, rng, min(TL * 0.97, elapsed() + TL * 0.065));
                if (attempt.cost < cur.cost)
                    cur = std::move(attempt);
                if (cur.cost > B)
                    frontierSearch(cur, rng, 7, 1 + rng.range(5), 1e10, TL * 0.97);
            }
        }
        offerBest(cur);
        if (mode == "anneal") {
            if ((double)cur.cost / B >= V32_GATE) V32_MU = V32_MUARG;
            if (VERBOSE) fprintf(stderr, "GATE0 %.4f\n", (double)cur.cost / B);
            anneal(cur, rng, TL * 0.72, 0.7);
            cur = BEST.p.empty() ? cur : BEST;
            exchangeSearch(cur, rng, TL * 0.85);
            cur = BEST.p.empty() ? cur : BEST;
            if (VERBOSE) fprintf(stderr, "GATE1 %.4f\n", (double)cur.cost / B);
            int sub = (double)cur.cost / B >= V32_GATE ? V32_SUB : 0;
            for (int it = 0; elapsed() < TL * 0.90; ++it) {
                if (sub == 1 || (sub == 2 && it % 4 == 3)) { subsetRepair(cur, rng, 10, TL * .90); continue; }
                if (it % 3 == 0)
                    frontierSearch(cur, rng, 7, 1 + rng.range(5), 1, TL * 0.90);
                else if (it % 3 == 1)
                    mergeChains(cur, rng, 0, N, 1);
                else
                    assignFragments(cur, rng, 1 + rng.range(4), 1);
            }
            anneal(cur, rng, TL * 0.97, 0.12);
        } else if (mode == "temper")
            temper(cur, rng, TL * 0.93);
        State s = BEST.p.empty() ? cur : BEST;
        polish(s, TL);
    }
    const vector<int> &out = BEST.p.empty() ? cur.p : BEST.p;
    string buf;
    for (int k = 0; k < N; k++) {
        buf += to_string(out[k] + 1);
        buf += k + 1 < N ? ' ' : '\n';
    }
    fputs(buf.c_str(), stdout);
    if (VERBOSE) fprintf(stderr, "SUB calls=%ld wins=%ld\n", SUBC, SUBW);
    if (VERBOSE)
        fprintf(stderr, "final F=%.6f points~%.6f time=%.2f\n", BEST_F,
                100.0 * exp(BEST_F) * (U > 0 ? 1.0 / U : 1.0), elapsed());
    return 0;
}
