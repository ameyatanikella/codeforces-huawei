# Testing new starting orders after the 912.384 run

The official leader among the tested local files remains [v39b under GNU G++23](../../../versions/compact/v39b.cpp). The new files are experiments. No new candidate was run through Custom Invocation or submitted. The projected gain requested for a browser test did not hold on independent inputs.

The three panels cover [300 disjoint inputs](../../experiments/altitude/overlap.log) and 1,900 timed runs. Every saved output was rescored. The latest comparison is [here](../../experiments/altitude/last.log). The [stratified uncertainty estimates](../../experiments/altitude/interval.log) treat profiles as fixed and use variation among the four siblings per profile per panel. Their intervals describe local sampling variation only. They do not account for the difference between the local generators and the judge or for choosing a solver after many experiments.

**Altitude had the most consistent local gains.** Its changes per 25 cases over the two original v38 controls were +0.1446, +0.1512, and +0.0837. Across 300 cases the change was +0.1265 (paired SE 0.0566), and +0.1013 (paired SE 0.0703) over v39b. The latter difference is small enough to be explained by sampling variation. The improvement falls well short of the requested half point or full point. The combined build scored 0.0893 less than Altitude on the third panel. I would keep v39b as the official reference. This does not guarantee a repeat of its preliminary score.

## Codeforces check on 18 December 2026

