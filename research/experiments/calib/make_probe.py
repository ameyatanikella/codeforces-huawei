#!/usr/bin/env python3
"""Build probe_v3.cpp: solver_v3 with a built-in N=500 instance and speed diagnostics.

Paste the output file into Codeforces Custom Invocation (empty input). It prints ONE short line
(Custom Invocation truncates long output): annealing iteration counts, final score, timers, four
micro-benchmarks, whether clock() advances during sleep (CPU time vs wall time) and platform facts.
Search budget is 2.0 s instead of 4.55 s, so the run stays short. Compare every number
with the local reference run (calib/probe_reference.txt).

MODE (third argument) changes only the math on the annealing path:
  normal  v3 as submitted (default)
  slow    local emulation of the judge: exp() and log() padded by a spin loop to about 55 ns per call
  fast    v3.1 candidate: acceptance uses an early reject (z < -20) plus Schraudolph's bit-trick exp,
          and a move's change in log(Q+G) uses the series ln(1+x) = x - x^2/2 + x^3/3 - x^4/4
          (exact log when |x| >= 0.05); every absolute score still uses the real log()

usage: make_probe.py [SOLVER_SRC] [OUT] [MODE] [PAD]
"""
import re, sys, os

here = os.path.dirname(os.path.abspath(__file__))
src = sys.argv[1] if len(sys.argv) > 1 else os.path.join(here, "..", "solver_v3.cpp")
out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(here, "probe_v3.cpp")
mode = sys.argv[3] if len(sys.argv) > 3 else "normal"
pad = int(sys.argv[4]) if len(sys.argv) > 4 else 25
if mode not in ("normal", "slow", "fast"):
    raise SystemExit("MODE must be normal, slow or fast")
s = open(src).read()

# Codeforces caps source size at 64 KB: drop full-line comments and blank lines.
s = "\n".join(l for l in s.splitlines() if l.strip() and not l.strip().startswith("//")) + "\n"

def sub(old, new):
    global s
    if s.count(old) != 1:
        raise SystemExit(f"expected exactly one occurrence of: {old[:60]!r}")
    s = s.replace(old, new)

head = r'''#ifdef _WIN32
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
static void probeSleep300() { Sleep(300); }
#else
#include <unistd.h>
static void probeSleep300() { usleep(300000); }
#endif
'''
s = head + s

sub("using ll = long long;\n", "using ll = long long;\nstatic long PROBE_IT1 = -1, PROBE_IT2 = -1;\nstatic const char *PROBE_MODE = \"" + mode + "\";\nstatic double PROBE_B[4], PROBE_SLEEP_CLK, PROBE_SLEEP_WALL, PROBE_PEXP;\n")
if mode == "normal":
    math = "static inline double PEXP(double z) { return exp(z); }\n"
elif mode == "slow":
    math = f"""static volatile double PROBE_SINK = 1.0;
static inline void probePad() {{ for (int i = 0; i < {pad}; i++) PROBE_SINK = PROBE_SINK * 1.0000001 + 1e-9; }}
static inline double PEXP(double z) {{ double r = exp(z); probePad(); return r; }}
static inline double PLOG(double z) {{ double r = log(z); probePad(); return r; }}
"""
else:
    math = r"""static inline double PEXP(double z) {
    if (z < -20.0) return 0.0;
    if (z >= 0.0) return 1.0;
    int32_t bits = (int32_t)(12102203.0f * (float)z + 1064986823.0f);
    float r;
    memcpy(&r, &bits, sizeof r);
    return (double)r;
}
"""
s = s.replace("using ll = long long;\n", "using ll = long long;\n" + math, 1)
if mode != "normal":
    for old, k in (("exp(d / T)", 3), ("exp(d / Tk[k])", 1), ("exp(a)", 1)):
        if s.count(old) != k:
            raise SystemExit(f"expected {k} x {old}, found {s.count(old)}")
        s = s.replace(old, "P" + old.upper()[:3] + old[3:])
