// Judge probe: how fast are the annealer's random table reads at different table sizes?
// Run in Codeforces Custom Invocation (G++20, empty input). Prints one line per case.
// Each iteration does six independent random reads (like one block-rotation delta) from an
// N x N table of the given entry width, plus a cheap accept test that rarely writes.
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <vector>
using namespace std;

static uint64_t S = 88172645463325252ULL;
static inline uint64_t nx() { S ^= S << 13; S ^= S >> 7; S ^= S << 17; return S; }

template <class T> static void run(const char *name, int n, double secs) {
	vector<T> tab((size_t)n * n);
	for (size_t i = 0; i < tab.size(); ++i) tab[i] = (T)(nx() & 0x7FFF);
	vector<int> perm(n);
	for (int i = 0; i < n; ++i) perm[i] = i;
	long it = 0;
	uint64_t acc = 0;
	auto t0 = chrono::steady_clock::now();
	double el = 0;
	while (el < secs) {
		for (int k = 0; k < 4096; ++k, ++it) {
			uint64_t r = nx();
			int a = (int)(((r & 0xFFFFFFFFu) * (uint64_t)n) >> 32), b = (int)(((r >> 32) * (uint64_t)n) >> 32);
			int c = (a + 1 + (int)(r & 7)) % n, d = (b + 3) % n;
			int pa = perm[a], pb = perm[b], pc = perm[c], pd = perm[d];
			uint32_t o = (uint32_t)tab[(size_t)pa * n + pb] + tab[(size_t)pb * n + pc] + tab[(size_t)pc * n + pd];
			uint32_t w = (uint32_t)tab[(size_t)pa * n + pc] + tab[(size_t)pd * n + pb] + tab[(size_t)pb * n + pa];
			if (w > o + 60000) { int t = perm[a]; perm[a] = perm[b]; perm[b] = t; }  // rare "accept"
			acc += w - o;
		}
		el = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
	}
	printf("%-10s n=%d table=%7.0f KB  ns/iter=%6.2f  (chk %llu)\n", name, n, tab.size() * sizeof(T) / 1024.0, el * 1e9 / it,
		   (unsigned long long)(acc & 0xFF));
}

int main() {
	const double t = 0.25;
	run<uint32_t>("u32", 128, t);  //  64 KB
	run<uint32_t>("u32", 256, t);  // 256 KB
	run<uint32_t>("u32", 362, t);  // 512 KB
	run<uint32_t>("u32", 500, t);  // 977 KB (V15 at N=500)
	run<uint32_t>("u32", 724, t);  //   2 MB
	run<uint16_t>("u16", 500, t);  // 488 KB
	run<uint8_t>("u8", 500, t);    // 244 KB
	run<uint32_t>("u32", 500, t);  // repeat, to see drift
	return 0;
}
