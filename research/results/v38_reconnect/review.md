# v38 review

The official target of 915 is 2.27636 above [v36d on GNU G++20](../analyses/v36d_analysis.md). This review predates the [four v38 judge runs](../analyses/v38_followup.md). A local model has a different baseline from the judge, so the useful comparison is the difference on matched inputs.

## Original trials

The [draft](../../experiments/v38/solver_v38_inj.cpp) adds early merges to [v36d](../../sources/solver_v46.cpp). It merges the observed feasible prefix sets from 40% of the main walk onward at 10% intervals. The [other experiments](../../experiments/v38/) test short reheats, changes to snapshot selection, extra frontier search, and the time split. Only the first three screens and one confirmation had archived paired scores when this review began.

| Trial | Variant | Cases | Change per 25 | 95% profile interval |
|---|---|---:|---:|---:|
| run_conf1 | inj4 | 300 | +0.0104 | -0.1034 to +0.1153 |
| run_conf1 | inj5 | 300 | +0.0166 | -0.1217 to +0.1471 |
| run_exp1 | rh15 | 100 | -0.1897 | -0.4311 to +0.0105 |
| run_exp2 | inj4 | 100 | +0.1723 | -0.0914 to +0.5143 |
| run_exp2 | inj6 | 100 | -0.0195 | -0.2123 to +0.1980 |
| run_exp3 | pk | 100 | -0.0433 | -0.2241 to +0.1527 |
| run_exp3 | pkinj | 100 | +0.0173 | -0.1894 to +0.2492 |

The [original script](../../experiments/v38/cmp.py) groups by the first part of each name. In the confirmation set that is the seed batch. The [reanalysis](../../experiments/v38_reconnect/review.py) groups by the embedded p01–p25 profile, averages within each profile, then resamples 25 means 10,000 times. These estimates use the archived points as recorded.

## Findings

- The draft copies a legal order into the walk, then calls `win.init(s)`. This updates individual distances but leaves `win.total` and the cumulative charges from the previous order in place. Even a fully legal replacement can then be treated as infeasible. A correct restart clears the total for a legal order. A replacement that may carry penalties must rebuild the total and every prefix.
- Replaying the entire history at every merge competes with the main search for time. The new tests include a restart with up to 640 recent records, and a variant that merges into the current walk at the current token and position prices. The ordinary final merge continues to require hard windows.
- The original repair trials usually test block lengths one and two. A separate change ranks lengths two through ten by the link that would remain after removing a block, the price of the released endpoint and a length penalty. These suggestions affect proposals only. The solver still evaluates the actual three joins, cost, precedence and position changes.
- The development sanitizer check of the combined penalty-aware variant covered 300 small merge problems and 53,381 supported orders with identical link gains, so the linear objective and true objective agree. The 161 starts with positive penalties all changed their penalty total. A separate check compared 175 ordinary history problems, 252 beam searches, 79,908 move deltas and 7,492 repair attempts against independent calculations. See [the checker](../../experiments/v38_reconnect/check.py) and [exhaustive merge test](../../experiments/v38_reconnect/soft_oracle.inc).


## New development work

Each screen used the local scorer on all outputs. The native Mac compiler was Apple Clang 21 in C++20 mode, with `-O3 -march=native -Wall`. The wall limit variable was 2.0 seconds. The harness used six workers on 18 physical cores, with randomized order within each input. It checked for competing CPU-heavy jobs between blocks and repeated interrupted blocks. The first block in search1 includes first-launch latency. All later screens launched the binaries on a public input before timing.

| Change per 25 against the exact v36d build | First 50 | Next 50 | Fresh 100 |
|---|---:|---:|---:|
| Rank block lengths for the main proposals | +0.3637 | −0.1001 | −0.0183 |
| Merge 640 recent records, clear stale penalties | +0.3408 | −0.1378 | −0.0127 |
| Both with 81% of time for annealing | — | — | −0.0167 |

The first two columns used counters in the development builds. The compact variants have no counters. A v36d build with only counters gained 0.2512 against the exact release in the first screen. The difference between these versions reflects stochastic variation in a timed search. [First screen](search1.csv) · [second screen](search2.csv) · [paired development](paired.csv) · [fresh compact builds](fresh.csv)

Changing the cuts evaluated inside the repair routine was less effective. Combining changes to three proposal types with early merges reduced the average number of chain calls from 0.810 million to 0.760 million on large cases in the first screen. The updated solver leaves the repair procedure intact.

An alternative stored recently created weak links and used them to start later proposals. Reusing one of the last 64 such links with probability 1/4 gained 0.2489 on 50 new inputs and lost 0.2761 on the next 50. The mean was −0.0136. The variant that used the recent links half the time lost 0.2763 in development. The separate tactic of beginning multi-step repairs earlier gained 0.0861, with a 95% profile interval of −0.0395 to +0.2207. This prompted an independent test of earlier repairs with and without the merge. [Recent weak links](active.csv) · [follow-up](adaptive.csv)
