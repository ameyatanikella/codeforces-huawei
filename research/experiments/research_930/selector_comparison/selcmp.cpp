// Controlled group-selection comparison for exact-cost subset repair.
// Usage: selcmp INSTANCE ROUTE LABEL TIME_BUDGET CALL_BUDGET SEEDS
// Every arm starts from the same route, uses the same fragment length, k=10, cap=6,
// and the same budget (wall time or number of repair calls).
#define main dev_main
#include "dev.cpp"
#undef main
#include <fstream>
static double now() { return chrono::duration<double>(chrono::steady_clock::now() - T_START).count(); }
// Fragment [a, a+len) is free if none of its positions is marked; marking a-1..a+len keeps
// at least one fixed agent between any two selected fragments.
static bool freeAt(const vector<char> &used, int a, int len) {
	if (a < 0 || a + len > N) return false;
	for (int t = a; t < a + len; ++t) if (used[t]) return false;
	return true;
}
static void mark(vector<char> &used, vector<int> &slots, int a, int len) {
	slots.push_back(a);
	for (int t = max(0, a - 1); t <= min(N - 1, a + len); ++t) used[t] = 1;
}
// 0 = uniform random over the route, 1 = random inside one window of max(35, N/3) positions,
// 2 = guided: directed insertion value (linearised gain/risk/cost) at an already selected slot.
static vector<int> selectGroup(const State &s, RNG &rng, int sel, int k, int len) {
	vector<int> slots; vector<char> used(N, 0);
	if (sel <= 1) {
		int range = sel == 1 ? min(N, max(35, N / 3)) : N, begin = rng.range(max(1, N - range + 1));
		for (int t = 0; t < 8 * k && int(slots.size()) < k; ++t) {
			int a = begin + rng.range(range);
			if (freeAt(used, a, len)) mark(used, slots, a, len);
		}
	} else {
		double slope = 1.0 / max(1.0, Qsum + s.G);
		vector<ll> Wf(N), Of(N);
		for (int a = 0; a + len <= N; ++a) { Wf[a] = s.PP[a + len] - s.PP[a]; Of[a] = s.PO[a + len] - s.PO[a]; }
		auto val = [&](int a, int before, int after, int j) {
			int f = s.p[a], l = s.p[a + len - 1];
			return slope * (sv(before, f) + sv(l, after)) - .002 * (rv(before, f) + rv(l, after))
				- double(s.PO[j] * Wf[a] + (s.PP[N] - s.PP[j + len]) * Of[a]) * INV_B;
		};
		int a0 = rng.range(N - len + 1);
		mark(used, slots, a0, len);
		vector<pair<double, int>> cand;
		for (int t = 0; t < 4 * k && int(slots.size()) < k; ++t) {
			int j = slots[rng.range(slots.size())], before = s.at(j - 1), after = s.at(j + len);
			cand.clear();
			for (int a = 0; a + len <= N; ++a) if (freeAt(used, a, len)) {
				int f = s.p[a], l = s.p[a + len - 1];
				if (j < lo[f] || j > hi[f] || j + len - 1 < lo[l] || j + len - 1 > hi[l]) continue;
				cand.push_back({val(a, before, after, j) - val(a, s.at(a - 1), s.at(a + len), a), a});
			}
			if (cand.empty()) { int a = rng.range(N - len + 1); if (freeAt(used, a, len)) mark(used, slots, a, len); continue; }
			int top = min(6, int(cand.size()));
			partial_sort(cand.begin(), cand.begin() + top, cand.end(), greater<pair<double, int>>());
			mark(used, slots, cand[rng.range(1 + rng.range(top))].second, len);
		}
	}
	sort(slots.begin(), slots.end());
	return slots;
}
int main(int argc, char **argv) {
	T_START = chrono::steady_clock::now(); CPU_START = clock(); CPU_BUDGET = false;
	if (argc < 7) return 2;
	FILE *in = freopen(argv[1], "r", stdin); (void)in;
	readAll();
	N = (int)readInt(); L0 = readInt(); B = readInt();
	Qv.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N); Qsum = 0;
	for (int i = 0; i < N; i++) { Qv[i] = readReal(); O[i] = readInt(); PIN[i] = readInt(); POUT[i] = readInt(); Qsum += Qv[i]; }
	SR.assign((size_t)N * N, 0);
	for (size_t i = 0; i < (size_t)N * N; i++) SR[i] = min(readMilli(), 100000u);
	for (size_t i = 0; i < (size_t)N * N; i++) SR[i] |= min(readMilli(), 1000u) << 17;
	int M = (int)readInt(); succ.assign(N, {}); pred.assign(N, {});
	for (int e = 0; e < M; e++) { int u = (int)readInt() - 1, v = (int)readInt() - 1; succ[u].push_back(v); pred[v].push_back(u); }
	lo.resize(N); hi.resize(N);
	for (int i = 0; i < N; i++) { lo[i] = (int)readInt() - 1; hi[i] = (int)readInt() - 1; }
	U = Qsum + 100.0 * (N - 1); INV_B = 1.0 / (double)B;
	propagateWindows();
	vector<int> start(N); { ifstream r(argv[2]); for (int &x : start) { r >> x; --x; } }
	if (!validOrder(start) || fullCost(start) > B) { fprintf(stderr, "bad start route\n"); return 3; }
	const char *label = argv[3]; double TB = atof(argv[4]); long CB = atol(argv[5]); int S = atoi(argv[6]);
	const char *names[] = {"random", "window", "guided"};
	if (argc > 7) { // control: v3.1's own 85-90% rotation (frontier / merge / assign) for the same wall time
		for (int seed = 1; seed <= S; ++seed) {
			RNG rng(uint64_t(seed) * 2654435761ULL + 1);
			State s; s.init(start); double F0 = s.F(), deadline = now() + TB; long calls = 0;
			for (int it = 0; now() < deadline; ++it, ++calls) {
				if (it % 3 == 0) frontierSearch(s, rng, 7, 1 + rng.range(5), 1, deadline);
				else if (it % 3 == 1) mergeChains(s, rng, 0, N, 1);
				else assignFragments(s, rng, 1 + rng.range(4), 1);
			}
			if (!validOrder(s.p) || fullCost(s.p) != s.cost || s.cost > B) { fprintf(stderr, "INVALID result\n"); return 4; }
			printf("%s,time,0,v31phase,%d,%ld,0,0,%.10f,0,0\n", label, seed, calls, s.F() - F0);
		}
		return 0;
	}
	for (int mode = 0; mode < 2; ++mode)
	for (int len = 1; len <= 3; ++len)
	for (int sel = 0; sel < 3; ++sel)
	for (int seed = 1; seed <= S; ++seed) {
		RNG rng(uint64_t(seed) * 2654435761ULL + 977 * len + 1);
		State s; s.init(start); double F0 = s.F();
		long calls = 0, wins = 0, sizeSum = 0; double tSel = 0, tRep = 0, t0 = now(), deadline = t0 + TB;
		while (mode == 0 ? now() < deadline : calls < CB) {
			double a = now();
			vector<int> slots = selectGroup(s, rng, sel, 10, len);
			double b = now();
			double before = s.F();
			if (int(slots.size()) >= 2) subsetSlots(s, slots, len, 6, mode == 0 ? deadline : 1e18);
			if (s.F() > before + 1e-12) ++wins;
			tSel += b - a; tRep += now() - b; ++calls; sizeSum += slots.size();
		}
		if (!validOrder(s.p) || fullCost(s.p) != s.cost || s.cost > B) { fprintf(stderr, "INVALID result\n"); return 4; }
		printf("%s,%s,%d,%s,%d,%ld,%ld,%.4f,%.10f,%.2f,%.2f\n", label, mode ? "calls" : "time", len, names[sel], seed,
			calls, wins, double(sizeSum) / max(1L, calls), s.F() - F0, 1e3 * tSel, 1e3 * tRep);
		fflush(stdout);
	}
}
