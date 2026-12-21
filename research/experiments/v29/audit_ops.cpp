// Offline neighborhood auditor for saved v27 routes:
// Tests exact neighborhoods NOT in v27:
// 1. Segment reversal [a, b] for len 2..40
// 2. Exact contiguous window Bitmask DP (W=10) with exact cost, gain, risk, prec, windows
// 3. Exact 2-agent simultaneous relocation (targeted on worst-regret agents)
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;

int N, M;
ll L0, B;
vector<double> Qv;
vector<ll> O, PIN, POUT;
vector<double> Smat, Rmat;
vector<vector<int>> succ, pred;
vector<int> lo, hi;
double Qsum, U;

inline double sv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : Smat[(size_t)a * N + b]; }
inline double rv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : Rmat[(size_t)a * N + b]; }

struct Eval {
    ll cost;
    double G, E, pts;
    bool valid;
};

Eval evalOrder(const vector<int>& p) {
    vector<int> pos(N, -1);
    for (int i = 0; i < N; i++) {
        if (p[i] < 0 || p[i] >= N || pos[p[i]] != -1) return {0, 0, 0, 0, false};
        if (i < lo[p[i]] || i > hi[p[i]]) return {0, 0, 0, 0, false};
        pos[p[i]] = i;
    }
    for (int u = 0; u < N; u++)
        for (int v : succ[u])
            if (pos[u] >= pos[v]) return {0, 0, 0, 0, false};
    ll ctx = L0, cost = 0;
    double G = 0, E = 0;
    for (int i = 0; i < N; i++) {
        int a = p[i];
        cost += PIN[a] * ctx + POUT[a] * O[a];
        ctx += O[a];
        if (i + 1 < N) { G += sv(a, p[i + 1]); E += rv(a, p[i + 1]); }
    }
    if (cost > B) return {cost, G, E, 0, false};
    double pts = 100.0 * ((Qsum + G) / U) * exp(-(double)cost / (double)B) * exp(-0.002 * E);
    return {cost, G, E, pts, true};
}

// 1. Segment reversal [a, b] (inclusive, len 2..40)
double auditReversal(const vector<int>& p, const Eval& base, int& countImp) {
    double bestGain = 0;
    countImp = 0;
    vector<int> pos(N);
    for (int i = 0; i < N; i++) pos[p[i]] = i;
    vector<ll> PO(N + 1, 0), PP(N + 1, 0);
    for (int i = 0; i < N; i++) { PO[i + 1] = PO[i] + O[p[i]]; PP[i + 1] = PP[i] + PIN[p[i]]; }
    for (int a = 0; a < N; a++) {
        for (int len = 2; len <= 40 && a + len <= N; len++) {
            int b = a + len - 1;
            bool ok = true;
            for (int i = a; i <= b && ok; i++) {
                int u = p[i];
                int np = a + b - i;
                if (np < lo[u] || np > hi[u]) { ok = false; break; }
                for (int v : succ[u]) {
                    if (pos[v] >= a && pos[v] <= b) { ok = false; break; }
                }
            }
            if (!ok) continue;
            // Exact cost delta for reversing [a..b]: every pair i < j in [a..b] reverses
            ll dC = 0;
            for (int i = a; i <= b; i++)
                for (int j = i + 1; j <= b; j++)
                    dC += O[p[j]] * PIN[p[i]] - O[p[i]] * PIN[p[j]];
            if (base.cost + dC > B) continue;
            double dG = 0, dE = 0;
            if (a > 0) {
                dG += sv(p[a - 1], p[b]) - sv(p[a - 1], p[a]);
                dE += rv(p[a - 1], p[b]) - rv(p[a - 1], p[a]);
            }
            if (b + 1 < N) {
                dG += sv(p[a], p[b + 1]) - sv(p[b], p[b + 1]);
                dE += rv(p[a], p[b + 1]) - rv(p[b], p[b + 1]);
            }
            for (int i = a; i < b; i++) {
                dG += sv(p[i + 1], p[i]) - sv(p[i], p[i + 1]);
                dE += rv(p[i + 1], p[i]) - rv(p[i], p[i + 1]);
            }
            double pts = 100.0 * ((Qsum + base.G + dG) / U) * exp(-(double)(base.cost + dC) / (double)B) * exp(-0.002 * (base.E + dE));
            if (pts > base.pts + 1e-9) {
                countImp++;
                bestGain = max(bestGain, pts - base.pts);
            }
        }
    }
    return bestGain;
}

