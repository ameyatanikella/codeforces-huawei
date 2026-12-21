# V16: can more search reach 914? (2026-12-12)

Short answer: no. 914 needs +0.76% over V15 (907.14 official). V15 given 16× and 64× its
judge-equivalent time gains only about +0.35% and +0.41% locally.

## Headroom (headroom.csv, headroom.sh, hsum.py)
V15 (`../solver_v15.cpp`, clang -O2), 8 dev instances (`../research_v11/dev`, generator offset 7770001),
2 s × 3 seeds vs 32 s and 128 s × 1 seed. Runs were 6 at a time (wall-clock TL), so treat single cells as noisy.

| instance | 2 s seed sd | 32 s (16×) | 128 s (64×) |
|---|---:|---:|---:|
| fa_0 | 0.09% | +0.21% | +0.43% |
| fb_0 | 0.24% | +0.34% | +0.10% |
| fc_0 | 0.06% | +0.41% | +0.18% |
| fd_0 | 0.17% | +0.46% | +0.37% |
| h00a | 0.01% | +0.22% | +0.24% |
| h05a | 0.06% | +0.52% | +0.45% |
| h09a | 0.27% | +0.48% | +0.83% |
| h11a | 0.28% | +0.12% | +0.66% |
| **mean** | | **+0.35%** | **+0.41%** |

Calibration so far: official ≈ 0.7-1.0 × mean(local hard, fp). So even a 64× faster V15 projects to
about +0.3-0.4% official (≈ 910-911), short of 914. Any route to 914 has to beat 64× the current search.

## Other checks
- Planted-path instances (planted.py, planted2.py; genx.py exposes the generator's hidden order):
  V15 beats the planted path by 2-5% points on fa/fb/fc/fd_0, using 82-96% of the planted links.
- Route structure (look.py): link value is about 70% of the per-agent best (an assignment-style bound
  that ignores cost); on h00a/h05a the route is far from Smith order (corr 0.56/0.17), on h09a/h11a close (0.96/0.88).

## Rewrite attempt: EAX-style genetic search (ga/, 2026-12-12) — gate failed
`ga/ga.cpp` = V15 input, seeds, budget repair and annealer, with the main search replaced by a population
of P annealed routes recombined by EAX-single (one AB-cycle of parent B's directed links applied to
parent A; subtours joined by the best directed 2-exchange over candidate lists; child replaces A if better).
`ga/ga_part.cpp` holds the new code; `ga/cfg.sh` reruns the population-size check. TL 2 s, seed 12345.

- P=30 (half the time building the population): 93-98% of children violate windows (and precedence on
  h00a); invalid children are 0.03-0.14 worse in F because global re-joins reorder the route and raise
  cost. Valid children average slightly worse than their parent; ~2% improve it. Points vs V15 2 s mean:
  h00a 32.04 vs 33.28 (−3.7%), fa_0 39.70 vs 40.21 (−1.3%), fb_0 38.91 vs 39.09.
- P=8 and P=4 (80-90% of time in the population): the GA phase found 0-7 improving children per run;
  the result is just the best of P shorter anneals, slightly below V15 (fa_0 40.18, fb_0 39.19/39.09,
  h00a 33.19/33.23, h09a 44.33/44.39 vs V15 40.21, 39.09, 33.28, 44.50).
- Why it fails: splitting the time across a population costs more than recombination recovers
  (16× time is worth only +0.35%, so 1/30 of the time costs several %), and joining subtours anywhere
  breaks positional windows and the order-dependent cost. This matches V15's finding that even exhaustive
  link-based crossover of strong parents lifts only +0.012%.
Not pursued further: no tuning or equal-time screen, since no configuration came near V15.

## V16: parameter screens and exact speedup (v16/, 2026-12-12)
`v16/v16.cpp` = V15 with env knobs for the annealer's constants (defaults reproduce V15 bit for bit
under `-DFAKE_CLOCK`); `v16b` adds an incoming-regret proposal arm; `v16c` adds the exact window speedup;
`v16d` adds a slow-then-quench cooling knob (K_QF). All runs TL 2.0, pooled against v15 + v16c controls
(identical behaviour, so their gap is the noise floor: ±0.01-0.04%).

