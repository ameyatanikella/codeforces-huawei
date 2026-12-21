// Ruin-and-recreate prototype (SISR-style string removal + greedy exact reinsertion + annealing).
// Standalone research tool, not a submission.
//
// usage: rr INSTANCE START_ROUTE SECONDS [SEED]   -> final route on stdout, stats on stderr
// env:   RR_ORDER (0 mix, 1 original position, 2 tightest window first), RR_T0 (start temperature on F, default 1e-4), RR_T1 (end, default RR_T0/100),
//        RR_KMIN / RR_KMAX (agents removed per move, default 3 / 25), RR_LMAX (max string length, 12),
//        RR_CHECK=1 (recompute every accepted route from scratch and abort on any mismatch).
//
// F = log(Q+G) - Cost/B - 0.002 E, the log of the official points up to a constant.
// Reinsertion keeps windows exact: with r agents still to insert, an agent at partial index i ends
// at a final position in [i, i+r], so every partial route keeps lo <= i+r and hi >= i. At r = 0 the
// route is exactly window-feasible. Precedence is checked against agents already present; the
// budget prunes, because inserting an agent never lowers the cost.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <numeric>
#include <vector>
using namespace std;
using ll = long long;

static int N;
static ll L0, B;
static double Qs;
static vector<ll> O, PIN, POUT;
static vector<double> S, R;
static vector<vector<int>> succ, pred, related;
static vector<int> lo, hi;

struct RNG {
	uint64_t s;
	uint64_t next() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
	double uni() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
	int range(int n) { return (int)(((next() >> 32) * (uint64_t)(uint32_t)n) >> 32); }
};

static inline double sv(int a, int b) { return (a < 0 || b < 0) ? 0.0 : S[(size_t)a * N + b]; }
static inline double rv(int a, int b) { return (a < 0 || b < 0) ? 0.0 : R[(size_t)a * N + b]; }

// Exact evaluation; returns false if the route is invalid.
static bool evalRoute(const vector<int> &p, ll &cost, double &G, double &E) {
	vector<int> pos(N, -1);
	for (int k = 0; k < N; k++) {
		int a = p[k];
		if (a < 0 || a >= N || pos[a] >= 0 || k < lo[a] || k > hi[a]) return false;
		pos[a] = k;
	}
	for (int a = 0; a < N; a++)
		for (int b : succ[a]) if (pos[a] >= pos[b]) return false;
	ll ctx = L0;
	cost = 0, G = 0, E = 0;
	for (int k = 0; k < N; k++) {
		int a = p[k];
		cost += PIN[a] * ctx + POUT[a] * O[a];
		ctx += O[a];
		if (k + 1 < N) G += sv(a, p[k + 1]), E += rv(a, p[k + 1]);
	}
	return cost <= B;
}
static inline double Fval(ll cost, double G, double E) { return log(Qs + G) - (double)cost / (double)B - 0.002 * E; }

