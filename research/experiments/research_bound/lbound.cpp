// Window-aware Lagrangian upper bound on the points any valid route can score.
//
// Points = 100 (Q+G)/U * exp(-C/B) * exp(-0.002 E), so
//   log F = log(100/U) + log(Q+G) - C/B - 0.002 E.
// 1. Tangent:   log(Q+G) <= log tau + (Q+G)/tau - 1 for every tau > 0.
// 2. Budget:    for nu >= 0 and any valid route, -C/B <= -(1+nu) C/B + nu.
// 3. Cost:      C(p) >= Cc + sum_k nodeC(k, p_k) for every valid order p (two position-dependent
//               lower bounds, mixed by eta, see costTables()).
// 4. Path:      a valid order is a path through the layered graph whose layer k holds the agents
//               whose (propagated) window contains k. Arcs a->b skip pairs where b must precede a and
//               immediate 2-cycles a->b->a are excluded. "Each agent exactly once" is relaxed with
//               multipliers lambda_a, giving a longest-path problem over N layers.
// Every (tau, nu, lambda) gives a valid bound; subgradient descent searches for a small one.
//
// usage: lbound INSTANCE [ROUTE] [--iters K] [--theta T] [--eta H] [--brute] [--quiet]
// prints one CSV line: see header() below.
#include <algorithm>
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
typedef long long ll;
static const ll INFLL = (ll)4e18;
static const double NEG = -1e30;
static const int MAXN = 512;

// ---------------------------------------------------------------- input
static vector<char> buf;
static size_t bp = 0;
static void skipWs() { while (bp < buf.size() && (buf[bp] == ' ' || buf[bp] == '\n' || buf[bp] == '\r' || buf[bp] == '\t')) bp++; }
static double nextD() { skipWs(); char *e; double v = strtod(buf.data() + bp, &e); bp = e - buf.data(); return v; }
static ll nextLL() { skipWs(); char *e; ll v = strtoll(buf.data() + bp, &e, 10); bp = e - buf.data(); return v; }

static int N, M;
static ll L0, B;
static vector<double> Qv, S, R;
static vector<ll> LEN, PIN, POUT;
static vector<int> lo, hi, lo0, hi0;
static vector<pair<int, int>> EDGES;
static vector<bitset<MAXN>> ANC; // ANC[v][u]: u must precede v
static double Qsum, U;

static bool readInstance(const char *path) {
	FILE *f = fopen(path, "rb");
	if (!f) return false;
	fseek(f, 0, SEEK_END);
	long sz = ftell(f);
	fseek(f, 0, SEEK_SET);
	buf.assign(sz + 1, 0);
	if (fread(buf.data(), 1, sz, f) != (size_t)sz) return false;
	fclose(f);
	N = (int)nextLL(); L0 = nextLL(); B = nextLL();
	Qv.resize(N); LEN.resize(N); PIN.resize(N); POUT.resize(N);
	Qsum = 0;
	for (int i = 0; i < N; i++) { Qv[i] = nextD(); LEN[i] = nextLL(); PIN[i] = nextLL(); POUT[i] = nextLL(); Qsum += Qv[i]; }
	S.resize((size_t)N * N); R.resize((size_t)N * N);
	for (auto &x : S) x = nextD();
	for (auto &x : R) x = nextD();
	M = (int)nextLL();
	EDGES.resize(M);
	for (auto &e : EDGES) { e.first = (int)nextLL() - 1; e.second = (int)nextLL() - 1; }
	lo.resize(N); hi.resize(N);
	for (int i = 0; i < N; i++) { lo[i] = (int)nextLL() - 1; hi[i] = (int)nextLL() - 1; }
	lo0 = lo; hi0 = hi;
	U = Qsum + 100.0 * (N - 1);
	return N >= 2 && N <= 500;
}

// ---------------------------------------------------------------- exact scoring
static bool validOrder(const vector<int> &p, bool checkBudget) {
	vector<int> pos(N, -1);
	for (int k = 0; k < N; k++) {
		int a = p[k];
		if (a < 0 || a >= N || pos[a] >= 0) return false;
		if (k < lo0[a] || k > hi0[a]) return false;
		pos[a] = k;
	}
	for (auto &e : EDGES) if (pos[e.first] >= pos[e.second]) return false;
	if (checkBudget) {
		ll ctx = L0, c = 0;
		for (int a : p) { c += PIN[a] * ctx + POUT[a] * LEN[a]; ctx += LEN[a]; }
		if (c > B) return false;
	}
	return true;
}
static ll fullCost(const vector<int> &p) {
	ll ctx = L0, c = 0;
	for (int a : p) { c += PIN[a] * ctx + POUT[a] * LEN[a]; ctx += LEN[a]; }
	return c;
}
static long double points(const vector<int> &p, long double *G = nullptr, long double *E = nullptr) {
	long double g = 0, e = 0;
	for (int k = 0; k + 1 < N; k++) { g += S[(size_t)p[k] * N + p[k + 1]]; e += R[(size_t)p[k] * N + p[k + 1]]; }
	if (G) *G = g;
	if (E) *E = e;
	long double c = (long double)fullCost(p);
	return 100.0L * (Qsum + g) / U * expl(-c / B) * expl(-0.002L * e);
}

