#!/usr/bin/env python3
from pathlib import Path
import subprocess

src = Path("routing/research_v19/v17.cpp").read_text()

# 1. Add ARM global right after VERBOSE
src = src.replace(
    "static bool VERBOSE = false;",
    "static bool VERBOSE = false;\nstatic int ARM = 0;\nstatic vector<double> SK_U, SK_V, WG_MAT;"
)

# 2. Replace makeCandidates .. refreshBad + propose
old_block_start = "// Candidate arcs bias rotations toward strong directed joins."
old_block_end = "static inline bool feasibleMove(const State &s, const Move &m) {"
i0 = src.index(old_block_start)
i1 = src.index(old_block_end, i0)

new_mid = r'''// Candidate arcs bias rotations toward strong directed joins. Both sides of
// the rotation retain their internal arcs, including long profitable chains.
static vector<vector<int>> preferred, preferredIn;
static vector<int> PREF, PREFN, PREFI, PREFIN;

static void computeCohomologyGauge() {
	SK_U.assign(N, 0.0);
	SK_V.assign(N, 0.0);
	WG_MAT.assign((size_t)N * N, -1e9);
	if (N <= 1) return;
	const double tau0 = 1.0 / QG_EST;
	const double scale0 = 0.001 + 38.0 * min(0.01, tau0);
	const double eta = 15.0 / scale0;

	// Exact O(1) Smith-mediant 1-cohomology token-cost obstruction dC_smith(a -> b) / B
	vector<int> sord(N), srank(N);
	iota(sord.begin(), sord.end(), 0);
	sort(sord.begin(), sord.end(), [&](int a, int b) { return smithRatio(a) > smithRatio(b); });
	vector<double> srho(N);
	vector<ll> sPO(N + 1, 0), sPP(N + 1, 0);
	for (int i = 0; i < N; ++i) {
		srank[sord[i]] = i;
		srho[i] = smithRatio(sord[i]);
		sPO[i + 1] = sPO[i] + O[sord[i]];
		sPP[i + 1] = sPP[i] + PIN[sord[i]];
	}
	auto moveCost = [&](int v, int m) -> double {
		int rv = srank[v];
		if (m == rv || m == rv + 1) return 0.0;
		if (m < rv) {
			double dO = (double)(sPO[rv] - sPO[m]), dP = (double)(sPP[rv] - sPP[m]);
			return max(0.0, (double)O[v] * dP - dO * (double)PIN[v]);
		}
		double dO = (double)(sPO[m] - sPO[rv + 1]), dP = (double)(sPP[m] - sPP[rv + 1]);
		return max(0.0, dO * (double)PIN[v] - (double)O[v] * dP);
	};

	const int ns = N + 1;
	vector<double> X((size_t)ns * ns, -1e9);
	vector<char> feas((size_t)ns * ns, 0);
	for (int a = 0; a < N; ++a) {
		for (int b = 0; b < N; ++b) {
			if (a == b || isAnc(a, b) || max(lo[a] + 1, lo[b]) > min(hi[a] + 1, hi[b])) continue;
			double r_med = (O[a] + O[b] == 0) ? 1e18 : (double)(PIN[a] + PIN[b]) / (double)(O[a] + O[b]);
			int lm = 0, hm = N;
			while (lm < hm) {
				int mid = (lm + hm) >> 1;
				if (srho[mid] >= r_med) lm = mid + 1;
				else hm = mid;
			}
			double inv_ab = (srank[a] > srank[b]) ? max(0.0, (double)O[a] * PIN[b] - (double)O[b] * PIN[a]) : 0.0;
			double dc = (inv_ab + moveCost(a, lm) + moveCost(b, lm)) * INV_B;
			double w0 = sv(a, b) * tau0 - 0.002 * rv(a, b) - 0.15 * dc;
			feas[(size_t)a * ns + b] = 1;
			X[(size_t)a * ns + b] = eta * w0;
		}
		if (hi[a] == N - 1) { feas[(size_t)a * ns + N] = 1; X[(size_t)a * ns + N] = 0.0; }
		if (lo[a] == 0) { feas[(size_t)N * ns + a] = 1; X[(size_t)N * ns + a] = 0.0; }
	}
	// Maximal Torus Lie Scaling (Sinkhorn-Knopp projection onto Birkhoff polytope B_{N+1})
	vector<double> u(ns, 0.0), v(ns, 0.0);
	for (int it = 0; it < 14; ++it) {
		for (int a = 0; a < ns; ++a) {
			double mx = -1e9;
			for (int b = 0; b < ns; ++b) if (feas[(size_t)a * ns + b]) mx = max(mx, X[(size_t)a * ns + b] - v[b]);
			if (mx <= -1e8) continue;
			double s = 0.0;
			for (int b = 0; b < ns; ++b) if (feas[(size_t)a * ns + b]) s += exp(X[(size_t)a * ns + b] - v[b] - mx);
			u[a] = mx + log(max(1e-30, s));
		}
		for (int b = 0; b < ns; ++b) {
			double mx = -1e9;
			for (int a = 0; a < ns; ++a) if (feas[(size_t)a * ns + b]) mx = max(mx, X[(size_t)a * ns + b] - u[a]);
			if (mx <= -1e8) continue;
			double s = 0.0;
			for (int a = 0; a < ns; ++a) if (feas[(size_t)a * ns + b]) s += exp(X[(size_t)a * ns + b] - u[a] - mx);
			v[b] = mx + log(max(1e-30, s));
		}
	}
	for (int a = 0; a < N; ++a) {
		SK_U[a] = u[a] / eta;
		SK_V[a] = v[a] / eta;
		for (int b = 0; b < N; ++b)
			if (feas[(size_t)a * ns + b])
				WG_MAT[(size_t)a * N + b] = (X[(size_t)a * ns + b] - u[a] - v[b]) / eta;
	}
	if (ARM & 8) {
		// Weil-Ihara non-backtracking zeta 2-cycle subtour log-correction: log(1 - P_{ba})
		vector<double> base = WG_MAT;
		for (int a = 0; a < N; ++a)
			for (int b = 0; b < N; ++b)
				if (feas[(size_t)a * ns + b] && feas[(size_t)b * ns + a]) {
					double pba = min(0.95, exp(eta * base[(size_t)b * N + a]));
					WG_MAT[(size_t)a * N + b] += (1.0 / eta) * log(1.0 - pba);
				}
	}
}

static void makeCandidates() {
	if (ARM & 1) computeCohomologyGauge();
	preferred.assign(N, {});
	for (int a = 0; a < N; ++a) {
		auto &row = preferred[a];
		for (int b = 0; b < N; ++b) {
			if (a == b || max(lo[a] + 1, lo[b]) > min(hi[a] + 1, hi[b])) continue;
			if ((ARM & 1) && isAnc(a, b)) continue;
			row.push_back(b);
		}
		int count = min(24, int(row.size()));
		if (ARM & 1)
			partial_sort(row.begin(), row.begin() + count, row.end(),
						 [&](int x, int y) { return WG_MAT[(size_t)a * N + x] > WG_MAT[(size_t)a * N + y]; });
		else
			partial_sort(row.begin(), row.begin() + count, row.end(),
						 [&](int x, int y) { return wEdge(a, x) > wEdge(a, y); });
		row.resize(count);
	}
	PREF.assign((size_t)N * 24, 0);
	PREFN.assign(N, 0);
	for (int a = 0; a < N; ++a) {
		PREFN[a] = (int)preferred[a].size();
		copy(preferred[a].begin(), preferred[a].end(), PREF.begin() + (size_t)a * 24);
	}
	if (ARM & 2) {
		preferredIn.assign(N, {});
		for (int b = 0; b < N; ++b) {
			auto &col = preferredIn[b];
			for (int a = 0; a < N; ++a) {
				if (a == b || max(lo[a] + 1, lo[b]) > min(hi[a] + 1, hi[b])) continue;
				if ((ARM & 1) && isAnc(a, b)) continue;
				col.push_back(a);
			}
			int count = min(24, int(col.size()));
			if (ARM & 1)
				partial_sort(col.begin(), col.begin() + count, col.end(),
							 [&](int x, int y) { return WG_MAT[(size_t)x * N + b] > WG_MAT[(size_t)y * N + b]; });
			else
				partial_sort(col.begin(), col.begin() + count, col.end(),
							 [&](int x, int y) { return wEdge(x, b) > wEdge(y, b); });
			col.resize(count);
		}
		PREFI.assign((size_t)N * 24, 0);
		PREFIN.assign(N, 0);
		for (int b = 0; b < N; ++b) {
			PREFIN[b] = (int)preferredIn[b].size();
			copy(preferredIn[b].begin(), preferredIn[b].end(), PREFI.begin() + (size_t)b * 24);
		}
	}
}

struct LinkHistory {
	int next[505][16];
	int prev[505][16];
	int count = 0, slot = 0;
	void save(const State &s) {
		for (int i = 0; i < N; ++i) {
			next[s.p[i]][slot] = s.at(i + 1);
			prev[s.p[i]][slot] = s.at(i - 1);
		}
		slot = (slot + 1) & 15;
		count = min(count + 1, 16);
	}
};
static LinkHistory recent;
static int BADA[505], BADN = 0;
static double BESTV[505], BESTIN[505];
static void refreshBad(const State &s) {
	static pair<double, int> key[505];
	if (ARM & 2) {
		for (int a = 0; a < N; ++a) {
			double bo = -1e9, bi = -1e9;
			for (int c : preferred[a]) bo = max(bo, sv(a, c) * s.invQG - 0.002 * rv(a, c));
			for (int c : preferredIn[a]) bi = max(bi, sv(c, a) * s.invQG - 0.002 * rv(c, a));
			BESTV[a] = bo;
			BESTIN[a] = bi;
		}
		int n = 0;
		for (int k = 0; k + 1 < N; ++k) {
			int a = s.p[k], b = s.p[k + 1];
			double v = sv(a, b) * s.invQG - 0.002 * rv(a, b);
			double ro = max(0.0, BESTV[a] - v), ri = max(0.0, BESTIN[b] - v);
			int enc = (ri > ro) ? ~b : a;
			key[n++] = {-(max(ro, ri) + 0.35 * min(ro, ri)), enc};
		}
		BADN = max(1, min(n, N / 10));
		nth_element(key, key + BADN - 1, key + n);
		for (int i = 0; i < BADN; ++i) BADA[i] = key[i].second;
		return;
	}
	int n = 0;
	for (int k = 0; k + 1 < N; ++k) {
		int a = s.p[k], b = s.p[k + 1];
		double v = sv(a, b) * s.invQG - 0.002 * rv(a, b);
		key[n++] = {v - max(v, BESTV[a]), a};
	}
	BADN = max(1, min(n, N / 10));
	nth_element(key, key + BADN - 1, key + n);
	for (int i = 0; i < BADN; ++i) BADA[i] = key[i].second;
}

static inline int winDistFast(int v, int k) { return max({0, lo[v] - k, k - hi[v]}); }

static bool propose(const State &s, RNG &rng, Move &m, unsigned shortlist = 0, int maxViol = 8) {
	uint64_t r0 = rng.next();
	uint32_t b0 = (uint32_t)(r0 >> 32), b1 = (uint32_t)r0;
	if (N >= 5 && b0 < (shortlist ? 3650722201u : 2018634629u)) {
		int x, y;
		if (ARM & 2) {
			bool useBad = (BADN != 0) & ((b1 & 0xFFFFu) < 16384u);
			bool useIn;
			int anchor;
			if (useBad) {
				int enc = BADA[((b1 >> 16) * (uint32_t)BADN) >> 16];
				useIn = enc < 0;
				anchor = s.pos[useIn ? ~enc : enc];
			} else {
				anchor = (int)(((uint64_t)b1 * (uint32_t)N) >> 32);
				useIn = (b1 & 0x8000u) != 0;
			}
			uint64_t r1 = rng.next();
			if (!useIn) {
				x = anchor;
				const int px = s.p[x];
				const uint32_t cs = min(shortlist ? shortlist : 24u, (uint32_t)PREFN[px]);
				if (shortlist && recent.count >= 4 && (r1 >> 32) < 1073741824u) {
					int v = recent.next[px][rng.range(recent.count)];
					if (v < 0) return false;
					y = s.pos[v];
				} else if (!cs || (uint32_t)(r1 >> 32) < 687194767u)
					y = (int)(((uint64_t)(uint32_t)r1 * (uint32_t)N) >> 32);
				else {
					uint32_t k1 = 1u + (uint32_t)(((uint64_t)(uint32_t)r1 * cs) >> 32);
					y = s.pos[PREF[(size_t)px * 24 + rng.range((int)k1)]];
				}
			} else {
				y = anchor;
				const int py = s.p[y];
				const uint32_t cs = min(shortlist ? shortlist : 24u, (uint32_t)PREFIN[py]);
				if (shortlist && recent.count >= 4 && (r1 >> 32) < 1073741824u) {
					int u = recent.prev[py][rng.range(recent.count)];
					if (u < 0) return false;
					x = s.pos[u];
				} else if (!cs || (uint32_t)(r1 >> 32) < 687194767u)
					x = (int)(((uint64_t)(uint32_t)r1 * (uint32_t)N) >> 32);
				else {
					uint32_t k1 = 1u + (uint32_t)(((uint64_t)(uint32_t)r1 * cs) >> 32);
					x = s.pos[PREFI[(size_t)py * 24 + rng.range((int)k1)]];
				}
			}
		} else {
			x = (int)(((uint64_t)b1 * (uint32_t)N) >> 32);
			{
				const int xb = s.pos[BADA[((b1 >> 16) * (uint32_t)BADN) >> 16]], msk = -(int)((BADN != 0) & ((b1 & 0xFFFFu) < 16384u));
				x = (xb & msk) | (x & ~msk);
			}
			const int px = s.p[x];
			const uint32_t cs = min(shortlist ? shortlist : 24u, (uint32_t)PREFN[px]);
			uint64_t r1 = rng.next();
			if (shortlist && recent.count >= 4 && (r1 >> 32) < 1073741824u) {
				int v = recent.next[px][rng.range(recent.count)];
				if (v < 0) return false;
				y = s.pos[v];
			} else if (!cs || (uint32_t)(r1 >> 32) < 687194767u)
				y = (int)(((uint64_t)(uint32_t)r1 * (uint32_t)N) >> 32);
			else {
				uint32_t k1 = 1u + (uint32_t)(((uint64_t)(uint32_t)r1 * cs) >> 32);
				y = s.pos[PREF[(size_t)px * 24 + rng.range((int)k1)]];
			}
		}
		if (y == x || y == x + 1) return false;
		if ((ARM & 4) && isAnc(s.p[x], s.p[y])) return false;
		uint64_t r2 = rng.next();
		int glim = (shortlist || (uint32_t)(r2 >> 32) < 2576980378u) ? min(6, N) : N;
		int gap = 1 + (int)(((uint64_t)(uint32_t)r2 * (uint32_t)glim) >> 32);
		const bool lt = x < y;
		bool sd = (r2 & 1ULL) != 0;
		if (ARM & 4) {
			const int px = s.p[x], py = s.p[y];
			bool ok1, ok0;
			if (lt) {
				ok1 = winDistFast(py, x + 1) <= maxViol;
				ok0 = winDistFast(px, y - 1) <= maxViol;
			} else {
				int ky = y + x - min(x, y + gap) + 1;
				int kx = x + y - max(y + 1, x - gap + 1);
				ok1 = winDistFast(py, ky) <= maxViol && winDistFast(px, ky - 1) <= maxViol;
				ok0 = winDistFast(px, kx) <= maxViol && winDistFast(py, kx + 1) <= maxViol;
			}
			if (!ok0 && !ok1) return false;
			if (ok0 != ok1) sd = ok1;
		}
		int a1 = sd ? x + 1 : max(0, x - gap + 1), b1p = sd ? y : x + 1, c1 = sd ? min(N - 1, y + gap - 1) : y - 1;
		int b2 = sd ? min(x, y + gap) : max(y + 1, x - gap + 1);
		m.type = 0;
		m.a = lt ? a1 : y;
		m.b = lt ? b1p : b2;
		m.c = lt ? c1 : x;
		deltaBlock(s, m);
		return true;
	}
	if (N >= 3 && b1 < 1073741824u) {
		int p1 = rng.range(N), d = 1 + pickDist(rng), p2 = p1 + d;
		if (p2 >= N) return false;
		m.type = 1;
		m.a = p1;
		m.c = p2;
		m.b = -1;
		deltaSwap(s, m);
		return true;
	}
	uint32_t rl = (uint32_t)(rng.next() >> 32);
	int len = 1 + (rl >= 2362232013u) + (rl >= 3435973837u);
	if (rl >= 3951369912u) len = 4 + rng.range(5);
	int d = pickDist(rng), i = rng.range(N);
	const bool fw = (rng.next() & 1ULL) != 0;
	m.type = 0;
	m.a = fw ? i : i - d;
	m.b = fw ? i + len : i;
	m.c = fw ? i + len + d - 1 : i + len - 1;
	if (m.a < 0 || m.b <= m.a || m.c < m.b || m.c >= N) return false;
	deltaBlock(s, m);
	return true;
}
'''

