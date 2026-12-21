# Handoff: Codeforces 2291 A, Multi-Agent Collaboration Routing (updated 2026-12-09)

Working directory: `/Users/ameya/Downloads/files/routing`. All paths below are relative to it. Earlier
handoffs are archived in `handoff/archive/` (`HANDOFF_2026-12-09_v3.md`, `HANDOFF_2026-12-09_v3_1.md`).

## Status

| Version | Official total (25 preliminary tests) | Notes |
|---|---:|---|
| v0 `solver.cpp` | 858.9887 | baseline |
| v2 `solver_v2.cpp` | 869.3618 | large neighbourhoods; +10.4 at equal time |
| v3 `solver_v3.cpp` | 882.8770 | 3-opt exchanges combined by DP, arc penalties, timer change |
| **v3.1 `solver_v3_1.cpp`, G++20** | **888.1460** | speed changes only; +5.27 over v3 (20 wins, 4 losses, 1 tie) |
| v3.1, G++23 | 859.6256 on tests 1-24 | test 25 missing from the pasted result; +4.01 over v3 on those 24 tests |
| v3.2 `solver_v3_2.cpp` | not submitted; **not promoted** | budget-gated research leads; locally neutral within noise (`solver_v3_2_notes.md`) |

- **Current final:** the user's last submission with a positive score, which is one of the v3.1 runs.
  The user hasn't said which one was last.
- **Not yet reported:** two noise-measurement copies were handed over for submission on G++20.
  `solver_v3_1_rerun.cpp` appends a comment, so it is the same code and the same seed.
  `solver_v3_1_seed2.cpp` changes the default seed from 12345 to 12346.
- **Leader:** 912.23 in the last public standings snapshot (historical).
- **The user's goal of 1,000 is very unlikely.** The evidence points to a ceiling in the low 900s.

Every per-test official result is in `official_results.csv`, with versions v0, v2, v3, v3.1_g23 and
v3.1_g20. Append each new submission there, and rerun
`python3 -I handoff/tools/analyze_official.py official_results.csv`. That script only reads the
v0/v2/v3 rows; extend it for new versions.

## Contest rules that matter (from the statement the user pasted)

- N <= 500; 0 <= Q, S <= 100; 0 <= R <= 1, all with at most 3 decimals; O <= 50000;
  prices <= 10000; L0 <= 200000; M <= 5000; B <= 1e15. Limits are 5 s and 256 MB.
- Points = 100 (Q+G)/(Q+100(N-1)) e^(-Cost/B) e^(-0.002E). An invalid output, TLE, RE or MLE scores 0
  on that test.
- **Only the last submission with a positive score goes to system testing.** Every experiment replaces
  the final. The chosen version must be resubmitted last, and confirmed positive, before the deadline.
- The final set is 100 tests: four new siblings of each preliminary test, with the same N and generator
  family and new seeds. Families are controlled so that gain, cost or risk dominates.
- The user can submit as often as they like. Codeforces rejects identical source, so make a one-line
  change: a comment for a pure timing rerun, or the `ROUTE_RNG` default for a seed rerun.
- The source limit is 65,536 bytes. `solver_v3_1.cpp` is 64,865 bytes (671 spare). v3.2 uses tab
  indentation, which frees about 10.9 KB with identical machine code: `solver_v3_2.cpp` is 60,553 bytes.
- The user submits and does the Custom Invocation runs themselves. Never submit on their behalf.
  Custom Invocation output is truncated after about 600 characters, so probes print one short line.

## Judge environment (measured with Custom Invocation probes)

The probe has a built-in N=500 instance and a 2.0 s budget. `it1` is the number of main-anneal
iterations. The development Mac (Apple Silicon) does about 22.5 M for v3 and 25.5 M for v3.1.

| Compiler | Pointer size | exp ns | 64-bit div ns | v3 `it1` | fast-math `it1` |
|---|---:|---:|---:|---:|---:|
| G++17 7.3.0 | 4 (32-bit) | 52.6 | 15.8 | 4.17 M | 5.29 M |
| G++20 13.2 | 8 | 64.2 | 12.1 | 4.20 M | 7.60 M |
| G++23 14.2 | 8 | 52.4 | 12.2 | 5.68 M | 6.62 M |

All of these are single runs: the user pasted each output twice, and the two copies were identical.
- On the judge, `clock()` measures wall time (msvcrt), so v3's "CPU budget" is effectively a wall-time
  budget there.
