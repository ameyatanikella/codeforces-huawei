# Generator calibration against official results (started 2026-12-09)

Goal: a local generator whose instances reproduce the official per-test behaviour of v0, v2 and v3
(score level, gain v0->v2, gain v2->v3), so local experiments predict judge results.
Official data: `../official_results.csv` (v0 = 858.99, v2 = 869.36, v3 = 882.88).

## Files

| File | Purpose |
|---|---|
| `local_memory.csv` | Peak RSS of v0/v2/v3 on this machine at N = 12..500 (rand and prec families) |
| `fit_sizes.py` | Estimates each official test's N from judge memory readings |
| `gen_param.py` | Parametric generator; knobs documented in its docstring |
| `sweep.py` | Runs v0/v2/v3 on generated instances, appends fingerprints to a CSV. `SPEED=0.5` halves all budgets |
| `sweep1..4.txt/.csv` | Sweep configurations and results, all at N = 500 |

Reproduce: `python3 -I fit_sizes.py local_memory.csv ../official_results.csv 500` and
`python3 -I sweep.py sweep1.txt out.csv WORKDIR BINDIR` (BINDIR holds compiled solver, solver_v2, solver_v3).

## Findings

1. **Sizes.** Model judge_mem = floor(k_v * (rss_v(N) - base)) with rss_v a quadratic in N fits 74 of 75 judge
   readings exactly (k: v0 1.00, v2 0.64, v3 0.76). Anchored on largest N <= 500, an assumption, since k and N
   trade off. Tests 3, 6, 10, 13, 23 are N ~ 494-500. The rest spread from ~30 (#20) to ~493 (#15): the
   rank groups of five hold, but sizes within a group vary (for example 311-355 and 387-424), so these are
   not five fixed sizes.
2. **Score level is set mainly by budget slack.** On the default configuration,
   ln(v3 points) = 4.379 - 0.905/slack (R^2 = 0.997, 12 instances). Inverting it, the official
   largest-tier scores of 33-37 correspond to slack of about 1.04-1.18, which are tight budgets. 25.2 (#13)
   is below the slack floor of about 32 and needs another factor (correlated risk, clusters, sparse gains).
3. **Flat official tests can be reproduced.** Gain-correlated risk (rcorr=0.9), dense short-range precedence
   (edges=8 span=25) and narrow windows (win=0.05) all give gains under 0.4% per step, like #3 and #13.
4. **Large official gains could not be reproduced.** Across 104 full-speed instances in about 40
   configurations, the largest combined v0->v3 gain was 4.4%, and none reached 5%. Officially, #10 gained
   13.0%, #23 11.0% and #6 6.0%. Replicate noise is about 0.5%, so the gap is real.
   Shrinking budgets to 1/2 and 1/4 did not produce large gains either (at most about 2.8% per step), so
   a slower judge CPU does not explain it.

5. **The four structural hypotheses don't reproduce the large gains** (sweep5, 34 instances): a budget
   near the cheapest cost under the constraints (`bmode=1`), high-gain chains against Smith order (`chain`,
   `anti`), heavy-tailed cost (`otail`, `pinlog`), and interacting constraints. The largest combined v0->v3
   gain is 3.5%. Several give official-like score levels (26-38) and flat behaviour.
6. **Extreme time starvation does** (sweep6/7, `SPEED`). With budgets at 1/20 and 1/50 of normal, responsive
   configurations jump: v0->v2 reaches +11-18% at 1/50, and v2->v3 reaches +4.7% at 1/20. The flat families
   (rcorr=0.9, edges=8 span=25) stay flat, like official #3 and #13. This revises finding 4, which only
   tested 1/2 and 1/4. Neither budget reproduces both official steps together (about +5% and then +5-8%),
   and a judge 20-50x slower than this machine is implausible for hardware alone.

## Status and next hypotheses

Leading hypothesis: on the judge the solvers do far less search per second than here. Candidates are a
32-bit build (GNU G++17 7.3.0 on Codeforces is 32-bit MinGW, slow at 64-bit integer arithmetic and long
double), a platform-specific slow call in a hot loop, or official instances that are expensive per move
(for example many precedence edges). Measure it directly with Codeforces custom invocation: run a copy of
v3 with VERBOSE on (stderr prints anneal iteration counts) on an instance with a known local iteration
count, and compare.

Validation (fit using only v0/v2, predict v3) is still pending until the speed factor is known.

## Judge speed probe

`make_probe.py` builds `probe_v3.cpp` (about 59.8 KB, under the 64 KB source limit): v3 with a built-in
deterministic N=500 instance, a 2.0 s search budget, verbose diagnostics on stdout, four micro-benchmarks,
a `clock()` sleep test and platform facts. Run it in Codeforces Custom Invocation with empty input, once
per compiler option, and compare with `probe_reference.txt`.
- Identical `seed ... F=` lines confirm the same instance was built.
- Ratio of the first `anneal: iters=` line (local about 21-22 million) = search speed ratio.
- `bench ns/op` separates 64-bit multiply, 64-bit divide, `exp` and random memory reads.
- `sleep 0.3 s: clock() advanced` near 0.3 means `clock()` measures wall time there (Windows msvcrt),
  so v3's CPU-time budget is really a wall-time budget on the judge.
