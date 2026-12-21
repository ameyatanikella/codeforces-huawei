// Offline probe: exact sliding-window permutation DP on a finished route.
// usage: wdp INSTANCE ROUTE K  -> prints old points, new points
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <vector>
using namespace std;
using ll = long long;
int N; ll L0, B; vector<double> Q; vector<ll> O, PI, PO; vector<vector<double>> S, R;
vector<vector<int>> pred; vector<int> lo, hi;
double points(const vector<int>& p, bool* ok = nullptr) {
    ll ctx = L0, c = 0; double g = 0, e = 0, qs = 0;
    for (int i = 0; i < N; i++) qs += Q[i];
    vector<int> pos(N);
    for (int k = 0; k < N; k++) pos[p[k]] = k;
    bool good = true;
    for (int k = 0; k < N; k++) {
        int a = p[k]; c += PI[a] * ctx + PO[a] * O[a]; ctx += O[a];
        if (k + 1 < N) g += S[a][p[k + 1]], e += R[a][p[k + 1]];
        if (k < lo[a] || k > hi[a]) good = false;
        for (int u : pred[a]) if (pos[u] >= k) good = false;
    }
    if (c > B) good = false;
    if (ok) *ok = good;
    double U = qs + 100.0 * (N - 1);
    return 100 * (U == 0 ? 1 : (qs + g) / U) * exp(-(double)c / B) * exp(-0.002 * e);
}
int main(int argc, char** argv) {
    ifstream in(argv[1]), rt(argv[2]); int K = atoi(argv[3]);
    in >> N >> L0 >> B; Q.resize(N); O.resize(N); PI.resize(N); PO.resize(N);
    for (int i = 0; i < N; i++) in >> Q[i] >> O[i] >> PI[i] >> PO[i];
    S.assign(N, vector<double>(N)); R = S;
    for (auto& r : S) for (auto& x : r) in >> x;
    for (auto& r : R) for (auto& x : r) in >> x;
    int M; in >> M; pred.assign(N, {});
    for (int i = 0; i < M; i++) { int a, b; in >> a >> b; pred[b - 1].push_back(a - 1); }
    lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; lo[i]--; hi[i]--; }
    vector<int> p(N); for (auto& x : p) { rt >> x; x--; }
    bool ok; double p0 = points(p, &ok);
    double qs = 0; for (double x : Q) qs += x;
    int improvedWindows = 0;
    for (int pass = 0; pass < 3; pass++) {
        bool any = false;
        for (int i = 0; i + 1 < N; i++) {
            int k = min(K, N - i);
            double G = 0; for (int t = 0; t + 1 < N; t++) G += S[p[t]][p[t + 1]];
            double inv = 1.0 / max(1.0, qs + G);
            vector<int> w(p.begin() + i, p.begin() + i + k);
            int left = i ? p[i - 1] : -1, right = i + k < N ? p[i + k] : -1;
            ll base = L0; for (int t = 0; t < i; t++) base += O[p[t]];
            // in-window predecessor masks
            vector<int> need(k, 0);
            for (int a = 0; a < k; a++) for (int u : pred[w[a]])
                for (int b = 0; b < k; b++) if (w[b] == u) need[a] |= 1 << b;
            int F = 1 << k; const double NEG = -1e300;
            vector<double> dp((size_t)F * k, NEG); vector<ll> osum(F, 0);
            for (int m = 1; m < F; m++) { int b = __builtin_ctz(m); osum[m] = osum[m & (m - 1)] + O[w[b]]; }
            auto val = [&](int x, int y) { return x < 0 || y < 0 ? 0.0 : S[x][y] * inv - 0.002 * R[x][y]; };
            vector<int> par((size_t)F * k, -1);
            for (int a = 0; a < k; a++) if (!need[a] && lo[w[a]] <= i && hi[w[a]] >= i)
                dp[(size_t)(1 << a) * k + a] = val(left, w[a]) - (double)(PI[w[a]] * base) / B;
            for (int m = 1; m < F; m++) {
                int pc = __builtin_popcount(m), slot = i + pc;
                for (int a = 0; a < k; a++) {
                    double v = dp[(size_t)m * k + a]; if (v == NEG) continue;
                    for (int b = 0; b < k; b++) {
                        if (m >> b & 1 || (need[b] & m) != need[b] || lo[w[b]] > slot || hi[w[b]] < slot) continue;
                        double nv = v + val(w[a], w[b]) - (double)(PI[w[b]] * (base + osum[m])) / B;
                        size_t id = (size_t)(m | 1 << b) * k + b;
                        if (nv > dp[id] + 1e-15) dp[id] = nv, par[id] = a;
                    }
                }
            }
            int best = -1; double bv = NEG;
            for (int a = 0; a < k; a++) { double v = dp[(size_t)(F - 1) * k + a]; if (v == NEG) continue; v += val(w[a], right); if (v > bv) bv = v, best = a; }
            if (best < 0) continue;
            vector<int> nw; int m = F - 1, a = best;
            while (a >= 0) { nw.push_back(w[a]); int pa = par[(size_t)m * k + a]; m ^= 1 << a; a = pa; }
            reverse(nw.begin(), nw.end());
            if (nw == w) continue;
            vector<int> q = p; copy(nw.begin(), nw.end(), q.begin() + i);
            bool ok2; double pq = points(q, &ok2);
            if (ok2 && pq > points(p) + 1e-12) { p = q; any = true; improvedWindows++; }
        }
        if (!any) break;
    }
    printf("%.10f %.10f %d %d\n", p0, points(p), improvedWindows, (int)ok);
}