// ---------------------------------------------------------------- precedence and windows
// Hall intervals (bounds consistency of "all positions distinct"): if the windows of exactly
// y-x+1 agents lie inside [x,y], those agents fill [x,y], so any other agent whose window starts
// (ends) inside [x,y] must start after y (end before x).
static bool hallPass = true;
static int hallChanges = 0;
static bool hallTighten() {
	bool changed = false;
	for (int x = 0; x < N; x++) {
		// agents with lo >= x, bucketed by hi
		vector<int> byHi(N, 0);
		for (int a = 0; a < N; a++) if (lo[a] >= x && hi[a] < N) byHi[hi[a]]++;
		int inside = 0;
		for (int y = x; y < N; y++) {
			inside += byHi[y];
			if (inside > y - x + 1) return changed; // infeasible; let the caller detect lo > hi later
			if (inside == y - x + 1) {
				for (int b = 0; b < N; b++) {
					bool in = lo[b] >= x && hi[b] <= y;
					if (in) continue;
					if (lo[b] >= x && lo[b] <= y && hi[b] > y) { lo[b] = y + 1; changed = true; hallChanges++; }
					else if (hi[b] >= x && hi[b] <= y && lo[b] < x) { hi[b] = x - 1; changed = true; hallChanges++; }
				}
			}
		}
	}
	return changed;
}

static bool closure() {
	vector<vector<int>> succ(N);
	vector<int> indeg(N, 0), topo;
	for (auto &e : EDGES) { succ[e.first].push_back(e.second); indeg[e.second]++; }
	for (int i = 0; i < N; i++) if (!indeg[i]) topo.push_back(i);
	for (size_t i = 0; i < topo.size(); i++)
		for (int v : succ[topo[i]]) if (--indeg[v] == 0) topo.push_back(v);
	if ((int)topo.size() != N) return false;
	ANC.assign(N, bitset<MAXN>());
	for (int u : topo)
		for (int v : succ[u]) { ANC[v] |= ANC[u]; ANC[v][u] = 1; }
	// Same counting rules as the solver's propagateWindows, iterated to a fixpoint.
	for (int round = 0; round < 200; round++) {
		bool changed = hallPass && hallTighten();
		for (int u = 0; u < N; u++) { // deadlines: descendants of u need distinct positions after u
			vector<int> hs;
			for (int v = 0; v < N; v++) if (ANC[v][u]) hs.push_back(hi[v]);
			sort(hs.begin(), hs.end());
			int best = hi[u];
			for (size_t k = 0; k < hs.size(); k++) best = min(best, hs[k] - (int)(k + 1));
			if (best < hi[u]) { hi[u] = best; changed = true; }
		}
		for (int v = 0; v < N; v++) { // releases
			vector<int> ls;
			for (int u = 0; u < N; u++) if (ANC[v][u]) ls.push_back(lo[u]);
			sort(ls.rbegin(), ls.rend());
			int best = lo[v];
			for (size_t k = 0; k < ls.size(); k++) best = max(best, ls[k] + (int)(k + 1));
			if (best > lo[v]) { lo[v] = best; changed = true; }
		}
		if (!changed) break;
	}
	for (int i = 0; i < N; i++) if (lo[i] > hi[i]) return false;
	return true;
}
static inline bool mustPrecede(int u, int v) { return ANC[v][u]; }

// ---------------------------------------------------------------- cost lower bounds
// C(p) = Cconst + sum over pairs of (pin[later] * len[earlier]).
// Pair bound: each pair costs at least `low`, the cheaper feasible orientation; the other orientation
// costs d >= 0 extra. Base = Cconst + sum low, and C = Base + sum of d over pairs in their non-preferred
// orientation ("inverted"). For agent a at position k, with Pref_a = agents preferred before a:
//   cat1(a) = inverted pairs with the partner before a,  cat2(a) = inverted pairs with the partner after a.
// Every inverted pair is in cat1 of its later agent and cat2 of its earlier agent, so
//   sum_inverted d = sum_a [theta cat1(a) + (1-theta) cat2(a)].
// Lower-bound each by counting: at most |Pref_a that can precede position k| preferred agents fit before
// a, so at least k minus that many non-preferred agents are before a; window-forced agents are counted
// exactly; the rest take the cheapest d values.
// Own-context bound (eta): agent a at position k pays pin[a] * (L0 + lengths of the k agents before it),
// at least L0 + forced predecessors + the cheapest free lengths. Mix: C >= eta*A + (1-eta)*(Base + extra).
static ll Base, Cconst;
static vector<ll> DB;      // DB[a*N+b]: extra cost of "a before b"; INFLL if impossible
static vector<char> PREF;  // PREF[a*N+b]: preferred orientation is a before b
static vector<double> NODEC; // NODEC[k*N+a]: lower-bound cost share of agent a at position k; <0 => impossible
static double CC;          // constant part of the cost lower bound