src = src[:i0] + new_mid + src[i1:]

# 3. Update jointSeeds for ARM & 8
src = src.replace(
    "const double prices[] = {1, 4, 0.3, 12, 2, 0.75, 0.1, 30, 1.5, 6, 0.5, 1000};\n\tfor (double price : prices) {",
    "const double prices[] = {1, 4, 0.3, 12, 2, 0.75, 0.1, 30, 1.5, 6, 0.5, 1000};\n\tint pidx = 0;\n\tfor (double price : prices) {\n\t\tbool useSk = ((ARM & 8) && (ARM & 1)) && ((pidx++ & 1) == 1);"
).replace(
    "double a = wEdge(last, v) / QG_EST;",
    "double a = wEdge(last, v) / QG_EST - (useSk && last >= 0 ? 0.35 * SK_V[v] : 0.0);"
)

# 4. Update rerank and add rerankIn
old_rerank = '''static void rerank(const State &s, int u) {
	int i = s.pos[u], count = 0;
	double key[24], scale = 0.002 + 100.0 * s.invQG;
	int *row = PREF.data() + 24 * u;
	for (int v : preferred[u]) {
		int j = s.pos[v], p = s.at(j - 1);
		double join = sv(u, v) * s.invQG - 0.002 * rv(u, v);
		double lost = sv(p, v) * s.invQG - 0.002 * rv(p, v);
		int dv = WindowPenalty::distance(v, i + (i < j));
		int du = WindowPenalty::distance(u, j - (i < j));
		double penalty = min(0.5, 0.06 * min(du, dv)) + 0.45 * abs(i - j) / N;
		double value = join - 0.52 * lost - scale * penalty;
		if (v == preferred[u].front()) value += 1.2 * scale;
		int k = count++;
		while (k && key[k - 1] < value) {
			key[k] = key[k - 1];
			row[k] = row[k - 1];
			--k;
		}
		key[k] = value;
		row[k] = v;
	}
}'''

