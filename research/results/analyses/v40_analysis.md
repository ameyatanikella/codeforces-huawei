# v40 experiment on original v38

[Compact file](../../../versions/compact/v40.cpp) · [Readable source](../../sources/solver_v57.cpp) · [Diff from original v38](../../experiments/v39/v40.diff) · [Build and benchmark commands](../../experiments/v39/README.md#main-search-after-the-official-results)

**Keep original v38 on G++23 as the benchmark at 912.874.** The closest v40 result was 912.839, leaving v38 ahead by 0.035 displayed points. The [v39 submissions](v39_analysis.md#official-results) fell short on both compilers. v40 changes the main search directly in original v38 and keeps its one-way beam.

## Judge results

| Compiler | Original v38 | v40 displayed | v40 raw | Raw change | Wins / losses / ties | Max ms |
|---|---:|---:|---:|---:|---:|---:|
| [G++23](https://codeforces.com/contest/2291/submission/402531958) | 912.874 | 912.839 | 912.8400998997 | −0.03160 | 11 / 11 / 3 | 4,671 |
| [G++20](https://codeforces.com/contest/2291/submission/402531972) | 912.652 | 912.147 | 912.1443567818 | −0.50787 | 9 / 13 / 3 | 4,718 |

Both submitted sources match the compact file by SHA-256 with one final newline. All 50 tests passed and used at most 44 MB per case. The [import script](../../experiments/v40/official.py) checks the source hash, both [scorecards](../../experiments/v40/reported.txt) and totals computed by rounding each score to three decimals before addition.

The mean raw difference against original v38 was −0.2697, with a 95% paired bootstrap interval of −0.9336 to +0.1872. Test 23 contributed −0.2775 on average. The other 24 cases gained 0.0078 together. On G++20, test 23 finished in 1,453 ms and lost 0.4706 points. The result gives no breakdown of time spent in each phase. It cannot establish what caused that loss. This is a retrospective comparison and all cases remain in the reported totals.

The best raw score per case across 64 recorded runs would sum to 913.8199. This hindsight comparison leaves open what a new solver could achieve. [Paired comparison](../v40/official.log) · [Per-case results](../v40/official_by_case.csv) · [Ledger](../official_results.csv)

## Search change

The original search samples a random threshold to decide which temporary losses it may accept. For each of the 4,096 original exponential thresholds x, v40 computes 4 × (1 − exp(−x/4)). It rescales the resulting table so the mean stays the same. The largest entry drops from 9.011 to 4.474 in temperature units. The number of entries over three drops from 204 to 105. This shifts probability toward smaller losses while still letting the route escape a local optimum. The score and feasibility checks are unchanged.

The [development screen](../v39/law_screen.csv) tested five threshold distributions. It included a changeover at 65% of the main search. The winner used the same distribution in both phases, so the second table initialization repeats the first. The frozen build retains that initialization for reproducibility. The winner gained 0.2248 per 25 over original v38 on 50 development cases, with 17 wins, 21 losses and 12 ties. Compared with an instrumented control it made 4.2% more repair calls and 4.6% fewer iterations on cases with repairs. [Work measurements](../v39/law_work.log)

## Independent comparison of the compact file

Each difference is relative to the average of two original v38 runs on the same inputs. Scores are normalized to 25 cases. Intervals use 10,000 bootstrap resamples of the 25 profile means. The archived cases are a previously used regression set.

| Cases | Original v38 mean | v36d | v40 | Change | 95% interval |
|---|---:|---:|---:|---:|---:|
| [50 held out, 2 s](../v39/law_holdout.csv) | 900.6302 | 900.4731 | 900.6918 | +0.0616 | −0.0870 to +0.2144 |
| [25 archived, default time](../v39/law_shadow.csv) | 913.3138 | 913.4028 | 913.4726 | +0.1587 | +0.0204 to +0.3131 |

The average change was positive on each set. Against each individual original v38 run, all four intervals included zero. The candidate also beat v36d by 0.2188 and 0.0698 respectively. The held-out gain over the first v38 run came from lower risk and cost outweighing reduced link quality. In the default-time comparison the risk gain outweighed losses on both cost and quality. [Full comparisons](../v39/law_comparisons.log)

## Checks

- All 700 solver outputs passed the independent scorer across the screen and the two follow-up runs. The slowest default-time v40 run took 4.738 seconds locally. Native builds used Apple Clang 21 in C++23 mode.
- [Source hashes](../v40/hashes.log) confirm the compact file matches the tested build called `limit39`. It has 64,436 bytes and 104 newlines, or 64,540 bytes with CRLF. The [fixed-clock check](../v39/law_fixed.log) matched every expanded token and all 27 orders and scores between readable and compact builds. The Windows timer passed a syntax check.
- Both v40 forms matched all [120 small-case optima](../v40/small_limit39.csv). The [497-agent run](../v40/smoke.log) took 4.67 seconds and used 39,141,376 bytes of peak resident memory, about 37.3 MiB.
- [GNU C++23 on Linux GCC 13.2](../v40/gnu23.log) passed both public cases. The Windows judge environment was not reproduced. The [compiler diagnostics](../v40/gcc_warnings.log) include the original backward-copy warning in the unchanged repair function. Its [bounds argument and separate tests](v38_followup.md) still apply.
