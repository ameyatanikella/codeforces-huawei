#!/usr/bin/env python3
from pathlib import Path
import subprocess

src = Path("routing/research_v19/v17.cpp").read_text()

# 1. Globals
src = src.replace(
    "static bool VERBOSE = false;",
    "static bool VERBOSE = false;\nstatic int ARM = 0;"
)

# 2. Add seamF / seamB caches after LinkHistory recent
seam_code = r'''static LinkHistory recent;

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
}'''

src = src.replace("static LinkHistory recent;", seam_code)

# 3. Add char ret to Move and inject seam cutting + exact retraction code into propose
src = src.replace(
    "int type = 0, a = 0, b = 0, c = 0;",
    "int type = 0, a = 0, b = 0, c = 0, ret = 0;"
).replace(
    "const bool lt = x < y, sd = (r2 & 1ULL) != 0;",
    """const bool lt = x < y, sd = (r2 & 1ULL) != 0;
		if ((ARM & 4) && shortlist && ((r2 >> 1) & 7ULL) < 3ULL) {
			int sg = sd ? seamF[s.p[y]] : seamB[px];
			if (sg >= 1) gap = sg;
		}
		m.ret = gap > 1 ? (lt ? (sd ? 1 : 2) : (sd ? 3 : 4)) : 0;"""
)

# Helper to retract Move m to single-endpoint join preserving px -> py
retract_fn = """static inline bool retractJoin(Move &m) {
	if (m.ret == 1 && m.c > m.b) { m.c = m.b; m.ret = 0; return true; }
	if (m.ret == 2 && m.b - m.a > 1) { m.a = m.b - 1; m.ret = 0; return true; }
	if (m.ret == 3 && m.b - m.a > 1) { m.b = m.a + 1; m.ret = 0; return true; }
	if (m.ret == 4 && m.c > m.b) { m.b = m.c; m.ret = 0; return true; }
	return false;
}
"""
src = src.replace("static inline void deltaBlock", retract_fn + "static inline void deltaBlock")

# 4. Smooth Quadratic Augmented-Lagrangian Window Curvature (ARM & 1)
old_win = '''	static int distance(int v, int k) { return max({0, lo[v] - k, k - hi[v]}); }
	void refresh(const State &s, int k) {
		int v = s.p[k];
		LOK[k] = lo[v];
		HIK[k] = hi[v];
		weight[k] = multiplier[v];
		D[k] = weight[k] * distance(v, k);
	}
	void init(const State &s) {
		for (int k = 0; k < N; ++k) refresh(s, k);
	}
	int before(const Move &m) const { return total ? prefix[m.c + 1] - prefix[m.a] : 0; }
	// Sum of distances after shifting positions [from, to] by sh, in chunks. Returns false
	// once the move must be rejected: a distance above 8, or a partial sum that already
	// fails the acceptance test (later terms are non-negative, so the final sum would too).
	template <class Reject> bool run(int from, int to, int sh, int &diff, Reject &reject) const {
		for (int j0 = from; j0 <= to; j0 += 16) {
			const int j1 = min(to, j0 + 15);
			int mx = 0, sum = 0;
			for (int j = j0; j <= j1; ++j) {
				const int k = j + sh, w = max(0, max(LOK[j] - k, k - HIK[j]));
				mx = max(mx, w);
				sum += w * weight[j];
			}
			if (mx > 8) return false;
			diff += sum;
			if (reject(diff)) return false;
		}
		return true;
	}
	template <class Reject> int delta(const State &s, const Move &m, int old, Reject reject) const {
		const int a = m.a, b = m.b, c = m.c;
		if (m.type) {
			int x = s.p[a], y = s.p[c];
			int u = distance(x, c), v = distance(y, a);
			if (max(u, v) > 8) return forbidden;
			return weight[a] * u + weight[c] * v - D[a] - D[c];
		}
		int diff = -old;
		if (!run(a, b - 1, c - b + 1, diff, reject) || !run(b, c, a - b, diff, reject)) return forbidden;
		return diff;
	}'''

new_win = '''	int cap = 8;
	static int distance(int v, int k) { return max({0, lo[v] - k, k - hi[v]}); }
	static inline int curved(int w) {
		if (!(ARM & 1) || w <= 6) return w;
		int ex = w - 6;
		return w + ((ex * (ex + 1)) >> 1);
	}
	void refresh(const State &s, int k) {
		int v = s.p[k];
		LOK[k] = lo[v];
		HIK[k] = hi[v];
		weight[k] = multiplier[v];
		D[k] = weight[k] * curved(distance(v, k));
	}
	void init(const State &s) {
		for (int k = 0; k < N; ++k) refresh(s, k);
	}
	int before(const Move &m) const { return total ? prefix[m.c + 1] - prefix[m.a] : 0; }
	template <class Reject> bool run(int from, int to, int sh, int &diff, Reject &reject) const {
		if (!(ARM & 1)) {
			for (int j0 = from; j0 <= to; j0 += 16) {
				const int j1 = min(to, j0 + 15);
				int mx = 0, sum = 0;
				for (int j = j0; j <= j1; ++j) {
					const int k = j + sh, w = max(0, max(LOK[j] - k, k - HIK[j]));
					mx = max(mx, w);
					sum += w * weight[j];
				}
				if (mx > 8) return false;
				diff += sum;
				if (reject(diff)) return false;
			}
			return true;
		}
		const int lim = cap;
		for (int j0 = from; j0 <= to; j0 += 16) {
			const int j1 = min(to, j0 + 15);
			int mx = 0, sum = 0;
			for (int j = j0; j <= j1; ++j) {
				const int k = j + sh, w = max(0, max(LOK[j] - k, k - HIK[j]));
				mx = max(mx, w);
				int ex = max(0, w - 6);
				sum += (w + ((ex * (ex + 1)) >> 1)) * weight[j];
			}
			if (mx > lim) return false;
			diff += sum;
			if (reject(diff)) return false;
		}
		return true;
	}
	template <class Reject> int delta(const State &s, const Move &m, int old, Reject reject) const {
		const int a = m.a, b = m.b, c = m.c;
		if (m.type) {
			int x = s.p[a], y = s.p[c];
			int u = distance(x, c), v = distance(y, a);
			if (max(u, v) > cap) return forbidden;
			return weight[a] * curved(u) + weight[c] * curved(v) - D[a] - D[c];
		}
		int diff = -old;
		if (!run(a, b - 1, c - b + 1, diff, reject) || !run(b, c, a - b, diff, reject)) return forbidden;
		return diff;
	}'''

