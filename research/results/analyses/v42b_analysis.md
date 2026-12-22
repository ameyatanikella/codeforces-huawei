# v42b against both v38 files

[Compact C++23 file](../../versions/v42b.cpp) · [Readable source](../../sources/unreleased/solver_v42b.cpp) · [Changes from original v38](../../experiments/v42/tail.diff) · [Algorithm and route replays](../v42/tail.md) · [Reproduction](../../experiments/v42/README.md)

**[Original v38 on G++23](https://codeforces.com/contest/2291/submission/402522968) remains the best recorded run at 912.874**, 2.126 points short of 915. Both v42b submissions scored below original v38 on the same compiler.

## Official results

| Submission | Compiler | Original v38 | v42b | Displayed change | Raw v42b sum | Wins / losses / ties | Peak ms |
|---|---|---:|---:|---:|---:|---:|---:|
| [402536336](https://codeforces.com/contest/2291/submission/402536336) | G++23 | 912.874 | 912.632 | −0.242 | 912.6315279569 | 8 / 13 / 4 | 4,781 |
| [402536343](https://codeforces.com/contest/2291/submission/402536343) | G++20 | 912.652 | 912.643 | −0.009 | 912.6444765735 | 12 / 9 / 4 | 4,765 |

All 50 tests passed. Both runs peaked at 44 MB. Rounding each test score to three decimals before summing reproduces the displayed totals. Both source listings matched the saved compact file in length and unsigned 32-bit checksum after normalizing to LF and removing the final newline.

Using unrounded scores, v42b averaged **−0.1240** against original v38 across compilers. It won 9 tests, lost 12 and tied 4 after averaging within each test. The paired 95% interval was −0.4327 to +0.1571 from 20,000 resamples of the 25 tests. Against revised v38 the mean difference was +0.1052, with an interval of −0.2471 to +0.4606. Separate judge runs cannot isolate the effect of the extra pass because timing also changes the earlier search.

[Scorecards](../../experiments/v43/reported.txt) · [Verification and import](../../experiments/v43/official.py) · [Per-test results](../v42/tail_official_by_case.csv) · [Paired comparisons](../v42/tail_official.log) · [Ledger](../official_results.csv)

## Results

The compact v42b adds one narrow beam search in the time left over after original v38 completes its final improvements. It keeps the current answer unless it finds a better legal one. It omits the experimental changes in [v42](v42_analysis.md).

| Inputs | Original v38 mean | Revised v38 | v36d | v42b | Change vs original | 95% interval | Wins / losses / ties |
|---|---:|---:|---:|---:|---:|---:|---:|
| [100 fresh, 2 s](../v42/tailfresh.log) | 904.2519 | 904.3909 | 904.3339 | 904.3986 | +0.1467 | −0.0094 to +0.3307 | 51 / 31 / 18 |
| [25 archived, default](../v42/tailshadow.log) | 913.5106 | 913.3776 | 913.6147 | 913.3739 | −0.1367 | −0.3283 to +0.0518 | 6 / 12 / 7 |

**Keep the original v38 as the reference.** Both paired intervals include zero. Against [revised v38](../../versions/v38.cpp), v42b was +0.0077 on fresh cases and −0.0037 on archived cases. Against [v36d](../../../versions/compact/v36d.cpp) it was +0.0647 and −0.2408. Neither comparison supports replacing the best recorded submission. The fresh sets for v42 and v42b used different seeds, so compare each candidate with its own controls.

All 750 timed orders passed the local scorer. These totals are scaled to 25 cases. Original v38 is the per-case mean of two runs using the default seed. The fresh panel used seed 426934213 and four inputs from each of 25 families. The confidence intervals resample the 25 family means or 25 archived cases in pairs 20,000 times. Apple Clang 21 C++23 builds ran in randomized order with eight workers on 18 physical cores. The maximum time measured for v42b was 2.0198 s in the reduced screen and 4.8349 s at default settings. [Fresh measurements](../v42/tailfresh.csv) · [Archived measurements](../v42/tailshadow.csv)

## Contribution of the extra pass

The [diagnostic build](../../experiments/v42/trace.py) records a second order during each run, immediately before starting the new pass. Both orders were scored independently. This isolates the improvement to the same incumbent. It avoids attributing the variation in the earlier time-controlled search to the final pass.

| Inputs | Pass started | Improved | Lost | Same score | Change per 25 |
|---|---:|---:|---:|---:|---:|
| [Fresh](../v42/tailfresh_trace.csv) | 96 | 1 | 0 | 99 | +0.00331 |
| [Archived](../v42/tailshadow_trace.csv) | 24 | 0 | 0 | 25 | 0 |

The only improvement was 0.013229 points on a single fresh input. The pass preserved the other 124 scores. It has a measurable effect on some routes, but this evidence does not support attributing the full 0.1467-point lead to it. The official gap is much larger.

## Validation

The compact file is 64,234 bytes plus 107 newlines, or 64,341 bytes with CRLF. [Hashes](../v42/tail_hashes.log) identify both versions. [Clock replay](../v42/tail_fixed.log) and [sanitizer checks](../v42/tail_sanitizer.log) passed. Details of the algorithm, 1,200 earlier saved-order trials and oracle checks are in [the method note](../v42/tail.md).

Both public examples passed under [offline Linux GCC 13.2 in C++23 mode](../v42/tail_gnu23.log). The Windows timer passed syntax checking. On a 497-agent input macOS [time -l](../v42/tail_smoke.log) reported 4.79 s and 40,435,712 bytes of peak RSS (38.6 MiB). All four builds reached all [120 exact optima](../v42/small_tail.csv), both v42b forms emitted identical orders, and all eight negative scorer controls were rejected. The Windows judge may have different timing and memory use.

The [GNU diagnostics](../v42/tail_warnings.log) include two indentation warnings from compression and the original v38 array-bounds warning in the backward copy inside `lift`. In that branch the scan retains at most `b-a` elements. Its source ends at `a+f ≤ b < c` and the destination begins at `c-f ≥ a`. Both ranges stay inside the 505-element buffer for at most 500 agents. The new pass leaves that code unchanged.

A separate [sanitized test of the backward and forward repairs](../v42/tail_lift.log) matched an independent stable partition on 30,000 trials.
