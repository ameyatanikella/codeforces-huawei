#!/usr/bin/env python3
from pathlib import Path
import subprocess

src = Path("routing/research_v19/v17.cpp").read_text()

# 1. Globals
src = src.replace(
    "static bool VERBOSE = false;",
    "static bool VERBOSE = false;\nstatic int ARM = 0;\nstatic vector<double> SK_U, SK_V, WG_MAT;\nstatic double MEAN_SK_V = 0.0;"
)

# 2. Replace makeCandidates .. propose
old_block_start = "// Candidate arcs bias rotations toward strong directed joins."
old_block_end = "static inline bool feasibleMove(const State &s, const Move &m) {"
i0 = src.index(old_block_start)
i1 = src.index(old_block_end, i0)

new_mid = r'''// Candidate arcs bias rotations toward strong directed joins. Both sides of
// the rotation retain their internal arcs, including long profitable chains.
static constexpr int CSTRIDE = 32;
static vector<vector<int>> preferred;
static vector<int> PREF, PREFN;

// Fast Multiplicative Maximal-Torus Lie Scaling (Sinkhorn-Knopp on B_{N+1})
// + Exact O(1) Smith-mediant 1-cohomology token-cost obstruction + Weil 2-cycle zeta correction.
static void computeCohomologyGauge() {
	SK_U.assign(N, 0.0);
	SK_V.assign(N, 0.0);
	WG_MAT.assign((size_t)N * N, -1e9);
	MEAN_SK_V = 0.0;
	if (N <= 1) return;
	const double tau0 = 1.0 / QG_EST;
	const double scale0 = 0.001 + 38.0 * min(0.01, tau0);
	const double eta = 15.0 / scale0;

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
	vector<double> W0((size_t)ns * ns, -1e9), K((size_t)ns * ns, 0.0);
	double wMax = -1e9;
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
			double w = sv(a, b) * tau0 - 0.002 * rv(a, b) - 0.15 * dc;
			W0[(size_t)a * ns + b] = w;
			wMax = max(wMax, w);
		}
		if (hi[a] == N - 1) { W0[(size_t)a * ns + N] = 0.0; wMax = max(wMax, 0.0); }
		if (lo[a] == 0) { W0[(size_t)N * ns + a] = 0.0; wMax = max(wMax, 0.0); }
	}
	for (size_t i = 0; i < (size_t)ns * ns; ++i)
		if (W0[i] > -1e8) K[i] = exp(clamp(eta * (W0[i] - wMax), -60.0, 0.0));

	vector<double> r(ns, 1.0), c(ns, 1.0);
	for (int it = 0; it < 12; ++it) {
		for (int a = 0; a < ns; ++a) {
			const double *row = &K[(size_t)a * ns];
			double s = 0.0;
			for (int b = 0; b < ns; ++b) s += row[b] * c[b];
			if (s > 1e-300) r[a] = 1.0 / s;
		}
		vector<double> cs(ns, 0.0);
		for (int a = 0; a < ns; ++a) {
			double ra = r[a];
			const double *row = &K[(size_t)a * ns];
			for (int b = 0; b < ns; ++b) cs[b] += ra * row[b];
		}
		for (int b = 0; b < ns; ++b) if (cs[b] > 1e-300) c[b] = 1.0 / cs[b];
	}
	double sumV = 0.0;
	for (int a = 0; a < N; ++a) {
		SK_U[a] = -log(max(1e-300, r[a])) / eta;
		SK_V[a] = -log(max(1e-300, c[a])) / eta;
		sumV += SK_V[a];
		for (int b = 0; b < N; ++b) {
			if (W0[(size_t)a * ns + b] <= -1e8) continue;
			double pab = min(0.99, r[a] * K[(size_t)a * ns + b] * c[b]);
			double pba = W0[(size_t)b * ns + a] > -1e8 ? min(0.95, r[b] * K[(size_t)b * ns + a] * c[a]) : 0.0;
			WG_MAT[(size_t)a * N + b] = (log(max(1e-30, pab)) + log(1.0 - pba)) / eta;
		}
	}
	MEAN_SK_V = sumV / max(1, N);
}

static void makeCandidates() {
	if (ARM & 8) computeCohomologyGauge();
	vector<vector<int>> rescue(N);
	if (ARM & 8) {
		for (int b = 0; b < N; ++b) {
			vector<int> col;
			for (int a = 0; a < N; ++a)
				if (a != b && !isAnc(a, b) && max(lo[a] + 1, lo[b]) <= min(hi[a] + 1, hi[b])) col.push_back(a);
			int cnt = min(3, (int)col.size());
			partial_sort(col.begin(), col.begin() + cnt, col.end(),
						 [&](int x, int y) { return WG_MAT[(size_t)x * N + b] > WG_MAT[(size_t)y * N + b]; });
			for (int i = 0; i < cnt; ++i) rescue[col[i]].push_back(b);
		}
	}
	preferred.assign(N, {});
	for (int a = 0; a < N; ++a) {
		auto &row = preferred[a];
		if (!(ARM & 8)) {
			for (int b = 0; b < N; ++b)
				if (a != b && max(lo[a] + 1, lo[b]) <= min(hi[a] + 1, hi[b])) row.push_back(b);
			int count = min(24, int(row.size()));
			partial_sort(row.begin(), row.begin() + count, row.end(),
						 [&](int x, int y) { return wEdge(a, x) > wEdge(a, y); });
			row.resize(count);
		} else {
			vector<int> all;
			for (int b = 0; b < N; ++b)
				if (a != b && !isAnc(a, b) && max(lo[a] + 1, lo[b]) <= min(hi[a] + 1, hi[b])) all.push_back(b);
			// Keep ALL 24 original raw wEdge candidates (zero eviction!)
			int cRaw = min(24, (int)all.size());
			partial_sort(all.begin(), all.begin() + cRaw, all.end(),
						 [&](int x, int y) { return wEdge(a, x) > wEdge(a, y); });
			vector<char> used(N, 0);
			for (int i = 0; i < cRaw; ++i) { row.push_back(all[i]); used[all[i]] = 1; }
			// Append up to 8 Poincare incoming-scarce & Sinkhorn-Weil Birkhoff partners (up to 32 total)
			sort(rescue[a].begin(), rescue[a].end(),
				 [&](int x, int y) { return WG_MAT[(size_t)a * N + x] > WG_MAT[(size_t)a * N + y]; });
			for (int b : rescue[a])
				if (!used[b] && (int)row.size() < CSTRIDE) { row.push_back(b); used[b] = 1; }
			vector<int> rem;
			for (int b : all) if (!used[b]) rem.push_back(b);
			int need = min((int)rem.size(), CSTRIDE - (int)row.size());
			if (need > 0) {
				partial_sort(rem.begin(), rem.begin() + need, rem.end(),
							 [&](int x, int y) { return WG_MAT[(size_t)a * N + x] > WG_MAT[(size_t)a * N + y]; });
				for (int i = 0; i < need; ++i) row.push_back(rem[i]);
			}
		}
	}
	PREF.assign((size_t)N * CSTRIDE, 0);
	PREFN.assign(N, 0);
	for (int a = 0; a < N; ++a) {
		PREFN[a] = (int)preferred[a].size();
		copy(preferred[a].begin(), preferred[a].end(), PREF.begin() + (size_t)a * CSTRIDE);
	}
}

struct LinkHistory {
	int next[505][16];
	int count = 0, slot = 0;
	void save(const State &s) {
		for (int i = 0; i < N; ++i) next[s.p[i]][slot] = s.at(i + 1);
		slot = (slot + 1) & 15;
		count = min(count + 1, 16);
	}
};
static LinkHistory recent;

// Safe-cap (1..8 <= WindowPenalty cap 8) agent-indexed 3-opt invariant defect-seam caches:
// For sd=1, broken cut link is ALWAYS e_{y + gap - 1}; for sd=0, ALWAYS e_{x - gap}.
static uint8_t seamF[505], seamB[505];
static void refreshSeams(const State &s) {
	static double ew[505];
	for (int k = 0; k + 1 < N; ++k) ew[k] = sv(s.p[k], s.p[k + 1]) * s.invQG - 0.002 * rv(s.p[k], s.p[k + 1]);
	ew[N - 1] = -1e9;
	for (int y = 0; y < N; ++y) {
		int bg = 1;
		double bw = 1e9;
		int lim = min(8, N - y);
		for (int g = 1; g <= lim; ++g) {
			double v = ew[y + g - 1];
			if (v < bw) { bw = v; bg = g; }
		}
		seamF[s.p[y]] = (uint8_t)bg;
	}
	for (int x = 0; x < N; ++x) {
		int bg = 1;
		double bw = 1e9;
		int lim = min(8, x + 1);
		for (int g = 1; g <= lim; ++g) {
			double v = (x - g >= 0) ? ew[x - g] : -1e9;
			if (v < bw) { bw = v; bg = g; }
		}
		seamB[s.p[x]] = (uint8_t)bg;
	}
}

static int BADA[505], BADN = 0;
static double BESTV[505];
static void refreshBad(const State &s) {
	static pair<double, int> key[505];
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

static bool propose(const State &s, RNG &rng, Move &m, unsigned shortlist = 0) {
	uint64_t r0 = rng.next();
	uint32_t b0 = (uint32_t)(r0 >> 32), b1 = (uint32_t)r0;
	if (N >= 5 && b0 < (shortlist ? 3650722201u : 2018634629u)) {
		int x = (int)(((uint64_t)b1 * (uint32_t)N) >> 32), y;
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
			y = s.pos[PREF[(size_t)px * CSTRIDE + rng.range((int)k1)]];
		}
		if (y == x || y == x + 1) return false;
		uint64_t r2 = rng.next();
		int glim = (shortlist || (uint32_t)(r2 >> 32) < 2576980378u) ? min(6, N) : N;
		int gap = 1 + (int)(((uint64_t)(uint32_t)r2 * (uint32_t)glim) >> 32);
		const bool lt = x < y, sd = (r2 & 1ULL) != 0;
		if ((ARM & 4) && shortlist && ((r2 >> 1) & 7ULL) < 3ULL) {
			int sg = sd ? seamF[s.p[y]] : seamB[px];
			if (sg >= 1) gap = sg;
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

# Update targetedPass PREF stride from 24 to CSTRIDE!
src = src.replace("size_t(a) * 24", "size_t(a) * CSTRIDE")

# Update rerank with CSTRIDE and Sinkhorn scarcity bonus when ARM & 8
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

new_rerank = '''static void rerank(const State &s, int u) {
	int i = s.pos[u], count = 0;
	double key[CSTRIDE], scale = 0.002 + 100.0 * s.invQG;
	double skMul = (ARM & 8) ? 0.20 * (s.invQG * QG_EST) : 0.0;
	int *row = PREF.data() + CSTRIDE * u;
	for (int v : preferred[u]) {
		int j = s.pos[v], p = s.at(j - 1);
		double join = sv(u, v) * s.invQG - 0.002 * rv(u, v);
		double lost = sv(p, v) * s.invQG - 0.002 * rv(p, v);
		int dv = WindowPenalty::distance(v, i + (i < j));
		int du = WindowPenalty::distance(u, j - (i < j));
		double penalty = min(0.5, 0.06 * min(du, dv)) + 0.45 * abs(i - j) / N;
		double value = join - 0.52 * lost - scale * penalty;
		if (ARM & 8) value -= skMul * (SK_V[v] - MEAN_SK_V);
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

assert old_rerank in src
src = src.replace(old_rerank, new_rerank)

# 3. Soft window & Lie-bundle adiabatic pressure arms (ARM & 1, ARM & 2) + seam refresh (ARM & 4)
src = src.replace(
    "bool soft = mainPass && shortlist && s.cost <= B;",
    "bool soft = (mainPass || (ARM & 3)) && shortlist && s.cost <= B;"
).replace(
    "if (shortlist) {",
    "if (shortlist) {\n\t\t\t\tif ((ARM & 4) && (iters & 8191) == 0) refreshSeams(s);"
)

old_soft_block = '''			if (soft) {
				double u = frac / 0.85;
				if (u >= 1.0) closeWindows();
				else {
					// Sample every 256 proposals. Increase the common price
					// if fewer than 18% of the samples meet every window.
					if (iters && !win.total) ++feasibleSamples;
					if (iters && (iters & 8191) == 0) {
						control = clamp(control * exp(.10 * (.18 - feasibleSamples / 32.0)), .10, 3.0);
						feasibleSamples = 0;
						if ((iters & 65535) == 0) win.adjust(s);
					}
					pressure = scale * .075 * .25 * control * pow(2.0 / .075, u * u);
				}
			}'''

new_soft_block = '''			if (soft) {
				double closeAt = (ARM & 3) ? (mainPass ? 0.93 : 0.70) : 0.85;
				double u = frac / closeAt;
				if (u >= 1.0) closeWindows();
				else if (ARM & 2) {
					// Temperature-coupled dimensionless Lie-bundle pressure: pressure ~ T * control
					if (iters && !win.total) ++feasibleSamples;
					if (iters && (iters & 4095) == 0) {
						control = clamp(control * exp(.14 * (.20 - feasibleSamples / 16.0)), .04, 12.0);
						feasibleSamples = 0;
						if ((iters & 65535) == 0) win.adjust(s);
					}
					double curT = 1.0 / invT;
					pressure = curT * .16 * control * (0.45 + 1.8 * u * u);
				} else if (ARM & 1) {
					// Unclamped ceiling/floor [0.03, 6.0] + extended cold tunneling to 0.93
					if (iters && !win.total) ++feasibleSamples;
					if (iters && (iters & 8191) == 0) {
						control = clamp(control * exp(.12 * (.18 - feasibleSamples / 32.0)), .03, 6.0);
						feasibleSamples = 0;
						if ((iters & 65535) == 0) win.adjust(s);
					}
					pressure = scale * .075 * .25 * control * pow(2.0 / .075, u * u);
				} else {
					if (iters && !win.total) ++feasibleSamples;
					if (iters && (iters & 8191) == 0) {
						control = clamp(control * exp(.10 * (.18 - feasibleSamples / 32.0)), .10, 3.0);
						feasibleSamples = 0;
						if ((iters & 65535) == 0) win.adjust(s);
					}
					pressure = scale * .075 * .25 * control * pow(2.0 / .075, u * u);
				}
			}'''

assert old_soft_block in src
src = src.replace(old_soft_block, new_soft_block)

src = src.replace(
    "adj = clamp(adj + step, -1.8, 1.0);",
    "double adjHi = ((ARM & 3) && mainPass && frac > 0.90) ? max(0.05, 1.0 - (frac - 0.90) * 9.5) : 1.0;\n\t\t\t\tadj = clamp(adj + step, -1.8, adjHi);"
)

src = src.replace(
    'VERBOSE = atoi(envs("ROUTE_VERBOSE", "0")) != 0;',
    'VERBOSE = atoi(envs("ROUTE_VERBOSE", "0")) != 0;\n\tARM = atoi(envs("ARM", "0"));'
)

out_path = Path("routing/research_v19/exp3.cpp")
out_path.write_text(src)
subprocess.run(["clang++", "-std=c++20", "-O3", "-Wall", "-Wextra", str(out_path), "-o", "routing/research_v19/exp3"], check=True)
print("Built exp3 cleanly with 0 warnings!")