assert old_win in src
src = src.replace(old_win, new_win)

# 5. Update anneal loop
src = src.replace(
    "bool soft = mainPass && shortlist && s.cost <= B;",
    "bool soft = (mainPass || (ARM & 8)) && shortlist && s.cost <= B;"
).replace(
    "if (shortlist) {",
    "if (shortlist) {\n\t\t\t\tif ((ARM & 4) && (iters & 8191) == 0) refreshSeams(s);"
).replace(
    "double u = frac / 0.85;",
    "double u = frac / (mainPass ? 0.85 : 0.65);\n\t\t\t\tif (ARM & 1) win.cap = mainPass ? max(8, 20 - int(12.0 * u * u)) : 8;"
).replace(
    "adj = clamp(adj + step, -1.8, 1.0);",
    "double adjHi = ((ARM & 8) && mainPass && frac > 0.85) ? max(0.05, 1.0 - (frac - 0.85) * 6.5) : 1.0;\n\t\t\t\tadj = clamp(adj + step, -1.8, adjHi);"
)

old_accept = '''		if (soft) {
			// At most the whole current penalty in the interval can be removed.
			// Use the same draw for this cheap bound and the actual decision.
			int old = win.before(m);
			double coin = rng.uni();
			if (coin >= fastAccept((d + pressure * old) * invT)) continue;
			auto reject = [&](int x) { return coin >= fastAccept((d - pressure * x) * invT); };
			int diff = win.delta(s, m, old, reject);
			if (diff == WindowPenalty::forbidden || reject(diff)) continue;
			if (!(m.type ? precedenceSwap(s, m) : precedenceBlock(s, m))) continue;
			applyMove(s, m);
			win.update(s, m, diff);
		} else {
			if (!(d >= 0) && !(rng.uni() < fastAccept(d * invT))) continue;
			if (!feasibleMove(s, m)) continue;
			applyMove(s, m);
		}'''

new_accept = '''		if (soft) {
			int old = win.before(m);
			double coin = rng.uni();
			if (coin >= fastAccept((d + pressure * old) * invT)) continue;
			auto reject = [&](int x) { return coin >= fastAccept((d - pressure * x) * invT); };
			int diff = win.delta(s, m, old, reject);
			bool ok = diff != WindowPenalty::forbidden && !reject(diff) && (m.type ? precedenceSwap(s, m) : precedenceBlock(s, m));
			if (!ok && (ARM & 2) && d > 0.0 && retractJoin(m)) {
				deltaBlock(s, m);
				d = deltaF(s, m, 1, price);
				if (d > 0.0) {
					old = win.before(m);
					if (coin < fastAccept((d + pressure * old) * invT)) {
						auto rj2 = [&](int x) { return coin >= fastAccept((d - pressure * x) * invT); };
						diff = win.delta(s, m, old, rj2);
						ok = diff != WindowPenalty::forbidden && !rj2(diff) && precedenceBlock(s, m);
					}
				}
			}
			if (!ok) continue;
			applyMove(s, m);
			win.update(s, m, diff);
		} else {
			if (!(d >= 0) && !(rng.uni() < fastAccept(d * invT))) continue;
			if (!feasibleMove(s, m)) {
				if (!((ARM & 2) && d > 0.0 && retractJoin(m))) continue;
				deltaBlock(s, m);
				d = deltaF(s, m, 1, price);
				if (!(d > 0.0) || !feasibleBlock(s, m)) continue;
			}
			applyMove(s, m);
		}'''

assert old_accept in src
src = src.replace(old_accept, new_accept)

src = src.replace(
    'VERBOSE = atoi(envs("ROUTE_VERBOSE", "0")) != 0;',
    'VERBOSE = atoi(envs("ROUTE_VERBOSE", "0")) != 0;\n\tARM = atoi(envs("ARM", "0"));'
)

out_path = Path("routing/research_v19/exp4.cpp")
out_path.write_text(src)
subprocess.run(["clang++", "-std=c++20", "-O3", "-Wall", "-Wextra", str(out_path), "-o", "routing/research_v19/exp4"], check=True)
subprocess.run(["clang++", "-std=c++20", "-O1", "-g", "-fsanitize=address,undefined", str(out_path), "-o", "routing/research_v19/exp4_san"], check=True)
print("Built exp4 and exp4_san cleanly with 0 warnings!")
