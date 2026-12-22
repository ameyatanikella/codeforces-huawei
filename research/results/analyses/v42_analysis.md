# v42 against original v38

**Keep [original v38 on G++23](https://codeforces.com/contest/2291/submission/402522968) at 912.874.** Reaching 915 requires 2.126 more displayed points. The best individual test results across all 66 recorded runs through v41 sum to [913.8199](../v42/history.log). This hindsight calculation shows how far selection among the old routes could go. It places no limit on new routes. No new submission was made.

[Compact v42](../../versions/v42.cpp) · [Readable v42](../../sources/unreleased/solver_v42.cpp) · [Diff from original v38](../../experiments/v42/relative_to_original.diff) · [Search and correctness checks](../v42/method.md) · [Reproduction commands](../../experiments/v42/README.md)

## Paired results for the compact source

| Inputs | Original v38 mean | Revised v38 | v36d | v42 | Change vs original | 95% interval | Wins / losses / ties |
|---|---:|---:|---:|---:|---:|---:|---:|
| [100 fresh, 2 s](../v42/confirm.log) | **899.9137** | 899.8737 | 899.8486 | 899.7033 | −0.2103 | −0.5366 to +0.0022 | 33 / 49 / 18 |
| [25 archived, default](../v42/shadow.log) | 913.4430 | 913.5388 | 913.5481 | **913.6388** | +0.1958 | −0.0927 to +0.5645 | 10 / 6 / 9 |
| [60 stress, 2 s](../v42/slope.log) | **953.8700** | — | 953.6973 | 953.7345 | −0.1355 | −0.5955 to +0.2933 | 28 / 32 / 0 |

All 865 orders passed the local scorer. Scores are scaled to 25 inputs within each set. The stress set uses unplanted instances with a different difficulty distribution. None of the totals estimates a Codeforces score. Original v38 is the per-input mean of two runs of the same executable with its default seed. The paired bootstrap resampled 25 profiles for the fresh set, 25 cases for the archived set and ten families for the stress set, 20,000 times each. The two time budgets use different cases. These comparisons cannot isolate the effect of time.

The main test was the 100-case panel generated with seed 428172269, four draws per profile. v42 trailed both original runs and fell 0.1704 behind [revised v38](../../versions/v38.cpp) and 0.1453 behind [v36d](../../../versions/compact/v36d.cpp). One [profile](../v42/confirm_by_profile.csv) accounted for 0.1415 points of the deficit. The remaining 24 together still lost 0.0689. The earlier 50-case selection result of +0.1791 against one original run did not carry over.

| Contribution vs original v38 | Link quality | Token cost | Risk |
|---|---:|---:|---:|
| [Fresh](../v42/confirm.csv) | −0.5080 | +0.0854 | +0.2123 |
| [Archived](../v42/shadow.csv) | −0.5495 | +0.1026 | +0.6428 |
| [Stress](../v42/slope.csv) | −0.2597 | +0.2130 | −0.0887 |

v42 periodically combines prefixes of recent routes while allowing small position violations in the working route. It retains only legal answers. It also cools earlier, changes backward proposals and checks the block moving farther first. On every panel link quality fell. The risk and cost savings covered that loss only on the reused archived set. [report.py](../../experiments/v42/report.py) converts the three changes in log score to points using the logarithmic mean of the paired scores.

## Verification

* The compact file has 64,276 bytes and 121 line breaks, or 64,397 bytes with CRLF. The [hashes](../v42/hashes.log) cover the candidate and controls.
* The maximum default-time v42 wall time in the archived panel was 4.7321 s. On a 497-agent input, [macOS time -l](../v42/smoke.log) reported 4.70 s and 40,747,008 bytes of peak RSS (38.9 MiB). Both public examples passed. The 5 s and 256 MB judge limits still require verification on the judge.
* All four builds matched the independent optima on [120 small inputs](../v42/small.csv), and the two v42 forms returned identical orders. The scorer rejected all eight malformed or infeasible controls. [Clock replay](../v42/fixed.log) also matched on 27 cases.
* Native Apple Clang 21 C++23 measured the timed panels with eight workers on 18 physical cores. The separate [offline GNU C++23 test](../v42/gnu23.log) passed both examples under Linux GCC 13.2 with two indentation warnings in the compressed source. The Windows timer passed a syntax check.