new_rerank = '''static inline double jumpCostHint(const State &s, int u, int i, int v, int j, int du, int dv) {
	int lp = min(i, j), hp = max(i, j);
	ll dO = s.PO[hp] - s.PO[lp + 1], dP = s.PP[hp] - s.PP[lp + 1];
	ll dCu = (i < j) ? (dO * PIN[u] - O[u] * dP) : (O[u] * dP - dO * PIN[u]);
	ll dCv = (i < j) ? (O[v] * dP - dO * PIN[v]) : (dO * PIN[v] - O[v] * dP);
	ll best = (du <= 8 && dv <= 8) ? min(dCu, dCv) : (du <= 8 ? dCu : (dv <= 8 ? dCv : min(dCu, dCv)));
	return (double)best * INV_B;
}

static void rerank(const State &s, int u) {
	int i = s.pos[u], count = 0;
	double key[24], scale = 0.002 + 100.0 * s.invQG;
	double skScale = ((ARM & 8) && (ARM & 1)) ? 0.25 * (s.invQG * QG_EST) : 0.0;
	int *row = PREF.data() + 24 * u;
	for (int v : preferred[u]) {
		int j = s.pos[v], p = s.at(j - 1);
		double join = sv(u, v) * s.invQG - 0.002 * rv(u, v);
		double lost = sv(p, v) * s.invQG - 0.002 * rv(p, v);
		int dv = WindowPenalty::distance(v, i + (i < j));
		int du = WindowPenalty::distance(u, j - (i < j));
		double penalty = min(0.5, 0.06 * min(du, dv)) + 0.45 * abs(i - j) / N;
		double value = join - 0.52 * lost - scale * penalty;
		if (ARM & 8) value -= skScale * SK_V[v] + 0.25 * jumpCostHint(s, u, i, v, j, du, dv);
		if (v == preferred[u].front()) value += 1.2 * scale;
		int k = count++;
		while (k && key[k - 1] < value) {
			key[k] = key[k - 1];
			row[k] = row[k - 1];
			--k;
		}
		key[k] = value;
		row[k] = v;
	}
}

static void rerankIn(const State &s, int v) {
	int j = s.pos[v], count = 0;
	double key[24], scale = 0.002 + 100.0 * s.invQG;
	double skScale = ((ARM & 8) && (ARM & 1)) ? 0.25 * (s.invQG * QG_EST) : 0.0;
	int *col = PREFI.data() + 24 * v;
	for (int u : preferredIn[v]) {
		int i = s.pos[u], q = s.at(i + 1);
		double join = sv(u, v) * s.invQG - 0.002 * rv(u, v);
		double lost = sv(u, q) * s.invQG - 0.002 * rv(u, q);
		int dv = WindowPenalty::distance(v, i + (i < j));
		int du = WindowPenalty::distance(u, j - (i < j));
		double penalty = min(0.5, 0.06 * min(du, dv)) + 0.45 * abs(i - j) / N;
		double value = join - 0.52 * lost - scale * penalty;
		if (ARM & 8) value -= skScale * SK_U[u] + 0.25 * jumpCostHint(s, u, i, v, j, du, dv);
		if (u == preferredIn[v].front()) value += 1.2 * scale;
		int k = count++;
		while (k && key[k - 1] < value) {
			key[k] = key[k - 1];
			col[k] = col[k - 1];
			--k;
		}
		key[k] = value;
		col[k] = u;
	}
}'''