- `exp`/`log` and 64-bit division are slow on every judge compiler. Multiply and memory are as fast as
  on the Mac on 64-bit.
- Even after v3.1 the judge searches about 3-4x slower than the Mac. Raw CPU speed probably explains
  part of the remainder. The rest is unexplained.
- My earlier prediction of 10-16 M iterations with fast math was wrong. Locally, padding `exp`/`log`
  overstated their share because the padding can't overlap with other work.

## v3.1 (see `solver_v3_1_notes.md`)

The search logic, schedule and timer are the same as v3. The five changes:
1. Acceptance uses `fastAccept`: reject below -20, otherwise Schraudolph's exp.
2. A move's change in log(Q+G) uses a 4-term series when |x| < 0.05. Absolute scores use the exact log.
3. `RNG::range` uses Lemire's multiply-shift.
4. 1/B and 1/T are precomputed.
5. S and R are stored exactly in thousandths, packed as `S | R<<17` in one `uint32_t` (1 MB in total).

Checked with the exact-encoding test, ASan/UBSan on 30 instances, and a 37-case local comparison paired
against v3, which came out neutral locally (-0.16 +- 1.15 at 1 s, +0.24 +- 1.19 at 4.3 s).

## What the official data says (`calib/README.md` has details)

1. **Which tests improve is persistent.** The gain from v0 to v2 predicts the gain from v2 to v3
   (Pearson 0.75, p = 0.0006). Five tests produced 56% of the gain from v0 to v3.
