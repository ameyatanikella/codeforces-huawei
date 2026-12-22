# Routing v24 • December 14, 2026

The latest 25 judge lines sum to **909.9866355449**. I recorded them as v23, the most recent verified solver. This is 0.3376641823 above v20 and 0.6631740078 above v22. All 25 passed, with a maximum reported time of 4,703 ms and maximum memory of 20 MB. The gap to 914 is **4.0133644551** points. The sum of the best recorded result for each test across the official history is just 910.8892771801, even with hindsight. Combining those observed outputs alone would still leave a 3.11-point gap.

**v24 is an unsubmitted candidate.** Its strongest local evidence is a consistent improvement across several types of instances. The local generator has missed both signs and sizes of official changes. Neither a 914 result nor a reliable judge forecast follows from the local totals. The last positive submission controls system testing. Keep v23 available for comparison.

## Default time

| Build | Valid within 5 s | Mean wall s | Max wall s | Max CPU s | Peak MiB | Local points |
|---|---:|---:|---:|---:|---:|---:|
| v20 | 25/25 | 4.824 | 4.925 | 4.751 | 17.05 | 911.0584894767 |
| v23 | 25/25 | 4.779 | 4.890 | 4.715 | 28.22 | 912.0380216113 |
| v24 | 25/25 | 4.783 | 4.915 | 4.717 | 26.92 | 912.6571516280 |

On the same 25 previously used synthetic inputs, v24 beat v23 15 times, lost 4 times and tied 6 times, for **+0.6191300167**. Against v20 it went 16–3–6 for +1.5986621513. Against v23, increased collaboration contributed +1.2601 points and reduced risk +0.1782, with higher token costs taking back 0.8193. Those changes are the terms of the log score ratio scaled by the logarithmic mean of the two point values. The sum recovers the score change before rounding.

Six workers ran shuffled single-process comparisons on macOS with the seed and time overrides removed. The default target is 4.75 s with a wall guard near 4.92 s. Timing includes process launch and exit and excludes the scorer. All outputs were hashed, reloaded and rescored. All reported gains, risks, costs, budgets and scores matched. The slowest v24 run took 4.915485 s. Its 84.515 ms margin is small and timings can differ on the judge. A 500-agent cost test took 4.700 s and 24.141 MiB. A second run with the system time utility reported 4.72 s and a valid output. Its kernel clock query was blocked, so the memory figures come from the individual process resource reports.

## Generalization check

Before confirmation I chose the implementation on development cases. The last 60-case screen favored trying at most 48 repairs, split over up to four incoming and four outgoing neighbors with short rotations in both directions. All three frozen solvers then ran at two seconds on 170 fresh cases, with eight workers and order randomized within each case. Each entry below is a paired change scaled to 25 cases. The profile estimates group all four seeds of a scenario when resampling. The intervals describe variation within the corresponding synthetic data and exclude generator mismatch and timing drift.

| Inputs | Cases | Δ vs v20 | Δ vs v23 | 95% bootstrap vs v23 | W / L / T vs v23 |
|---|---:|---:|---:|---:|---:|
| 25 modeled scenarios, four seeds each | 100 | +1.363 | +0.430 | +0.183 to +0.722 | 49 / 23 / 28 |
| No planted links | 40 | +2.627 | +1.694 | +1.132 to +2.287 | 34 / 6 / 0 |
| Controlled cost, gain, risk, ties and roles | 30 | +1.322 | +0.797 | +0.438 to +1.180 | 24 / 3 / 3 |
| Combined | 170 | +1.653 | +0.792 | | 107 / 32 / 31 |

All 510 outputs passed. v24 gained on average in all ten groups outside the profile generator. In the 100 modeled cases the decomposition versus v23 was +0.5315 from collaboration, +0.1307 from cost and −0.2320 from risk. The direction of the cost and risk changes differs from the default-time comparison. The two runs used different inputs. Avoid attributing the difference to time alone.

## How two rotations escape a local optimum

A rotation exchanges adjacent blocks X and Y. Internal directed links do not change. A rotation changes at most three boundary links, and its exact change in token cost is the sum of output lengths of Y times the sum of input prices of X minus the analogous product for X and Y in reverse. The original request and the output price terms cancel. Prefix sums give the four quantities in constant time.