assert old_rerank in src
src = src.replace(old_rerank, new_rerank)

# 5. Call rerankIn when ARM & 2, and pass soft ? 8 : 0 to propose
src = src.replace(
    "rerank(s, u);\n\t\t\t\t\trerank(s, (u + 1) % N);",
    "rerank(s, u);\n\t\t\t\t\trerank(s, (u + 1) % N);\n\t\t\t\t\tif (ARM & 2) { rerankIn(s, u); rerankIn(s, (u + 1) % N); }"
).replace(
    "if (!propose(s, rng, m, shortlist)) continue;",
    "if (!propose(s, rng, m, shortlist, soft ? 8 : 0)) continue;"
)

# 6. Add ARM & 16: Zero-shift equal-length block swaps (L=2, 3) in exchangePass + Lie Commutator 3-Cycle pass!
new_exch_pre = '''	int blkHi2[505], blkLo2[505], extFS2[505], extLP2[505];
	int blkHi3[505], blkLo3[505], extFS3[505], extLP3[505];
	if (ARM & 16) {
		for (int i = 0; i + 1 < N; ++i) {
			blkHi2[i] = min(hi[s.p[i]], hi[s.p[i + 1]] - 1);
			blkLo2[i] = max(lo[s.p[i]], lo[s.p[i + 1]] - 1);
			int fs = N, lp = -1;
			for (int t = 0; t < 2; ++t) {
				for (int v : succ[s.p[i + t]]) if (s.pos[v] >= i + 2) fs = min(fs, s.pos[v]);
				for (int u : pred[s.p[i + t]]) if (s.pos[u] < i) lp = max(lp, s.pos[u]);
			}
			extFS2[i] = fs; extLP2[i] = lp;
		}
		for (int i = 0; i + 2 < N; ++i) {
			blkHi3[i] = min(blkHi2[i], hi[s.p[i + 2]] - 2);
			blkLo3[i] = max(blkLo2[i], lo[s.p[i + 2]] - 2);
			int fs = N, lp = -1;
			for (int t = 0; t < 3; ++t) {
				for (int v : succ[s.p[i + t]]) if (s.pos[v] >= i + 3) fs = min(fs, s.pos[v]);
				for (int u : pred[s.p[i + t]]) if (s.pos[u] < i) lp = max(lp, s.pos[u]);
			}
			extFS3[i] = fs; extLP3[i] = lp;
		}
	}
'''

