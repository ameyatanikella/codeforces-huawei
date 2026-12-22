# v36d test release

The [submission](../../../versions/compact/v36d.cpp) is the compact form of [rotary](../../sources/solver_v46.cpp). It is the release form of treatment j1. Its working code starts from the verified v27b source and reuses the v36c search recipe. The 64,427 source bytes and 104 line feeds become 64,531 bytes under CRLF. The digest of the frozen submission is `34be5b0d98f0be161b0d23dfd6b985b94bd02af52e39f978e5930240fbd3a372`.

## Search change

For a selected position, take two adjacent blocks on its left, A and B, and two on its right, C and D. Optimize A B | C D to B A | D C. Either half may also stay fixed. This brings the end of A next to the start of D. The two halves have independent token bills and window charges, while the choice of the new middle link depends on both. Rank the possible lengths on each side separately. Use the concavity of log quality to bound the remaining options and check any surviving combinations with the actual score, budget, precedence and window conditions. Keep the best legal full order visited by the existing search.

The solver starts trying this move after 28% of its main walk, every 2,048 iterations until hard windows resume. For about five eighths of attempts it centers on an agent with a weak current outgoing link, when available. A separate random stream samples the new moves. The old repair routine and history index stay in place.

## Why this version was sent for testing

The development screen used 50 fresh cases on model A, two draws from each of 25 families, and 17 arms in random order. All 850 outputs were valid. The solver used to measure j1 included counters. Read these differences as exploratory estimates normalized to 25 cases. The control called studyc is an instrumented copy of v36c.

| Comparison | Change | 95% family interval | Wins / losses / ties | Quality | Cost | Risk |
|---|---:|---:|---:|---:|---:|---:|
| v36c vs v27b | +.598 | +.349 to +.849 | 35 / 8 / 7 | +.548 | −.236 | +.286 |
| j1 vs v36c | +.198 | +.038 to +.379 | 25 / 11 / 14 | −.212 | +.514 | −.103 |
| j1 vs studyc | +.115 | −.097 to +.354 | 20 / 15 / 15 | +.759 | +.125 | −.769 |

The lead against v36c did not survive adjustment for evaluating many variants (shared sign-flip p=.313). The observed average change of the three related pivot treatments against studyc was +.002. On the 48 cases running the large search, j1 made 97.95% as many chain calls as studyc. It used an average of 3,425 new queries and 320 accepted moves, of which 36 moved both halves. Forcing both halves to move reduced the total. Avoid relying on a single estimated component because runtime differences change the subsequent stochastic path.

The [matched release comparison](../../experiments/v36/cfstat/structure01_vs_v36c.csv), [counter control](../../experiments/v36/cfstat/structure01_vs_studyc.csv) and [work measurements](../../experiments/v36/cfstat/structure01_usage.csv) retain all results. The early test file preserves the selected algorithm with counters removed. No claim of 914 follows from these local differences.

## Integrity checks

The [small independent oracle](../../experiments/v36/pivotcheck.log) evaluated 436,512 full permutations and matched 5,980 decisions. The first C++23 local run passed both examples and a 497-job default-time input in 4.68 seconds with peak RSS of 40,714,240 bytes on the large input. [Raw output](../../experiments/v36/quick36d.log) and [release record](../../experiments/v36/v36d.lock.json) are available.

The full [release checks](../../experiments/v36/release36d.log) passed both native language modes and the readable source. Each of three builds matched the optimum on 120 independently enumerated small instances. All 360 outputs agreed byte for byte. The oracle examined 16,613,982 permutations in total. The scorer rejected eight intentionally malformed or infeasible answers. The new movement matched all 5,980 small decisions in a separate run with AddressSanitizer and UBSan. The [Linux GNU checks](../../experiments/cf_local/submit36d.log) compiled the submission with GCC 14.2.0 (G++23) and GCC 13.2.0 (G++20). Both public inputs passed on each GNU build, along with the v20 and v27b controls.

## Reported results

The [G++20 run](../../experiments/v36/posted36dg20.raw) is the highest reported total, **912.7236441376**, 1.2763558624 short of 914. The [G++23 run](../../experiments/v36/posted36dg23.raw) scored **912.0719447229**. All 50 attempts passed. The submission file still matches the hash above.

| Build | Compared with | Sum of changes | Paired SE | Wins / losses / ties | Peak ms | Peak MB |
|---|---|---:|---:|---:|---:|---:|
| G++20 | v27b | +.99600 | .39489 | 21 / 4 / 0 | 4,734 | 44 |
| G++20 | v36c G++20 | +.39867 | .43764 | 12 / 10 / 3 | 4,734 | 44 |
| G++23 | v27b | +.34430 | .50600 | 19 / 6 / 0 | 4,703 | 44 |
| G++23 | v36c G++23 | −.46222 | .33659 | 12 / 10 / 3 | 4,703 | 44 |

The G++20 result surpassed the previous best by .189475. Its score on test 23 alone was .234075 higher than that previous best, v36c G++23. The other 24 scored .04460 lower in aggregate. Within v36d, test 23 contributed .498188 of the .651699 difference between compiler runs. Across the four pairs from v36 through v36d, the average G++20 minus G++23 difference was +.00046, with paired SE .13629 after averaging within each input. Without the provisionally labeled v36b pair the difference was +.0852 with paired SE .20197. Runtime, load, program trajectory and compiler are confounded here.