v23 routinely declined a move when a new weak link outweighed a good one. During the main search on larger cases v24 provisionally performs some of those rotations. It identifies the weakest newly exposed link by marginal collaboration less risk. It then tries a second rotation that attaches a favored successor to the left end or a favored predecessor to the right end. The directional lists account for competing uses of a vertex. The second rotation breaks one of the links created by the first. This can change five original links in one decision. The search uses the same random acceptance threshold for the whole pair, with no second draw to accept a loss. A time-dependent gate limits attempts during the early search.

A cheap filter screens the second change using the tangent of log quality, followed by the full move check. The search uses the existing small-change log approximation. Scores of saved routes use the full logarithm. Both steps preserve precedence and the hard budget. Temporary window distances are penalized and capped at eight positions. Only orders with all windows satisfied can become the answer. If the pair fails, the inverse rotation restores the state and all active window-prefix penalties. I removed the older end-stage exchange pass and extended the time for annealing, recombination and interval search to fit the time and source limits.

This is a heuristic. There is no claim of optimality or of guaranteed feasibility on every possible adversarial budget. No test index, measured score, generator family or data from another run is used at inference.

## Isolating the change

On a separate 50-case screen at 1.85 seconds, disabling only the repair left the rest of the v24 implementation and phase schedule intact. With repairs enabled, v24 won 37 cases, lost six, tied seven and gained 0.659 per 25 against that control. The same run gained 0.796 against v23. This supports the contribution of the new operation. The magnitude varied strongly by family.

I also tried choosing links by their opportunity costs, finding a middle agent that scores well with both neighbors, and extending rotations to the ends of persistent chains. The last option gained 0.353 over v24 per 25 in this first screen, with a standard error of 0.300. On a 75-case follow-up with fresh seeds, that advantage reversed. The frozen v24 was ahead by 0.179 per 25 against the longer-chain variant and 0.696 against v23. I kept the verified pair search. The two additional screens used 1.85 and 1.90 seconds per process, respectively. They are excluded from the 170-case comparison.

## Scorer and transfer

An independent Python implementation checked the supplied C++ scorer against 80 small instances with exhaustive enumeration, arbitrary whitespace, tight budgets and directed matrices. All 240 solver outputs were valid and optimal on those small cases. All 60 smoke-test outputs passed, with sanitizers on the candidate. An instrumented test checked 92,406 accepted pairs and 92,339 rejections by rebuilding the permutation, positions, integer gain and risk, prefix costs, precedence and active window data. It also ran 1,200 small dynamic programming comparisons and 852 checks of nested rearrangements. Address and undefined behavior sanitizers reported no failure.

The historical v23 model anticipated +1.680 versus v20. The actual change was +0.338, with a per-case correlation of 0.226. Across seven successive historical comparisons from v15 through v23, 175 paired per-test changes gave a mean absolute prediction error of 0.08289 for raw simulation, 0.07503 for predicting zero change and 0.07461 for a rolling fit of the three score components. The small improvement over zero does not establish reliable calibration. v18 has no official run in the CSV and the project has no v19 source. The official inputs and submitted orders are unavailable. The next useful evidence would be the 25 official v24 score lines if tested, public example instances representative of the generator, or any permitted per-case scores from a 914-level run. These would distinguish a broad search deficit from losses concentrated in a few families.

## Build and audit

The contest file is `versions/compact/v24.cpp` (64,791 bytes, 133 line feeds, 64,924 bytes with CRLF). The readable implementation is `research/sources/solver_v23.cpp`. The compiler emitted identical assembly after normalizing file names and assembler comments. SHA-256 of the contest file is `76aff98a45d057f8d708eb10f63c420b2f3c1d68bb10778a241a2f8a4ec9230d`. Both copies of v20 stayed unchanged.

In a fresh extraction of the evidence archive, run `bash research/experiments/v24/replay.sh` to rebuild the candidate, compare it byte for byte, compile all three versions, test both samples, check the algorithms and score the archived orders. Adding `all` repeats the two timed comparisons. The replay defaults to two workers. Time-driven solver outputs vary. The archive includes the earlier research notes on all twelve papers and PARCO, the v23-to-v24 diff, the recorded official results and the local comparison data.

The second move draws on [ejection chains](https://doi.org/10.1016/0166-218X%2894%2900037-E) and [partial neighbor search](https://probability.ca/jeff/ftpdir/PNSopt.pdf). The weakest-link rule, two-direction lookup and shared acceptance test are specific to this solver.