if mode == "slow":
    sub("return U == 0 ? 0.0 : log(max(Qsum + G, 1e-12));", "return U == 0 ? 0.0 : PLOG(max(Qsum + G, 1e-12));")
if mode == "fast":
    sub("return logq(s.G + m.dG) - logq(s.G) -", "return dlogq(s.G, m.dG) -")
    sub("static ll fullCost(const vector<int> &p) {", r"""static inline double dlogq(double G, double dG) {
    if (U == 0) return 0.0;
    double base = Qsum + G;
    if (base < 1.0 || Qsum + G + dG < 1e-12) return logq(G + dG) - logq(G);
    double x = dG / base;
    if (x >= 0.05 || x <= -0.05) return logq(G + dG) - logq(G);
    return x * (1.0 - x * (0.5 - x * (1.0 / 3.0 - x * 0.25)));
}
static ll fullCost(const vector<int> &p) {""")
sub('    if (VERBOSE)\n        fprintf(stderr, "anneal: iters=%ld', '    if (PROBE_IT1 < 0) PROBE_IT1 = iters; else if (PROBE_IT2 < 0) PROBE_IT2 = iters;\n    if (VERBOSE)\n        fprintf(stderr, "anneal: iters=%ld')

# Built-in deterministic instance (identical on every platform: integer RNG, integer formatting).
gen = r'''static uint64_t PROBE_S = 20261209ULL;
static uint64_t probeNext() {
    uint64_t z = (PROBE_S += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}
static void probeReal(string &t, unsigned milli) {
    char b[16];
    snprintf(b, sizeof b, "%u.%03u ", milli / 1000, milli % 1000);
    t += b;
}
static void readAll() {
    const int n = 500;
    string t;
    t.reserve(4 << 20);
    vector<int> h(n), pos(n);
    for (int i = 0; i < n; i++) h[i] = i;
    for (int i = n - 1; i > 0; i--) swap(h[i], h[probeNext() % (uint64_t)(i + 1)]);
    for (int k = 0; k < n; k++) pos[h[k]] = k;
    vector<ll> o(n), pi(n), po(n);
    const ll l0 = 2000;
    for (int i = 0; i < n; i++) {
        o[i] = (ll)(probeNext() % 3001);
        pi[i] = 1 + (ll)(probeNext() % 200);
        po[i] = 1 + (ll)(probeNext() % 200);
    }
    ll ctx = l0, c = 0;
    for (int k = 0; k < n; k++) {
        int a = h[k];
        c += pi[a] * ctx + po[a] * o[a];
        ctx += o[a];
    }
    t += to_string(n) + " " + to_string(l0) + " " + to_string(2 * c) + "\n";
    for (int i = 0; i < n; i++) {
        probeReal(t, (unsigned)(probeNext() % 100001));
        t += to_string(o[i]) + " " + to_string(pi[i]) + " " + to_string(po[i]) + "\n";
    }
    for (int m = 0; m < 2; m++)
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++)
                probeReal(t, i == j ? 0u : (unsigned)(probeNext() % (m == 0 ? 100001 : 1001)));
            t += "\n";
        }
    vector<pair<int, int>> e;
    while ((int)e.size() < 250) {
        int a = (int)(probeNext() % n), b = (int)(probeNext() % n);
        if (a == b) continue;
        if (a > b) swap(a, b);
        pair<int, int> ed(h[a], h[b]);
        if (find(e.begin(), e.end(), ed) == e.end()) e.push_back(ed);
    }
    t += to_string(e.size()) + "\n";
    for (auto &ed : e) t += to_string(ed.first + 1) + " " + to_string(ed.second + 1) + "\n";
    for (int i = 0; i < n; i++) {
        int k = pos[i], w = (int)(probeNext() % (n / 2 + 1));
        int lo = max(0, k - (int)(probeNext() % (w + 1))), hi = min(n - 1, k + (int)(probeNext() % (w + 1)));
        t += to_string(lo + 1) + " " + to_string(hi + 1) + "\n";
    }
    IN.assign(t.begin(), t.end());
    IN.push_back(0);
}
static void probeBench() {
    using C = chrono::steady_clock;
    auto sec = [](C::time_point a, C::time_point b) { return chrono::duration<double>(b - a).count(); };
    auto t0 = C::now();
    uint64_t x = 1;
    for (int i = 0; i < 20000000; i++) x = x * 6364136223846793005ULL + 1442695040888963407ULL;
    auto t1 = C::now();
    volatile ll dv = 7;
    ll y = 1;
    for (int i = 0; i < 10000000; i++) y = y / dv + (ll)i * 1000003LL;
    auto t2 = C::now();
    double ex = 0;
    for (int i = 0; i < 5000000; i++) ex += exp(-(double)(i & 1023) * 1e-3);
    auto t3 = C::now();
    vector<double> a(250000);
    for (size_t i = 0; i < a.size(); i++) a[i] = (double)i * 0.5;
    uint64_t r = 12345;
    double acc = 0;
    for (int i = 0; i < 10000000; i++) {
        r = r * 6364136223846793005ULL + 1;
        acc += a[(r >> 33) % 250000];
    }
    auto t4 = C::now();
    PROBE_B[0] = sec(t0, t1) * 1e9 / 2e7;
    PROBE_B[1] = sec(t1, t2) * 1e9 / 1e7;
    PROBE_B[2] = sec(t2, t3) * 1e9 / 5e6;
    PROBE_B[3] = sec(t3, t4) * 1e9 / 1e7;
    auto t5 = C::now();
    double pe = 0;
    for (int i = 0; i < 2000000; i++) pe += PEXP(-(double)(i & 1023) * 1e-3 - 1e-4);
    PROBE_PEXP = sec(t5, C::now()) * 1e9 / 2e6;
    if (pe == 0.123) puts("");
    if ((double)(x >> 11) + (double)y + ex + acc == 0.123) puts("");
    clock_t c0 = clock();
    auto w0 = C::now();
    probeSleep300();
    PROBE_SLEEP_CLK = double(clock() - c0) / CLOCKS_PER_SEC;
    PROBE_SLEEP_WALL = sec(w0, C::now());
}
'''
s = re.sub(r"static void readAll\(\) \{.*?IN\.push_back\(0\);\n\}\n", lambda m: gen, s, count=1, flags=re.S)
if "probeBench" not in s:
    raise SystemExit("readAll replacement failed")

