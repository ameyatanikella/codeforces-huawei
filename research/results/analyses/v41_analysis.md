# v41 joint route placement

[Compact source](../../versions/v41.cpp) · [Readable source](../../sources/unreleased/solver_v41.cpp) · [Changes from original v38](../../experiments/v41/relative_to_original.diff) · [Reproduction commands](../../experiments/v41/README.md)

**Keep [original v38 on G++23](https://codeforces.com/contest/2291/submission/402522968) as the best recorded run at 912.874.** v41 scored below original v38 on both compilers. The remaining official gap to 915 is 2.126 displayed points.

## Official results

| Submission | Compiler | Original v38 | v41 | Displayed change | Raw v41 sum | Wins / losses / ties | Max ms |
|---|---|---:|---:|---:|---:|---:|---:|
| [402533718](https://codeforces.com/contest/2291/submission/402533718) | G++23 | 912.874 | 912.602 | −0.272 | 912.6014811624 | 11 / 10 / 4 | 4,703 |
| [402533761](https://codeforces.com/contest/2291/submission/402533761) | G++20 | 912.652 | 912.470 | −0.182 | 912.4690402860 | 11 / 11 / 3 | 4,671 |

All 50 tests passed. Both runs peaked at 45 MB. Both submitted listings match the saved compact file by SHA-256 after normalizing to LF with one trailing newline. Summing the test scores rounded individually to three decimals reproduces both displayed totals.

The raw score change averaged **−0.2267** across compilers, with 9 wins, 14 losses and 2 ties after averaging within tests. The paired 95% interval was −0.4762 to −0.0104, using 20,000 resamples of the 25 tests with compilers paired. Each compiler’s separate interval included zero. The comparison describes these runs and cannot separate solver effects from timing variation or repeated selection on the same tests.

Test 23 cost 0.1641 points on G++23 and gained 0.0046 on G++20. Even excluding it, the other 24 lost 0.1062 and 0.1878 respectively. Test 3 lost on both compilers. The small gains in the local comparisons below did not carry over. The judge results provide no breakdown of link quality, token cost or risk.

[Scorecards](../../experiments/v41/reported.txt) · [Import and verification script](../../experiments/v41/official.py) · [Per-case differences](../v41/official_by_case.csv) · [Paired comparisons](../v41/official.log) · [Ledger](../official_results.csv)

## Results on the frozen compact file

| Local comparison | Original v38 mean | v36d | v40 | v41 | v41 minus v38 | Paired 95% interval |
|---|---:|---:|---:|---:|---:|---:|
| [100 fresh cases, 2 s](../v41/confirm.csv) | 905.1553 | 905.1451 | 905.0775 | **905.2366** | +0.0813 | −0.0752 to +0.2547 |
| [25 archived cases, default](../v41/shadow.csv) | 913.5185 | **913.6316** | 913.5507 | 913.5560 | +0.0375 | −0.0740 to +0.1584 |

Each total is normalized to 25 cases. The reference is the mean of two runs on the same inputs with the same seed. v41 won, lost and tied 42 / 38 / 20 times on fresh cases and 8 / 10 / 7 on archived cases against that mean. Neither difference establishes a reliable advantage. The intervals resample 25 profile means 10,000 times, keeping siblings and solver outputs together. The archived cases have been used before. [Paired comparisons](../v41/repeats.log) · [Individual arms](../v41/frozen.log)

| Contribution vs original v38 | Link quality | Token cost | Risk | Total |
|---|---:|---:|---:|---:|
| Fresh | +0.3520 | +0.0077 | −0.2784 | +0.0813 |
| Archived | +0.6285 | +0.2975 | −0.8885 | +0.0375 |

Higher risk canceled most of the gains in both comparisons. The [analysis script](../../experiments/v41/report.py) expresses the difference in log scores as three additive contributions and converts them to points with the logarithmic mean of each pair of scores. Results are averaged over both baseline runs. A negative risk contribution means the new route incurred more risk in aggregate. The component changes varied across the development panels.

## What changed

v40 and the earlier v39 runs both fell short of [original v38](v38_followup.md) on both compilers. Even picking the best score on each official test across the 66 recorded runs through v41 gives only 913.8199. A choice among those existing orders alone would still miss 915. The [v40 review](v40_analysis.md) records the compiler results, including the large G++20 loss on test 23. The new search uses no case identifiers.

v41 starts with original v38 and keeps its timing, acceptance thresholds, repair routine and final beam. The change is a new move during annealing for routes with at least 50 agents. It runs once per 32,768 iterations between 24% and 98.2% of the annealing phase when soft windows are active.

1. Find a stretch of up to 96 agents, usually near a weak link. For each starting point, score runs up to seven agents long by how well the gap closes and the estimated value of the two exposed ends. Take up to ten disjoint runs.
2. Number these runs in route order. Place odd runs in one queue and even runs in a second. The remaining agents form the third queue. The search can relocate all the runs together while preserving each queue’s internal order.
3. Track three prefix lengths and which queue supplied the last agent. These fix the next slot, the output tokens already emitted and the available links. Each extension checks precedence, the original eight-slot tolerance and the full weighted window charge. It includes the variable token bill exactly. Terms internal to a run are constant across placements.
4. Optimize a linear approximation to log quality with a small random perturbation to links. Rebuild the proposed route and check its full budget and actual log objective. Retain any better legal answer. Use the existing annealing rule for continuing from that route, then refresh all window charges.

The dynamic program is exact for the weighted proposal objective within those queues. It can miss the best legal route because quality is linearized, the budget is checked after reconstruction, and queue order restricts the search.

## Development

| Search | Cases | Change per 25 vs original v38 | Interpretation |
|---|---:|---:|---|
| [Three free fragments](../v41/sweep.csv) | 25 | +0.2379 | The same setting lost 0.0818 on the next 50 cases. |
| [Three fragments near a preferred link](../v41/focused.csv) | 50 | +0.0831 | Accepted moves changed 3.23 successors on average. |
| [Repeat on a separate panel](../v41/links.csv) | 50 | −0.1106 | Forcing a preference during proposal ranking gave little evidence of a benefit. |
| [Ten fragments in ordered queues](../v41/queues_screen.csv) | 50 | +0.1347 | 24 wins, 16 losses, 10 ties. The 95% interval was −0.2348 to +0.5687. |

Each of the four screens included v36d, original v38 and an instrumented build with the new move disabled. The selected queue setting averaged 179.7 completed searches and 77.6 accepted moves per active case. Those changed 5.41 successors on average while preserving 99.6% of the repair calls relative to the instrumented control. More movement by itself does not ensure a higher score. The 24-fragment variant averaged 9.84 changes and lost 0.0673 points per 25. [Work counts](../v41/usage.log) · [All development results](../v41/screens.log)

The queue build was frozen before the fresh comparison. The compact file contains only the selected method. The [experiment instructions](../../experiments/v41/README.md) give the build and replay commands.

## Verification

- All **2,025 timed outputs** passed the local scorer, including 1,400 in development and 625 in the frozen comparisons. Native builds used Apple Clang 21 in C++23 mode. The slowest archived v41 run took 4.7543 seconds.
- The [placement oracle](../v41/weave.log) checked 1,250 small subproblems with 85,061 complete interleavings. Among them, 50,959 passed the precedence and window-distance checks. The proposal matched the best weighted objective in each subproblem. In 49 cases a legal improvement from a legal start beat every single swap and contiguous block relocation. The test also exercised 1,800 calls on routes of 50 to 500 agents, including timeouts and tight budgets.
- The earlier [move, beam and route tests](../v41/sanitizer.log) passed with AddressSanitizer and UndefinedBehaviorSanitizer. The same sanitizers covered the placement oracle.
- In a [separate replay](../v41/confirm_replay.csv) I gave 512 extra searches to each of 288 eligible final answers from original v38, v36d and v41. The other 12 were below the 50-agent cutoff. With a near-zero temperature and a high window penalty, no answer improved. This is why v41 uses the move during annealing. The [additional work](../v41/replay.log) is excluded from the timed comparison.
- The [clock test](../v41/fixed.log) confirmed the same expanded search tokens and identical orders and scores on all 27 inputs. The compact file is 64,416 bytes with 162 newlines, or 64,578 bytes with CRLF. [Source hashes](../v41/hashes.log)
- Both v41 forms matched the independently enumerated optimum on [120 small cases](../v41/small.csv). The [497-agent run](../v41/smoke.log) took 4.68 seconds and used 40,009,728 bytes of peak resident memory, or 38.2 MiB.
- GCC 13.2 on Linux x86-64 passed both public inputs in [GNU C++20](../v41/gnu20.log) and [GNU C++23](../v41/gnu23.log). The Windows timer passed a separate syntax check. These checks do not reproduce the Windows judge. GCC reports indentation warnings from compression and an array-bounds warning for the existing backward copy in `lift` on both controls and v41. The [previous bounds analysis](v38_followup.md) covers the unchanged function. [C++20 diagnostics](../v41/gcc20_warnings.log) · [C++23 diagnostics](../v41/gcc_warnings.log)
