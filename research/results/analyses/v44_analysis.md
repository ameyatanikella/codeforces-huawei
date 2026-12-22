# v44 · Joint selection of two block lengths

[Submission source](../../versions/v44.cpp) · [Readable source](../../sources/unreleased/solver_v44.cpp) · [Diff from original v38](../../experiments/v44/relative_to_original.diff) · [Experiment notes](../../experiments/v44/README.md)

The solver starts from the [original v38](../../../versions/compact/v38_original.cpp). Once 15% of the main search has elapsed, every 128th proposal during the soft window phase considers multiple left and right block lengths at one boundary. It combines promising incoming and outgoing links, short blocks, observed groups and a random length. It ranks feasible rotations using all three changed links, the exact change to token cost, and an allowance for a weak link that a later rotation might repair. The existing v38 acceptance test applies to the entire move. The search still recomputes all window charges.

## Official result

[Submission 402612166](https://codeforces.com/contest/2291/submission/402612166) scored **912.196** on GNU G++23 on 2026-12-17. The [25 judge rows](../v44/v44_g23.txt) add to 912.1950719439 before per-test rounding. Every test passed. The judge reported a mean of 4,188.32 ms, a maximum of 4,687 ms and up to 44 MB. The source retrieved from the submission has the same SHA-256 as the saved source after removing trailing whitespace.

| Reference | Displayed | v44 change | v44 wins / losses / ties |
|---|---:|---:|---:|
| Original v38 G++23 | 912.874 | −0.678 | 7 / 15 / 3 |
| v36d G++20 | 912.726 | −0.530 | 10 / 12 / 3 |
| v36d G++23 | 912.070 | +0.126 | 10 / 13 / 2 |
| v43 G++23 | 911.991 | +0.205 | 12 / 12 / 1 |

The two largest drops against original v38 were on tests 10 (−0.2793) and 15 (−0.1157). Neither score is used to branch in the solver. A single official comparison is noisy. There is no evidence here to promote v44 over original v38. The remaining gap to 915 for v44 is 2.804.

## Local tests

Scores are normalized to 25 cases. The v38 column averages two runs. The paired 95% intervals use resampling by modeled profile. Each row uses the same inputs for all solvers. Absolute totals on the generated cases depend on the generator and do not predict the judge total.

| Test | Cases | Original v38 | v36d | v44 | Δ v38 and 95% interval | Δ v36d |
|---|---:|---:|---:|---:|---:|---:|
| [Fresh draws, 2 s](../v44/fresh1.csv) | 100 | 905.8322 | 905.8272 | 905.7454 | −0.0868 [−0.3149, +0.0810] | −0.0818 |
| [Archived cases, default time](../v44/idle_shadow.csv) | 25 | 913.4735 | 913.5791 | 913.4979 | +0.0244 [−0.2037, +0.2447] | −0.0812 |
| [Archived cases with competing jobs](../v44/shared_shadow.csv) | 25 | 913.5864 | 913.6226 | 913.3523 | −0.2341 [−0.7338, +0.1314] | −0.2702 |
| [Archived cases, 7,340,032 proposals and 32 beam sweeps](../v44/stepShadow.csv) | 25 | 913.0323 | 913.0647 | 913.3214 | +0.2890 [+0.0866, +0.5363] | +0.2566 |

The gain at a fixed number of proposals did not survive a time limit. On the fresh inputs the contributions against original v38 were −0.272 from link quality, +0.028 from token cost and +0.157 from risk. At default time on the archived inputs the corresponding contributions were +0.131, −0.161 and +0.055. The shared-machine run is supplemental. The fixed-work run uses a second seed as its v38 repeat. All four rows passed the independent scorer for both controls and v44.

## Checks

The compact source has 64,816 bytes and 106 lines. A CRLF conversion gives 64,922 bytes. The compact and readable builds produced the same 25 routes in the [fixed-work parity check](../v44/parityCheck.log). The [GCC 14.2 Linux smoke test](../v44/gnuTest.log) uses C++23. The judge runs MSYS2.

The [full-budget memory check](../v44/v44.memory) on 497 agents reported 38,977,536 bytes peak resident memory and 4.68 s wall time. Six additional [AddressSanitizer and UndefinedBehaviorSanitizer runs](../v44/v44.sanitizer) passed the independent scorer at a reduced search budget.