static bool pairTables() {
	DB.assign((size_t)N * N, 0);
	PREF.assign((size_t)N * N, 0);
	Cconst = 0;
	for (int a = 0; a < N; a++) Cconst += L0 * PIN[a] + POUT[a] * LEN[a];
	Base = Cconst;
	for (int a = 0; a < N; a++)
		for (int b = a + 1; b < N; b++) {
			ll x = PIN[b] * LEN[a], y = PIN[a] * LEN[b]; // a before b, b before a
			bool fab = !mustPrecede(b, a) && lo[a] < hi[b];
			bool fba = !mustPrecede(a, b) && lo[b] < hi[a];
			if (!fab && !fba) return false;
			ll low = min(fab ? x : INFLL, fba ? y : INFLL);
			Base += low;
			DB[(size_t)a * N + b] = fab ? x - low : INFLL;
			DB[(size_t)b * N + a] = fba ? y - low : INFLL;
			bool aFirst = fab && x == low;
			PREF[(size_t)a * N + b] = aFirst;
			PREF[(size_t)b * N + a] = !aFirst;
		}
	return true;
}

static void costTables(double theta, double eta) {
	NODEC.assign((size_t)N * N, -1.0);
	CC = (1 - eta) * (double)Base;
	vector<int> byLen(N);
	iota(byLen.begin(), byLen.end(), 0);
	sort(byLen.begin(), byLen.end(), [](int x, int y) { return LEN[x] < LEN[y]; });
	for (int a = 0; a < N; a++) {
		// cat1 candidates: b not preferred before a, cost DB[b][a]; cat2: b preferred before a, cost DB[a][b]
		vector<pair<ll, int>> L1, L2;
		for (int b = 0; b < N; b++) {
			if (b == a) continue;
			if (PREF[(size_t)b * N + a]) L2.push_back({DB[(size_t)a * N + b], b});
			else L1.push_back({DB[(size_t)b * N + a], b});
		}
		sort(L1.begin(), L1.end());
		sort(L2.begin(), L2.end());
		const int pa = (int)L2.size();
		for (int k = lo[a]; k <= hi[a]; k++) {
			bool ok = true;
			double extra = 0;
			if (eta < 1) {
				int prefCanBefore = 0, f2 = 0;
				for (auto &x : L2) { if (lo[x.second] < k) prefCanBefore++; else f2++; }
				// cat1
				ll f1 = 0; double s1 = 0;
				for (auto &x : L1) if (hi[x.second] <= k) { if (x.first >= INFLL) ok = false; else s1 += (double)x.first; f1++; }
				ll need = max<ll>(0, (ll)(k - prefCanBefore) - f1);
				for (size_t i = 0; i < L1.size() && need > 0 && ok; i++) {
					int b = L1[i].second;
					if (hi[b] <= k || lo[b] >= k) continue;
					if (L1[i].first >= INFLL) break;
					s1 += (double)L1[i].first; need--;
				}
				if (need > 0) ok = false;
				// cat2
				double s2 = 0;
				for (auto &x : L2) if (lo[x.second] >= k) { if (x.first >= INFLL) ok = false; else s2 += (double)x.first; }
				ll need2 = max<ll>(0, (ll)pa - k + f1 - f2);
				for (size_t i = 0; i < L2.size() && need2 > 0 && ok; i++) {
					int b = L2[i].second;
					if (lo[b] >= k || hi[b] <= k) continue;
					if (L2[i].first >= INFLL) break;
					s2 += (double)L2[i].first; need2--;
				}
				if (need2 > 0) ok = false;
				extra = theta * s1 + (1 - theta) * s2;
			}
			double own = 0;
			if (eta > 0 && ok) {
				// forced before: hi[b] <= k or b must precede a; excluded: lo[b] >= k or a must precede b
				ll ctx = L0; int forced = 0;
				for (int b = 0; b < N; b++) {
					if (b == a) continue;
					if (hi[b] <= k || mustPrecede(b, a)) { ctx += LEN[b]; forced++; }
				}
				if (forced > k) ok = false;
				int need = k - forced;
				for (int i = 0; i < N && need > 0 && ok; i++) {
					int b = byLen[i];
					if (b == a || hi[b] <= k || mustPrecede(b, a) || lo[b] >= k || mustPrecede(a, b)) continue;
					ctx += LEN[b]; need--;
				}
				if (need > 0) ok = false;
				own = (double)PIN[a] * (double)ctx + (double)POUT[a] * (double)LEN[a];
			}
			if (ok) NODEC[(size_t)k * N + a] = eta * own + (1 - eta) * extra;
		}
	}
}

// ---------------------------------------------------------------- Lagrangian relaxation
struct PathResult { double value; vector<int> path; };
static vector<double> WT;   // WT[b*N+a] = arc weight a->b
static vector<char> ARC;    // ARC[a*N+b]: a->b allowed
static vector<double> NW;   // node weights NW[k*N+a]
static vector<short> P1, P2;

