// Exact local-optimality probe: for a route, evaluate every move of several classes by full
// recomputation of the official score (windows, precedence and budget enforced) and report how
// many improve it and by how much. usage: probe_moves INSTANCE ROUTE
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <vector>
using namespace std;
int N; long long L0, B; vector<double> Q; vector<long long> O, PIN, POUT; vector<double> S, R;
vector<pair<int,int>> E; vector<int> LO, HI; double Qs, UP;
double score(const vector<int>& p, vector<int>& pos) {  // -1 if invalid
	for (int k = 0; k < N; k++) { int a = p[k]; if (k + 1 < LO[a] || k + 1 > HI[a]) return -1; pos[a] = k; }
	for (auto [a, b] : E) if (pos[a] >= pos[b]) return -1;
	long long ctx = L0, c = 0; double g = 0, r = 0;
	for (int k = 0; k < N; k++) {
		int a = p[k]; c += PIN[a] * ctx + POUT[a] * O[a]; ctx += O[a];
		if (k + 1 < N) { g += S[(size_t)a * N + p[k + 1]]; r += R[(size_t)a * N + p[k + 1]]; }
	}
	if (c > B) return -1;
	return 100.0 * (Qs + g) / UP * exp(-(double)c / B) * exp(-0.002 * r);
}
int main(int argc, char** argv) {
	ifstream in(argv[1]), out(argv[2]);
	in >> N >> L0 >> B; Q.resize(N); O.resize(N); PIN.resize(N); POUT.resize(N); Qs = 0;
	for (int i = 0; i < N; i++) { in >> Q[i] >> O[i] >> PIN[i] >> POUT[i]; Qs += Q[i]; }
	S.resize((size_t)N * N); R.resize((size_t)N * N);
	for (auto& x : S) in >> x; for (auto& x : R) in >> x;
	int M; in >> M; E.resize(M); for (auto& [a, b] : E) { in >> a >> b; a--; b--; }
	LO.resize(N); HI.resize(N); for (int i = 0; i < N; i++) in >> LO[i] >> HI[i];
	UP = Qs + 100.0 * (N - 1);
	vector<int> p(N), pos(N); for (auto& x : p) { out >> x; x--; }
	double base = score(p, pos);
	struct Stat { long tried = 0, valid = 0, impr = 0; double best = 0; } st[6];
	const char* nm[6] = {"swap(v5 has)", "orOpt1-3 fwd(v5 has)", "reverse len2", "reverse len3-8", "reverse len9+", "orOpt2-3 reversed"};
	auto test = [&](int cls, const vector<int>& q) {
		st[cls].tried++; double v = score(q, pos); if (v < 0) return; st[cls].valid++;
		double d = v / base - 1; if (d > 1e-12) { st[cls].impr++; st[cls].best = max(st[cls].best, d); }
	};
	vector<int> q;
	for (int i = 0; i < N; i++) for (int j = i + 2; j < N; j++) { q = p; swap(q[i], q[j]); test(0, q); }
	for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) {
		int len = j - i + 1; q = p; reverse(q.begin() + i, q.begin() + j + 1);
		test(len == 2 ? 2 : len <= 8 ? 3 : 4, q);
	}
	for (int L = 1; L <= 3; L++) for (int i = 0; i + L <= N; i++) for (int t = 0; t + L <= N; t++) {
		if (t == i) continue;
		vector<int> seg(p.begin() + i, p.begin() + i + L), rest; rest.reserve(N);
		for (int k = 0; k < N; k++) if (k < i || k >= i + L) rest.push_back(p[k]);
		q = rest; q.insert(q.begin() + t, seg.begin(), seg.end()); test(1, q);
		if (L >= 2) { q = rest; q.insert(q.begin() + t, seg.rbegin(), seg.rend()); test(5, q); }
	}
	printf("base %.6f\n", base);
	for (int c = 0; c < 6; c++) printf("%-22s tried %8ld valid %8ld improving %6ld best %+.4f%%\n", nm[c], st[c].tried, st[c].valid, st[c].impr, 100 * st[c].best);
}