sub('const double TL = atof(envs("ROUTE_TL", "4.55"));', 'const double TL = atof(envs("ROUTE_TL", "2.0"));')
sub("    fputs(buf.c_str(), stdout);\n", "")
sub("    return 0;\n}\n", r"""    double probeWall = chrono::duration<double>(chrono::steady_clock::now() - T_START).count();
    double probeClk = double(clock() - CPU_START) / CLOCKS_PER_SEC;
    probeBench();
    printf("it1=%ld it2=%ld pts=%.3f F=%.5f wall=%.2f clk=%.2f mul=%.2f div=%.2f exp=%.2f rr=%.2f pexp=%.2f mode=%s sleep:clk=%.2f,wall=%.2f ptr=%d long=%d gcc=%s\n",
           PROBE_IT1, PROBE_IT2, 100.0 * exp(BEST_F) * (U > 0 ? 1.0 / U : 1.0), BEST_F, probeWall, probeClk,
           PROBE_B[0], PROBE_B[1], PROBE_B[2], PROBE_B[3], PROBE_PEXP, PROBE_MODE, PROBE_SLEEP_CLK, PROBE_SLEEP_WALL, (int)sizeof(void *), (int)sizeof(long),
#ifdef __VERSION__
           __VERSION__
#else
           "?"
#endif
    );
    return 0;
}
""")

open(out, "w").write(s)
print(f"wrote {out}: {len(s.encode())} bytes")