| arm | hard | fp | mixed | varied | verdict |
|---|---:|---:|---:|---:|---|
| K_TGT 0.7 / 1.4 | | | | | −0.10% / +0.01% (s1, dev) — dead |
| K_GLIM 3 / 10 | | | | | −0.10% / −0.08% — dead |
| K_INQ 0.125 (incoming regret) | +0.01% | −0.04% | | | dead (c1) |
| K_SL12 8 | +0.00% | −0.00% | | | dead (c1) |
| K_EXTRA 0.5 (early cost weight) | −0.07% | +0.00% | −0.03% | +0.01% | dead (c6, 162 inst) |
| K_DECS 0.06 (slower cooling) | +0.11% | −0.04% | −0.07% | +0.07% | family-split |
| K_DECS 0.08 | +0.15% | −0.06% | −0.12% | +0.10% | family-split |
| K_DECS 0.06-0.08 + K_QF 0.8 (quench) | +0.12% | −0.05% | −0.05% | +0.04% | family-split |

Slower cooling helps instances whose anneal is still far from converged (hard, high run-to-run spread)
and hurts fp (planted path) and gen.py mixed. Gating by window width, gain sparsity, or mid-run
link-snapshot agreement recovered at most +0.02-0.05% overall, found post hoc on the same data —
not shipped.

Exact speedup (kept): WindowPenalty caches each position's window and distance, scans a rotation in
16-position chunks and stops as soon as the partial sum already fails the acceptance test (all later terms
are ≥ 0), and refreshes only the moved range. Main-anneal iterations +1% to +9%; routes identical to V15
under the fake clock on 45 instances (hard, fp, mixed, varied, stress, N=1, N=2).
Worth about +0.01% (16× time = +0.35%), below official noise.

Shipped as `routing/solver_v16.cpp` / `solver_v16_submit.cpp` (61,611 B LF, 2,205 lines, 63,816 B CRLF),
made with `research_v16/minify.py`; posix and mock-Windows assembly identical to the readable source;
0 warnings on C++17/20/23; ASan+UBSan clean on 9 instances.
Minifier hazard found: dropping the space in `extern "C" __declspec` gives `"C"__declspec`, a user-defined
literal — an error only on Windows, invisible to the local assembly diff. minify.py now treats quotes as
word characters; check the `_WIN32` block by replacing `#ifdef _WIN32` with `#if 1` and running
`clang++ -fsyntax-only -DMOCK_WIN -fms-extensions -fdeclspec`.

Judge cache probe: `calib/probe_mem.cpp` times random reads from 64 KB-2 MB tables (Custom Invocation,
empty input). Locally (M5) a 1 MB uint32 table costs only ~10% more than 488 KB uint16. SR packs 27 bits
(gain 17 + risk 10), so a smaller table would need an approximate pre-filter; only worth building if the
judge shows a large gap.

Judge result (user's Custom Invocation, 2026-12-12), ns per probe iteration, judge vs M5:
u32 64 KB 8.36 vs 4.48 (1.87×), 256 KB 8.67 vs 4.64 (1.87×), 512 KB 10.10 vs 4.27 (2.37×),
977 KB 10.81/10.62 vs 4.39/4.67 (≈2.4×), 2 MB 10.92 vs 5.12; u16 488 KB 8.86 vs 3.92;
u8 244 KB 5.64 vs 3.43 (not comparable: its sums never reach the rare "accept" branch).
The judge's cache edge is between 256 and 512 KB. V15's 977 KB table costs about +25% over an in-cache
table on this read-only probe, and a u16 table would recover only ~17% of probe time. Table reads are a
small part of a real iteration, so a smaller SR would speed the solver ~3-5% (≈ +0.005-0.01% score) and
needs an approximate pre-filter because gain+risk take 27 bits. Not built.

## V16 official result (2026-12-12)
906.81 (rows added to routing/official_results.csv as v16). vs V15 907.14: −0.34, 14W/10L, per-test diff
sd 0.13. Same-design totals V13/V13r/V14/V15/V16 = 906.73/907.12/906.92/907.14/906.81, sd 0.19, so the
gap is noise, as expected for a solver whose routes match V15's. Per-test records on tests 2, 14, 15, 21, 25
lift the sum of per-test bests from 908.80 to 908.99. Test 25 ran 2,921 ms CPU, the wall-cap fallback
under judge load (V13 tests 14/24 and V14 test 6 did the same), and still set a record.