For a descriptive assessment, count each input once by averaging the two observed scores from the same version. The mean of the v36d totals is 912.39779443025. It beat v27b by .67015, with a 95% interval of −.05545 to +1.33413 from resampling matched cases. Eighteen cases won twice and cases 4, 6 and 10 lost twice. The mean change against v36c was −.03178 with SE .20787 and 95% interval −.46523 to +.33578. Seven cases improved twice, five lost twice. Case 10 alone contributed −.13790. The two releases remain useful controls. Selecting v36d on its highest run alone would overstate the evidence for a repeatable gain.

The case numbers describe historical outcomes only. Even choosing each case's highest score from every reported version and compiler yields just 913.6035675898. New routes are needed. See the [complete pairings](../v36d/judge_summary.csv), [by-case values](../v36d/judge_by_case.csv), [compiler averages](../v36d/judge_averages.csv) and [four compiler pairs](../v36d/compiler_repeat.csv).

### Where the gains are missing

The [family analysis](../v36d/response.csv) uses both compilers as repeated observations. Across the 25 inputs, the association of v36d minus v27b with the historical log score change from v4 to v20 was −.609 (rank correlation −.319). Dropping any one input left a correlation from −.687 to −.411. The seven cases with the largest early improvements lost .182 in aggregate versus v27b. The remaining 18 gained .852. Against v36c the same contrast had correlation −.289 and dropping one case could reverse the sign. The association with size alone was weaker (−.229 against v27b). These descriptive statistics suggest looking for a search which makes progress on difficult cases even when the average effect is positive. They do not imply a solver rule keyed to individual inputs.

The direction persists with earlier reference builds, although the size is sensitive to which is used. On the seven historical high-progress cases, v27b gained .416 on the per-case average of v24, both v25 runs and v26b. It gained .054 on the other 18. Against that same average v36d gained .234 and .906, respectively. Against v26b alone v36d gained .014 and .846. This accounts for part of the apparent difficulty against v27b, but a single reported v27b run cannot distinguish a search advantage from favorable variation. See the [control sensitivity](../v36d/reference_effect.csv).

## Local recheck of the exact v36d file

Each difference uses the same input, seed and time policy in both arms. Intervals resample the 25 family means. The changes in quality, token cost and risk are measured in points per 25. A failed run scores zero. Its contribution is separate from those three columns. The default-time shadow cases were used in past research. Keep them distinct from generated siblings and from the judge.

| Group | Cases | Total per 25 | Control | Change | 95% family interval | Wins / losses / ties | Quality | Token | Risk | Failures (d / control) |
|---|---:|---:|---|---:|---:|---:|---:|---:|---:|---:|
| coherent01 | 100 | 905.0111 | v27b | +1.0010 | +0.7158 to +1.2960 | 73 / 11 / 16 | +1.2075 | -0.4927 | +0.2861 | 0 / 0 |
| coherent01 | 100 | 905.0111 | v36c | -0.0413 | -0.2176 to +0.1380 | 38 / 37 / 25 | +0.1740 | +0.0961 | -0.3115 | 0 / 0 |
| shadow | 25 | 880.4102 | v27b | -32.6506 | -99.0012 to +0.7188 | 14 / 4 / 7 | -1.0393 | +0.8640 | +0.6052 | 1 / 0 |
| shadow | 25 | 880.4102 | v36c | -33.3285 | -99.7392 to -0.0461 | 6 / 11 / 8 | -0.1480 | +0.3424 | -0.3473 | 1 / 0 |
| compact02 | 100 | 902.5457 | v27b | +0.7864 | +0.5292 to +1.0652 | 73 / 11 / 16 | +0.6344 | -0.3342 | +0.4862 | 0 / 0 |
| compact02 | 100 | 902.5457 | v36c | -0.1266 | -0.2881 to +0.0342 | 32 / 43 / 25 | -0.2964 | +0.0786 | +0.0912 | 0 / 0 |
| serial | 25 | 913.3908 | v27b | +0.6434 | +0.2197 to +1.0704 | 15 / 3 / 7 | -1.0485 | +0.3530 | +1.3389 | 0 / 0 |
| serial | 25 | 913.3908 | v36c | -0.1892 | -0.4230 to -0.0050 | 5 / 11 / 9 | +0.3070 | -0.2504 | -0.2458 | 0 / 0 |

On shadow the 24 mutually valid pairs against v27b gave +0.4478 per 25. On shadow the 24 mutually valid pairs against v36c gave -0.1593 per 25. This sensitivity check is conditional on completion.

In coherent01, v36d beat v27b on 4 of 4 panels. Omitting any one family gave +0.9330 to +1.0436 per 25. The largest gain was +0.2498 on p23_s03_N497. The largest loss was -0.0867 on p03_s01_N497.

The shadow release test used compiler mode project20. The slowest measured wall time was 5.006 s. Peak memory was 40.03 MiB.

In compact02, v36d beat v27b on 4 of 4 panels. Omitting any one family gave +0.7150 to +0.8203 per 25. The largest gain was +0.2443 on p23_s03_N497. The largest loss was -0.0787 on p10_s02_N497.

The serial release test used compiler mode project20. The slowest measured wall time was 4.736 s. Peak memory was 39.84 MiB.

The [full checks](../v36d/local_summary.csv) include v20, v36 and v36b. The [paired data](../v36d/local_comparisons.csv) retain each attempt. The [diff from v27b](../../experiments/v36/release/v36d_vs_v27b.diff) and [diff from v36c](../../experiments/v36/release/v36d_vs_v36c.diff) use readable sources.