static void buildArcs() {
	ARC.assign((size_t)N * N, 0);
	for (int a = 0; a < N; a++)
		for (int b = 0; b < N; b++) {
			if (a == b || mustPrecede(b, a)) continue;
			// some k with k in window(a) and k+1 in window(b)
			if (max(lo[a], lo[b] - 1) > min(hi[a], hi[b] - 1)) continue;
			ARC[(size_t)a * N + b] = 1;
		}
}
static void arcWeights(double tau) {
	WT.assign((size_t)N * N, NEG);
	for (int a = 0; a < N; a++)
		for (int b = 0; b < N; b++)
			if (ARC[(size_t)a * N + b]) WT[(size_t)b * N + a] = S[(size_t)a * N + b] / tau - 0.002 * R[(size_t)a * N + b];
}

static bool twoCycle = true;
static int stallLimit = 20;
static double alphaMin = 2e-3;
static PathResult longestPath() {
	vector<double> b1(N), b2(N), n1(N), n2(N);
	vector<int> p1(N), np1(N), np2(N);
	P1.assign((size_t)N * N, -1);
	P2.assign((size_t)N * N, -1);
	for (int a = 0; a < N; a++) { b1[a] = NW[a]; b2[a] = NEG; p1[a] = -1; }
	vector<double> lab(N);
	for (int k = 0; k + 1 < N; k++) {
		const double *nw = &NW[(size_t)(k + 1) * N];
		for (int b = 0; b < N; b++) {
			if (nw[b] <= NEG / 2) { n1[b] = n2[b] = NEG; np1[b] = np2[b] = -1; continue; }
			const double *w = &WT[(size_t)b * N];
			double best = NEG, second = NEG;
			int ia = -1, ib = -1;
			for (int a = 0; a < N; a++) {
				double v = ((twoCycle && p1[a] == b) ? b2[a] : b1[a]) + w[a];
				if (v > second) {
					if (v > best) { second = best; ib = ia; best = v; ia = a; }
					else { second = v; ib = a; }
				}
			}
			n1[b] = best + nw[b]; np1[b] = ia;
			n2[b] = second + nw[b]; np2[b] = ib;
			if (best <= NEG / 2) { n1[b] = NEG; np1[b] = -1; }
			if (second <= NEG / 2) { n2[b] = NEG; np2[b] = -1; }
		}
		for (int b = 0; b < N; b++) {
			P1[(size_t)(k + 1) * N + b] = (short)np1[b];
			P2[(size_t)(k + 1) * N + b] = (short)np2[b];
		}
		b1.swap(n1); b2.swap(n2); p1 = np1;
	}
	PathResult r;
	int a = (int)(max_element(b1.begin(), b1.end()) - b1.begin());
	r.value = b1[a];
	if (r.value <= NEG / 2) return r;
	r.path.assign(N, -1);
	int label = 1;
	for (int k = N - 1; k >= 0; k--) {
		r.path[k] = a;
		if (k == 0) break;
		int pr = label == 1 ? P1[(size_t)k * N + a] : P2[(size_t)k * N + a];
		label = (twoCycle && P1[(size_t)(k - 1) * N + pr] == a) ? 2 : 1;
		a = pr;
	}
	return r;
}

struct BoundResult {
	double logUB = 1e300, tau = 0, nu = 0;
	int iters = 0;
	double coverage = 0, overlap = 0, pathAdj = 0, pathCost = 0;
	int cuts = 0;
	vector<int> walk;
};

// Subtour cuts. For any valid order and any agent set S, the order has at most |S|-1 links with
// both ends in S (it splits S into subpaths). Relaxed with multiplier mu_S >= 0: every link inside S
// costs mu_S and the bound gains mu_S (|S|-1). Cuts come from the loops of the relaxed walk.
static int secMaxLen = 0, secCap = 4000, secStart = 0;
static double secAlpha = 0.1;
struct Cut { bitset<MAXN> in; vector<int> mem; double mu = 0; int idle = 0; size_t h = 0; };