2. **Sizes,** from judge memory readings with a fitted model (`calib/fit_sizes.py`, 74 of 75 readings
   fitted), assuming the largest N is 500:
   - #3, #6, #10, #13 and #23 are about 494-500.
   - The rest range from about 30 (#20) to about 493.
   - No test has N <= 10: v2/v3 finish such tests instantly, and every official run took 1.9 s or more.
3. **Flat tests** (#3, #13, #20, #21, #8, #9) barely move across versions. #20 scores exactly 29.2808911263
   every time, so it is probably optimal. Local families with strongly correlated risk, dense short-range
   precedence or narrow windows reproduce this flatness.
4. **Score level** follows the budget: ln(points) = 4.379 - 0.905/slack locally (R^2 = 0.997). The
   largest official tests imply slack of about 1.04-1.18, i.e. tight budgets.
5. **Large official gains (#10 +13%, #23 +11%) are not reproduced locally** across 138 full-speed
   instances in about 60 configurations (at most 4.4%). Starving the solver to 1/50 of its time
   reproduces the gain from v0 to v2, but not both steps at once. The local generator
   (`calib/gen_param.py`) is therefore only a coarse filter. Now that submissions are unlimited, judge
   A/B tests are the real measurement.
6. **Time elasticity.** Regressing the official gain from v2 to v3 on CPU time gives about +2% per
   doubling of time (weak, t = 1.6). Locally, 4x more time is worth about +1.7-2.5% per test on
   configurations with official-like scores.

## v3.2 and the 930 research (2026-12-09)

`research_930/routing_930_research.md` proposed exact-cost Pareto subset repair and a soft budget
penalty. Neither held up on fresh local instances. Ungated, subset repair was -0.159% (13/27) and
the soft budget +0.034% (22/18). v3.2 switches both on only when the route uses >= 88% of B.
Gated, on 6 tight families that were not used to set the gate, the change was -0.038% (22/26). An
A/A check with the gate off moved totals by up to 0.5%, so **local timing noise is as large as every
effect measured**. v3.2 is a judge A/B candidate on the theory that the large official tests are
budget-tight. Expect a tie. Details and raw CSVs: `solver_v3_2_notes.md`.

**Decision (user, 2026-12-09): keep v3.1.** The mathematical connection is sound, but its performance
benefit is unproved. The +0.136% guided-repair result was too small and noisy to support promotion,
and 930 still needs +4.71% officially. Before spending more runtime on repair, compare
group-selection methods from identical starting routes, with identical fragment sizes and time
budgets (`research_930/selector_comparison.md`).

That test is done. Guided selection beats random 18/0 and 16/0 at equal time, and single agents beat
longer fragments. But v3.1's own 85-90% phase beats guided repair at equal time from the same routes
(4/16 from early routes, 6/13 from late ones), so repair does not earn more runtime as it stands.
Any new repair kernel must beat the `v31phase` control in that harness before a full-solver screen.

## Proposed next steps, in order

1. **Noise baseline.** Collect the `rerun` and `seed2` results on G++20 and compute the per-test
   spread. Treat differences under about 3 points as ties until repeated.
2. **Schedule variants** (proposed, not built). The current boundaries in `main`: anneal to
   `TL*0.72` with heat 0.7, `exchangeSearch` to 0.85, the DP-neighbourhood loop to 0.90, the final
   anneal to 0.97 with heat 0.12, then polish.
   - A: anneal to 0.80, exchange to 0.88, DP to 0.92.
   - B: anneal to 0.62.
   - C: heat 1.0.
   Screen each locally at `SPEED=0.25` (`calib/sweep.py`), then submit and compare test by test
   against v3.1 G++20.
3. **Phase-timing probe** (proposed). Time seeds, budget repair, anneal, exchange and DP on the judge
   to find the next bottleneck. Suspects are feasibility checks with many precedence edges and the
   O(N^3) assignment seed.
4. **Finish.** Resubmit the chosen version last (one-line change if the code is identical) and confirm
   it scored above zero.

Not recommended: a longer time budget or a different timer (at most about +1 point, against TLE risk
on 100 final tests; the longest v3.1 run was 4.44 s), or switching compiler (G++20 and G++23 are
within noise). Expect about +1-4 from the schedule and +1-3 from speed. Reaching 912 needs a stronger
idea on the large tests that keep improving.

## Cautions

- **Picking the best of many noisy runs overstates it.** Choose on consistent per-test gains,
  confirmed by a repeat, not on a single high total.
- **Keep official and local results apart** in every report.
- **Claims I made and later retracted:**
  - Test sizes form "five tiers of exactly five". They don't: sizes vary within each group.
  - "A slower judge doesn't explain the gains." That rested on testing only 1/2 and 1/4 of the time.
  - The 10-16 M iteration prediction and the +15-25 point estimate for v3.1. Actual: +5.3.
- The Codeforces statement page refuses automated fetches (HTTP 403). The user pasted it instead.

## File map

| Path | What |
|---|---|
| `solver_v3_1.cpp` | current best (SHA-256 prefix ba40a8e9270ca02f) |
| `solver_v3_2.cpp`, `solver_v3_2_notes.md` | budget-gated A/B candidate (SHA-256 prefix 771ec8766a60b1fb); `handoff/tools/v32/` rebuilds it |
| `research_930/` | 930 research report, evidence bundle, v3.2 screen CSVs, another session's audit |
| `solver_v3_1_rerun.cpp`, `solver_v3_1_seed2.cpp` | noise-run copies (comment / seed 12346) |
| `solver_v3.cpp`, `solver_v2.cpp`, `solver.cpp` | earlier versions; v3 SHA-256 prefix 3addd01950e660ba |
| `solver_v3_1_notes.md`, `solver_v3_notes.md`, `solver_research.md` | per-version notes |
| `official_results.csv` | every official per-test result: time, memory, points |
| `../local_scorer.cpp`, `local_scorer` | the supplied scorer (source is one folder up, binary is here) |
| `calib/README.md` | calibration findings |
| `calib/gen_param.py` | parametric generator (about 30 knobs) |
| `calib/sweep.py` | runs v0/v2/v3 and writes fingerprints; `SPEED` scales budgets |
| `calib/sweep1-7.txt/.csv` | sweep configurations and results |
| `calib/fit_sizes.py`, `calib/local_memory.csv` | memory-to-N fit |
| `calib/make_probe.py` | builds a judge probe from any solver source; modes normal, slow, fast |
| `calib/probe_v3.cpp`, `calib/probe_v3_fast.cpp`, `calib/probe_v3_1.cpp` | ready-to-paste probes |
| `calib/probe_reference.txt` | local probe outputs |
| `handoff/tools/analyze_official.py` | statistics on official results |
| `gen.py`, `handoff/tools/generate_stress.py`, `handoff/tools/verify.cpp` | older generators and the randomized checker (targets v3) |

Compiled binaries and run outputs were in the session scratchpad and may be gone. Rebuild with
`c++ -std=c++17 -O2 FILE.cpp -o NAME`. `sweep.py` expects binaries named `solver`, `solver_v2` and
`solver_v3` in the directory passed as BINDIR.