int main(int argc, char **argv) {
	if (argc < 4) { fprintf(stderr, "usage: rr INSTANCE START SECONDS [SEED]\n"); return 2; }
	auto T_START = chrono::steady_clock::now();
	auto elapsed = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - T_START).count(); };
	const double TL = atof(argv[3]);
	RNG rng{(argc > 4 ? strtoull(argv[4], nullptr, 10) : 1) * 2654435761ULL + 7};
	auto envd = [](const char *k, double d) { const char *v = getenv(k); return v ? atof(v) : d; };
	const double T0 = envd("RR_T0", 1e-4), T1 = envd("RR_T1", T0 / 100);
	const int KMIN = (int)envd("RR_KMIN", 3), LMAX = (int)envd("RR_LMAX", 12);
	const bool CHECK = envd("RR_CHECK", 0) != 0;
	const int ORDER = (int)envd("RR_ORDER", 0); // 0 random/tightest mix, 1 original position, 2 tightest first

	ifstream in(argv[1]), st(argv[2]);
	in >> N >> L0 >> B;
	vector<double> Q(N);
	O.resize(N), PIN.resize(N), POUT.resize(N);
	Qs = 0;
	for (int i = 0; i < N; i++) in >> Q[i] >> O[i] >> PIN[i] >> POUT[i], Qs += Q[i];
	S.resize((size_t)N * N), R.resize((size_t)N * N);
	for (auto &x : S) in >> x;
	for (auto &x : R) in >> x;
	int M;
	in >> M;
	succ.assign(N, {}), pred.assign(N, {});
	for (int e = 0; e < M; e++) { int a, b; in >> a >> b; succ[a - 1].push_back(b - 1); pred[b - 1].push_back(a - 1); }
	lo.resize(N), hi.resize(N);
	for (int i = 0; i < N; i++) { in >> lo[i] >> hi[i]; lo[i]--, hi[i]--; }
	const int KMAX = (int)envd("RR_KMAX", min(25, max(KMIN, N / 4)));
	// related agents: strongest two-way gain partners
	related.assign(N, {});
	for (int a = 0; a < N; a++) {
		vector<int> c(N);
		iota(c.begin(), c.end(), 0);
		int k = min(N - 1, 10);
		partial_sort(c.begin(), c.begin() + k + 1, c.end(), [&](int x, int y) {
			double wx = x == a ? -1e9 : sv(a, x) + sv(x, a), wy = y == a ? -1e9 : sv(a, y) + sv(y, a);
			return wx > wy;
		});
		related[a].assign(c.begin(), c.begin() + k);
	}

	vector<int> cur(N);
	for (auto &x : cur) { st >> x; x--; }
	ll cCost;
	double cG, cE;
	if (!evalRoute(cur, cCost, cG, cE)) { fprintf(stderr, "start route invalid\n"); return 1; }
	double cF = Fval(cCost, cG, cE), bestF = cF, startF = cF;
	vector<int> best = cur, curPos(N);

	vector<char> removed(N);
	vector<int> part, rem, pidx(N);
	vector<ll> PO, PP;
	vector<int> PM, SM;
	long moves = 0, failed = 0, accepted = 0, improvedBest = 0;
	const double invB = 1.0 / (double)B;
	while (true) {
		double t = elapsed();
		if (t >= TL) break;
		double frac = t / TL, T = T0 * pow(T1 / T0, frac);
		moves++;
		for (int k = 0; k < N; k++) curPos[cur[k]] = k;
		// ---- ruin: strings around a seed agent and its related agents
		fill(removed.begin(), removed.end(), 0);
		rem.clear();
		int target = KMIN + rng.range(KMAX - KMIN + 1);
		int seed = rng.range(N);
		vector<int> centres = {seed};
		for (int x : related[seed]) centres.push_back(x);
		for (int ci = 0; ci < (int)centres.size() && (int)rem.size() < target; ci++) {
			if (ci > 0 && rng.range(2)) continue;
			int pc = curPos[centres[ci]];
			int len = 1 + rng.range(min(LMAX, target - (int)rem.size()));
			int st0 = max(0, min(N - len, pc - rng.range(len)));
			for (int k = st0; k < st0 + len; k++)
				if (!removed[cur[k]]) removed[cur[k]] = 1, rem.push_back(cur[k]);
		}
		part.clear();
		for (int a : cur) if (!removed[a]) part.push_back(a);
		// partial route bookkeeping
		ll cost = 0;
		double G = 0, E = 0;
		{
			ll ctx = L0;
			for (size_t k = 0; k < part.size(); k++) {
				int a = part[k];
				cost += PIN[a] * ctx + POUT[a] * O[a];
				ctx += O[a];
				if (k + 1 < part.size()) G += sv(a, part[k + 1]), E += rv(a, part[k + 1]);
			}
		}
		// ---- recreate: random order, or tightest windows first
		if (ORDER == 1) sort(rem.begin(), rem.end(), [&](int x, int y) { return curPos[x] < curPos[y]; });
		else if (ORDER == 2 || rng.range(10) < 3) sort(rem.begin(), rem.end(), [&](int x, int y) { return hi[x] - lo[x] < hi[y] - lo[y]; });
		else for (int i = (int)rem.size() - 1; i > 0; i--) swap(rem[i], rem[rng.range(i + 1)]);
		int r = (int)rem.size();
		bool ok = true;
		fill(pidx.begin(), pidx.end(), -1);
		for (size_t k = 0; k < part.size(); k++) pidx[part[k]] = (int)k;
		for (int v : rem) {
			int m = (int)part.size(), ra = r - 1;
			PO.assign(m + 1, L0), PP.assign(m + 1, 0);
			for (int k = 0; k < m; k++) PO[k + 1] = PO[k] + O[part[k]], PP[k + 1] = PP[k] + PIN[part[k]];
			PM.assign(m + 1, 1 << 29), SM.assign(m + 1, 1 << 29);
			for (int k = 0; k < m; k++) PM[k + 1] = min(PM[k], k - lo[part[k]]);
			for (int k = m - 1; k >= 0; k--) SM[k] = min(SM[k + 1], hi[part[k]] - k);
			int jmin = max(0, lo[v] - ra), jmax = min(m, hi[v]);
			for (int u : pred[v]) if (pidx[u] >= 0) jmin = max(jmin, pidx[u] + 1);
			for (int w : succ[v]) if (pidx[w] >= 0) jmax = min(jmax, pidx[w]);
			const double lq = log(Qs + G);
			double bestVal = -1e300;
			int bestJ = -1;
			double bdG = 0, bdE = 0;
			ll bdC = 0;
			for (int j = jmin; j <= jmax; j++) {
				if (PM[j] < -ra) break;   // an agent before j could no longer reach its lo
				if (SM[j] < 1) continue;  // an agent at/after j would pass its hi
				if (rng.range(100) == 0) continue; // blink
				int a = j > 0 ? part[j - 1] : -1, b = j < m ? part[j] : -1;
				double dG = sv(a, v) + sv(v, b) - sv(a, b), dE = rv(a, v) + rv(v, b) - rv(a, b);
				ll dC = PIN[v] * PO[j] + POUT[v] * O[v] + O[v] * (PP[m] - PP[j]);
				if (cost + dC > B) continue;
				double val = log(Qs + G + dG) - lq - (double)dC * invB - 0.002 * dE;
				if (val > bestVal) bestVal = val, bestJ = j, bdG = dG, bdE = dE, bdC = dC;
			}
			if (bestJ < 0) { ok = false; break; }
			part.insert(part.begin() + bestJ, v);
			for (int k = bestJ; k <= m; k++) pidx[part[k]] = k;
			cost += bdC, G += bdG, E += bdE, r--;
		}
		if (!ok) { failed++; continue; }
		double nF = Fval(cost, G, E);
		if (nF >= cF || rng.uni() < exp((nF - cF) / T)) {
			if (CHECK) {
				ll c2;
				double g2, e2;
				if (!evalRoute(part, c2, g2, e2) || c2 != cost || fabs(Fval(c2, g2, e2) - nF) > 1e-9) {
					fprintf(stderr, "CHECK FAILED at move %ld\n", moves);
					return 3;
				}
			}
			cur = part, cF = nF, accepted++;
			if (cF > bestF + 1e-12) bestF = cF, best = cur, improvedBest++;
		}
	}
	ll c;
	double g, e;
	if (!evalRoute(best, c, g, e)) { fprintf(stderr, "final invalid\n"); return 1; }
	for (int k = 0; k < N; k++) printf("%d%c", best[k] + 1, k + 1 < N ? ' ' : '\n');
	fprintf(stderr, "rr: moves=%ld failed=%ld accepted=%ld newbest=%ld startF=%.6f bestF=%.6f gain%%=%.4f\n", moves, failed,
			accepted, improvedBest, startF, bestF, 100 * (exp(bestF - startF) - 1));
}