static BoundResult lagrangian(double tau0, double target, int maxIt, const vector<int> *ref, bool quiet) {
	BoundResult res;
	vector<double> lambda(N, 0.0);
	double nu = 0, tau = tau0, alpha = 1.0;
	int stall = 0;
	const double c0 = log(100.0 / U);
	vector<int> refNext(N, -1);
	if (ref) for (int k = 0; k + 1 < N; k++) refNext[(*ref)[k]] = (*ref)[k + 1];
	vector<Cut> pool;
	vector<size_t> seen;
	vector<double> PEN((size_t)N * N, 0.0);
	bool cutsStarted = false;
	for (int it = 0; it < maxIt; it++) {
		arcWeights(tau);
		double secConst = 0;
		if (!pool.empty()) {
			fill(PEN.begin(), PEN.end(), 0.0);
			for (auto &c : pool) {
				if (c.mu <= 0) continue;
				secConst += c.mu * ((double)c.mem.size() - 1);
				for (int a : c.mem)
					for (int b : c.mem) PEN[(size_t)a * N + b] += c.mu;
			}
			for (int a = 0; a < N; a++)
				for (int b = 0; b < N; b++)
					if (ARC[(size_t)a * N + b]) WT[(size_t)b * N + a] -= PEN[(size_t)a * N + b];
		}
		NW.assign((size_t)N * N, NEG);
		for (int k = 0; k < N; k++)
			for (int a = 0; a < N; a++) {
				double c = NODEC[(size_t)k * N + a];
				if (c >= 0) NW[(size_t)k * N + a] = -(1 + nu) * c / (double)B - lambda[a];
			}
		PathResult pr = longestPath();
		res.iters = it + 1;
		if (pr.value <= NEG / 2) { res.logUB = -1e300; return res; } // no path: no valid route exists
		double sl = accumulate(lambda.begin(), lambda.end(), 0.0);
		double D = c0 + log(tau) - 1 + Qsum / tau - (1 + nu) * CC / (double)B + nu + sl + secConst + pr.value;
		// path statistics
		vector<int> cnt(N, 0);
		double G = 0, adj = 0, cost = CC;
		int hits = 0;
		for (int k = 0; k < N; k++) {
			int a = pr.path[k];
			cnt[a]++;
			cost += NODEC[(size_t)k * N + a];
			if (k + 1 < N) {
				int b = pr.path[k + 1];
				G += S[(size_t)a * N + b];
				adj += S[(size_t)a * N + b] / tau - 0.002 * R[(size_t)a * N + b];
				hits += refNext[a] == b;
			}
		}
		if (D < res.logUB - 1e-12) {
			res.logUB = D; res.tau = tau; res.nu = nu; stall = 0;
			int once = 0;
			for (int a = 0; a < N; a++) once += cnt[a] == 1;
			res.coverage = once / (double)N;
			res.overlap = hits / (double)(N - 1);
			res.pathAdj = adj; res.pathCost = cost; res.walk = pr.path;
		} else if (++stall >= stallLimit) { alpha *= 0.5; stall = 0; }
		if (!quiet && (it % 25 == 0 || it == maxIt - 1))
			fprintf(stderr, "it %d D %.6f best %.6f gap %.4f%% tau %.3f nu %.4f alpha %.4g cover %.3f cuts %zu\n", it, D, res.logUB,
			        100 * (exp(res.logUB - target) - 1), tau, nu, alpha, res.coverage, pool.size());
		bool cutsOn = secMaxLen > 0 && (it >= secStart || alpha < 2 * alphaMin);
		if (cutsOn && !cutsStarted) { cutsStarted = true; alpha = max(alpha, secAlpha); stall = 0; }
		else if (alpha < alphaMin) break;
		// subgradients: lambda_a -> cnt-1, nu -> cost/B - 1
		double g2 = 0;
		for (int a = 0; a < N; a++) g2 += (double)(cnt[a] - 1) * (cnt[a] - 1);
		double gnu = cost / (double)B - 1;
		bool nuActive = nu > 0 || gnu > 0;
		if (nuActive) g2 += gnu * gnu;
		// separate new cuts from the walk's loops, then take cut subgradients
		if (cutsStarted) {
			vector<int> last(N, -1);
			for (int j = 0; j < N; j++) {
				int a = pr.path[j], i = last[a];
				last[a] = j;
				if (i < 0 || j - i > secMaxLen || (int)pool.size() >= secCap) continue;
				Cut c;
				for (int k = i; k < j; k++) c.in[pr.path[k]] = 1;
				c.h = hash<bitset<MAXN>>()(c.in);
				if (find(seen.begin(), seen.end(), c.h) != seen.end()) continue;
				for (int b = 0; b < N; b++) if (c.in[b]) c.mem.push_back(b);
				seen.push_back(c.h);
				pool.push_back(std::move(c));
			}
		}
		vector<double> gcut(pool.size(), 0.0);
		for (size_t s = 0; s < pool.size(); s++) {
			const auto &in = pool[s].in;
			int inside = 0;
			for (int k = 0; k + 1 < N; k++) inside += in[pr.path[k]] && in[pr.path[k + 1]];
			gcut[s] = inside - ((double)pool[s].mem.size() - 1);
			if (pool[s].mu > 0 || gcut[s] > 0) g2 += gcut[s] * gcut[s];
		}
		double gap = max(D - target, 1e-6);
		if (g2 > 0) {
			double step = alpha * gap / g2;
			for (int a = 0; a < N; a++) lambda[a] += step * (cnt[a] - 1);
			if (nuActive) nu = max(0.0, nu + step * gnu);
			for (size_t s = 0; s < pool.size(); s++) pool[s].mu = max(0.0, pool[s].mu + step * gcut[s]);
		}
		// drop cuts that stayed inactive
		for (size_t s = 0; s < pool.size();) {
			pool[s].idle = pool[s].mu > 0 ? 0 : pool[s].idle + 1;
			if (pool[s].idle > 60) {
				seen.erase(find(seen.begin(), seen.end(), pool[s].h));
				pool[s] = std::move(pool.back());
				pool.pop_back();
			} else s++;
		}
		res.cuts = (int)pool.size();
		// tangent point: move toward the relaxed path's own Q+G
		double t2 = max(1e-9, Qsum + G);
		tau += 0.5 * (t2 - tau);
	}
	return res;
}

