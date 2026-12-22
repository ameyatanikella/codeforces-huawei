# v43 from original v38

[Compact v43](../../versions/v43.cpp) · [Readable v43](../../sources/unreleased/solver_v43.cpp) · [Diff from original v38](../../experiments/v43/relative_to_original.diff) · [Method and other approaches](../v43/method.md) · [Reproduction](../../experiments/v43/README.md)

**Keep original v38 as the reference.** The three comparisons below all have 95% intervals that cross zero. The 0.0363-point lead on the archived set becomes a 0.0528-point deficit when its largest win is removed, with the other weights unchanged. The results provide no evidence of a 2.126-point gain. I did not submit v43.

## Results on the frozen candidate

| Inputs | Original v38 mean | v36d | v43 | Change vs original | Paired 95% interval | Wins / losses / ties |
|---|---:|---:|---:|---:|---:|---:|
| [100 fresh, 2 s](../v43/fresh.log) | 907.5376 | 907.6037 | 907.5244 | −0.0133 | −0.2010 to +0.1862 | 45 / 36 / 19 |
| [25 archived, default](../v43/shadow.log) | 913.5804 | 913.2594 | 913.6167 | +0.0363 | −0.1956 to +0.2980 | 9 / 9 / 7 |
| [60 unplanted, 2 s](../v43/slope.log) | 953.5799 | 953.7649 | 953.7533 | +0.1734 | −0.1690 to +0.5821 | 27 / 31 / 2 |

All 740 timed orders were valid. The slowest v43 run in the archived set took 4.7731 s. The primary comparison used seed 431093839 and 100 fresh inputs, four for each of 25 profiles. The archived comparison reuses 25 cases and the unplanted set has 60 cases from ten families with a different score distribution. Both runs of original v38 used its default seed. The reference is their per-case average. Intervals use 20,000 paired bootstrap resamples over profiles, archived cases or unplanted families. The runner used Apple Clang 21 in C++23 mode and eight workers on 18 physical cores. Results are scaled to 25 cases. They cannot predict a Codeforces total.

| Point contribution vs original v38 | Link quality | Token cost | Risk |
|---|---:|---:|---:|
| [100 fresh, 2 s](../v43/fresh.csv) | −0.0866 | −0.1475 | +0.2208 |
| [25 archived, default](../v43/shadow.csv) | −0.1567 | +0.1978 | −0.0048 |
| [60 unplanted, 2 s](../v43/slope.csv) | −0.6135 | +0.4252 | +0.3617 |

On the fresh comparison v43 won more often than it lost, but its wins averaged 0.02623 and its losses averaged 0.03426 points each. The first v38 run beat v43 by 0.0812 points per 25 while the second trailed v43 by 0.0547. Choosing the best order from all four complete runs on each input in hindsight would gain [0.5296 points per 25](../v43/diagnostic.log) over the v38 mean. That would cost multiple search budgets. The per-component changes use the logarithmic mean of the two scores to express contributions to the log score in points, averaged over the two reference runs.

## Official v43 results

Both submissions passed all 25 tests. The displayed source listings match the local v43 file by length and rolling checksum. [G++23](https://codeforces.com/contest/2291/submission/402539263) scored **911.991**, down 0.883 from original v38. [G++20](https://codeforces.com/contest/2291/submission/402539246) scored **912.105**, down 0.547. The judge reported peak times of 4,734 ms and 4,687 ms respectively, with 46 MB peak memory for both. The 50 individual scores are recorded in the ledger and [scorecard](../../experiments/v43/v43_reported.txt).

## Judge results before v43

The Codeforces source listings matched v42b. It scored [912.632 on G++23](https://codeforces.com/contest/2291/submission/402536336) and [912.643 on G++20](https://codeforces.com/contest/2291/submission/402536343). On the same compilers, the displayed losses to original v38 were 0.242 and 0.009. All 50 tests passed. The [v42b analysis](v42b_analysis.md) records per-case comparisons, source checks and unrounded scores.

[Original v38 on G++23](https://codeforces.com/contest/2291/submission/402522968) scored 912.874. The target of 915 requires 2.126 more displayed points. Even taking the best recorded result for each official test across all 68 run labels through v42b yields [913.8206](../v42/tail_official.log). That calculation measures the historical orders only. It gives no upper bound on v43 or any other new solver.

## Search design

Original v38 sets up the candidate graph early. v43 periodically rebuilds that graph during the main search. First it estimates where each pair of agents could meet at low cost. Then it uses a soft assignment to lower the rank of links whose endpoints have many other good uses. Both steps influence which moves get tried. The objective, acceptance rule, timing targets and final beam come from original v38. The changed code is in [LivePrice](../../sources/unreleased/solver_v43.cpp#L830) and [the annealing loop](../../sources/unreleased/solver_v43.cpp#L2071).

The first 25-case screen favored changing link prices over keeping a population of alternative routes. In a second comparison, open ejection chains made thousands of accepted changes but lost ground as a standalone addition. On the [50-case selection screen](../v43/assign.csv), the chosen assignment variant scored 903.8269 against 903.4609 for original v38 and 903.4344 for v36d. Its advantage over v38 was +0.3661 points per 25, with 25 wins, 14 losses and 11 ties. Risk contributed +0.328 points, token cost +0.022 and link quality +0.016. Removing the strongest single win left +0.2630 on the same scale. The largest contributing family accounted for +0.1404. These are exploratory results after comparing multiple variants.

On [25 other development cases](../v43/balance.csv) the same assignment settings gained +0.1461 over original v38. Across all 75 inputs used for this variant, the mean changes per 25 were +0.2927 over v38 and +0.3488 over v36d. The [screen summary](../v43/screens.log) includes the population, ejection, assignment and capacity trials. All 1,000 development orders were valid. Several methods reused the same cases. The development results are separate from the following test of the frozen file.

## Verification

* On a 497-agent input, [macOS time -l](../v43/smoke.log) measured 4.73 s and 36,126,720 bytes (34.5 MiB) of peak resident memory for the compact v43 binary. The judge limits are 5 s and 256 MB. [Final audit](../v43/audit.log) covers all 1,740 timed orders, source hashes and separation of development and fresh inputs.

* [Frozen source](../v43/hashes.log) measures 64,277 bytes and 129 newlines, or 64,406 bytes with CRLF. The primary, release and versioned files match. The [fixed-clock test](../v43/fixed.log) checked expanded tokens and matching orders and scores on 27 inputs.
* All four builds reached the optimum on all [120 small cases](../v43/small.csv), with identical compact and readable v43 orders. The independent scorer [rejected all eight negative controls](../v43/small.log).
* [Address and undefined behavior sanitizers](../v43/sanitizer.log) checked 80,169 move deltas, 7,915 repairs, 175 route merges and 252 small beam comparisons. Independent oracles covered [108,120 prices for possible links](../v43/price.log) and [24,480 endpoint price updates](../v43/assignment.log).
* [Linux GCC 13.2 in C++23 mode](../v43/gnu23.log) passed both public examples. The Windows timer branch passed syntax checking. [GCC warnings](../v43/warnings.log) cover indentation after compression and the original backward copy in lift. On this branch the retained length f is at most b − a, so the source ends at a + f ≤ b < c and the destination begins at c − f ≥ a. The [independent repair test](../v43/lift.log) passed 30,000 sanitized trials. The judge uses a different platform.
