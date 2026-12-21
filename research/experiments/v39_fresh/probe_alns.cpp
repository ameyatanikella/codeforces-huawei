#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <string>
#include <vector>
using namespace std;
using ll = long long;
using u64 = uint64_t;

struct RNG {
    u64 s;
    RNG(u64 x = 12345) : s(x * 2654435761ULL + 1) {}
    inline u64 next() { u64 x = s; x ^= x << 13; x ^= x >> 7; x ^= x << 17; return s = x; }
    inline int range(int n) { return (int)(((unsigned __int128)next() * n) >> 64); }
    inline double uni() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};

static int N;
static ll L0, B;
static double Qsum, U_norm, INV_B;
static vector<double> Qv, S_mat, R_mat;
static vector<ll> O, PIN, POUT;
static vector<int> lo, hi;
static vector<vector<int>> succ, pred;
static vector<array<u64, 8>> ancMask, descMask;

static inline double sv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : S_mat[a * N + b]; }
static inline double rv(int a, int b) { return (a < 0 || b < 0 || a >= N || b >= N) ? 0.0 : R_mat[a * N + b]; }

struct Eval {
    bool valid;
    ll cost;
    double G, E, F, pts;
};

static Eval evaluate(const vector<int>& p) {
    vector<int> pos(N, -1);
    for (int i = 0; i < N; i++) {
        int v = p[i];
        if (v < 0 || v >= N || pos[v] != -1 || i < lo[v] || i > hi[v]) return {false, 0, 0, 0, -1e99, 0};
        pos[v] = i;
    }
    for (int u = 0; u < N; u++) for (int v : succ[u]) if (pos[u] >= pos[v]) return {false, 0, 0, 0, -1e99, 0};
    ll ctx = L0, cost = 0;
    double G = 0, E = 0;
    for (int i = 0; i < N; i++) {
        int a = p[i];
        cost += PIN[a] * ctx + POUT[a] * O[a];
        ctx += O[a];
        if (i + 1 < N) { G += sv(a, p[i+1]); E += rv(a, p[i+1]); }
    }
    if (cost > B) return {false, cost, G, E, -1e99, 0};
    double F = log((Qsum + G) / U_norm) - (double)cost * INV_B - 0.002 * E;
    return {true, cost, G, E, F, 100.0 * exp(F)};
}

// Fast exact local descent: 1-node relocate + block(1..4) relocate + 2-node swap (feasible only)
static void fastDescent(vector<int>& p, double& curF, ll& curCost, double& curG, double& curE) {
    vector<int> pos(N);
    vector<ll> PO(N + 1), PP(N + 1);
    auto rebuild = [&]() {
        PO[0] = 0; PP[0] = 0;
        for (int i = 0; i < N; i++) {
            pos[p[i]] = i;
            PO[i + 1] = PO[i] + O[p[i]];
            PP[i + 1] = PP[i] + PIN[p[i]];
        }
    };
    rebuild();
    bool improved = true;
    int passes = 0;
    while (improved && passes < 4) {
        improved = false;
        passes++;
        double invQG = 1.0 / max(1.0, Qsum + curG);
        // 1. Block relocate len 1..3
        for (int len = 1; len <= 3; len++) {
            for (int a = 0; a + len <= N; a++) {
                int b = a + len;
                int x = p[a], y = p[b - 1];
                int lo0 = 0, hi0 = N - len;
                for (int i = a; i < b; i++) {
                    int u = p[i];
                    lo0 = max(lo0, lo[u] - (i - a));
                    hi0 = min(hi0, hi[u] - (i - a));
                    for (int v : pred[u]) if (pos[v] < a) lo0 = max(lo0, pos[v] + 1);
                    for (int v : succ[u]) if (pos[v] >= b) hi0 = min(hi0, pos[v] - len);
                }
                if (lo0 > hi0) continue;
                int prevA = a > 0 ? p[a - 1] : -1, nextB = b < N ? p[b] : -1;
                double baseG = sv(prevA, x) + sv(y, nextB) - sv(prevA, nextB);
                double baseR = rv(prevA, x) + rv(y, nextB) - rv(prevA, nextB);
                ll blockO = PO[b] - PO[a], blockP = PP[b] - PP[a];
                int bestK = -1; double bestDF = 1e-11; ll bestDC = 0; double bestDG = 0, bestDR = 0;
                // Try inserting block right before index k (k in [lo0, hi0+len], k not in [a..b])
                for (int k = lo0; k <= hi0 + len; k++) {
                    if (k >= a && k <= b) continue;
                    int newPos = (k < a) ? k : (k - len);
                    if (newPos < lo0 || newPos > hi0) continue;
                    int preK = k > 0 ? p[k - 1] : -1, atK = k < N ? p[k] : -1;
                    double dG = sv(preK, x) + sv(y, atK) - sv(preK, atK) - baseG;
                    double dR = rv(preK, x) + rv(y, atK) - rv(preK, atK) - baseR;
                    ll dC;
                    if (k < a) {
                        ll midO = PO[a] - PO[k], midP = PP[a] - PP[k];
                        dC = blockO * midP - blockP * midO;
                    } else {
                        ll midO = PO[k] - PO[b], midP = PP[k] - PP[b];
                        dC = midO * blockP - midP * blockO;
                    }
                    if (curCost + dC > B) continue;
                    double dF = log((Qsum + curG + dG) / (Qsum + curG)) - (double)dC * INV_B - 0.002 * dR;
                    if (dF > bestDF) {
                        // Check shifted middle nodes windows & prec
                        bool ok = true;
                        if (k < a) {
                            for (int i = k; i < a; i++) if (i + len > hi[p[i]]) { ok = false; break; }
                        } else {
                            for (int i = b; i < k; i++) if (i - len < lo[p[i]]) { ok = false; break; }
                        }
                        if (ok) { bestDF = dF; bestK = k; bestDC = dC; bestDG = dG; bestDR = dR; }
                    }
                }
                if (bestK >= 0) {
                    if (bestK < a) rotate(p.begin() + bestK, p.begin() + a, p.begin() + b);
                    else rotate(p.begin() + a, p.begin() + b, p.begin() + bestK);
                    curCost += bestDC; curG += bestDG; curE += bestDR; curF += bestDF;
                    rebuild();
                    improved = true;
                }
            }
        }
    }
}

