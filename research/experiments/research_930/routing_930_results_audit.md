# Audit of the routing 930 research results

**Verdict: the original score calculations and small-instance correctness checks reproduce, but there is no validated performance improvement supporting 930. A newer holdout CSV weakens the case for replacing v3.1 with the experimental repairs.**

This audit checked the attached research report against the available workspace files. It also found `v32_holdout_screen.csv`, which was absent from the report's original results and archived evidence bundle. The original report, evidence bundle, and production solver were left unchanged.

**Checks completed.**

- Recomputed every original experiment total and win/loss count from `pilot.csv`, `subset_pilot.csv` and `targeted_pilot.csv`. They match `summary.json` and the report.
- Ran the supplied scorer again on all 140 saved input/output pairs. Every output is valid and every score matches the recorded CSV exactly to the printed precision.
- Confirmed that all five experimental source hashes match the recorded validation manifest.
- Recompiled the archived subset-verification harness with AddressSanitizer and UndefinedBehaviorSanitizer and executed it. It passed 60 cases covering 172,800 enumerated permutations.
- Confirmed that the production v3.1 source still has SHA-256 `ba40a8e9270ca02fc467da65551ee33659e3e5d6b3218b867cd4d4e55ff5752d`.

The kernel validation applies to the uncapped neighborhood DP on those small cases, within the harness's numerical tolerance. The timed repair caps labels at six and is heuristic. Neither validation establishes large-instance speed, global optimality, or judge performance.

**Newer holdout data.**

The new CSV contains 200 rows: 20 input cases, two solver RNG seeds per case, and five arms. Every `(config, input seed, solver seed)` has exactly one row for each arm; there are no missing or duplicate matched runs. Input seeds are 930200/930201 and solver RNG seeds are 12345/4242. The input seeds differ from the original screen's 930100/930101.

The baseline total is **1363.676566 across 40 runs**. This is a synthetic repeated-run total, not the official 25-test score.

| Arm label in CSV | Total over 40 runs | Paired difference | Relative change | Wins / losses |
|---|---:|---:|---:|---:|
| `mu1` | 1364.146327 | +0.469761 | +0.0344% | 22 / 18 |
| `sub1` | 1361.503494 | -2.173072 | -0.1594% | 13 / 27 |
| `sub2` | 1362.234326 | -1.442240 | -0.1058% | 15 / 25 |
| `sub1mu1` | 1362.111452 | -1.565114 | -0.1148% | 16 / 24 |

The CSV marks all 200 rows valid. Its generator/runner script, arm-to-source mapping, source hashes, time budget, runtimes and raw output paths are not recorded in the file and were not found alongside it. I therefore verified its arithmetic and matched-run structure, but could not independently rescore these 200 outputs or establish the exact algorithm/configuration behind each label. In particular, the labels `sub1` and `sub2` should not be silently equated with the earlier random and guided probes.

The `mu1` result is sensitive to solver seed: its paired gain is **+1.252963** for RNG 12345 and **−0.783202** for RNG 4242. The `sub1` result changes from **+0.212094** to **−2.385166**. These are not consistent wins. The two solver seeds on each input are repeated observations, not 40 independent input instances.

**How the conclusion changes.**

The original +0.13595% guided-repair result remains arithmetically correct, but it was already unconfirmed: 10 wins and 10 losses on 20 cases. Its mean paired improvement was about one cross-instance standard error. The newer subset-labelled arms all have negative aggregate differences. Without their source mapping, this is not a strict replication failure of the exact guided prototype; it is additional negative evidence against promoting the tested repair family.

The earlier 44 accepted repairs versus 8 does not isolate the benefit of better group selection. The guided probe used single agents, the random probe used fragments of lengths 1–3, and their timed searches entered the repair phase with different incumbent routes. Operator acceptance counts also do not capture the downstream search displaced by spending time on repair. The original report mentions these confounders, but its opening description of this as the “most useful” connection should be read as a research hypothesis, not an empirical ranking.

The token-cost decomposition and subset-state argument are sound. They make exact local cost accounting possible; they do not establish that the resulting neighborhood is productive enough. Random repair was slightly negative, guided repair had a small uncertain gain, and the newer results provide no robust winner. Increasing the group size or allocating more runtime to the same operator is therefore not yet supported.

**The 930 target remains unresolved.**

The official CSV still records **888.1459685** for v3.1 G++20. The required gain is **41.8540315 points, or 4.712517%**. None of these synthetic totals can be substituted for an official score, and the original “low 900s ceiling” is not a proof of impossibility.

One clarification to the bound discussion: the displayed relaxation bounds the log objective F. To compare against 930, first convert each instance's bound to points using `100 * exp(F_upper) / U`, with `U = Q + 100(N−1)`, and then sum the point bounds. Handle the scorer's zero-denominator special case separately. Summing raw log-objective bounds would be invalid. The proposed formula itself is consistent with the cost decomposition and assignment relaxation; it has not been evaluated on unavailable official inputs.

**Recommended decision.** Keep v3.1 as the measured baseline. Do not promote a repair or soft-budget variant based on the present data. If development continues, first recover the holdout runner and exact source mapping, then compare random versus related-group selection from identical saved incumbent routes with the same fragment lengths, group sizes, label cap and time allowance. That isolates whether group selection creates useful moves. Only a successful isolated comparison should proceed to repeated end-to-end runs on fresh inputs and, ultimately, a user-submitted official comparison.

This audit adds no new optimization benchmark and makes no submission. It verifies the recorded evidence and narrows what that evidence supports.
