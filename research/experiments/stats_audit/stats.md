# Multi-Agent Collaboration Routing · Judge results through v34

**Keep v27b as the reference.** Its 911.7276417861 points lead v26b by 0.1900 and leave **2.2724 points to reach 914**. That takes an average gain of 0.0909 per test. The highest recorded run after v27b was **v28 at 911.4238**. The latest run, v34 on GNU G++20, scored **910.8305082151**, placing 12th of 40 complete runs.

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

## What to check before the next submission

1. Keep v27b as the primary baseline and v26b as a second check. Freeze the candidate and evaluation plan before opening a new set of generated cases.
2. Give each profile equal weight. Use fresh instances per profile, run every build on the same inputs with matched seed sets, and randomize execution order. Repeat identical build, seed and input combinations separately to measure timing variability.
3. Report the overall change, the largest estimated size group and its complement. Track collaboration, cost and risk separately. Check whether the result survives a second baseline seed and omission of the most favorable profile. Preserve the contest weights and avoid rules tied to hidden test IDs.
4. Compare future local predictions against the zero-change baseline and the next actual judge results. A local gain alone gives too little evidence to forecast 914.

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

## Full judge history

| Run | Tests | Points | Rank | Mean ms | Max ms | Peak MB |
|:---|---:|---:|---:|---:|---:|---:|
| v0 | 25 | 858.9887 | 40 | 3525 | 4125 | 6 |
| v2 | 25 | 869.3618 | 39 | 3491 | 3921 | 7 |
| v3 | 25 | 882.8770 | 38 | 4288 | 4453 | 10 |
| v3.1_g23 | 24 | 859.6256 | — | 4216 | 4437 | 7 |
| v3.1_g20 | 25 | 888.1460 | 37 | 4099 | 4359 | 7 |
| v3.3 | 25 | 888.3270 | 36 | 4105 | 4406 | 7 |
| v4 | 25 | 889.6687 | 34 | 3888 | 4390 | 7 |
| v5 | 25 | 888.8369 | 35 | 4096 | 4468 | 6 |
| v6 | 25 | 893.6851 | 33 | 3722 | 4437 | 6 |
| v7 | 25 | 896.4398 | 32 | 3718 | 4453 | 6 |
| v8 | 25 | 900.1400 | 31 | 3882 | 4421 | 6 |
| v9 | 25 | 900.6424 | 30 | 4310 | 4515 | 6 |
| v10 | 25 | 906.1707 | 26 | 4201 | 4484 | 6 |
| v11 | 25 | 906.0370 | 27 | 3920 | 4390 | 6 |
| v12 | 25 | 905.8267 | 28 | 4470 | 4531 | 6 |
| v13 | 25 | 906.7276 | 25 | 4313 | 4531 | 6 |
| v13_repeat | 25 | 907.1242 | 22 | 4481 | 4515 | 6 |
| v14 | 25 | 906.9215 | 23 | 4464 | 4562 | 6 |
| v15 | 25 | 907.1408 | 21 | 4531 | 4578 | 6 |
| v16 | 25 | 906.8051 | 24 | 4473 | 4562 | 6 |
| v17 | 25 | 907.4861 | 20 | 4529 | 4562 | 7 |
| v17_quarter | 25 | 902.0372 | 29 | 1035 | 1171 | 6 |
| v17_densegate | 25 | 908.5497 | 19 | 4313 | 4562 | 6 |
| v20 | 25 | 909.6490 | 16 | 4532 | 4578 | 6 |
| v21 | 25 | 908.9616 | 18 | 4231 | 4687 | 22 |
| v22 | 25 | 909.3235 | 17 | 4362 | 4765 | 16 |
| v23 | 25 | 909.9866 | 15 | 4481 | 4703 | 20 |
| v24 | 25 | 911.0809 | 10 | 4512 | 4734 | 17 |
| v25_g20 | 25 | 911.2607 | 7 | 4516 | 4750 | 17 |
| v25_g23 | 25 | 911.1534 | 8 | 4701 | 4750 | 17 |
| v26b | 25 | 911.5376 | 2 | 4714 | 4765 | 17 |
| v27b | 25 | 911.7276 | 1 | 4570 | 4750 | 18 |
| v28 | 25 | 911.4238 | 3 | 4328 | 4765 | 18 |
| v28b | 25 | 910.8288 | 13 | 4163 | 4765 | 18 |
| v28c | 25 | 910.1221 | 14 | 4438 | 4765 | 18 |
| v28d | 25 | 910.9399 | 11 | 4477 | 4765 | 18 |
| v29 | 25 | 911.1508 | 9 | 4586 | 4750 | 18 |
| v30 | 25 | 911.3249 | 5 | 4561 | 4750 | 18 |
| v33b | 25 | 911.3285 | 4 | 4497 | 4750 | 19 |
| v33c | 25 | 911.2974 | 6 | 4414 | 4718 | 18 |
| v34 | 25 | 910.8305 | 12 | 4307 | 4734 | 19 |

The accompanying `stats_audit.zip` contains the input snapshots, calculations and verification checks. Run `python3 report.py` and then `python3 verify.py` in the extracted folder. The primary input is the project ledger `research/results/official_results.csv`. Calculations retain the supplied ten decimal places for score sums, ties and exact sign flips. Displayed results are rounded.
