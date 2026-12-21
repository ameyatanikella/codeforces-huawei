# V11 → 910 attempt (2026-12-12)

Base: `solver_v11.cpp` (official 906.0370; V10 906.1707). 910 = +0.42% over V10.

## Calibration (local hard/fp vs official, from the judged steps)
| Step | local hard | local fp | official |
|---|---:|---:|---:|
| v4→v5 (speed) | +0.29% | — | −0.09% |
| v8→v9 (speed) | +0.10% | +0.03% | +0.06% |
| v9→v10 (link history) | +0.55% | +0.52% | +0.61% |
| v10→v11 | +0.19% | +0.04% | −0.02% |
Official ≈ 0.7-1.0 × mean(hard, fp) with ±0.1% judge noise; speed-only steps land below their local figure.
So 910 needs about +0.45% on hard+fp locally.

## Screens (`solver_v11_arms.cpp`, 48 new hard+fp instances `dev/`, 3 seeds, TL 1.2, control `v11c`)
All against V11 (`python3 bench.py wN.csv v11`). Control drift −0.01 to +0.03%.
| Arm | Change | ALL | t |
|---|---|---:|---:|
| 1 | link frequency added to greedy candidate rank (MABB-LKH) | +0.016% | +0.43 |
| 2 | freeze links all 16 snapshots agree on, after 30% | **−0.333%** | −9.6 |
| 4 | history share 25% → 50% | −0.065% | −1.9 |
| 8 / 16 | snapshot interval ×½ / ×2 | −0.026 / −0.013% | |
| 32 | 32 snapshots | −0.023% | |
| 64 | best of all placements (both sides, gaps 1-6) per join | **−0.964%** | −8.5 |
| 512 | best of both sides per join | −0.301% | −4.4 |
| 128 | main anneal to 0.95 TL | +0.059% / −0.027% (two screens) | |
| 1024 | directed proposals start at agents weighted by best link | −0.014% | |
| 2048 | V10's interval copying (IPT) on top of V11 | −0.030% | |
| 4096 | in-place history link falls back to ranked list | −0.072% | −2.4 |

