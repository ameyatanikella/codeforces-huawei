# v38 evaluation · 16 December 2026

**Judge update.** The [earlier v38](../../../versions/compact/v38_original.cpp) scored 912.874 on Codeforces under GNU G++23. The [revised v38](../../versions/v38.cpp) scored 912.639. See the [four submissions and follow-up](v38_followup.md). The local comparisons below predate those runs and use v36d as control.

## What changed

The [original draft](../../experiments/v38/solver_v38_inj.cpp) tried to merge routes earlier. Its two merge schedules gained only 0.0104 and 0.0166 points per 25 cases on the archived 300-case confirmation. Both intervals include zero after grouping by problem profile. The [review](../v38_reconnect/review.md) covers the old comparison script, reheating, alternative repairs, and the new screens.

- **Clear stale penalties.** The draft refreshed distances after restarting from a legal route but could retain the preceding route's window penalty. The [readable v38](../../sources/unreleased/solver_v38.cpp) resets the total on restart. The first new violation rebuilds all prefix sums.
- **Start deeper repairs earlier.** Simple repairs can begin at 1.8% of the main walk. The deeper search starts by 34%, down from 49%. Stagnation can bring that forward.
- **Limit the work at each merge.** For at least 50 agents, the main walk runs to 82% of the time budget. Starting at 62.5% of that walk, up to five merges use the latest 960 saved orders and the best legal route. Retain every legal improvement, but restart the walk only when it also improves the objective at current token prices and window penalties. The last merge still uses the full history.
- **Preserve time for output.** The default CPU target stays at 4.75 seconds. The wall guard moves from 4.92 to 4.82 seconds. A reverse traversal now places retained jobs directly in their final slots, avoiding a redundant reverse and backward copy.

## Candidate selection

On the [100-case selection set](../v38_reconnect/confirm.csv), earlier repairs with later merges gained 0.1508 points per 25 over v36d. On the [25-case default-time regression](../v38_reconnect/shadow.csv), the same variant gained 0.0256. Both intervals included zero. A variant starting the merges sooner gained 0.1772 on the first set and lost 0.1377 on the regression. I picked the later schedule before running the fresh comparison below. These figures precede the equivalent change in how the repair writes the order.

## Results for the exact candidate file

Scores and changes are in points per 25 cases. The [fresh run](../v38_reconnect/frozen.csv) used seed 3899179 with four draws per profile and a 2.0 s budget. The [default-time run](../v38_reconnect/default_final.csv) reused the archived regression inputs. Each comparison used six workers, randomized solver order, the native Apple Clang 21 C++20 builds, and the local scorer. All 375 runs passed. The slowest v38 run took 4.722 seconds.

| Test | v36d | Draft | v38 | Change vs v36d | 95% interval vs v36d | Wins / losses / ties vs v36d |
|---|---:|---:|---:|---:|---:|---:|
| Fresh 100 | 906.5251 | 906.5020 | **906.5743** | +0.0492 | −0.1023 to +0.2187 | 38 / 37 / 25 |
| Default 25 | 913.5618 | 913.5601 | **913.6125** | +0.0507 | −0.2418 to +0.3285 | 8 / 8 / 9 |

Against the draft, the gains were +0.0723 (−0.0640 to +0.2246) and +0.0523 (−0.2267 to +0.3725). The [paired intervals](../v38_reconnect/comparisons.log) resample the 25 profile means 10,000 times. All four intervals include zero. Neither local score predicts an official total.

The fresh comparison gained 0.189 points from token cost and 0.310 from risk while losing 0.449 from quality, rounded independently. Even choosing the highest score from all three builds for each fresh case would gain only 0.4636 over v36d. The [best recorded answer per official case](../v38_reconnect/headroom.log) across 56 runs totals 913.6992, leaving 1.3008 points even with perfect selection. Achieving 915 requires finding better routes.

## Validation

| Check | Result |
|---|---|
| Source | 64,153 bytes and 107 newlines. CRLF size 64,260 bytes, 1,276 bytes spare. |
| [GNU G++20](../v38_reconnect/gnu_final.log) | GCC 13.2.0, Linux x86-64, static `-O2 -Wall`. Clean candidate build. Both public examples valid. |
| [Memory and time](../v38_reconnect/smoke.log) | macOS `/usr/bin/time -l`, 497 agents, default settings. Peak RSS 40,615,936 bytes (38.7 MiB) in 4.67 s for v38, 40,943,616 bytes (39.0 MiB) in 4.67 s for v36d. |
| [Exact small tests](../v38_reconnect/small.csv) | Each of v36d, compact v38 and readable v38 attained all 120 independent optima. Both v38 builds emitted identical orders. All eight invalid controls were rejected. |
| [Address and undefined behavior sanitizers](../v38_reconnect/sanitizer_final.log) | Passed 175 route-merge comparisons, 252 beam comparisons, 80,169 move checks and 7,915 chain checks. |
| [Repeatable clock](../v38_reconnect/equivalence_final.log) | Same expanded solver tokens for compact and readable builds. Both produced identical orders to the prior reverse-copy repair on two examples and 25 development cases. The final whitespace edits preserved the tokens. |

[Reproduction instructions](../../experiments/v38_reconnect/README.md) · [Variant builder](../../experiments/v38_reconnect/build.py) · [Paired analysis](../../experiments/v38_reconnect/compare.py)

SHA-256 of `versions/compact/v38.cpp` is `fd252db07d66418e2e08da3650d24077f71d675285c6bb79fb1c91f0ed9ecc5a`.