// Repair order toward target order p (EDF-guided topological repair, guaranteed feasible if instance feasible)
static vector<int> repairOrder(const vector<int>& target) {
    vector<int> rk(N);
    for (int i = 0; i < N; i++) rk[target[i]] = i;
    vector<int> indeg(N, 0);
    for (int u = 0; u < N; u++) for (int v : succ[u]) indeg[v]++;
    vector<char> used(N, 0);
    vector<int> out; out.reserve(N);
    for (int k = 0; k < N; k++) {
        // Must pick node with hi == k if any; otherwise min(hi) if tight; else smallest rk among lo<=k
        int best = -1, forced = -1;
        for (int v = 0; v < N; v++) {
            if (used[v] || indeg[v] > 0 || lo[v] > k) continue;
            if (hi[v] < k) return {};
            if (hi[v] == k) {
                if (forced >= 0) return {};
                forced = v;
            }
            if (best < 0 || rk[v] < rk[best]) best = v;
        }
        int pick = (forced >= 0) ? forced : best;
        if (pick < 0) return {};
        // Check if picking `pick` leaves a Hall violation for hi == k+1
        if (forced < 0 && k + 1 < N) {
            int cnt1 = 0, urg = -1;
            for (int v = 0; v < N; v++) if (!used[v] && hi[v] == k + 1) {
                cnt1++;
                if (indeg[v] == 0 && lo[v] <= k && (urg < 0 || rk[v] < rk[urg])) urg = v;
            }
            if (cnt1 >= 2 && urg >= 0) pick = urg;
        }
        used[pick] = 1;
        out.push_back(pick);
        for (int w : succ[pick]) indeg[w]--;
    }
    return out;
}