## Diagnosis (`diag.py`, `cross.py`)
- Budget never binds on hard/fp (cost/B 0.50-0.87): cost acts as a linear penalty.
- Two seeds, or 1× vs 16× time, share only 40-65% of links (hard) / 85-90% (fp); F differs 0.1-0.9%. Glassy landscape.
- Common-interval decomposition between two independent runs: 1-3 differing segments; best child = best parent. Recombination has no power.
- 28-43% of main-anneal iterations are empty proposals (mostly history links already in place); cheap (~7 ns), recovering them did not help.
- Every arm that costs iterations loses more than its better choices gain. Only free proposal-quality changes (V10's history) and raw speed have ever helped.

## Remaining lever: judge-side speed (needs Custom Invocation)
`../calib/probe_v11_base.cpp`, `probe_v11_o3.cpp`, `probe_v11_avx2.cpp`: built-in N=500 instance, 2.0 s, one line each with
`main_iters`, `wall`, `clock` and `process_cpu` (GetProcessTimes on Windows). Local: ~43.9M / 43.7M / 42.8M iterations.

## Judge probes (user-run, G++20, 2026-12-12)
| Probe | main_iters | wall | process CPU | iters per CPU s |
|---|---:|---:|---:|---:|
| v11-base | 16.43M | 2.000 | 1.641 (Used 1609 ms) | 10.0M |
| v11-O3 | 16.88M | 2.013 | 1.828 (Used 1828 ms) | 9.2M |
- O3 pragma: no gain. AVX2 probe not run yet.
- Judge "Used" = process CPU time. The process gets ~82% of wall as CPU, and clock() = wall there, so V11 stops at
  4.55 s wall and uses only ~3.4-4.4 s of the 5 s CPU limit.

## V12 = V11 + process-CPU budget on Windows
`../solver_v12.cpp` → `../solver_v12_submit.cpp` (63,162 B LF / 64,994 B CRLF, 542 B headroom).
On `_WIN32` only: elapsed() reads GetProcessTimes (every 5 ms, wall time in between, so it can only overestimate),
stops at 4.55 s CPU or 5.8 s wall. Non-Windows build is assembly-identical to V11, so all local results carry over.
Checks: mock build (`-DMOCK_WIN`, getrusage) alone: CPU 4.43-4.48 s, wall 4.53-4.88 s; 30 copies on 18 cores:
wall cap hits at 5.76-5.88 s with CPU 2.1-2.3 s; outputs valid. No warnings C++17/20/23 (both branches);
ASan+UBSan clean. Expected: ~+12% search on average (+30% on tests that used 3.4-3.6 s), about +0.3-0.5 points.
Before submitting: run `../calib/probe_v12_timer.cpp` (full default budget) in Custom Invocation and check it finishes
with process_cpu ~4.5 and wall ~5.5 without a limit error.
Judge probe results (G++20): `probe_v12_timer` wall 4.550, process CPU 4.500, Used 4468 ms (unloaded judge, timer stops
safely). `probe_v12_sleep` (1.2 s sleep first): wall 5.759, process CPU 3.750, Used 3781 ms, not killed; the 5.8 s wall
cap stopped it, and the process again got ~82% of the non-sleeping wall time. Long wall time is tolerated in Custom Invocation.

## V12 official (2026-12-12): 905.8267
−0.2103 vs V11 (13W/11L/1T, t=−0.46), −0.3440 vs V10 (t=−0.85): noise-level. Avg Used 3920 → 4470 ms (all tests 4.33-4.53 s).
Test 20 fell to 29.2612 (v0/v2's value; v3-v11 all 29.2809). Check for a timer bug: V12 with a Windows-like 15.625 ms CPU
counter and the CPU budget forced on (`x1.csv`, 36 small instances N=20-50 × 4 seeds) vs V11: +0.001%, 32 of 36 tied,
same as the identical control. No systematic small-instance effect; test 20 is most likely an occasional second-best
optimum (13 straight hits is consistent with a ~5% miss rate).

## Why V12 (905.83) did not beat V10 (906.17), and the judge-equivalent budget (2026-12-12)
- Judge speed (V11 probe): 10.0M main iterations per CPU second vs 22M locally = 2.2×. With V12 using ~4.5 s CPU the
  judge-equivalent local budget is **TL ≈ 2.0 s**, not 1.2 (V10/V11 at ~3.9-4.2 s CPU ≈ 1.8 s). Screen at 2.0 from now on.
- V11 vs V10 at 2.0 s (`z1.csv`, dev hard+fp, 2 seeds): +0.095% (identical control +0.045%) → still ahead, so the shortfall is
  not a budget-mismatch artefact. Small instances (`y1.csv`, 150 mixed N=30-150): V11 +0.025%, control +0.029% (no harm).
- V12 timer effect on the judge: tests that got ≥700 ms more CPU (6,7,14,15,16,18,20,21,24) gained **+0.38** (noise sd 0.27);
  the other 16 tests (same moves, about the same time) lost −0.59 (sd 0.36), a pure noise draw that hid the gain.
- Tests 7, 20, 24 (N ≈ 30-140) land in one of a few nearby optima per code version (test 7: 32.0728 v5/v9/v10, 31.9575 v11/v12);
  that lottery cost 0.20 vs V10. Restarts do not help locally (`y2`/`y3`: best of 4×0.3 s −0.027%, best of 2×0.6 s +0.005%).
- Per-submission noise: per-test sd of a same-moves difference 0.09-0.18 → sd of a total difference 0.45-0.9 points.
  Expected V12−V10 ≈ +0.9; observed −0.34 (1.4-2.7σ short): mostly noise, possibly weaker transfer of V11's local gain.
- Re-screen at 2.0 s (`z2.csv`): snapshot spacing ×2 +0.047% (hard +0.10%), but holdout (`z3.csv`, 48 new instances × 3 seeds)
  −0.008% vs control −0.005%: not real. Other arms within ±0.03%.
- The user-supplied links (Puppeteer 2505.19591, STRMAC 2511.02200, MasRouter, AgentRouter, OI-MAS 2601.04861, caura.ai) are
  LLM-routing papers (learned per-step agent/model selection); none gives an ordering algorithm for this problem. IEEE 11441200 unreadable (HTTP 418).

## Regret-targeted proposals → V13 candidate (2026-12-12)
- Sources: the user's three new arXiv links are matrix papers (fixed-sparsity approximation 2402.09379, distance to
  stability 1611.00595, matrix completion 2612.05894): nothing applicable. From the pasted list, the LOP paper
  (2605.31051) applies structurally: Cost is a rank-one LOP term, but O(1) block-move deltas via prefix sums are
  already in the solver, and the full O(n^2) insertion scan was arm 64 (−0.96%).
- Gap decomposition (16 dev/hard, V11 at 2.0 s vs 16 s, scratchpad gap/): ΔF +0.0057 = risk E +0.0034 (60%),
  gain +0.0022, cost −0.0004. The worst 10% of links (by S/(Q+G) − 0.002R) hold half of the improvement.
- Arm 32768 (in solver_v11_arms.cpp): a quarter of directed draws start x at one of the 10% of agents with the largest
  regret (best candidate value − current outgoing link value); list refreshed every 16384 iterations; branch-free.
  Arm 16384 = absolute worst links instead. Knobs BF (fraction), BQ (share); bench.py takes `arms@X:BQ=0.5`.
- Scored against the per-instance mean of identical controls (`pooled.py`; one identical control alone reached +0.07%):
  | set (2.0 s)               | fp      | hard    | other |
  | dev t1 (2 seeds)          | +0.074% | +0.085% |  |
  | hold t2 (3 seeds)         | +0.110% | −0.037% |  |
  | holdfull t3 (2 seeds)     | +0.139% | −0.066% | mixed +0.001%, varied −0.049% |
  | fresh t4 (3 seeds)        | +0.130% | +0.024% |  |
  | fresh t5, V13 build       | +0.141% | +0.009% | mixed +0.049%, varied +0.034%; ALL +0.059% (50W 31L) |
  BQ 0.5 is worse; BQ 0.125 similar (fresh: fp +0.086%, hard +0.043%). Costs ~6% main-anneal iterations.
- Expected official: +0.04-0.06% (≈ +0.4-0.5 points; per-submission noise sd ≈ 0.5-0.9), via official ≈ 0.7-1.0 × mean(hard, fp).
- V13 = V12 + this (solver_v13.cpp / solver_v13_submit.cpp). Submit made with `make_submit.py ... --dedent` (new opt-in flag:
  also strips indentation; V12 output without the flag is byte-identical). 60,274 B LF / 62,133 B CRLF, headroom 3,403 B.
  Checks: dev/submit asm identical (plain and -DMOCK_WIN); 0 warnings C++17/20/23 both branches; ASan+UBSan clean on 6
  instances + 80 tiny (N 1-25), all valid; mock-Windows CPU budget stops at 4.44-4.45 s CPU.

## V13 official and the three follow-up ideas (2026-12-12)
- V13 official **906.7276** (best so far): +0.90 vs V12 (18W 7L, t +1.98), +0.56 vs V10, +0.69 vs V11; new per-test bests on
  4, 6, 10, 11, 12, 13, 15, 17, 25. Tests 14/22/24 got only 2.75/3.75/2.69 s CPU (judge load; the 5.8 s wall cap stopped them, no TLE).
  Rows in official_results.csv; v13_scorecard.csv.
- Gap after V13 on fp (8 dev/fp, 2 s vs 16 s): ΔF +0.0019 = risk 73%, cost 24%, gain 3%. Hard (V11): risk 60%, gain 39%, cost −7%.
- Candidate lists are not the bottleneck: links only the 16 s run finds rank like 2 s links (hard 36% top-5, 16% beyond 48;
  fp 48% / 18%); predecessor-side ranks add almost nothing (min(succ, pred) top-5 40.6% vs 36.2%).
- Idea 1 (multilevel: merge strong chains, reorder globally): the global-order (cost) part of the gap is ~0 on hard,
  0.0005 F on fp; consensus freeze was −0.33%; existing chain/fragment operators add ≤0.002 F. Not built.
- Idea 2 (restricted decision diagrams on 30-60-agent segments): V9 segment destroy + beam repair (post-anneal and
  in-anneal Metropolis) within ±0.06%; long-run changes need displacements up to 100-350 positions on hard. Not built.
- Idea 3 (instance-specific tuning) on the lever with family-dependent effect, regret share/fraction (`t6.csv`, hold+fresh fp/hard
  × 2 seeds, vs pooled v13/v13c/arms@32768): fp: every variant −0.016 to −0.044% (V13 defaults best);
  hard: BQ 0.125 +0.033%, BF 0.2 +0.029%, inside the identical-control spread (v13c +0.043%, t +2.13). No gain.
  (Note: hold/ and fresh/ reuse file names, so pooled.py merges each name pair into one key; n = 24 per suite.)
