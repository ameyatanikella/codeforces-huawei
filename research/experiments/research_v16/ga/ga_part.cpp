// ---- EAX-style genetic search (research prototype)
// Individuals are successor permutations on N agents plus a dummy (index N) that
// opens the cycle into a path. A child is parent A with one AB-cycle of edges taken
// from parent B; the resulting subtours are joined by the best directed 2-exchange.
static double GW_INVT = 1.0;
static inline double linkW(int a, int b) {
	if (a == N || b == N) return 0.0;
	return sv(a, b) * GW_INVT - 0.002 * rv(a, b);
}
struct Indiv {
	vector<int> p, nx;
	double F = -1e300;
	ll cost = 0;
};
static void setNext(Indiv &x) {
	x.nx.assign(N + 1, N);
	x.nx[N] = x.p[0];
	for (int k = 0; k < N; ++k) x.nx[x.p[k]] = k + 1 < N ? x.p[k + 1] : N;
}
static bool finishIndiv(Indiv &x) {
	if (!validOrder(x.p)) return false;
	x.cost = fullCost(x.p);
	if (x.cost > B) return false;
	x.F = scoreF(x.p);
	setNext(x);
	return true;
}
static vector<vector<int>> INCAND; // best predecessors by wEdge
static void makeInCand() {
	INCAND.assign(N, {});
	for (int b = 0; b < N; ++b) {
		vector<int> row;
		for (int a = 0; a < N; ++a)
			if (a != b) row.push_back(a);
		int cnt = min(12, (int)row.size());
		partial_sort(row.begin(), row.begin() + cnt, row.end(), [&](int x, int y) { return wEdge(x, b) > wEdge(y, b); });
		row.resize(cnt);
		INCAND[b] = row;
	}
}
struct GAStats {
	long children = 0, invalid = 0, improved = 0, merges = 0, cycles = 0;
};
static GAStats GS;
// Build a child; returns false if the result is not a valid order.
static bool makeChild(const Indiv &A, const Indiv &Bp, const vector<int> &cyc, Indiv &ch, RNG &rng,
					  vector<int> &comp, vector<int> &compSize, vector<int> &prv) {
	const int V = N + 1;
	vector<int> &nx = ch.nx;
	nx = A.nx;
	for (int v : cyc) nx[v] = Bp.nx[v];
	prv.assign(V, -1);
	for (int v = 0; v < V; ++v) prv[nx[v]] = v;
	comp.assign(V, -1);
	compSize.clear();
	int nc = 0;
	for (int v = 0; v < V; ++v)
		if (comp[v] < 0) {
			int sz = 0;
			for (int u = v; comp[u] < 0; u = nx[u]) { comp[u] = nc; ++sz; }
			compSize.push_back(sz);
			++nc;
		}
	int live = nc;
	while (live > 1) {
		// smallest live component
		int U = -1;
		for (int c = 0; c < nc; ++c)
			if (compSize[c] > 0 && (U < 0 || compSize[c] < compSize[U])) U = c;
		int start = -1;
		for (int v = 0; v < V; ++v)
			if (comp[v] == U) { start = v; break; }
		double best = -1e300;
		int ba = -1, bb = -1;
		int a = start;
		do {
			int a2 = nx[a];
			if (a < N)
				for (int c : preferred[a]) {
					if (comp[c] == U) continue;
					int b = prv[c];
					double g = linkW(a, c) + linkW(b, a2) - linkW(a, a2) - linkW(b, c);
					if (g > best) { best = g; ba = a; bb = b; }
				}
			if (a2 < N)
				for (int b : INCAND[a2]) {
					if (comp[b] == U) continue;
					int c = nx[b];
					double g = linkW(a, c) + linkW(b, a2) - linkW(a, a2) - linkW(b, c);
					if (g > best) { best = g; ba = a; bb = b; }
				}
			a = a2;
		} while (a != start);
		if (ba < 0) { // fall back: any node outside U
			int b;
			do b = rng.range(V); while (comp[b] == U);
			ba = start;
			bb = b;
		}
		int a2 = nx[ba], c = nx[bb], W = comp[bb];
		nx[ba] = c; prv[c] = ba;
		nx[bb] = a2; prv[a2] = bb;
		for (int v = 0, u = a2; v < compSize[U]; ++v, u = nx[u]) comp[u] = W;
		compSize[W] += compSize[U];
		compSize[U] = 0;
		--live;
		++GS.merges;
	}
	ch.p.resize(N);
	int u = nx[N];
	for (int k = 0; k < N; ++k) {
		if (u == N) return false;
		ch.p[k] = u;
		u = nx[u];
	}
	if (u != N) return false;
	if (!validOrder(ch.p)) return false;
	ch.cost = fullCost(ch.p);
	if (ch.cost > B) return false;
	ch.F = scoreF(ch.p);
	return true;
}
static void abCycles(const Indiv &A, const Indiv &Bp, vector<vector<int>> &cycles) {
	const int V = N + 1;
	vector<int> binv(V);
	for (int v = 0; v < V; ++v) binv[Bp.nx[v]] = v;
	vector<char> seen(V, 0);
	cycles.clear();
	for (int v = 0; v < V; ++v) {
		if (seen[v] || A.nx[v] == Bp.nx[v]) continue;
		vector<int> c;
		for (int u = v; !seen[u]; u = binv[A.nx[u]]) { seen[u] = 1; c.push_back(u); }
		cycles.push_back(std::move(c));
	}
}

static Indiv GA_BEST;
static void gaSearch(vector<Indiv> &pop, RNG &rng, double deadline, int nch) {
	int P = (int)pop.size();
	vector<int> order(P), comp, compSize, prv;
	vector<vector<int>> cycles;
	Indiv ch, bestCh;
	int gen = 0;
	while (elapsed() < deadline && P >= 2) {
		iota(order.begin(), order.end(), 0);
		for (int i = P - 1; i > 0; --i) swap(order[i], order[rng.range(i + 1)]);
		for (int i = 0; i < P && elapsed() < deadline; ++i) {
			Indiv &A = pop[order[i]];
			const Indiv &Bp = pop[order[(i + 1) % P]];
			abCycles(A, Bp, cycles);
			GS.cycles += cycles.size();
			if (cycles.empty()) continue;
			bestCh.F = -1e300;
			int tries = min(nch, (int)cycles.size());
			for (int t = 0; t < tries; ++t) {
				int j = t + rng.range((int)cycles.size() - t);
				swap(cycles[t], cycles[j]);
				++GS.children;
				if (!makeChild(A, Bp, cycles[t], ch, rng, comp, compSize, prv)) { ++GS.invalid; continue; }
				if (ch.F > bestCh.F && fabs(ch.F - Bp.F) > 1e-12) swap(ch, bestCh);
			}
			if (bestCh.F > A.F) {
				A = bestCh;
				++GS.improved;
				if (A.F > GA_BEST.F) GA_BEST = A;
			}
		}
		++gen;
		if (VERBOSE && (gen % 20 == 0)) {
			double mx = -1e300, mean = 0;
			for (auto &x : pop) { mx = max(mx, x.F); mean += x.F / P; }
			fprintf(stderr, "gen %d t=%.2f best %.6f mean %.6f children %ld invalid %ld improved %ld\n", gen, elapsed(), mx, mean, GS.children, GS.invalid, GS.improved);
		}
	}
	if (VERBOSE) fprintf(stderr, "ga: gens=%d children=%ld invalid=%ld improved=%ld merges=%ld cycles/pair=%.1f\n", gen, GS.children, GS.invalid, GS.improved, GS.merges, (double)GS.cycles / max(1L, (long)gen * P));
}
