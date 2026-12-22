# Multi-Agent Collaboration Routing · Judge results and local checks

**[Original v38](versions/compact/v38_original.cpp) on GNU G++23 remains the best recorded submission at [912.874](https://codeforces.com/contest/2291/submission/402522968).** It needs 2.126 more displayed points to reach 915. Use [the readable original](research/sources/solver_v50.cpp) as the primary reference and v36d as the secondary control.

> **Historical records below.** Follow the [current handoff](research/docs/HANDOFF.md). Disregard all work after original v38, including the revised v38.

[v47](research/results/analyses/v47_analysis.md) scored [912.492 on G++23](https://codeforces.com/contest/2291/submission/402637952), 0.382 behind original v38. It updates the alternatives for each incoming link as job positions change and estimates the value of substitutes on both ends of a repair. The local gains of 0.164 on 50 fresh cases and 0.144 on the archive did not carry over. Test 13 reached a new high.

[v46](research/results/analyses/v46_analysis.md) scored [912.745 on G++23](https://codeforces.com/contest/2291/submission/402637069). All 25 tests passed. Reusing the intermediate prefix sets of failed repairs and evaluating eight shifted positions at once gained 0.124 per 25 on fresh cases and 0.202 on the archived set. The judge total fell 0.129 below original v38. Tests 9 and 21 reached new highs.

[v45](research/results/analyses/v45_analysis.md) scored [912.668 on G++23](https://codeforces.com/contest/2291/submission/402635588). It ranks links by the best complete route through each link in a graph of sampled prefixes. All 25 tests passed. It finished 0.206 behind original v38 and 0.058 behind v36d on G++20. Local changes per 25 against the mean of two original v38 runs were −0.0901 on 100 fresh inputs, +0.1401 on 25 archived inputs and +0.0350 on 60 stress cases. All three paired intervals crossed zero.

[v44b](research/results/analyses/v44b_analysis.md) scored [912.158 on G++23](https://codeforces.com/contest/2291/submission/402616351). All 25 tests passed. The five-cut move gained 0.0913 on 100 fresh local cases and 0.3183 on 25 archived cases against two original v38 runs. On Codeforces it fell 0.716 behind original v38 and 0.568 behind v36d on G++20.

[v44](research/results/analyses/v44_analysis.md) scored [912.196 on G++23](https://codeforces.com/contest/2291/submission/402612166). It passed 25/25 and trailed original v38 by 0.678 and v36d on G++20 by 0.530. It jointly selects two block lengths before applying the existing checks. Local changes per 25 against two original v38 runs averaged −0.0868 on 100 fresh cases at 2 s and +0.0244 on 25 archived cases at the default time. Both intervals include zero.

[v43](research/results/analyses/v43_analysis.md) scored 911.991 on G++23 and 912.105 on G++20, losing 0.883 and 0.547 against original v38 on the respective compilers. It starts from original v38 and updates link prices during the main search. It changed the score by −0.0133 points per 25 on 100 fresh inputs, +0.0363 on 25 archived inputs and +0.1734 on 60 unplanted cases, each compared with the mean of two original v38 runs. All three paired 95% intervals include zero. These are local results.

[v42b](research/results/analyses/v42b_analysis.md) scored [912.632 on G++23](https://codeforces.com/contest/2291/submission/402536336) and [912.643 on G++20](https://codeforces.com/contest/2291/submission/402536343). It lost 0.1240 points on average against original v38 across compilers, using the raw scores. All 50 tests passed. Its extra search improved just one of 125 routes in a separate local check.

[v42](research/results/analyses/v42_analysis.md) lost 0.2103 points per 25 against original v38 on a different 100 fresh inputs at 2 s. It gained 0.1958 on 25 archived inputs at default time and lost 0.1355 on 60 unplanted cases. All three paired 95% intervals included zero. These are local comparisons only.

## Recent official results

The changes below use displayed totals on the same compiler. The full ledger stores unrounded test scores. A dash indicates a baseline or a compiler with no recorded run.

| Version | G++23 | Change | G++20 | Change | Method |
|---|---:|---:|---:|---:|---|
| [Original v38](versions/compact/v38_original.cpp) | **912.874** | — | **912.652** | — | Primary baseline |
| [Revised v38](versions/v38.cpp) | 912.639 | −0.235 | 912.427 | −0.225 | Changed the leftward copy in `lift` |
| [v39](research/results/analyses/v39_analysis.md) | 912.373 | −0.501 | 912.500 | −0.152 | Bidirectional beam finish |
| [v40](research/results/analyses/v40_analysis.md) | 912.839 | −0.035 | 912.147 | −0.505 | Adjusted acceptance thresholds |
| [v41](research/results/analyses/v41_analysis.md) | 912.602 | −0.272 | 912.470 | −0.182 | Three-queue fragment placement |
| [v42b](research/results/analyses/v42b_analysis.md) | 912.632 | −0.242 | 912.643 | −0.009 | Additional beam pass |
| [v43](research/results/analyses/v43_analysis.md) | 911.991 | −0.883 | 912.105 | −0.547 | Updated link prices |
| [v44](research/results/analyses/v44_analysis.md) | 912.196 | −0.678 | — | — | Joint choice of rotation lengths |
| [v44b](research/results/analyses/v44b_analysis.md) | 912.158 | −0.716 | — | — | Five simultaneous cuts |
| [v45](research/results/analyses/v45_analysis.md) | 912.668 | −0.206 | — | — | Best route through each proposed link |
| [v46](research/results/analyses/v46_analysis.md) | 912.745 | −0.129 | — | — | Prefix sets from failed repairs and vectorized window checks |
| [v47](research/results/analyses/v47_analysis.md) | 912.492 | −0.382 | — | — | Live predecessor lists and matching prices for repairs |

### v41 judge update

[v41](versions/v41.cpp) scored [912.602 on G++23](https://codeforces.com/contest/2291/submission/402533718) and [912.470 on G++20](https://codeforces.com/contest/2291/submission/402533761). All 50 tests passed. The two source listings match the compact file. Relative to original v38, the raw loss averaged 0.2267 across compilers. It still averaged 0.1470 excluding test 23. The local gains of 0.0813 on fresh cases and 0.0375 on archived cases both had 95% intervals spanning zero. [Official and local comparison](research/results/analyses/v41_analysis.md) · [Per-case results](research/results/v41/official_by_case.csv) · [Diff from original v38](research/experiments/v41/relative_to_original.diff)

### v40 judge update

[v40](versions/compact/v40.cpp) scored [912.839 on G++23](https://codeforces.com/contest/2291/submission/402531958) and [912.147 on G++20](https://codeforces.com/contest/2291/submission/402531972). Both submitted files match the saved source. All 50 cases passed. Test 23 accounted for 0.4706 of the 0.5079 raw loss on G++20. Original v38 stays ahead on both compilers. [Results and validation](research/results/analyses/v40_analysis.md) · [Readable source](research/sources/solver_v57.cpp)

### v39 judge update

[v39](versions/compact/v39.cpp) scored [912.373 on G++23](https://codeforces.com/contest/2291/submission/402530962) and [912.500 on G++20](https://codeforces.com/contest/2291/submission/402530953). These are 0.501 and 0.152 below original v38 on the same compiler. All 50 tests passed. The raw loss averaged 0.3252 over both compilers, with 76% coming from tests 23 and 10. The local two-way finish gained just 0.0144 per 25 from identical intermediate orders. [Results and validation](research/results/analyses/v39_analysis.md) · [Readable source](research/sources/solver_v51.cpp)

### v38 judge update

Both compiler pairs were verified against the submitted sources. Codeforces sums each test rounded to three decimals. Tables here use the raw per-test sums for consistency with earlier runs.

| Build | G++20 | G++23 | Mean |
|---|---:|---:|---:|
| [Earlier v38](versions/compact/v38_original.cpp) | 912.65223 | **912.87170** | 912.76196 |
| [Revised v38](versions/v38.cpp) | 912.42612 | 912.63947 | 912.53279 |
| Change | −0.22610 | −0.23223 | −0.22917 |

[Source comparison and follow-up](research/results/analyses/v38_followup.md) · [Original local analysis](research/results/analyses/v38_analysis.md)

## Historical v37 comparisons against v36d

[Gap to 915](research/results/v37/headroom.md) · [Experimental changes](research/results/v37/exploration.md) · [Papers and tests](research/experiments/v37/literature.md) · [v37b test build](research/results/analyses/v37b_analysis.md) · [Best observed cases](research/results/v37/hindsight.md) · [v37c results](research/results/analyses/v37c_analysis.md)

The v37 experiments used the [exact v36d file](versions/compact/v36d.cpp) as the main reference, matching compilers and inputs. The best single v36d run used G++20. Its two runs averaged 912.3977944303.

### New results

| Run | v36d | Candidate | Change | W/L/T | 95% paired interval |
|---|---:|---:|---:|---:|---:|
| v37b G++23 | 912.07194 | 912.60409 | +0.53214 | 13/9/3 | -0.19642 to +1.57360 |
| v37b G++20 | 912.72364 | 912.41717 | -0.30647 | 12/11/2 | -0.85137 to +0.18280 |
| v37b mean | 912.39779 | 912.51063 | +0.11283 | 11/13/1 | -0.24861 to +0.53089 |
| v37c G++23 | 912.07194 | 912.61572 | +0.54378 | 13/9/3 | -0.11480 to +1.52289 |
| v37c G++20 | 912.72364 | 912.30224 | -0.42140 | 8/14/3 | -0.86212 to -0.03654 |
| v37c mean | 912.39779 | 912.45898 | +0.06119 | 11/12/2 | -0.23581 to +0.43128 |

The mean row averages the two differences within each test before counting wins, losses and ties. v37b passed all 50 runs. Its change from v36d drops to +0.05000 over the other 23 cases when cases 10 and 23 are excluded. See [v37b results](research/results/analyses/v37b_analysis.md) and [regional search tests](research/results/v37/frozen.md).

v37c also passed all 50 tests. Its compiler average gained 0.06119 against v36d. Cases 10 and 23 provided 0.17734 and the other 23 lost 0.11615. [Judge results and compact checks](research/results/analyses/v37c_analysis.md).

### Original v37

| Run | v36d | v37 | Change | W / L / T |
|---|---:|---:|---:|---:|
| G++20 | 912.72364 | 912.34554 | -0.37811 | 10 / 14 / 1 |
| G++23 | 912.07194 | 912.61453 | +0.54258 | 13 / 9 / 3 |

The compiler-averaged change on the judge is **+0.08224**, with a 95% paired interval of −0.21749 to +0.38019. The data do not establish an improvement. [Judge and local evidence](research/results/analyses/v37_analysis.md).

Fresh across 400 inputs, **-0.0254 per 25** against v36d, with a 95% family interval of -0.1030 to +0.0499 and 155/156/89 wins/losses/ties.

Default time across 25 inputs, **-27.2569 per 25** against v36d, with a 95% family interval of -81.6399 to +0.1477 and 10/8/7 wins/losses/ties.

The v37 total includes 1 failed run(s) scored as zero. These account for -27.0893 of the change. See [the timing analysis](research/results/analyses/v37_analysis.md).

## Secondary comparison against v36d

Pair by case and compiler, then average the two differences for each case. The 95% interval resamples 25 cases together with both compiler observations. W/L/T counts the signs of these 25 averages. The v36b labels are provisional.

| Submission | G++20 | vs v36d | G++23 | vs v36d | Mean change | 95% interval | W/L/T |
|---|---:|---:|---:|---:|---:|---:|---:|
| **v36d** | 912.72364 | — | 912.07194 | — | — | — | — |
| v36 | 911.83442 | -0.88923 | 912.02133 | -0.05061 | -0.46992 | -0.791 to -0.184 | 5/19/1 |
| v36b | 911.67726 | -1.04638 | 911.93099 | -0.14095 | -0.59366 | -1.072 to -0.132 | 6/17/2 |
| v36c | 912.32497 | -0.39867 | 912.53417 | +0.46222 | +0.03178 | -0.335 to +0.465 | 11/11/3 |
| v37 | 912.34554 | -0.37811 | 912.61453 | +0.54258 | +0.08224 | -0.217 to +0.380 | 11/13/1 |
| v37b | 912.41717 | -0.30647 | 912.60409 | +0.53214 | +0.11283 | -0.249 to +0.531 | 11/13/1 |
| v37c | 912.30224 | -0.42140 | 912.61572 | +0.54378 | +0.06119 | -0.236 to +0.431 | 11/12/2 |
| v38_original | 912.65223 | −0.07142 | 912.87170 | +0.79975 | +0.36417 | +0.072 to +0.710 | 17/5/3 |
| v38 | 912.42612 | −0.29752 | 912.63947 | +0.56752 | +0.13500 | −0.220 to +0.512 | 11/13/1 |
| v39 | 912.50108 | -0.22256 | 912.37243 | +0.30049 | +0.03896 | -0.251 to +0.318 | 12/11/2 |
| v40 | 912.14436 | -0.57929 | 912.84010 | +0.76816 | +0.09443 | -0.502 to +0.604 | 14/9/2 |
| v41 | 912.46904 | -0.25460 | 912.60148 | +0.52954 | +0.13747 | -0.166 to +0.478 | 13/11/1 |

[Earlier per-case differences](research/results/v37/judge_against_v36d_by_case.csv) · [Earlier intervals and adjusted tests](research/results/v37/judge_against_v36d.csv) · [v39](research/results/v39/official.log) · [v40](research/results/v40/official.log) · [v41](research/results/v41/official.log)

## Historical comparisons against v27b

| Reported run | Total | Change vs v27b | W / L / T | Paired SE | Worst time | Peak MB |
|---|---:|---:|---:|---:|---:|---:|
| v35b | 911.1770270001 | -0.55061 | 8 / 17 / 0 | 0.2989 | 4609 ms | 18 |
| v36 G++20 | 911.8344168613 | +0.10678 | 17 / 8 / 0 | 0.5015 | 4734 ms | 30 |
| v36 G++23 | 912.0213316607 | +0.29369 | 20 / 5 / 0 | 0.3542 | 4718 ms | 31 |
| v36b G++20 | 911.6772644467 | -0.05038 | 15 / 10 / 0 | 0.4018 | 4671 ms | 33 |
| v36b G++23 | 911.9309944724 | +0.20335 | 19 / 6 / 0 | 0.4666 | 4640 ms | 33 |
| v36c G++20 | 912.3249723912 | +0.59733 | 19 / 6 / 0 | 0.3726 | 4703 ms | 44 |
| v36c G++23 | 912.5341691074 | +0.80653 | 20 / 5 / 0 | 0.2497 | 4718 ms | 44 |
| v36d G++20 | 912.7236441376 | +0.99600 | 21 / 4 / 0 | 0.3949 | 4734 ms | 44 |
| v36d G++23 | 912.0719447229 | +0.34430 | 19 / 6 / 0 | 0.5060 | 4703 ms | 44 |
| v37 G++20 | 912.3455359244 | +0.61789 | 19 / 6 / 0 | 0.3792 | 4656 ms | 46 |
| v37 G++23 | 912.6145262061 | +0.88688 | 21 / 4 / 0 | 0.2867 | 4687 ms | 46 |
| v37b G++20 | 912.4171698194 | +0.68953 | 18 / 7 / 0 | 0.4078 | 4718 ms | 46 |
| v37b G++23 | 912.6040875561 | +0.87645 | 22 / 3 / 0 | 0.3819 | 4703 ms | 46 |
| v37c G++20 | 912.3022416917 | +0.57460 | 20 / 5 / 0 | 0.3484 | 4703 ms | 44 |
| v37c G++23 | 912.6157212253 | +0.88808 | 20 / 5 / 0 | 0.2655 | 4671 ms | 44 |

The pair of unlabeled runs immediately after v36b is provisionally attributed to that file. Its average over both compilers lost 0.12374 points against v36. The paired standard error of this difference was 0.15367, computed after averaging inside each case. Both runs lost on cases 2, 8, 15, 17 and 21. The conclusions are descriptive because many versions were tried on these same cases.

Taking the highest reported score separately on each case across the 66 run labels through v41 gives 913.8198600092. This hindsight calculation cannot be submitted. For details see [paired comparisons](research/results/v36c/judge_summary.csv), [scores by case](research/results/v36c/judge_by_case.csv) and [original rows](research/results/official_results.csv).

## v37 test release

The [v37 file](versions/compact/v37.cpp) adds a search over the positions where two agents can meet and recalculates candidate costs using their shared predecessors. The two compiler runs averaged 912.4800310653, gaining 0.75239 over v27b. Compared with v36d on the same compiler, G++23 gained 0.54258 and G++20 lost 0.37811. The mean gain of 0.08224 has a 95% paired interval of −0.21749 to +0.38019. Cases 4, 6 and 10 still trailed v27b on both runs. See [the v37 report](research/results/analyses/v37_analysis.md), [paired judge data](research/results/v37/judge_summary.csv) and [local measurements](research/results/v37/comparisons.csv).

## v36d test release

The [submission](versions/compact/v36d.cpp) optimizes two rotations around one connection. Both reports passed all 25 cases. G++20 gained .39867 over the corresponding v36c run, while G++23 lost .46222. The mean difference was −.03178 and its paired standard error was .20787. Test 23 accounted for 76% of the difference between the two v36d runs. These were the controls for that study. See the [test report](research/results/analyses/v36d_analysis.md) and [per-case records](research/results/v36d/judge_by_case.csv).

## v36c test release

The [compact file](versions/compact/v36c.cpp) uses 64,534 bytes with CRLF. The [archived source](research/experiments/v36/release/v36c.cpp) has one fewer space. The [study](research/results/analyses/v36c_analysis.md) describes the prefix search and the transition to deeper repairs. The [local runner](research/tools/cfbench/README.md) keeps controls on the same inputs.

| Local set against v27b | Cases | Change per 25 | Profile interval, 95% | W / L / T |
|---|---:|---:|---:|---:|
| onset01 (readable) | 50 | +1.0041 | +0.6422 to +1.4312 | 34 / 4 / 12 |
| shh (compact) | 25 | +0.8161 | +0.4417 to +1.2495 | 18 / 1 / 6 |
| core01 (compact) | 100 | +0.7377 | +0.4280 to +1.0704 | 69 / 15 / 16 |

The onset01 screen was used to choose the build. The shh cases have been used before. The profile intervals describe variation in the local case mix. Codeforces can give different results.

---

## What to check before promoting a new candidate

1. Use original v38 (G++23) as the primary baseline and v36d as a second check. Compare with the same compiler on matched inputs. Freeze the candidate and evaluation plan before opening a new set of generated cases.
2. Give each profile equal weight. Use fresh instances per profile, run every build on the same inputs with matched seed sets, and randomize execution order. Repeat identical build, seed and input combinations separately to measure timing variability.
3. Report the overall change, the largest estimated size group and its complement. Track collaboration, cost and risk separately. Check whether the result survives a second baseline seed and omission of the most favorable profile. Preserve the contest weights and avoid rules tied to hidden test IDs.
4. Compare future local predictions against the zero-change baseline and the next actual judge results. A local gain alone gives too little evidence to forecast 915.

## Full judge history

The [ledger](research/results/official_results.csv) contains 66 run labels through v41. Ranks use raw totals for the 65 complete runs. The v3.1_g23 run lacks test 25.

| Run | Tests | Points | Rank | Mean ms | Max ms | Peak MB |
|:---|---:|---:|---:|---:|---:|---:|
| v0 | 25 | 858.9887 | 65 | 3525 | 4125 | 6 |
| v2 | 25 | 869.3618 | 64 | 3491 | 3921 | 7 |
| v3 | 25 | 882.8770 | 63 | 4288 | 4453 | 10 |
| v3.1_g23 | 24 | 859.6256 | — | 4216 | 4437 | 7 |
| v3.1_g20 | 25 | 888.1460 | 62 | 4099 | 4359 | 7 |
| v3.3 | 25 | 888.3270 | 61 | 4105 | 4406 | 7 |
| v4 | 25 | 889.6687 | 59 | 3888 | 4390 | 7 |
| v5 | 25 | 888.8369 | 60 | 4096 | 4468 | 6 |
| v6 | 25 | 893.6851 | 58 | 3722 | 4437 | 6 |
| v7 | 25 | 896.4398 | 57 | 3718 | 4453 | 6 |
| v8 | 25 | 900.1400 | 56 | 3882 | 4421 | 6 |
| v9 | 25 | 900.6424 | 55 | 4310 | 4515 | 6 |
| v10 | 25 | 906.1707 | 51 | 4201 | 4484 | 6 |
| v11 | 25 | 906.0370 | 52 | 3920 | 4390 | 6 |
| v12 | 25 | 905.8267 | 53 | 4470 | 4531 | 6 |
| v13 | 25 | 906.7276 | 50 | 4313 | 4531 | 6 |
| v13_repeat | 25 | 907.1242 | 47 | 4481 | 4515 | 6 |
| v14 | 25 | 906.9215 | 48 | 4464 | 4562 | 6 |
| v15 | 25 | 907.1408 | 46 | 4531 | 4578 | 6 |
| v16 | 25 | 906.8051 | 49 | 4473 | 4562 | 6 |
| v17 | 25 | 907.4861 | 45 | 4529 | 4562 | 7 |
| v17_quarter | 25 | 902.0372 | 54 | 1035 | 1171 | 6 |
| v17_densegate | 25 | 908.5497 | 44 | 4313 | 4562 | 6 |
| v20 | 25 | 909.6490 | 41 | 4532 | 4578 | 6 |
| v21 | 25 | 908.9616 | 43 | 4231 | 4687 | 22 |
| v22 | 25 | 909.3235 | 42 | 4362 | 4765 | 16 |
| v23 | 25 | 909.9866 | 40 | 4481 | 4703 | 20 |
| v24 | 25 | 911.0809 | 35 | 4512 | 4734 | 17 |
| v25_g20 | 25 | 911.2607 | 31 | 4516 | 4750 | 17 |
| v25_g23 | 25 | 911.1534 | 33 | 4701 | 4750 | 17 |
| v26b | 25 | 911.5376 | 26 | 4714 | 4765 | 17 |
| v27b | 25 | 911.7276 | 24 | 4570 | 4750 | 18 |
| v28 | 25 | 911.4238 | 27 | 4328 | 4765 | 18 |
| v28b | 25 | 910.8288 | 38 | 4163 | 4765 | 18 |
| v28c | 25 | 910.1221 | 39 | 4438 | 4765 | 18 |
| v28d | 25 | 910.9399 | 36 | 4477 | 4765 | 18 |
| v29 | 25 | 911.1508 | 34 | 4586 | 4750 | 18 |
| v30 | 25 | 911.3249 | 29 | 4561 | 4750 | 18 |
| v33b | 25 | 911.3285 | 28 | 4497 | 4750 | 19 |
| v33c | 25 | 911.2974 | 30 | 4414 | 4718 | 18 |
| v34 | 25 | 910.8305 | 37 | 4307 | 4734 | 19 |
| v35b | 25 | 911.1770 | 32 | 4210 | 4609 | 18 |
| v36_g23 | 25 | 912.0213 | 21 | 4566 | 4718 | 31 |
| v36_g20 | 25 | 911.8344 | 23 | 4429 | 4734 | 30 |
| v36b_g20 | 25 | 911.6773 | 25 | 4282 | 4671 | 33 |
| v36b_g23 | 25 | 911.9310 | 22 | 4238 | 4640 | 33 |
| v36c_g23 | 25 | 912.5342 | 10 | 4141 | 4718 | 44 |
| v36c_g20 | 25 | 912.3250 | 17 | 4155 | 4703 | 44 |
| v36d_g20 | 25 | 912.7236 | 3 | 4198 | 4734 | 44 |
| v36d_g23 | 25 | 912.0719 | 20 | 4159 | 4703 | 44 |
| v37_g23 | 25 | 912.6145 | 7 | 4212 | 4687 | 46 |
| v37_g20 | 25 | 912.3455 | 16 | 4081 | 4656 | 46 |
| v37b_g23 | 25 | 912.6041 | 8 | 4455 | 4703 | 46 |
| v37b_g20 | 25 | 912.4172 | 14 | 4423 | 4718 | 46 |
| v37c_g23 | 25 | 912.6157 | 6 | 4373 | 4671 | 44 |
| v37c_g20 | 25 | 912.3022 | 18 | 4271 | 4703 | 44 |
| v38_original_g23 | 25 | 912.8717 | 1 | 4539 | 4734 | 44 |
| v38_original_g20 | 25 | 912.6522 | 4 | 4611 | 4734 | 44 |
| v38_g23 | 25 | 912.6395 | 5 | 4484 | 4671 | 44 |
| v38_g20 | 25 | 912.4261 | 13 | 4134 | 4718 | 44 |
| v39_g23 | 25 | 912.3724 | 15 | 4633 | 4781 | 49 |
| v39_g20 | 25 | 912.5011 | 11 | 4336 | 4765 | 49 |
| v40_g23 | 25 | 912.8401 | 2 | 4421 | 4671 | 44 |
| v40_g20 | 25 | 912.1444 | 19 | 4023 | 4718 | 44 |
| v41_g23 | 25 | 912.6015 | 9 | 4323 | 4703 | 45 |
| v41_g20 | 25 | 912.4690 | 12 | 4383 | 4671 | 45 |

---

# Archive · Judge results through v34 (v27b era)

*Historical. Everything below compares against v27b, the reference until v36d replaced it. For current comparisons use the original v38 results at the top.*

**At the time, v27b was the reference.** Its 911.7276417861 points lead v26b by 0.1900 and leave **2.2724 points to reach 914**. That takes an average gain of 0.0909 per test. The highest recorded run after v27b was **v28 at 911.4238**. The latest run, v34 on GNU G++20, scored **910.8305082151**, placing 12th of 40 complete runs.

The strongest reason to change the benchmark is a specific failure. At default time it predicted that v34 would improve on all five profiles with the largest estimated agent counts. **v34 lost on all five corresponding judge tests.** Those tests accounted for 83.0% of its net deficit.

## Where the points went

All changes below use the same test IDs. Positive values favor the named run over v27b unless another reference is specified.

**v34 lost 0.8971 points.** It won 7 tests, lost 16 and tied 2. Its median change was −0.00688 per test, far smaller than its mean change of −0.03589. Tests 10 (−0.3445), 3 (−0.1566) and 23 (−0.1390) cost 0.6401 together, or 71.4% of the net loss. Removing test 10 still leaves v34 behind by 0.5526. Its best gains came on tests 15 (+0.0977), 12 (+0.0540) and 2 (+0.0473).

Two different groups of five tests help explain the pattern. They overlap on tests 3, 10 and 23, so their contributions cannot be added.

- **Grouped by observed results.** All nine later runs lost to v27b on tests **3, 4, 5, 10 and 23**. Together these cost 0.6415 of the average 0.7002 deficit (91.6%). The other 20 tests cost only 0.0587 on average. This grouping was chosen after seeing the results. Against v26b the same five cost 0.3279. On tests **15 and 22**, all nine runs beat v27b, yet their combined average gain of 0.0971 becomes a loss of 0.0040 against v26b. The reference matters.
- **Grouped by estimated size.** The project assigns tests **3, 6, 10, 13 and 23** an estimated 497 agents each, with a recorded range of 494–500. Each of the nine later runs lost on their combined score against **both** v27b and v26b. The average loss there was 0.5411 against v27b and 0.4286 against v26b. The hidden sizes are unverified, so this identifies a group worth investigating without establishing size as the cause.

| Run or average | Five largest Δ | Other 20 Δ | All 25 Δ |
|:---|---:|---:|---:|
| v26b | −0.1125 | −0.0776 | −0.1900 |
| v28 | −0.3981 | +0.0943 | −0.3038 |
| v33b | −0.2345 | −0.1647 | −0.3991 |
| v33c | −0.5040 | +0.0737 | −0.4303 |
| v34 | −0.7446 | −0.1525 | −0.8971 |
| Nine later runs | −0.5411 | −0.1591 | −0.7002 |

## How stable is the lead?

v27b beat v26b on 12 tests, lost 11 and tied 2. Its median difference was zero. Two gains, on tests 10 and 17, added 0.2721. Without both, v26b leads by 0.0820. The paired t statistic for v27b minus v26b is **+0.685**, with a 95% interval of **[−0.01530, +0.03050]** points per test. The lead on these 25 tests is exact. Evidence about fresh instances is much weaker.

To measure sensitivity to the test mix, I recomputed the winner among all 40 complete runs after omitting every possible single test and every possible set of five tests.

- v27b won **all 25** panels of 24 tests.
- On the **53,130** panels of 20 tests, v27b won **46,688 (87.88%)**, v26b won 4,429 (8.34%) and v28 won 1,062 (2.00%). Four other runs split the remaining 951. These overlapping panels measure sensitivity to omissions. They give no probability of winning on new seeds.

**How much can past results explain?** Summing the best recorded score on each test yields **912.8092** across the whole history, or **912.7936** using only the 18 runs from v20 onward. The difference comes entirely from v17_densegate on test 19. Even perfect hindsight across all recorded scores would recover only 1.0816 points and leave **1.1908** to reach 914. New runs can exceed those individual records.

## Did the local benchmark predict the judge?

I matched the saved local comparisons to the judge by profile number. The two-second panel has 100 synthetic cases and the default-time panel has 50. Each of the 25 profiles gets equal weight. The input manifests list 150 distinct hashes. These are synthetic approximations of hidden tests. The earlier controls are retrospective checks.

Error is the local total change minus the judge change. MAE is the mean absolute error across the 25 profile changes. The comparison column shows the error from simply predicting zero change on every test. Pearson r measures whether profiles with larger local gains also tended to show larger judge gains.

| Budget | Run | Local Δ | Judge Δ | Error | MAE | MAE if Δ = 0 | Pearson r |
|:---|---:|---:|---:|---:|---:|---:|---:|
| 2 s | v20 | −1.4480 | −2.0787 | +0.6307 | 0.0645 | 0.0924 | +0.493 |
| 2 s | v33b | +0.0988 | −0.3991 | +0.4980 | 0.0426 | 0.0388 | +0.084 |
| 2 s | v33c | −0.0155 | −0.4303 | +0.4148 | 0.0411 | 0.0453 | +0.222 |
| 2 s | v34 | −0.3282 | −0.8971 | +0.5690 | 0.0641 | 0.0568 | +0.003 |
| Default | v20 | −1.6524 | −2.0787 | +0.4263 | 0.0731 | 0.0924 | +0.272 |
| Default | v34 | −0.2409 | −0.8971 | +0.6562 | 0.0687 | 0.0568 | −0.372 |

- **The benchmark was optimistic in all six comparisons.** The comparisons reuse builds, profiles and v27b, so six errors cannot justify subtracting a fixed correction. Both v34 panels predicted a loss overall. On individual profiles, predicting zero change was more accurate than either panel for v34.
- **The largest group explains the default-time miss.** Its local estimate was +0.0597 against a judge result of −0.7446, an error of +0.8043. The remaining profiles offset 0.1481 of that error. Among the 22 profiles with nonzero changes on both sides, default time got 6 directions right and two seconds got 14.
- **The baseline seed changed the local verdict.** At default time v34 scored −0.2409 against the original v27b seed, +0.1051 against its alternate seed and −0.0679 against their mean. These are local comparisons on identical inputs. They do not estimate the judge variance of v27b.
- **Local scoring components suggest a tradeoff to test.** At default time v34 gained 0.3238 points from lower cost and 0.6653 from lower risk but lost 1.2301 from collaboration. The audit splits the score change using the logarithmic mean of the two scores times each change in log score. Judge totals alone cannot tell us which component changed there.

## Paired results and uncertainty

The ledger has **1,024 rows** across **41 run labels**. Forty have all 25 tests. v3.1_g23 lacks test 25 and is excluded from the ranking. No separate v31 or v32 scores appear in this ledger. I checked the per-test scores against the v13 repeat, v27b, v33 and v34 scorecards. The recent comparison covers the 14 recorded runs from v24 through v34, including the reference. W/L/T means wins, losses and exact ties.

| Run | Points | Δ total | W/L/T | 95% interval per test | Flip p | Holm p |
|:---|---:|---:|---:|---:|---:|---:|
| v26b | 911.5376 | −0.1900 | 11/12/2 | [−0.03050, +0.01530] | 0.5058 | 1.0000 |
| v28 | 911.4238 | −0.3038 | 9/14/2 | [−0.04096, +0.01665] | 0.3994 | 1.0000 |
| v33b | 911.3285 | −0.3991 | 11/12/2 | [−0.04180, +0.00987] | 0.2342 | 1.0000 |
| v30 | 911.3249 | −0.4027 | 11/12/2 | [−0.04371, +0.01149] | 0.2424 | 1.0000 |
| v33c | 911.2974 | −0.4303 | 12/11/2 | [−0.04481, +0.01039] | 0.2250 | 1.0000 |
| v25_g20 | 911.2607 | −0.4669 | 9/14/2 | [−0.04159, +0.00424] | 0.1061 | 0.7426 |
| v25_g23 | 911.1534 | −0.5742 | 8/16/1 | [−0.05173, +0.00579] | 0.1136 | 0.7426 |
| v29 | 911.1508 | −0.5768 | 9/14/2 | [−0.05079, +0.00464] | 0.0709 | 0.5675 |
| v24 | 911.0809 | −0.6467 | 8/15/2 | [−0.04574, −0.00600] | 0.0109 | 0.1307 |
| v28d | 910.9399 | −0.7877 | 8/14/3 | [−0.06315, +0.00013] | 0.0494 | 0.4445 |
| v34 | 910.8305 | −0.8971 | 7/16/2 | [−0.07178, +0.00001] | 0.0360 | 0.3598 |
| v28b | 910.8288 | −0.8989 | 7/17/1 | [−0.06657, −0.00533] | 0.0149 | 0.1638 |
| v28c | 910.1221 | −1.6055 | 5/19/1 | [−0.10354, −0.02490] | 0.0003 | 0.0034 |

**Why the earlier analysis overstated the evidence.** The nine later runs produced 79 wins, 129 losses and 17 ties across 225 comparisons. Each judge test and its v27b score appear nine times. Averaging the nine differences within each test gives **10 positive, 14 negative and 1 tied**. The two-sided sign test gives **p = 0.5413**. The magnitude-sensitive sign-flip test gives **p = 0.0298**. Large losses on a few tests explain why the two summaries differ. Against v26b the average deficit falls to 0.5102 and the flip p rises to 0.0658. Excluding the four v28 variants leaves five later runs averaging −0.5412 against v27b (flip p = 0.0794).

**v34 is a borderline example.** The unadjusted paired t test gives p = 0.05008, with the upper endpoint just above zero. Its sign test gives p = 0.0931. The flip test gives p = 0.0360 before adjustment and 0.3598 afterward. Only v28c remains below 0.05 after Holm adjustment of the 13 flip tests. This provides limited evidence for ranking algorithms on fresh seeds.

**How to read the statistics.** Intervals use the paired mean ± the 97.5th percentile of Student’s t with 24 degrees of freedom times the sample standard error (23 degrees for the 24-test comparison). The sign test counts non-ties with equally likely directions under the null. The exact flip test counts independent sign assignments at least as extreme in absolute total change, assuming symmetric differences under the null. Holm adjusts for testing 13 runs against one reference. The aggregate sensitivity checks are exploratory. The fixed test mix, possible shared families, repeated tuning and selection of the best reference limit inference. These intervals describe variation across test differences under a sampling model. They cannot measure repeatability on the same inputs or predict the final score.

## Compiler, repeatability and time

| First run minus second | Tests | Δ total | W/L/T | 95% interval per test |
|:---|---:|---:|---:|---:|
| v13_repeat − v13 | 25 | +0.3966 | 13/11/1 | [−0.01549, +0.04722] |
| v25_g20 − v25_g23 | 25 | +0.1073 | 13/11/1 | [−0.01595, +0.02453] |
| v3.1_g20 − v3.1_g23 | 24 | +1.0270 | 10/13/1 | [−0.04675, +0.13233] |
| v27b − v26b | 25 | +0.1900 | 12/11/2 | [−0.01530, +0.03050] |
| v17_quarter − v17 | 25 | −5.4489 | 1/23/1 | [−0.29137, −0.14454] |

The v3.1 comparison uses tests 1–24 on both sides. Both compiler contrasts favor G++20 in total, but neither establishes a repeatable advantage. There is no matched G++17 comparison here. The one labeled v13 repeat changed by 0.3966. Its per-test difference SD of 0.0760 cannot establish a universal threshold for promoting a new build.

v27b used 4,570 ms on average and at most 4,750 ms. v34 averaged 4,307 ms and peaked at 4,734 ms. The recent maximum was 4,765 ms, only 235 ms below the limit. Recent peak memory was 19 MB of 256 MB. The quarter-time v17 run illustrates the cost of a large time cut for that build. It cannot predict the return on an extra 100 ms for v27b.

## Per-test reference

Later columns cover the nine recorded runs after v27b. Recent SD measures spread across 14 builds and runs, including v27b. Best uses the full history. Test 7 tied across all 18 runs from v20 onward. Test 20 has a previous best 0.0866 above v27b. A stable score alone cannot establish optimality.

| Test | v27b | v34 Δ | Later mean Δ | Later W/L/T | Recent SD | Best − v27b | Best run |
|:---|---:|---:|---:|---:|---:|---:|---:|
| 1 | 48.0448 | −0.1047 | −0.0028 | 5/4/0 | 0.0381 | +0.0617 | v33c |
| 2 | 43.8312 | +0.0473 | +0.0040 | 4/5/0 | 0.0430 | +0.0739 | v28d |
| 3 | 35.1974 | −0.1566 | −0.1017 | 0/9/0 | 0.0554 | 0.0000 | v27b |
| 4 | 33.1484 | −0.0722 | −0.0865 | 0/9/0 | 0.0466 | 0.0000 | v27b |
| 5 | 30.0415 | −0.0360 | −0.0631 | 0/9/0 | 0.0381 | 0.0000 | v27b |
| 6 | 38.6938 | −0.0931 | −0.0521 | 2/7/0 | 0.0708 | +0.0918 | v26b |
| 7 | 32.0765 | 0.0000 | 0.0000 | 0/0/9 | 0.0000 | 0.0000 | 19 tied |
| 8 | 39.8140 | −0.0038 | −0.0001 | 5/4/0 | 0.0148 | +0.0207 | v26b |
| 9 | 29.3807 | +0.0137 | +0.0051 | 6/3/0 | 0.0164 | +0.0272 | v33b |
| 10 | 37.7715 | −0.3445 | −0.2043 | 0/9/0 | 0.1125 | 0.0000 | v27b |
| 11 | 46.9111 | −0.0064 | +0.0078 | 4/5/0 | 0.0307 | +0.0583 | v28 |
| 12 | 27.5025 | +0.0540 | +0.0125 | 6/3/0 | 0.0312 | +0.0717 | v30 |
| 13 | 25.3899 | −0.0114 | +0.0029 | 5/4/0 | 0.0167 | +0.0299 | v24 |
| 14 | 46.8875 | −0.0332 | −0.0503 | 1/8/0 | 0.0565 | +0.0244 | v25_g20 |
| 15 | 44.3493 | +0.0977 | +0.0782 | 9/0/0 | 0.0640 | +0.1876 | v28 |
| 16 | 36.0905 | −0.0046 | +0.0111 | 6/2/1 | 0.0138 | +0.0416 | v24 |
| 17 | 33.4311 | −0.0476 | −0.0520 | 1/8/0 | 0.0430 | +0.0341 | v33c |
| 18 | 30.1312 | +0.0183 | −0.0088 | 3/6/0 | 0.0281 | +0.0350 | v26b |
| 19 | 40.3899 | +0.0182 | +0.0182 | 6/3/0 | 0.0408 | +0.1013 | v17_densegate |
| 20 | 29.1942 | 0.0000 | +0.0127 | 2/0/7 | 0.0224 | +0.0866 | 21 tied |
| 21 | 41.2233 | −0.0069 | −0.0369 | 1/8/0 | 0.0296 | +0.0191 | v33c |
| 22 | 29.8327 | +0.0120 | +0.0189 | 9/0/0 | 0.0171 | +0.0546 | v26b |
| 23 | 36.7830 | −0.1390 | −0.1860 | 0/9/0 | 0.0941 | 0.0000 | v27b |
| 24 | 47.8271 | −0.0702 | −0.0117 | 2/7/0 | 0.0382 | +0.0470 | 3 tied |
| 25 | 27.7845 | −0.0283 | −0.0154 | 2/7/0 | 0.0146 | +0.0149 | v30 |

The accompanying `stats_audit.zip` contains the input snapshots, calculations and verification checks. Run `python3 report.py` and then `python3 verify.py` in the extracted folder. The primary input is the project ledger `research/results/official_results.csv`. Calculations retain the supplied ten decimal places for score sums, ties and exact sign flips. Displayed results are rounded.
