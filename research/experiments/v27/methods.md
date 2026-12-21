## Official results and the compiler choice

The 25 v26b rows came from the user's GNU G++20 submission. I summed the displayed decimals and kept the runs separate. All 25 v26b cases passed. Average reported time was 4,713.96 ms, maximum time 4,765 ms and maximum memory 17 MB.

| Official run | Points | v26b advantage | v26b wins / losses / ties |
|---|---:|---:|---:|
| v20 | 909.6489713626 | 1.8886249428 | 21 / 3 / 1 |
| v25 GNU G++23 | 911.1534065965 | 0.3841897089 | 15 / 9 / 1 |
| v25 GNU G++20 | 911.2607294460 | 0.2768668594 | 11 / 12 / 2 |
| v26b GNU G++20 | 911.5375963054 | — | — |

Combining all versions retrospectively by taking the best recorded score on each case gives 912.2918352743. This describes the archive. It says nothing about the best scores possible on those inputs. The gap from v26b to 914 is 2.4624036946, about 0.0985 per test.

I would keep GNU G++20 for the next judge comparison. With v25 the two standards differed by 0.1073 across 25 judge tests. The paired standard error scaled to a total was 0.2452. These are single runs, so neither the compiler effect nor run-to-run variability can be isolated. The solver stops on time, meaning a faster build spends most of the saved time visiting more permutations.

[Codeforces' published command lines](https://codeforces.com/blog/entry/121114) list both 32-bit and 64-bit G++17 environments. A 32-bit target is a questionable bet for a solver with 64-bit products, prefix sums and random-number generation. The contest menu determines what is actually available. The public table does not certify this contest's installed compilers or CPU.

I changed only the C++ language standard in a local v26b throughput experiment. All builds used Apple Clang 21 on ARM64 with optimization level 3 and native CPU tuning. Each build logged main-loop iterations at the end of the run. There were 16 larger development instances, two seeds, 1.25 seconds per process and randomized order within each pair of instance and seed. All 160 outputs, including controls, were valid.

| Standard | Mean iterations | Mean paired change vs C++20 | Median paired change |
|---|---:|---:|---:|
| C++17 | 13,704,440 | −0.115% | −0.544% |
| C++20 | 13,718,288 | — | — |
| C++23 | 13,839,536 | +0.732% | +0.078% |

These changes are smaller than their paired standard errors of 0.756% and 1.008%. Local Clang cannot establish Codeforces GCC throughput or points. The G++20 control also avoids changing the algorithm and compiler at once. Because the last positive submission counts, a compiler-only trial can replace a stronger result.

## What the local tests can tell us

The supplied scorer checks a proposed answer on a known input. A different program generates synthetic inputs from estimated profiles. Comparing these two roles prevents false confidence from a coincidental match. On the previous 50 modeled cases v26b's estimated change over v25 was +0.27562 per 25. The judge recorded +0.27687 in G++20. Despite this close total, the correlation of the 25 modeled changes with the actual changes was −0.398. Mean absolute error of 0.05238 per case exceeded the 0.04651 from simply predicting zero change. The G++23 comparison had correlation −0.074. No prediction correction was fitted to those 25 results.

The confirmation uses four new seeds at each of 25 modeled profiles. The case sizes and families in the generator are estimates. The independent tests cover unplanted directed graphs and controlled variation of cost, collaboration, risk, ties and role structure. They help detect regressions under different assumptions. All comparisons use the same instance for each solver. Confidence intervals resample whole profiles together, preserving dependence between synthetic siblings. The default-time set has been used in earlier rounds and serves as a regression check.