// Volume algorithm (Barahona & Anbil 2000): the same dual, but subgradients come from an exponentially
// smoothed average of the walks (an approximate fractional primal), steps start from the best dual
// point found so far, and subtour cuts are priced on the smoothed arc flows.
static double volBeta = 0.1;
static bool useVolume = false;
static BoundResult volumeLagrangian(double tau0, double target, int maxIt, bool quiet) {
	BoundResult res;
	const double c0 = log(100.0 / U);
	vector<double> lam(N, 0.0), lamC(N, 0.0);
	double nu = 0, nuC = 0, tau = tau0, tauC = tau0, alpha = 0.5, Dc = 1e300;
	vector<Cut> pool;
	vector<double> muC; // centre multipliers of pool cuts
	vector<size_t> seen;
	vector<double> PEN((size_t)N * N, 0.0), Xbar((size_t)N * N, 0.0), cbar(N, 0.0);
	double costbar = 0, Gbar = 0;
	int nulls = 0;
	for (int it = 0; it < maxIt; it++) {
		// evaluate the trial point
		arcWeights(tau);
		double secConst = 0;
		if (!pool.empty()) {
			fill(PEN.begin(), PEN.end(), 0.0);
			for (auto &c : pool) {
				if (c.mu <= 0) continue;
				secConst += c.mu * ((double)c.mem.size() - 1);
				for (int a : c.mem)
					for (int b : c.mem) PEN[(size_t)a * N + b] += c.mu;
			}
			for (int a = 0; a < N; a++)
				for (int b = 0; b < N; b++)
					if (ARC[(size_t)a * N + b]) WT[(size_t)b * N + a] -= PEN[(size_t)a * N + b];
		}
		NW.assign((size_t)N * N, NEG);
		for (int k = 0; k < N; k++)
			for (int a = 0; a < N; a++) {
				double c = NODEC[(size_t)k * N + a];
				if (c >= 0) NW[(size_t)k * N + a] = -(1 + nu) * c / (double)B - lam[a];
			}
		PathResult pr = longestPath();
		res.iters = it + 1;
		if (pr.value <= NEG / 2) { res.logUB = -1e300; return res; }
		double sl = accumulate(lam.begin(), lam.end(), 0.0);
		double D = c0 + log(tau) - 1 + Qsum / tau - (1 + nu) * CC / (double)B + nu + sl + secConst + pr.value;
		vector<int> cnt(N, 0);
		double G = 0, cost = CC;
		for (int k = 0; k < N; k++) {
			cnt[pr.path[k]]++;
			cost += NODEC[(size_t)k * N + pr.path[k]];
			if (k + 1 < N) G += S[(size_t)pr.path[k] * N + pr.path[k + 1]];
		}
		// smoothed primal
		double bt = it == 0 ? 1.0 : volBeta;
		for (auto &x : Xbar) x *= 1 - bt;
		for (int k = 0; k + 1 < N; k++) Xbar[(size_t)pr.path[k] * N + pr.path[k + 1]] += bt;
		for (int a = 0; a < N; a++) cbar[a] = (1 - bt) * cbar[a] + bt * cnt[a];
		costbar = (1 - bt) * costbar + bt * cost;
		Gbar = (1 - bt) * Gbar + bt * G;
		// serious or null step
		if (D < Dc) {
			Dc = D; lamC = lam; nuC = nu; tauC = tau;
			muC.resize(pool.size());
			for (size_t s = 0; s < pool.size(); s++) muC[s] = pool[s].mu;
			alpha = min(1.0, alpha * 1.1); nulls = 0;
			if (D < res.logUB) {
				res.logUB = D; res.tau = tau; res.nu = nu; res.walk = pr.path;
				int once = 0;
				for (int a = 0; a < N; a++) once += cnt[a] == 1;
				res.coverage = once / (double)N;
			}
		} else if (++nulls >= stallLimit) { alpha *= 0.66; nulls = 0; }
		if (!quiet && (it % 50 == 0 || it == maxIt - 1))
			fprintf(stderr, "vol it %d D %.6f best %.6f gap %.4f%% alpha %.4g cuts %zu\n", it, D, res.logUB,
			        100 * (exp(res.logUB - target) - 1), alpha, pool.size());
		if (alpha < alphaMin) break;
		// new cuts from the walk's short loops (start with zero multiplier)
		if (secMaxLen > 0 && it >= secStart) {
			vector<int> last(N, -1);
			for (int j = 0; j < N; j++) {
				int a = pr.path[j], i = last[a];
				last[a] = j;
				if (i < 0 || j - i > secMaxLen || (int)pool.size() >= secCap) continue;
				Cut c;
				for (int k = i; k < j; k++) c.in[pr.path[k]] = 1;
				c.h = hash<bitset<MAXN>>()(c.in);
				if (find(seen.begin(), seen.end(), c.h) != seen.end()) continue;
				for (int b = 0; b < N; b++) if (c.in[b]) c.mem.push_back(b);
				seen.push_back(c.h);
				pool.push_back(std::move(c));
				muC.push_back(0.0);
			}
		}
		// subgradient at the smoothed primal, step from the centre
		double g2 = 0;
		for (int a = 0; a < N; a++) g2 += (cbar[a] - 1) * (cbar[a] - 1);
		double gnu = costbar / (double)B - 1;
		bool nuAct = nuC > 0 || gnu > 0;
		if (nuAct) g2 += gnu * gnu;
		vector<double> gcut(pool.size());
		for (size_t s = 0; s < pool.size(); s++) {
			double inside = 0;
			for (int a : pool[s].mem)
				for (int b : pool[s].mem) inside += Xbar[(size_t)a * N + b];
			gcut[s] = inside - ((double)pool[s].mem.size() - 1);
			if (muC[s] > 0 || gcut[s] > 0) g2 += gcut[s] * gcut[s];
		}
		if (g2 <= 0) break;
		double step = alpha * max(Dc - target, 1e-6) / g2;
		for (int a = 0; a < N; a++) lam[a] = lamC[a] + step * (cbar[a] - 1);
		nu = nuAct ? max(0.0, nuC + step * gnu) : nuC;
		for (size_t s = 0; s < pool.size(); s++) pool[s].mu = max(0.0, muC[s] + step * gcut[s]);
		tau = tauC + 0.5 * (max(1e-9, Qsum + Gbar) - tauC);
		res.cuts = (int)pool.size();
	}
	return res;
}