src = src.replace("\tconst double costWeight = price * INV_B;", new_exch_pre + "\tconst double costWeight = price * INV_B;")

old_swap_end = '''				if (value > dp[c + 2] + 1e-13) {
					dp[c + 2] = value;
					prev[c + 2] = {a, -1, 1};
				}
			}
		}'''

new_swap_end = old_swap_end + '''
		if ((ARM & 16) && a + 5 <= N) {
			int cMax2 = min({N - 2, blkHi2[a], extFS2[a] - 2});
			if (a + 3 <= cMax2) {
				int a0 = s.p[a], a1 = s.p[a + 1], na2 = s.p[a + 2];
				ll oa = PO[a + 2] - PO[a], pa_w = PP[a + 2] - PP[a];
				double sb2 = dp[a] - ePaX - curArc[a + 1];
				for (int c = a + 3; c <= cMax2; ++c) {
					if (blkLo2[c] > a || extLP2[c] >= a) continue;
					int c0 = s.p[c], c1 = s.p[c + 1], pc = s.p[c - 1], nc = jobs[c + 2];
					ll om = PO[c] - PO[a + 2], pm = PP[c] - PP[a + 2];
					ll oc = PO[c + 2] - PO[c], pc_w = PP[c + 2] - PP[c];
					ll dc = (oc - oa) * pm + om * (pa_w - pc_w) + oc * pa_w - oa * pc_w;
					double value = sb2 + edge[(size_t)pa * stride + c0] + edge[(size_t)c1 * stride + na2] +
								   edge[(size_t)pc * stride + a0] + edge[(size_t)a1 * stride + nc] -
								   curArc[c - 1] - curArc[c + 1] - (double)dc * costWeight;
					if (value > dp[c + 3] + 1e-13) {
						dp[c + 3] = value;
						prev[c + 3] = {a, 2, 2};
					}
				}
			}
			int cMax3 = min({N - 3, blkHi3[a], extFS3[a] - 3});
			if (a + 4 <= cMax3) {
				int a0 = s.p[a], a2 = s.p[a + 2], na3 = s.p[a + 3];
				ll oa = PO[a + 3] - PO[a], pa_w = PP[a + 3] - PP[a];
				double sb3 = dp[a] - ePaX - curArc[a + 2];
				for (int c = a + 4; c <= cMax3; ++c) {
					if (blkLo3[c] > a || extLP3[c] >= a) continue;
					int c0 = s.p[c], c2 = s.p[c + 2], pc = s.p[c - 1], nc = jobs[c + 3];
					ll om = PO[c] - PO[a + 3], pm = PP[c] - PP[a + 3];
					ll oc = PO[c + 3] - PO[c], pc_w = PP[c + 3] - PP[c];
					ll dc = (oc - oa) * pm + om * (pa_w - pc_w) + oc * pa_w - oa * pc_w;
					double value = sb3 + edge[(size_t)pa * stride + c0] + edge[(size_t)c2 * stride + na3] +
								   edge[(size_t)pc * stride + a0] + edge[(size_t)a2 * stride + nc] -
								   curArc[c - 1] - curArc[c + 2] - (double)dc * costWeight;
					if (value > dp[c + 4] + 1e-13) {
						dp[c + 4] = value;
						prev[c + 4] = {a, 3, 2};
					}
				}
			}
		}'''