The [standings](https://codeforces.com/contest/2291/standings/page/5) showed ameya. in 265th place with 912.951, and 100th place at 913.984. The [statement](https://codeforces.com/contest/2291/problem/A) assigns the last positive submission to 100 new tests, with four siblings of each preliminary case. As of the check, that rule selects the 912.384 run.

| Verified source | Compiler | Displayed | Sum of pasted scores | Max time | Max memory |
|---|---|---:|---:|---:|---:|
| [v39b](https://codeforces.com/contest/2291/submission/402669914) | G++23 | 912.951 | 912.9523304974 | 4,718 ms | 45 MB |
| [Sundial](https://codeforces.com/contest/2291/submission/402730016) | G++23 | 912.384 | 912.3824656862 | 4,687 ms | 52 MB |

Rounding each test independently to three decimals and summing reproduces the [displayed totals](../../experiments/altitude/checkscores.log). The earlier result was referred to as v38b. The rendered source matched the local v39b fingerprint after normalizing one space in the vector include. The newer listing matched Sundial. Both comparisons trim the ends of the source. See [fingerprints](../../experiments/altitude/fingerprint.log).

The total of the pasted changes was −0.569865 on 8 wins, 14 losses and 3 ties. Cases 3, 10 and 23 contributed −0.427063. Case 19 gained 0.043186. Even selecting the highest historical score on each test separately across all 89 recorded labels gives only 913.864629. That is a hindsight comparison across the archive, with no implication that future scores are bounded by it. See [test differences](../../experiments/altitude/differences.csv).

On 12 locally modeled cases from those three profiles and three random seeds, Sundial scored 0.0115 ± 0.0149 points per case above v39b at 2 seconds. Restricting Sundial to 1 second cost 0.1347 ± 0.0170 per case relative to itself. This is a sensitivity check. These are generated inputs, and the clock experiment cannot establish causality for the two official runs. The [timing log](../../experiments/altitude/diagnostic.log) reports descriptive SE over 36 trials with repeated inputs.

## Timed comparisons

Each number is a difference in points scaled to 25 cases, followed by the paired standard error. The v38 reference is the mean of two runs on each input. The right column compares each candidate directly with the source from the 912.951 run. All outputs were kept, including those from slower time periods.

| Panel | Code | Change vs original v38 | Change vs v39b |
|---|---|---:|---:|
| [Development](../../experiments/altitude/screen.log) | v36d | +0.0992 ± 0.1320 | +0.0199 ± 0.1402 |
| [Development](../../experiments/altitude/screen.log) | v39b | +0.0793 ± 0.0859 | — |
| [Development](../../experiments/altitude/screen.log) | sundial | +0.0802 ± 0.1115 | +0.0009 ± 0.1199 |
| [Development](../../experiments/altitude/screen.log) | altitude | +0.1446 ± 0.1053 | +0.0653 ± 0.1217 |
| [Development](../../experiments/altitude/screen.log) | updraft | +0.2113 ± 0.1469 | +0.1321 ± 0.1550 |
| [Independent](../../experiments/altitude/contrast.log) | v36d | +0.0076 ± 0.0903 | -0.0600 ± 0.1157 |
| [Independent](../../experiments/altitude/contrast.log) | v39b | +0.0676 ± 0.0961 | — |
| [Independent](../../experiments/altitude/contrast.log) | altitude | +0.1512 ± 0.0941 | +0.0836 ± 0.1280 |
| [Independent](../../experiments/altitude/contrast.log) | updraft | +0.0270 ± 0.1069 | -0.0406 ± 0.1145 |
| [First two](../../experiments/altitude/both.log) | v36d | +0.0534 ± 0.0798 | -0.0200 ± 0.0907 |
| [First two](../../experiments/altitude/both.log) | v39b | +0.0734 ± 0.0643 | — |
| [First two](../../experiments/altitude/both.log) | altitude | +0.1479 ± 0.0705 | +0.0744 ± 0.0881 |
| [First two](../../experiments/altitude/both.log) | updraft | +0.1192 ± 0.0908 | +0.0457 ± 0.0963 |
| [Third](../../experiments/altitude/last.log) | v36d | +0.0843 ± 0.0991 | +0.1557 ± 0.0979 |
| [Third](../../experiments/altitude/last.log) | v39b | -0.0714 ± 0.0968 | — |
| [Third](../../experiments/altitude/last.log) | altitude | +0.0837 ± 0.0953 | +0.1551 ± 0.1167 |
| [Third](../../experiments/altitude/last.log) | glide | -0.0056 ± 0.1004 | +0.0658 ± 0.1207 |
| [All three](../../experiments/altitude/three.log) | v36d | +0.0637 ± 0.0625 | +0.0386 ± 0.0688 |
| [All three](../../experiments/altitude/three.log) | v39b | +0.0251 ± 0.0537 | — |
| [All three](../../experiments/altitude/three.log) | altitude | +0.1265 ± 0.0566 | +0.1013 ± 0.0703 |

The first panel used s1217a and nine workers. The two-second wall budget translated to less than 1.5 CPU seconds on about 40 cases per solver. The contrast100 comparison used seven workers. See [timing](../../experiments/altitude/load.log) and [the independent rescoring check](../../experiments/altitude/audit.log). The comparison uses Apple Clang with native optimization, and the contest judge uses Windows GCC. The local panels measure changes between versions. Their point totals do not predict the official score.

### Choosing between constructors

[Glide](../../versions/glide.cpp) uses the longer exploratory schedule if the mean original scheduling window contains more than 160 positions. This is a structural choice fixed on the development set, without any case IDs. It otherwise uses the shorter initial schedule with block relocations. [Policy comparison](../../experiments/altitude/selection-test.log) is a replay using the two measured outputs per instance. It is an estimate, not a timed run of the combined binary.

The selector replay gave +0.3365 on the development set and +0.1039 per 25 on contrast100, relative to two runs of original v38. The selector was fixed before inspecting contrast100 results. A third timing comparison uses the packed Glide solver directly on the separate finalist set.

### Build and resource checks

All builds passed 123 additional short-clock inputs and 12 AddressSanitizer and UndefinedBehaviorSanitizer tests each. Two full-budget local runs per solver used p13 and p23. These tests do not bound worst-case time on the judge.

| Packed source | CRLF bytes | Max local wall time | Max local RSS |
|---|---:|---:|---:|
| [Altitude](../../versions/altitude.cpp) | 64,977 | 4.70 s | 37.95 MiB |
| [Updraft](../../versions/updraft.cpp) | 64,993 | 4.69 s | 38.11 MiB |
| [Glide](../../versions/glide.cpp) | 64,990 | 4.75 s | 37.72 MiB |

See [build and memory checks](../../experiments/altitude/integrity.log), [source hashes](../../experiments/altitude/checksums.log), and [fixed-work equivalence](../../experiments/altitude/equal.log). Four Linux GCC builds per candidate passed using GCC 13.2 and 14.2 with both G++20 and G++23. Each packed source matched all 27 outputs of its readable version when the timer returned the same increasing counter. [Glide also matched the selected solver](../../experiments/altitude/selection.log) for those 27 cases.

## What changed

I used v39b as the starting point for the new files because its source matches the higher of the two judge reports. Original v38 remains the primary benchmark. Both programs replace the usual large-instance construction, retain the search and finishing code from v39b, and move the start of the cooling schedule. They reserve the older budget-repair paths for difficult starts.

- [Altitude](../../sources/unreleased/solver_altitude.cpp) creates six possible orders by inserting jobs between existing partial prefixes and suffixes. It scans each completed order for profitable single-agent insertions, then begins the main walk 15% into its schedule.
- [Updraft](../../sources/unreleased/solver_updraft.cpp) creates three such orders. During each improvement pass it samples longer ordered groups of agents and scans their legal placements. The walk begins 29% into its schedule.

Each insertion evaluates additional link quality and risk, together with the extra token cost determined by the agents already placed. The prefix and suffix tests check the current partial order. They cannot guarantee a future gap for every remaining agent. The deadline scheduler repairs an incomplete embedding and the solver checks complete orders before scoring. Both versions retain the time limits and memory layout of the reference search.

### Starting scores and final scores

On the [second pilot panel](../../experiments/altitude/start2.seed), the six-order prototype improved the mean opening score from 27.1325 to 30.1730 and reduced average setup time from 51.8 to 34.4 ms. The final gain over the two v38 controls was only 0.1010 per 25. On the [third panel](../../experiments/altitude/start3.seed), this version gained 0.1597 per 25. The stronger group relocation prototype started at 30.0752 against 27.2869 and gained 0.2520 per 25. These were exploratory builds. The packed builds restore the reference fallbacks for difficult budgets. The development cases include the pilots.

### Other experiments

| Search change | Observed result |
|---|---|
| [Cycles of displaced groups](../../experiments/altitude/moves.log) | Short, price-balanced exchanges gained 0.053 per 25. Unrestricted substitutions lost 0.818. |
| [Whole-state history](../../experiments/altitude/returnall.log) | Checked cost, gain and risk before charging a return. A strong penalty lost 0.282 per 25. The first diagnostic crashed after taking a rejected repair beyond depth zero. The corrected version rejects it immediately. Neither packed solver includes this experiment. |
| [Predecessor sampling](../../experiments/altitude/directions.log) | Five choices for the direction and price of a repair failed to beat v39b on the 12-case pilot. |
| [Variable repair width](../../experiments/altitude/fast.log) | Shorter early repairs increased the number of proposals by about 26% and lost 0.026 per wide case. |
| [Separate temperatures for each agent](../../experiments/altitude/heat.log) | Four of five combinations of local mobility estimates scored below the v38 pair mean on the wide cases. |
| [Dynamic prices](../../experiments/altitude/arc1.log) | Updated a sparse directed assignment around the current route. All four options lost on the wide cases. |
| [Changing effective scheduling windows](../../experiments/altitude/slack.log) | All but one setting lost. Temporarily shrinking wide windows by three slots gained only 0.038 per 25. |

### Reproduction

Run the following from the project root on a machine with 18 physical cores. Use new run names on subsequent launches. The scripts refuse to replace previous timing runs. Results vary with scheduling.

```bash
D=research/experiments/altitude
bash "$D/confirm.sh" repeat_ascent v39b altitude updraft sundial
bash "$D/separate.sh" repeat_aloft v39b altitude updraft
bash "$D/final.sh" repeat_glide v39b altitude glide
python3 "$D/paired.py" repeat_ascent repeat_aloft repeat_glide
python3 research/experiments/quarry/equivalence.py v39b altitude updraft glide
python3 "$D/verify_selection.py"
```

This comparison uses all 25 families. The first two panels have both new constructors as separate competitors. The third tests the combined version directly against Altitude. Score differences apply to the modeled cases, and testing on real preliminary and system-test instances requires the contest judge.
