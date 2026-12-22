// Upper bound on the points any valid order can score, for one instance.
//
// Points = 100 * (Q+G)/U * exp(-Cost/B) * exp(-0.002 E). Bound each part, ignoring
// precedence and windows (dropping constraints can only raise the maximum):
//   * Cost >= cost of the Smith-ratio order (exact minimum of 1||sum w_j C_j without constraints)
//   * log(Q+G) - 0.002 E: log is concave, so for any G0
//       log(Q+G) <= log(Q+G0) + (G - G0)/(Q+G0),
//     and max over paths of G/(Q+G0) - 0.002 E is at most a max-weight cycle cover on
//     agents + one dummy node (a Hamiltonian path plus the dummy is one such cover).
//     Minimise the resulting bound over a grid of G0.
// usage: bound < INSTANCE      prints: bound quality_ub cost_factor_ub risk_quality_ub
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <numeric>
#include <vector>
using namespace std;
using ll = long long;

static double hungarianMax(const vector<double>& w, int n) {   // max-weight assignment, w n*n
    const double INF = 1e18;
    vector<double> u(n + 1, 0), v(n + 1, 0), minv(n + 1);
    vector<int> p(n + 1, 0), way(n + 1, 0);
    vector<char> used(n + 1);
    for (int i = 1; i <= n; i++) {
        p[0] = i; int j0 = 0;
        fill(minv.begin(), minv.end(), INF); fill(used.begin(), used.end(), 0);
        do {
            used[j0] = 1; int i0 = p[j0], j1 = 0; double delta = INF;
            for (int j = 1; j <= n; j++) if (!used[j]) {
                double cur = -w[(size_t)(i0 - 1) * n + j - 1] - u[i0] - v[j];
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            for (int j = 0; j <= n; j++) if (used[j]) { u[p[j]] += delta; v[j] -= delta; } else minv[j] -= delta;
            j0 = j1;
        } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
    }
    double tot = 0;
    for (int j = 1; j <= n; j++) tot += w[(size_t)(p[j] - 1) * n + j - 1];
    return tot;
}

int main() {
    int N; ll L0, B;
    if (scanf("%d %lld %lld", &N, &L0, &B) != 3) return 1;
    vector<double> Q(N); vector<ll> O(N), pin(N), pout(N);
    double Qs = 0;
    for (int i = 0; i < N; i++) { scanf("%lf %lld %lld %lld", &Q[i], &O[i], &pin[i], &pout[i]); Qs += Q[i]; }
    vector<double> S((size_t)N * N), R((size_t)N * N);
    for (auto& x : S) scanf("%lf", &x);
    for (auto& x : R) scanf("%lf", &x);
    double U = Qs + 100.0 * (N - 1);

    // cost lower bound: Smith order
    vector<int> ord(N); iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return (__int128)pin[a] * O[b] > (__int128)pin[b] * O[a]; });
    ll ctx = L0, cmin = 0;
    for (int a : ord) { cmin += pin[a] * ctx + pout[a] * O[a]; ctx += O[a]; }
    double costF = exp(-(double)cmin / (double)B);

    if (N == 1 || U == 0) { printf("%.6f %.6f %.6f %.6f\n", 100 * costF * (U == 0 ? 1 : Qs / U), U == 0 ? 1 : Qs / U, costF, U == 0 ? 1 : Qs / U); return 0; }

    int n = N + 1;
    const double FORBID = -1e9;
    auto coverMax = [&](double a, double b) {   // max over covers of sum (a*S - b*R)
        vector<double> w((size_t)n * n, 0);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            double& x = w[(size_t)i * n + j];
            if (i == j) x = FORBID;
            else if (i < N && j < N) x = a * S[(size_t)i * N + j] - b * R[(size_t)i * N + j];
            else x = 0;
        }
        return hungarianMax(w, n);
    };
    double Gmax = coverMax(1, 0);
    double best = 1e300;   // bound on log(Q+G) - 0.002E
    for (int k = 0; k <= 24; k++) {
        double G0 = Gmax * k / 24.0;
        double QG0 = Qs + G0;
        if (QG0 <= 0) continue;
        double b = log(QG0) - G0 / QG0 + coverMax(1.0 / QG0, 0.002);
        best = min(best, b);
    }
    double qr = exp(best) / U;   // bound on quality * risk factor
    printf("%.6f %.6f %.6f %.6f\n", 100 * qr * costF, (Qs + Gmax) / U, costF, qr);
}