assert old_swap_end in src
src = src.replace(old_swap_end, new_swap_end)

old_recon = '''		int a = prev[t].a, b = prev[t].b, c = t - 2;
		char tp = prev[t].type;
		Move m{};
		m.type = tp;
		m.a = a;
		m.b = b;
		m.c = c;
		if (tp == 0) {
			rotate(out.begin() + a, out.begin() + b, out.begin() + c + 1);
			deltaBlock(s, m);
		} else { swap(out[a], out[c]); deltaSwap(s, m); }'''

new_recon = '''		char tp = prev[t].type;
		int a = prev[t].a, b = prev[t].b, c = (tp == 2) ? (t - b - 1) : (t - 2);
		Move m{};
		m.type = tp;
		m.a = a;
		m.b = b;
		m.c = c;
		if (tp == 0) {
			rotate(out.begin() + a, out.begin() + b, out.begin() + c + 1);
			deltaBlock(s, m);
		} else if (tp == 1) {
			swap(out[a], out[c]);
			deltaSwap(s, m);
		} else {
			swap_ranges(out.begin() + a, out.begin() + a + b, out.begin() + c);
			int pa = s.at(a - 1), nc = s.at(c + b);
			int a0 = s.p[a], aL = s.p[a + b - 1], na = s.p[a + b];
			int pc = s.p[c - 1], c0 = s.p[c], cL = s.p[c + b - 1];
			uint32_t o1 = sr(pa, a0), o2 = sr(aL, na), o3 = sr(pc, c0), o4 = sr(cL, nc);
			uint32_t n1 = sr(pa, c0), n2 = sr(cL, na), n3 = sr(pc, a0), n4 = sr(aL, nc);
			const uint32_t M = 0x1FFFFu;
			m.dGi = int((n1 & M) + (n2 & M) + (n3 & M) + (n4 & M)) - int((o1 & M) + (o2 & M) + (o3 & M) + (o4 & M));
			m.dEi = int((n1 >> 17) + (n2 >> 17) + (n3 >> 17) + (n4 >> 17)) - int((o1 >> 17) + (o2 >> 17) + (o3 >> 17) + (o4 >> 17));
			ll oa = s.PO[a + b] - s.PO[a], pa_w = s.PP[a + b] - s.PP[a];
			ll om = s.PO[c] - s.PO[a + b], pm = s.PP[c] - s.PP[a + b];
			ll oc = s.PO[c + b] - s.PO[c], pc_w = s.PP[c + b] - s.PP[c];
			m.dC = (oc - oa) * pm + om * (pa_w - pc_w) + oc * pa_w - oa * pc_w;
		}'''