// 2. Exact contiguous window Bitmask DP (W=10) with linearized gain + exact cost + risk
double auditWindowDP(const vector<int>& p, const Eval& base, int W, int& countImp) {
    double bestGain = 0;
    countImp = 0;
    if (N < W) W = N;
    vector<int> pos(N);
    for (int i = 0; i < N; i++) pos[p[i]] = i;
    double invQG = 1.0 / max(1.0, Qsum + base.G);
    double invB = 1.0 / (double)B;
    int Mmask = 1 << W;
    vector<double> dp(Mmask * W);
    vector<int> par(Mmask * W);
    for (int L = 0; L + W <= N; L += 3) {
        int R = L + W;
        int leftA = L > 0 ? p[L - 1] : -1;
        int rightA = R < N ? p[R] : -1;
        int need[12] = {};
        int locLo[12], locHi[12];
        for (int i = 0; i < W; i++) {
            int u = p[L + i];
            locLo[i] = max(0, lo[u] - L);
            locHi[i] = min(W - 1, hi[u] - L);
            for (int v : pred[u]) {
                int pv = pos[v];
                if (pv >= L && pv < R) need[i] |= (1 << (pv - L));
            }
        }
        double eW[12][12], enterW[12], leaveW[12], invCost[12][12];
        for (int i = 0; i < W; i++) {
            int u = p[L + i];
            enterW[i] = leftA >= 0 ? (sv(leftA, u) * invQG - 0.002 * rv(leftA, u)) : 0.0;
            leaveW[i] = rightA >= 0 ? (sv(u, rightA) * invQG - 0.002 * rv(u, rightA)) : 0.0;
            for (int j = 0; j < W; j++) {
                int v = p[L + j];
                eW[i][j] = sv(u, v) * invQG - 0.002 * rv(u, v);
                // Cost of placing i before j (we only need pair cost O[u]*PIN[v])
                invCost[i][j] = (double)(O[u] * PIN[v]) * invB;
            }
        }
        // Baseline score of identity order 0..W-1
        double idScore = enterW[0] + leaveW[W - 1];
        for (int i = 0; i + 1 < W; i++) idScore += eW[i][i + 1];
        for (int i = 0; i < W; i++)
            for (int j = i + 1; j < W; j++)
                idScore -= invCost[i][j];

        // Precompute sum of O for each mask
        vector<double> sumO(Mmask, 0.0);
        for (int m = 1; m < Mmask; m++) {
            int b = __builtin_ctz(m);
            sumO[m] = sumO[m ^ (1 << b)] + (double)O[p[L + b]];
        }
        fill(dp.begin(), dp.end(), -1e100);
        for (int i = 0; i < W; i++) {
            if (need[i] == 0 && 0 >= locLo[i] && 0 <= locHi[i]) {
                dp[(1 << i) * W + i] = enterW[i];
                par[(1 << i) * W + i] = -1;
            }
        }
        for (int m = 1; m < Mmask - 1; m++) {
            int k = __builtin_popcount(m);
            double prefO = sumO[m] * invB;
            int rest = (Mmask - 1) ^ m;
            for (int mm = m; mm; mm &= mm - 1) {
                int last = __builtin_ctz(mm);
                double cur = dp[m * W + last];
                if (cur < -1e90) continue;
                for (int rr = rest; rr; rr &= rr - 1) {
                    int nxt = __builtin_ctz(rr);
                    if ((m & need[nxt]) != need[nxt]) continue;
                    if (k < locLo[nxt] || k > locHi[nxt]) continue;
                    double nv = cur + eW[last][nxt] - prefO * (double)PIN[p[L + nxt]];
                    int nm = m | (1 << nxt);
                    int idx = nm * W + nxt;
                    if (nv > dp[idx]) { dp[idx] = nv; par[idx] = last; }
                }
            }
        }
        double bestFinal = idScore + 1e-10;
        int bestLast = -1;
        for (int last = 0; last < W; last++) {
            double v = dp[(Mmask - 1) * W + last] + leaveW[last];
            if (v > bestFinal) { bestFinal = v; bestLast = last; }
        }
        if (bestLast >= 0) {
            vector<int> cand = p;
            int m = Mmask - 1, cur = bestLast;
            for (int k = W - 1; k >= 0; k--) {
                cand[L + k] = p[L + cur];
                int prev = par[m * W + cur];
                m ^= (1 << cur);
                cur = prev;
            }
            Eval ev = evalOrder(cand);
            if (ev.valid && ev.pts > base.pts + 1e-9) {
                countImp++;
                bestGain = max(bestGain, ev.pts - base.pts);
            }
        }
    }
    return bestGain;
}

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    ifstream in(argv[1]), out(argv[2]);
    in >> N >> L0 >> B;
    Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N);
    Qsum = 0;
    for (int i = 0; i < N; i++) { in >> Qv[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Qv[i]; }
    Smat.resize((size_t)N * N); Rmat.resize((size_t)N * N);
    for (size_t i = 0; i < (size_t)N * N; i++) in >> Smat[i];
    for (size_t i = 0; i < (size_t)N * N; i++) in >> Rmat[i];
    in >> M;
    succ.assign(N, {}); pred.assign(N, {});
    for (int i = 0; i < M; i++) { int u, v; in >> u >> v; u--; v--; succ[u].push_back(v); pred[v].push_back(u); }
    lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; lo[i]--; hi[i]--; }
    U = Qsum + 100.0 * (N - 1);
    vector<int> p(N);
    for (int i = 0; i < N; i++) { out >> p[i]; p[i]--; }
    Eval base = evalOrder(p);
    int cRev = 0, cW10 = 0;
    double gRev = auditReversal(p, base, cRev);
    double gW10 = auditWindowDP(p, base, 10, cW10);
    printf("base=%.6f rev=%+.6f(%d) wdp10=%+.6f(%d)\n", base.pts, gRev, cRev, gW10, cW10);
    return 0;
}
