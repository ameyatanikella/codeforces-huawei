# v39 bidirectional beam search

**Keep [original v38](../../../versions/compact/v38_original.cpp) on GNU G++23 as the benchmark.** Its [recorded Codeforces score](https://codeforces.com/contest/2291/submission/402522968) is 912.874, leaving 2.126 displayed points to reach 915. Both [v39](../../../versions/compact/v39.cpp) runs scored below the original on the same compiler.

[Readable C++](../../sources/solver_v51.cpp) · [Diff from original v38](../../experiments/v39/relative_to_original.diff) · [Commands, seeds and scripts](../../experiments/v39/README.md) · [Source hashes](../v39/hashes.log)

## Official results

| Submission | Compiler | Original v38 | v39 | Displayed change | Raw v39 sum | Wins / losses / ties | Peak time |
|---|---|---:|---:|---:|---:|---:|---:|
| [402530962](https://codeforces.com/contest/2291/submission/402530962) | G++23 | 912.874 | 912.373 | −0.501 | 912.3724314326 | 9 / 14 / 2 | 4,781 ms |
| [402530953](https://codeforces.com/contest/2291/submission/402530953) | G++20 | 912.652 | 912.500 | −0.152 | 912.5010833756 | 8 / 13 / 4 | 4,765 ms |

Both submitted listings match the compact file by SHA-256 with LF and one final newline. All 50 cases passed. Both runs peaked at 49 MB. Rounding each case to three decimals before adding reproduces the displayed totals. The remaining comparisons use unrounded scores.

Across compilers v39 lost **0.3252** points on average against original v38. The paired 95% interval was −0.7420 to +0.0159, resampling the 25 compiler-averaged case differences 20,000 times. This gives no evidence to promote v39. It also leaves uncertainty about how much of the loss came from the changed finish versus variation in the earlier time-based search.

| Test | G++23 change | G++20 change | Mean change |
|---|---:|---:|---:|
| 23 | −0.2697 | −0.0559 | −0.1628 |
| 10 | −0.0756 | −0.0933 | −0.0845 |
| Other 23 together | −0.1539 | −0.0020 | −0.0779 |

Tests 23 and 10 account for 76% of the mean loss. They also accounted for 68% of the sum of squared differences between compiler runs across v36d, v37, v37b, v37c, original v38 and revised v38. These cases were identified after scoring. The historical spread includes differences in elapsed time and the resulting search paths. It cannot isolate a compiler effect.

Even taking the highest score on each case across the four original v38 and v39 runs would total only 913.3212. Across all 62 recorded runs that figure remains 913.8015. Further gains require finding better orders.

[Verified scorecards](../../experiments/v39/reported.txt) · [Case comparisons](../v39/official_by_case.csv) · [Paired statistics](../v39/official.log) · [Ledger](../official_results.csv)

## What changed

Original v38 builds a new prefix in either direction, looking for a way to finish with the unchanged remainder. v39 runs two connected searches on the same pieces. When the forward sweep has no improvement, the reverse sweep can match any retained forward prefix that uses exactly the complementary pieces. A join can improve the whole order even when completing either half in the old order would lose points.

Each half tracks its internal link values and pairwise token costs. To join them, add the link between the two endpoints and charge the product of all output lengths on the left and all input prices on the right. This includes every token pair across the cut once. Fixed charges internal to each piece cancel. Matching uses a hash to limit work. The solver traces both halves, rejects repeated pieces, checks the order and token budget and recomputes the nonlinear score before accepting an improvement. The beam width, the linear ranking of quality and the time limit can still cause missed improvements.

The original annealing loop, repair rules, history optimization, and time limits are unchanged. After the final local improvements converge, v39 uses remaining time for another two-way search if at least 1 ms remains.

## End-to-end comparison

Scores are normalized to 25 cases. Each row compares the exact compact v39 with two independent runs of the same original v38 binary and one v36d control. The difference is relative to the per-case average of the two original runs. The intervals resample the 25 problem profiles in pairs 10,000 times. These local totals do not predict a Codeforces score.

| Local test | v38 run 1 | v38 run 2 | v36d | v39 | Difference | 95% interval |
|---|---:|---:|---:|---:|---:|---:|
| [Fresh 100, 2 s](../v39/confirm.csv) | 902.1387 | 902.0038 | 901.9097 | 902.0495 | −0.0218 | −0.1594 to +0.1108 |
| [Archived 25, default time](../v39/shadow.csv) | 913.4119 | 913.4526 | 913.5654 | 913.6227 | +0.1904 | −0.0165 to +0.4251 |

All 500 outputs passed the independent scorer. The slowest default-time v39 run took 4.773 s locally. The fresh and default-time inputs are different, so the change in relative performance cannot be attributed to the time limit. Against v36d the changes were +0.1398 and +0.0573 respectively. Both intervals include zero. [All paired comparisons](../v39/repeats.log)

## Isolating the new algorithm

The [diagnostic build](../../experiments/v39/paired_finish.py) saved the original search state immediately before the final beam, then ran both methods using the same input, incumbent, random state and remaining allowance. A scorer checked all five orders per case wherever the beam was active. The diagnostic uses extra time to run both finishes and was excluded from release timing. Its returned order averaged 0.1823 points below a separately timed original v38 run. The comparison below holds the earlier walk fixed to isolate the effect of the finish.

| Comparison on 100 development cases | Change per 25 | 95% interval | Wins / losses / ties |
|---|---:|---:|---:|
| Original finish over start | +0.1692 | +0.1047 to +0.2407 | 46 / 0 / 54 |
| Bidirectional finish before extra pass over start | +0.1826 | +0.1115 to +0.2583 | 47 / 0 / 53 |
| Bidirectional finish including extra pass over original finish | +0.0144 | −0.0187 to +0.0516 | 21 / 10 / 69 |

[Individual scores](../v39/finish_scores.csv) · [Paired intervals](../v39/finish.log) · [Control runs](../v39/isolate.csv)

This isolates the scale of the gain. The entire original finishing stage added about 0.17 points per 25 on these inputs. The new join recovered about 0.014 more. Closing the remaining gap would likely require a much stronger order before that stage.

## Earlier experiments

- **Population annealing.** Several complete routes compete at a common token price and window charge. The most promising three-route treatment gained 0.4071 on a [50-case screen](../v39/particles2.csv). On [100 new cases](../v39/trial.csv) the frozen treatment lost 0.0400 relative to the two-run v38 mean. The interval was −0.1285 to +0.0624. The first [25-case screen](../v39/particles1.csv) also showed early branching was expensive.
- **Temporary link penalties.** Start from an already scored answer. Increase the cost of selected links during a short search, refund it when comparing legal answers and clear it before finishing. Several [initial settings](../v39/probe.csv) found no improvements on 50 original v38 starts. The best [short penalty pulses](../v39/cold.csv) improved three of the other 50 by 0.0134 per 25 in total. The existing beam gained 0.0157 on those same starts.
- **Two-way continuation.** With 300 ms on each of 100 saved original v38 and 100 v36d orders, the original beam improved 25 and the paired beam improved 31. The mean difference was +0.0084 per 25, with an interval from −0.0059 to +0.0259. The v38-only difference was +0.0013. [First half](../v39/joins.csv) · [Second half](../v39/joins2.csv)

## Validation

- The compact file occupies 64,434 bytes with 122 newlines, or 64,556 bytes with CRLF. The [fixed-clock verification](../v39/fixed.log) confirmed token identity after macro expansion and identical orders and scores on 27 inputs.
- AddressSanitizer and UndefinedBehaviorSanitizer passed the [existing search tests](../v39/sanitizer.log) and [new join tests](../v39/joins.log). The new oracle checked 3,438 reconstructed matches by full recomputation. The joined search beat both single-direction passes in 50 of 440 comparisons. It also handled 44 expired forward passes.
- The compact and readable builds each matched [120 independently enumerated optima](../v39/small.csv). Both original v38 and v36d passed the same check. A 497-agent [memory check](../v39/smoke.log) took 4.75 s and used 41,402,368 bytes of peak resident memory, about 39.5 MiB.
- The native runs used Apple Clang 21 with C++23. [Linux GCC 13.2 in C++23 mode](../v39/gnu23.log) passed both public examples, and the Windows timer passed a separate syntax check. The Windows judge was not reproduced. [GNU diagnostics](../v39/gcc_warnings.log) include compressed indentation and the original backward-copy bounds warning in `lift`. Its code is unchanged from original v38. The [separate sanitizer test](../v39/lift.log) passed 30,000 checks, including 3,950 left and 3,295 right moves. The [original follow-up](v38_followup.md) explains the destination bounds.