// Ruin-and-Recreate with Regret-2 exact global insertion!
static bool ruinAndRecreate(const vector<int>& base, vector<int>& out, RNG& rng, int mode, int K, double noiseScale, double slope) {
    // Choose K nodes to remove
    vector<char> rem(N, 0);
    vector<int> removed; removed.reserve(K);
    vector<int> pos(N);
    for (int i = 0; i < N; i++) pos[base[i]] = i;

    if (mode == 0) {
        // SISR: 2 or 3 adjacent strings of total length K
        int nStr = 1 + rng.range(3);
        int left = K;
        for (int s = 0; s < nStr && left > 0; s++) {
            int len = (s + 1 == nStr) ? left : max(2, rng.range(left - 1) + 1);
            int start = rng.range(max(1, N - len + 1));
            for (int i = start; i < min(N, start + len) && (int)removed.size() < K; i++) {
                int v = base[i];
                if (!rem[v]) { rem[v] = 1; removed.push_back(v); }
            }
            left = K - (int)removed.size();
        }
    } else if (mode == 1) {
        // Shaw / Related removal: seed u + most related in (pos, Smith ratio, S affinity)
        int u = rng.range(N);
        double logR_u = log((double)(PIN[u] + 1) / (double)(O[u] + 1));
        vector<pair<double, int>> rel;
        rel.reserve(N);
        double wPos = 0.5 + rng.uni();
        double wSm  = 0.5 + rng.uni();
        double wS   = 0.5 + rng.uni();
        for (int v = 0; v < N; v++) {
            double dp = abs(pos[u] - pos[v]) / (double)N;
            double ds = abs(logR_u - log((double)(PIN[v] + 1) / (double)(O[v] + 1))) * 0.25;
            double da = -max(sv(u, v), sv(v, u)) * 0.01;
            rel.push_back({wPos * dp + wSm * ds + wS * da, v});
        }
        sort(rel.begin(), rel.end());
        double pdet = 3.0 + rng.uni() * 4.0;
        while ((int)removed.size() < K) {
            int idx = (int)(pow(rng.uni(), pdet) * N);
            if (idx >= N) idx = N - 1;
            int v = rel[idx].second;
            if (!rem[v]) { rem[v] = 1; removed.push_back(v); }
        }
    } else {
        // Worst-edge incident removal (with randomization)
        vector<pair<double, int>> bad;
        for (int i = 0; i < N; i++) {
            int a = i > 0 ? base[i - 1] : -1, v = base[i], b = i + 1 < N ? base[i + 1] : -1;
            double e = slope * (sv(a, v) + sv(v, b)) - 0.002 * (rv(a, v) + rv(v, b));
            bad.push_back({e, v});
        }
        sort(bad.begin(), bad.end());
        double pdet = 2.5 + rng.uni() * 4.0;
        while ((int)removed.size() < K) {
            int idx = (int)(pow(rng.uni(), pdet) * N);
            if (idx >= N) idx = N - 1;
            int v = bad[idx].second;
            if (!rem[v]) { rem[v] = 1; removed.push_back(v); }
        }
    }

    // Build backbone partial tour
    vector<int> T; T.reserve(N);
    for (int v : base) if (!rem[v]) T.push_back(v);

    // Precompute prefix O and P on T
    int M = (int)T.size();
    vector<ll> PO(N + 1), PP(N + 1);
    vector<int> posT(N, -1);
    auto syncT = [&]() {
        M = (int)T.size();
        PO[0] = 0; PP[0] = 0;
        for (int i = 0; i < M; i++) {
            posT[T[i]] = i;
            PO[i + 1] = PO[i] + O[T[i]];
            PP[i + 1] = PP[i] + PIN[T[i]];
        }
    };
    syncT();

    // Regret-2 / Noisy insertion of all removed nodes!
    vector<int> unins = removed;
    bool useRegret = (rng.range(4) != 0);
    double blink = rng.range(3) == 0 ? 0.05 : 0.0;
    double winPenW = 0.002; // gentle window guidance during partial insertion

    while (!unins.empty()) {
        int remCnt = (int)unins.size();
        int chosenIdx = -1, chosenSlot = -1;
        double bestPriority = -1e99;

        // If !useRegret, just pick random node in unins (fast!)
        int startI = 0, endI = remCnt;
        if (!useRegret) {
            startI = rng.range(remCnt);
            endI = startI + 1;
        }

        for (int ui = startI; ui < endI; ui++) {
            int v = unins[ui];
            // Precedence bounds from already-inserted nodes in T
            int minSlot = 0, maxSlot = M;
            for (int u : pred[v]) if (posT[u] >= 0) minSlot = max(minSlot, posT[u] + 1);
            for (int w : succ[v]) if (posT[w] >= 0) maxSlot = min(maxSlot, posT[w]);
            // Also soft window range: final position of slot j is roughly j * N / (M+1), within [j, j + remCnt - 1]
            int wLo = max(minSlot, lo[v] - (remCnt - 1));
            int wHi = min(maxSlot, hi[v]);
            if (wLo > wHi) { wLo = minSlot; wHi = maxSlot; }
            if (wLo > wHi) return false;

            double b1 = -1e99, b2 = -1e99;
            int s1 = -1;
            ll ppTot = PP[M];
            for (int j = wLo; j <= wHi; j++) {
                if (blink > 0 && rng.uni() < blink && j != wLo) continue;
                int pre = j > 0 ? T[j - 1] : -1;
                int nxt = j < M ? T[j] : -1;
                double dG = sv(pre, v) + sv(v, nxt) - sv(pre, nxt);
                double dR = rv(pre, v) + rv(v, nxt) - rv(pre, nxt);
                ll dC = PIN[v] * (L0 + PO[j]) + O[v] * (ppTot - PP[j]);
                // Expected final index ~ j + (remCnt-1)*j/max(1,M)
                int estPos = j + (int)((ll)(remCnt - 1) * j / max(1, M));
                int wDist = max({0, lo[v] - estPos, estPos - hi[v]});
                double val = slope * dG - 0.002 * dR - (double)dC * INV_B - winPenW * wDist;
                if (noiseScale > 0) val += noiseScale * (rng.uni() - 0.5);
                if (val > b1) { b2 = b1; b1 = val; s1 = j; }
                else if (val > b2) { b2 = val; }
            }
            if (s1 < 0) return false;
            double prio = useRegret ? (b1 - (b2 > -1e90 ? b2 : b1 - 1.0)) : b1;
            if (prio > bestPriority) {
                bestPriority = prio;
                chosenIdx = ui;
                chosenSlot = s1;
            }
        }
        int v = unins[chosenIdx];
        T.insert(T.begin() + chosenSlot, v);
        unins.erase(unins.begin() + chosenIdx);
        syncT();
    }

    // Check validity; if window/prec broken, repair toward T
    Eval ev = evaluate(T);
    if (!ev.valid) {
        T = repairOrder(T);
        if (T.empty()) return false;
    }
    out = std::move(T);
    return true;
}

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    double TL = argc >= 4 ? atof(argv[3]) : 2.0;
    auto t0 = chrono::steady_clock::now();
    ifstream in(argv[1]), initF(argv[2]);
    in >> N >> L0 >> B;
    Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N);
    Qsum = 0;
    for (int i = 0; i < N; i++) { in >> Qv[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Qv[i]; }
    S_mat.resize(N * N); R_mat.resize(N * N);
    for (int i = 0; i < N * N; i++) in >> S_mat[i];
    for (int i = 0; i < N * N; i++) in >> R_mat[i];
    int M; in >> M;
    succ.assign(N, {}); pred.assign(N, {});
    for (int i = 0; i < M; i++) { int a, b; in >> a >> b; succ[a-1].push_back(b-1); pred[b-1].push_back(a-1); }
    lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; lo[i]--; hi[i]--; }
    for (int it = 0; it < N; it++) {
        bool ch = false;
        for (int u = 0; u < N; u++) for (int v : succ[u]) {
            if (lo[v] < lo[u] + 1) { lo[v] = lo[u] + 1; ch = true; }
            if (hi[u] > hi[v] - 1) { hi[u] = hi[v] - 1; ch = true; }
        }
        if (!ch) break;
    }
    U_norm = Qsum + 100.0 * (N - 1);
    INV_B = 1.0 / (double)B;

    vector<int> cur(N);
    for (int i = 0; i < N; i++) { initF >> cur[i]; cur[i]--; }
    Eval curEv = evaluate(cur);
    Eval bestEv = curEv;
    vector<int> best = cur;
    double startPts = curEv.pts;

    RNG rng(12345);
    int iters = 0, valids = 0, improves = 0, accepts = 0;
    double T_init = 0.004, T_end = 0.0001;
    while (true) {
        double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        if (sec >= TL) break;
        double frac = sec / TL;
        double Temp = T_init * pow(T_end / T_init, frac);
        iters++;
        int mode = rng.range(3);
        int K = 6 + rng.range(min(38, N / 6));
        double noise = (rng.range(2) ? 0.0 : 0.002 * rng.uni());
        double slope = 1.0 / max(1.0, Qsum + curEv.G);
        vector<int> cand;
        if (!ruinAndRecreate(cur, cand, rng, mode, K, noise, slope)) continue;
        Eval ev = evaluate(cand);
        if (!ev.valid) continue;
        valids++;
        // Fast local descent on promising candidates!
        if (ev.F > bestEv.F - 0.015) {
            fastDescent(cand, ev.F, ev.cost, ev.G, ev.E);
            ev = evaluate(cand);
        }
        if (!ev.valid) continue;
        double dF = ev.F - curEv.F;
        if (dF > 0 || rng.uni() < exp(dF / Temp)) {
            cur = std::move(cand);
            curEv = ev;
            accepts++;
        }
        if (ev.F > bestEv.F + 1e-12) {
            best = cur;
            bestEv = ev;
            improves++;
        }
        // Re-center on best occasionally
        if (iters % 200 == 0 && curEv.F < bestEv.F - 0.01) {
            cur = best; curEv = bestEv;
        }
    }
    printf("start=%7.4f -> end=%7.4f (d=%+7.4f) | it=%d val=%d acc=%d imp=%d\n",
           startPts, bestEv.pts, bestEv.pts - startPts, iters, valids, accepts, improves);
    return 0;
}