// ---------------------------------------------------------------- separate bound (Smith pairs + AP)
static double hungarianMax(const vector<double> &w, int n, vector<int> &match) {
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
	match.assign(n, -1);
	double tot = 0;
	for (int j = 1; j <= n; j++) { match[p[j] - 1] = j - 1; tot += w[(size_t)(p[j] - 1) * n + j - 1]; }
	return tot;
}
// returns log of the bound; also the AP value (adjacency part) at this tau
static double separateBound(double tau, double &apValue) {
	int n = N + 1; // dummy N closes the path into a cycle
	vector<double> w((size_t)n * n, -1e9);
	for (int a = 0; a < N; a++) {
		for (int b = 0; b < N; b++)
			if (ARC[(size_t)a * N + b]) w[(size_t)a * n + b] = S[(size_t)a * N + b] / tau - 0.002 * R[(size_t)a * N + b];
		if (lo[a] == 0) w[(size_t)N * n + a] = 0;
		if (hi[a] == N - 1) w[(size_t)a * n + N] = 0;
	}
	vector<int> match;
	apValue = hungarianMax(w, n, match);
	return log(100.0 / U) + log(tau) - 1 + Qsum / tau + apValue - (double)Base / (double)B;
}

// ---------------------------------------------------------------- main
static void header() {
	printf("id,N,ref_points,sep_ub,new_ub,sep_gap_pct,new_gap_pct,sep_adj_slack_pct,sep_cost_slack_pct,"
	       "tau_ref,tau,nu,coverage,overlap,iters,seconds,theta,eta,ref_costlb_slack_pct,hall_changes,win_sum_before,win_sum_after,cuts\n");
}

