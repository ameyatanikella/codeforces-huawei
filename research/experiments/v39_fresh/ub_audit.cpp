#include <algorithm>
#include <bitset>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <numeric>
#include <queue>
#include <vector>
using namespace std;
using ll = long long;

// Min-cost bipartite matching (Hungarian) on n x n matrix a[i*n + j]
static double hungarian_max(const vector<double>& w, int n) {
    const double INF = 1e30;
    vector<double> u(n + 1, 0), v(n + 1, 0);
    vector<int> p(n + 1, 0), way(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        vector<double> minv(n + 1, INF);
        vector<char> used(n + 1, 0);
        do {
            used[j0] = 1;
            int i0 = p[j0], j1 = 0;
            double delta = INF;
            const double* row = &w[(size_t)(i0 - 1) * n];
            for (int j = 1; j <= n; ++j) if (!used[j]) {
                double cur = -row[j - 1] - u[i0] - v[j];
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            for (int j = 0; j <= n; ++j) {
                if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
    }
    double ans = 0;
    for (int j = 1; j <= n; ++j) ans += w[(size_t)(p[j] - 1) * n + (j - 1)];
    return ans;
}

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    ifstream in(argv[1]), out(argv[2]);
    int N; ll L0, B;
    in >> N >> L0 >> B;
    vector<double> Q(N);
    vector<ll> O(N), PIN(N), POUT(N);
    double Qsum = 0;
    for (int i = 0; i < N; i++) { in >> Q[i] >> O[i] >> PIN[i] >> POUT[i]; Qsum += Q[i]; }
    vector<double> S(N * N), R(N * N);
    for (int i = 0; i < N * N; i++) in >> S[i];
    for (int i = 0; i < N * N; i++) in >> R[i];
    int M; in >> M;
    vector<vector<int>> succ(N), pred(N);
    for (int i = 0; i < M; i++) { int a, b; in >> a >> b; succ[a-1].push_back(b-1); pred[b-1].push_back(a-1); }
    vector<int> lo(N), hi(N);
    for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; lo[i]--; hi[i]--; }

    vector<int> ord(N);
    for (int i = 0; i < N; i++) { out >> ord[i]; ord[i]--; }
    ll ctx = L0, cost = 0;
    double G = 0, E = 0;
    for (int k = 0; k < N; k++) {
        int a = ord[k];
        cost += PIN[a] * ctx + POUT[a] * O[a];
        ctx += O[a];
        if (k + 1 < N) { G += S[a * N + ord[k+1]]; E += R[a * N + ord[k+1]]; }
    }
    double U = Qsum + 100.0 * (N - 1);
    double curF = log((Qsum + G) / U) - (double)cost / B - 0.002 * E;
    double pts = 100.0 * exp(curF);
    double slope = 1.0 / (Qsum + G);

    // Transitive closure for forbidden arcs u->v (if v is ancestor of u, u cannot immediately precede v)
    vector<bitset<512>> anc(N);
    vector<int> indeg(N, 0);
    for (int u = 0; u < N; u++) for (int v : succ[u]) indeg[v]++;
    queue<int> q;
    for (int i = 0; i < N; i++) if (!indeg[i]) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : succ[u]) {
            anc[v] |= anc[u];
            anc[v].set(u);
            if (--indeg[v] == 0) q.push(v);
        }
    }
    // Tightened AP on link value (slope*S - 0.002*R), forbidding u->v if v in anc[u] or lo[u]+1 > hi[v] or hi[u]+1 < lo[v]
    int K = N + 1;
    vector<double> W(K * K, 0.0);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            bool forb = (i == j) || anc[i].test(j) || (lo[i] + 1 > hi[j]) || (hi[i] + 1 < lo[j]);
            W[i * K + j] = forb ? -1e6 : (slope * S[i * N + j] - 0.002 * R[i * N + j]);
        }
        W[i * K + N] = (hi[i] == N - 1) ? 0.0 : -1e6; // can end path
        W[N * K + i] = (lo[i] == 0) ? 0.0 : -1e6;     // can start path
    }
    W[N * K + N] = -1e6;
    double ap_link = hungarian_max(W, K);
    double cur_link = slope * G - 0.002 * E;
    double gap_link_pt = pts * (ap_link - cur_link);

    // Unconstrained Smith LB on Cost
    vector<int> idx(N); iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b) {
        return (__int128)PIN[a] * O[b] > (__int128)PIN[b] * O[a];
    });
    ctx = L0; ll c_lb = 0;
    for (int v : idx) { c_lb += PIN[v] * ctx + POUT[v] * O[v]; ctx += O[v]; }
    double gap_cost_pt = pts * ((double)(cost - c_lb) / B);

    // Window stats
    int w_active = 0; vector<int> widths;
    for (int i = 0; i < N; i++) { if (lo[i] > 0 || hi[i] < N - 1) w_active++; widths.push_back(hi[i] - lo[i] + 1); }
    sort(widths.begin(), widths.end());
    int w_med = widths[N / 2];

    printf("%3d %4d %4.2f %3d | %7.3f %5.3f %6.1f %5.1f | dLink=%6.3f dCost=%6.3f\n",
           N, M, (double)w_active / N, w_med, pts, (double)cost / B, G / max(1, N - 1), E, gap_link_pt, gap_cost_pt);
    return 0;
}