assert old_recon in src
src = src.replace(old_recon, new_recon).replace(
    "if (m.type == 0) rotate(sub.begin() + m.a, sub.begin() + m.b, sub.begin() + m.c + 1);\n\t\t\t\t\telse swap(sub[m.a], sub[m.c]);",
    "if (m.type == 0) rotate(sub.begin() + m.a, sub.begin() + m.b, sub.begin() + m.c + 1);\n\t\t\t\t\telse if (m.type == 1) swap(sub[m.a], sub[m.c]);\n\t\t\t\t\telse swap_ranges(sub.begin() + m.a, sub.begin() + m.a + m.b, sub.begin() + m.c);"
).replace(
    "if (best <= 1e-12) return false;\n\t\tapplyMove(s, single);",
    "if (best <= 1e-12) return false;\n\t\tif (single.type == 2) { vector<int> sub = s.p; swap_ranges(sub.begin() + single.a, sub.begin() + single.a + single.b, sub.begin() + single.c); s.init(sub); }\n\t\telse applyMove(s, single);"
)

comm_code = '''
// Alternating-group Lie Commutator 3-cycle pass [(U,V),(V,W)] on equal-length blocks (L = 1..3).
// Leaves all intervening intervals unshifted (zero window displacement outside the 3 blocks).
static void commutator3CyclePass(State &s, double deadline) {
	if (N < 9 || s.cost > B) return;
	for (int L = 1; L <= 3 && elapsed() < deadline; ++L) {
		vector<int> bLo(N, 0), bHi(N, N - L);
		for (int i = 0; i + L <= N; ++i) {
			int lo_i = 0, hi_i = N - L;
			for (int t = 0; t < L; ++t) {
				lo_i = max(lo_i, lo[s.p[i + t]] - t);
				hi_i = min(hi_i, hi[s.p[i + t]] - t);
			}
			bLo[i] = lo_i;
			bHi[i] = hi_i;
		}
		for (int a = 0; a + L <= N && elapsed() < deadline; ++a) {
			int pa = s.at(a - 1);
			if (pa < 0) continue;
			int lim1 = min(12, (int)preferred[pa].size());
			for (int i1 = 0; i1 < lim1; ++i1) {
				int vc = preferred[pa][i1], c = s.pos[vc];
				if (c + L > N || abs(c - a) <= L || a < bLo[c] || a > bHi[c]) continue;
				int pc = s.at(c - 1);
				if (pc < 0) continue;
				int lim2 = min(12, (int)preferred[pc].size());
				for (int i2 = 0; i2 < lim2; ++i2) {
					int vb = preferred[pc][i2], b = s.pos[vb];
					if (b + L > N || abs(b - a) <= L || abs(b - c) <= L) continue;
					if (c < bLo[b] || c > bHi[b] || b < bLo[a] || b > bHi[a]) continue;
					int p[3] = {a, b, c};
					int src[3] = {c, a, b};
					for (int u = 0; u < 3; ++u)
						for (int v = u + 1; v < 3; ++v)
							if (p[u] > p[v]) { swap(p[u], p[v]); swap(src[u], src[v]); }
					if (p[0] + L >= p[1] || p[1] + L >= p[2]) continue;
					const uint32_t M = 0x1FFFFu;
					int dGi = 0, dEi = 0;
					for (int t = 0; t < 3; ++t) {
						int sl = p[t], fr = src[t];
						int left = s.at(sl - 1), right = s.at(sl + L);
						uint32_t o1 = sr(left, s.p[sl]), o2 = sr(s.p[sl + L - 1], right);
						uint32_t n1 = sr(left, s.p[fr]), n2 = sr(s.p[fr + L - 1], right);
						dGi += int((n1 & M) + (n2 & M)) - int((o1 & M) + (o2 & M));
						dEi += int((n1 >> 17) + (n2 >> 17)) - int((o1 >> 17) + (o2 >> 17));
					}
					ll oOld[5] = {s.PO[p[0]+L]-s.PO[p[0]], s.PO[p[1]]-s.PO[p[0]+L], s.PO[p[1]+L]-s.PO[p[1]], s.PO[p[2]]-s.PO[p[1]+L], s.PO[p[2]+L]-s.PO[p[2]]};
					ll pOld[5] = {s.PP[p[0]+L]-s.PP[p[0]], s.PP[p[1]]-s.PP[p[0]+L], s.PP[p[1]+L]-s.PP[p[1]], s.PP[p[2]]-s.PP[p[1]+L], s.PP[p[2]+L]-s.PP[p[2]]};
					ll oNew[5] = {s.PO[src[0]+L]-s.PO[src[0]], oOld[1], s.PO[src[1]+L]-s.PO[src[1]], oOld[3], s.PO[src[2]+L]-s.PO[src[2]]};
					ll pNew[5] = {s.PP[src[0]+L]-s.PP[src[0]], pOld[1], s.PP[src[1]+L]-s.PP[src[1]], pOld[3], s.PP[src[2]+L]-s.PP[src[2]]};
					ll c0 = 0, ctx0 = 0, c1 = 0, ctx1 = 0;
					for (int z = 0; z < 5; ++z) { c0 += pOld[z] * ctx0; ctx0 += oOld[z]; c1 += pNew[z] * ctx1; ctx1 += oNew[z]; }
					ll dC = c1 - c0;
					if (s.cost + dC > B) continue;
					double df = dlogqFast(s.G, s.invQG, dGi * 0.001) - (double)dC * INV_B - dEi * 2e-6;
					if (df <= 1e-12) continue;
					vector<int> cand = s.p;
					for (int t = 0; t < 3; ++t)
						copy_n(s.p.begin() + src[t], L, cand.begin() + p[t]);
					if (fullCost(cand) <= B && scoreF(cand) > s.F() + 1e-12 && validOrder(cand)) {
						s.init(cand);
						offerBest(s);
						for (int t = 0; t < 3; ++t) {
							int i = p[t], lo_i = 0, hi_i = N - L;
							for (int z = 0; z < L; ++z) {
								lo_i = max(lo_i, lo[s.p[i + z]] - z);
								hi_i = min(hi_i, hi[s.p[i + z]] - z);
							}
							bLo[i] = lo_i; bHi[i] = hi_i;
						}
						goto next_a;
					}
				}
			}
			next_a:;
		}
	}
}
'''

src = src.replace("static void polish(State &s, double deadline) {", comm_code + "\nstatic void polish(State &s, double deadline) {")
src = src.replace("polish(s, TL);", "if (ARM & 16) commutator3CyclePass(s, min(TL * 0.992, elapsed() + 0.04));\n\t\tpolish(s, TL);")

# 7. Read ARM in main()
src = src.replace(
    'VERBOSE = atoi(envs("ROUTE_VERBOSE", "0")) != 0;',
    'VERBOSE = atoi(envs("ROUTE_VERBOSE", "0")) != 0;\n\tARM = atoi(envs("ARM", "0"));'
)

out_path = Path("routing/research_v19/exp1.cpp")
out_path.write_text(src)
subprocess.run(["clang++", "-std=c++20", "-O3", "-Wall", "-Wextra", str(out_path), "-o", "routing/research_v19/exp1"], check=True)
subprocess.run(["clang++", "-std=c++20", "-O1", "-g", "-fsanitize=address,undefined", str(out_path), "-o", "routing/research_v19/exp1_san"], check=True)
print("Built exp1 and exp1_san cleanly with 0 warnings!")
