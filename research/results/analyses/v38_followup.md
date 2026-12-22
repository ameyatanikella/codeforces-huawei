# v38 judge results and follow-up

**The earlier v38 on GNU G++23 has the highest recorded score.** [Submission 402522968](https://codeforces.com/contest/2291/submission/402522968) scored **912.874**, leaving 2.126 displayed points to reach 915. I recovered the [exact earlier file](../../../versions/compact/v38_original.cpp) from the development build called `later`. The [revised submission](../../versions/v38.cpp) is preserved separately. v36d remains the designated control. No new submission was made.

## What the judge ran

| Submission | Source | Compiler | Displayed | Raw sum | Mean ms | Max ms |
|---|---|---|---:|---:|---:|---:|
| [402522968](https://codeforces.com/contest/2291/submission/402522968) | Earlier | G++23 | 912.874 | 912.8716971530 | 4,539 | 4,734 |
| [402522972](https://codeforces.com/contest/2291/submission/402522972) | Earlier | G++20 | 912.652 | 912.6522250902 | 4,611 | 4,734 |
| [402523356](https://codeforces.com/contest/2291/submission/402523356) | Revised | G++23 | 912.639 | 912.6394654510 | 4,484 | 4,671 |
| [402523361](https://codeforces.com/contest/2291/submission/402523361) | Revised | G++20 | 912.427 | 912.4261204696 | 4,134 | 4,718 |

All 100 tests passed with a reported peak of 44 MB per run. Rounding each per-test score to three decimals before summing reproduces all four displayed totals. The [ledger](../official_results.csv) retains the raw scores. With a trailing newline and LF line endings, both code listings in each pair match the respective local file by SHA-256. The [import script](../../experiments/v38_followup/report.py) checks these hashes, the number of tests and the displayed totals and skips identical existing entries.

## What changed and what the evidence supports

The earlier v38 already included the 960-order merge, corrected window reset, accelerated repair schedule and 4.82-second wall guard. It differs from the archived `solver_v38_inj.cpp` used as the draft in the earlier local report. Comparing the two submitted sources isolates one implementation change in `lift`. For a leftward move, one version reverses the retained jobs and copies them to the end of the interval. The revision places each retained job directly in that final location. The search parameters are identical.

| Revised minus earlier, raw | Points | Wins / losses / ties | Paired 95% interval |
|---|---:|---:|---:|
| G++20 | −0.2261 | 8 / 16 / 1 | −0.4844 to +0.0262 |
| G++23 | −0.2322 | 10 / 12 / 3 | −1.0652 to +0.3898 |
| Average within each test | −0.2292 | 9 / 15 / 1 | −0.6337 to +0.0825 |

On G++23, test 10 lost 0.3228 points with a 16 ms time difference. The other 24 tests gained 0.0906 together. On G++20, eight tests had over 500 ms less reported time and together lost 0.1316. These observations do not establish the reason for the timing differences. The annealer uses elapsed time, so small differences in throughput can lead to different accepted routes. The [official comparison](../v38_followup/official.log) resamples the 25 tests 20,000 times, pairing both compilers within each test for the mean. The earlier v38 averaged +0.3642 over v36d across compilers (17 wins, 5 losses, 3 ties). Selection among many historical versions adds uncertainty.

## Repair experiments

A [50-case comparison](../v38_reconnect/repair_diag.csv) measured the two submitted files alongside v36d. The revised file gained 0.1866 over the earlier file on this sample. Separate builds with counters showed 0.93% fewer main iterations and 0.65% fewer repair calls for the revision. The official drop did not repeat consistently.

The next [50 cases](../v38_reconnect/repair_dev.csv) tested four ideas. The baseline for work counts was the earlier source with identical counters. The score column compares each variant with the exact v36d file, per 25 cases.

| Change | Iterations | Repair calls | Score vs v36d |
|---|---:|---:|---:|
| Fewer multi-cut proposals | −1.04% | +6.45% | +0.1271 |
| Keep near misses for repair | −4.34% | +4.48% | +0.0405 |
| Reject impossible window checks sooner | +2.06% | +4.08% | +0.1509 |
| Rerank incoming links as the route changes | −1.24% | −1.96% | +0.1327 |

[v38b](../../versions/v38b.cpp) keeps the earlier copy routine with an explicit bound on the retained count. It checks the shorter block first because it travels farther. During a repair the old charge is subtracted up front. All remaining charges are nonnegative. As soon as the partial charge rules out the move, finishing the sum cannot rescue it. The separate `fx38` experiment also changes proposal frequency and incoming-link selection. Both builds were frozen before the next run.

## Independent comparisons

All 625 orders on the two panels below passed the local scorer and time limit. Each entry is a sum scaled to 25 cases. Native Apple Clang 21 builds used C++20, optimization level 3 and native CPU instructions. The [full comparisons](../v38_followup/paired.log) include paired profile intervals from 10,000 bootstrap draws. The fresh set used four draws per profile and the archived regression used one. Some timing blocks were repeated after competing CPU work interrupted them.

| Build | [Fresh 100 at 2.0 s](../v38_reconnect/repair_hold.csv) | Change vs earlier | [Default 25](../v38_reconnect/repair_default.csv) | Change vs earlier |
|---|---:|---:|---:|---:|
| v36d | 905.0555 | +0.0039 | 913.5159 | −0.0718 |
| Earlier v38 | 905.0517 | — | 913.5877 | — |
| Revised v38 | 905.1681 | +0.1164 | 913.4896 | −0.0981 |
| v38b | 905.0835 | +0.0318 | 913.4652 | −0.1225 |
| fx38 | 905.1274 | +0.0757 | 913.4813 | −0.1064 |

For v38b versus earlier v38, the fresh interval was −0.2371 to +0.2641 and the default-time interval was −0.3743 to +0.1121. Neither follow-up earned a recommendation over the earlier file. The slowest v38b run took 4.759 s.

### How much does a shorter deadline explain?

The reported G++20 mean runtime fell by about 10%. I tested a similar reduction in the local time allowance on 50 existing diagnostic cases with the exact earlier executable. The two 2.0 s repeats scored 902.3686 and 902.3373 per 25. The 1.8 s run scored 902.5593. It gained 0.2064 over their mean, with a 95% profile interval of +0.0313 to +0.3998. [Paired analysis](../v38_followup/clock.log) · [All observations](../v38_reconnect/repair_clock.csv)

The shorter run changes when the solver cools and switches phases. This single panel does not show that reducing the budget would help on the judge. It also does not reproduce the observed loss. Leave the time guard unchanged.

**Decision.** Keep the earlier GNU G++23 submission as the best observed answer and retain v36d as control. Even selecting the highest raw score per test across the 60 recorded judge runs would total only 913.8015. Reaching 915 requires better routes than those recorded on some tests.

## Checks on v38b

- [Fixed-clock C++23 comparison](../v38_followup/fixed.log) produced identical orders and scores on 27 inputs for the compact and readable v38b, the earlier v38, and the revised v38. The compact solver's expanded tokens match the readable solver.
- [Sanitizers and oracle tests](../v38_followup/sanitizer.log) passed 433,782 checks of the partial rejection condition, including 230,967 with a nonzero penalty on the starting route. The same run covered 80,169 moves, 7,915 chains, 175 trellis comparisons and 252 beam comparisons.
- [GNU C++23](../v38_followup/gnu23.log) passed both public examples using Linux GCC 13.2. The Windows timer passed a native syntax check. The judge's GCC 14 Windows environment was not reproduced.
- [Compiler warnings](../v38_followup/gcc_warnings.log) include compressed indentation and a possible out-of-bounds backward copy in the earlier repair. In the left branch, the retained count satisfies `0 < f <= b-a` and `b < c`. The destination starts at `c-f > a` and ends at `c <= N`. The separate [partition test](../../experiments/v38_followup/lift_test.cpp) compares the complete order with independent construction and recomputes cost, gain, risk and window state.
- Across the [three sanitizer runs](../v38_followup/lift.log), each build matched an independent stable partition on 30,000 attempts, including 3,950 applied left and 3,295 applied right moves. This test disabled optional group extension to isolate the direction and copy operations.
- [Small cases and memory](../v38_followup/smoke.log) matched 120 independently enumerated optima for v36d and the compact and readable v38b. Both v38b builds returned identical orders. Peak resident memory for v38b was 40,878,080 bytes (39.0 MiB) on a 497-agent case at 4.67 s.
- The earlier file uses 64,270 bytes with CRLF and v38b uses 64,422, both below the 65,536-byte limit.

[Readable earlier v38](../../sources/solver_v50.cpp) · [Readable v38b](../../sources/unreleased/solver_v38b.cpp) · [Commands and seeds](../../experiments/v38_followup/README.md)