int main(int argc, char **argv) {
	if (argc < 2) { fprintf(stderr, "usage: lbound INSTANCE [ROUTE] [--iters K] [--theta T] [--eta H] [--brute]\n"); return 2; }
	if (!strcmp(argv[1], "--header")) { header(); return 0; }
	const char *inst = argv[1], *route = nullptr;
	int iters = 300;
	double theta = 0.5, eta = 0.0;
	bool brute = false, quiet = false;
	for (int i = 2; i < argc; i++) {
		string s = argv[i];
		if (s == "--iters") iters = atoi(argv[++i]);
		else if (s == "--theta") theta = atof(argv[++i]);
		else if (s == "--eta") eta = atof(argv[++i]);
		else if (s == "--brute") brute = true;
		else if (s == "--quiet") quiet = true;
		else if (s == "--no2cyc") twoCycle = false;
		else if (s == "--nohall") hallPass = false;
		else if (s == "--stall") stallLimit = atoi(argv[++i]);
		else if (s == "--sec") secMaxLen = atoi(argv[++i]);
		else if (s == "--seccap") secCap = atoi(argv[++i]);
		else if (s == "--secstart") secStart = atoi(argv[++i]);
		else if (s == "--volume") useVolume = true;
		else if (s == "--beta") volBeta = atof(argv[++i]);
		else if (s == "--secalpha") secAlpha = atof(argv[++i]);
		else if (s == "--amin") alphaMin = atof(argv[++i]);
		else route = argv[i];
	}
	auto t0 = chrono::steady_clock::now();
	if (!readInstance(inst)) { fprintf(stderr, "bad instance\n"); return 2; }
	if (!closure() || !pairTables()) { printf("%s,%d,0,0,0,,,,,,,,,,,,,\n", inst, N); return 0; }
	buildArcs();
	costTables(theta, eta);

	vector<int> ref;
	long double refPts = 0, Gref = 0, Eref = 0;
	if (route) {
		FILE *f = fopen(route, "r");
		if (!f) return 2;
		ref.resize(N);
		for (int &x : ref) { if (fscanf(f, "%d", &x) != 1) return 2; x--; }
		fclose(f);
		if (!validOrder(ref, true)) { fprintf(stderr, "reference route invalid\n"); return 3; }
		refPts = points(ref, &Gref, &Eref);
	}

	long double bruteOpt = -1;
	if (brute) {
		if (N > 9) return 2;
		vector<int> p(N);
		iota(p.begin(), p.end(), 0);
		ll legal = 0, bad = 0;
		do {
			if (!validOrder(p, false)) continue;
			legal++;
			// every legal order must be a path of the relaxation and obey the cost bound
			double lbc = CC;
			for (int k = 0; k < N; k++) {
				double c = NODEC[(size_t)k * N + p[k]];
				if (c < 0) { bad++; fprintf(stderr, "node (%d,%d) wrongly excluded\n", k, p[k]); }
				lbc += c;
				if (k + 1 < N && !ARC[(size_t)p[k] * N + p[k + 1]]) { bad++; fprintf(stderr, "arc wrongly excluded\n"); }
			}
			ll c = fullCost(p);
			if (lbc > (double)c + 1e-6 * (1 + (double)c)) { bad++; fprintf(stderr, "cost bound %.3f > cost %lld\n", lbc, c); }
			if (c <= B) {
				long double v = points(p);
				if (v > bruteOpt) { bruteOpt = v; ref = p; }
			}
		} while (next_permutation(p.begin(), p.end()));
		if (bad) { printf("BRUTE FAIL %s: %lld violations\n", inst, bad); return 1; }
		if (bruteOpt < 0) { printf("BRUTE none %s legal=%lld\n", inst, legal); return 0; }
		refPts = points(ref, &Gref, &Eref);
	}

	double tauRef = ref.empty() ? max(1.0, Qsum + 0.5 * 100 * (N - 1)) : max(1e-9, (double)(Qsum + Gref));
	double target = ref.empty() ? 0 : log((double)refPts);
	double ap = 0;
	double sepLog = separateBound(tauRef, ap);
	BoundResult br = useVolume ? volumeLagrangian(tauRef, target, iters, quiet)
	                           : lagrangian(tauRef, target, iters, ref.empty() ? nullptr : &ref, quiet);
	double newLog = min(br.logUB, sepLog + 1e9); // separate bound is reported, not mixed in
	double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();

	if (getenv("DUMPWALK")) {
		FILE *f = fopen(getenv("DUMPWALK"), "w");
		for (int a : br.walk) fprintf(f, "%d\n", a);
		fclose(f);
	}
	double sepPts = exp(sepLog), newPts = br.logUB < -1e200 ? 0 : exp(newLog);
	double adjSlack = 0, costSlack = 0;
	if (!ref.empty()) {
		double refAdj = (double)Gref / tauRef - 0.002 * (double)Eref;
		adjSlack = 100 * (ap - refAdj);
		costSlack = 100 * ((double)fullCost(ref) - (double)Base) / (double)B;
	}
	if (brute) {
		bool ok = newPts >= (double)bruteOpt * (1 - 1e-9) && sepPts >= (double)bruteOpt * (1 - 1e-9);
		printf("BRUTE %s %s opt=%.8Lf new=%.8f sep=%.8f gap=%.3f%%\n", ok ? "ok" : "FAIL", inst, bruteOpt, newPts, sepPts,
		       100 * (newPts / (double)bruteOpt - 1));
		return ok ? 0 : 1;
	}
	double refLB = CC;
	if (!ref.empty()) for (int k = 0; k < N; k++) refLB += NODEC[(size_t)k * N + ref[k]];
	long winBefore = 0, winAfter = 0;
	for (int a = 0; a < N; a++) { winBefore += hi0[a] - lo0[a] + 1; winAfter += hi[a] - lo[a] + 1; }
	printf("%s,%d,%.10Lf,%.10f,%.10f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.5f,%.4f,%.4f,%d,%.2f,%.3f,%.3f,%.4f,%d,%ld,%ld,%d\n", inst, N,
	       refPts, sepPts, newPts, refPts > 0 ? 100 * (sepPts / (double)refPts - 1) : 0.0,
	       refPts > 0 ? 100 * (newPts / (double)refPts - 1) : 0.0, adjSlack, costSlack, tauRef, br.tau, br.nu,
	       br.coverage, br.overlap, br.iters, secs, theta, eta,
	       ref.empty() ? 0.0 : 100 * ((double)fullCost(ref) - refLB) / (double)B, hallChanges, winBefore, winAfter, br.cuts);
	return 0;
}
