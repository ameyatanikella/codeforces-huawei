# Global routing experiments after the v90 judge run

The [v90 result](https://codeforces.com/contest/2291/submission/402661875) was 912.703 displayed, 912.7034216951 summed from the 25 tests. All passed on GNU G++23, with peak reported time 4,718 ms. The ledger records this as v90_g23. At the [standings check](https://codeforces.com/contest/2291/standings/page/5) the account was #259 on 912.874 and #100 had 913.893. The difference was 1.019, unchanged from the earlier check at #258. Only the user submits.

## Calibrated 100-case comparison

The new solver, [channel.cpp](../../versions/channel.cpp), builds a distribution over agent pairs and time intervals. It balances incoming, outgoing and slot occupancy, then updates token prices and expected dependency conflicts. It uses this distribution for construction and candidate ranking. The original annealing score, feasibility checks, repair recursion and final search stay intact. See [readable C++](../../sources/unreleased/solver_channel.cpp).

The test used the 100 inputs from s1217a with the native C++23 simulator, 8 workers and two calibration blocks. Mean points and changes are per 25, relative to the mean of two original v38 runs. SE is the standard error across 100 paired differences scaled to 25. Input families and machine load can make repeated results differ. During this test the simulator measured a change in host CPU share from 0.987 to 0.783 and recalibrated its work rate. The same cases and settings were used in each arm. No score here predicts a judge rank.

| Solver | Mean | Change | SE | Link gain | Token cost | Risk |
|---|---:|---:|---:|---:|---:|---:|
| v38 original | 900.2443 | −0.0325 | 0.0460 | +0.0500 | −0.1328 | +0.0504 |
| v38 repeat | 900.3093 | +0.0325 | 0.0460 | −0.0500 | +0.1328 | −0.0504 |
| v36d | 900.1422 | −0.1346 | 0.0883 | −0.7282 | +0.3858 | +0.2078 |
| Channel | 900.4559 | +0.1791 | 0.0863 | −0.0799 | −0.2117 | +0.4707 |

All 400 outputs scored as valid. Channel beat the paired v38 mean on 48 cases, trailed on 35 and tied on 17. Its worst profile averaged −0.0200 on p03. The profile weights come from the workspace generator. Selection used some of these cases, so the SE does not account for selection bias. On the 100 cases the total gain is below both the guide's +0.3 target and the requested +1.0. The component breakdown attributes the differences using the logarithmic mean of the points from each comparison. Positive cost and risk values in the table mean savings.

## Independent default-time check

The [25 separate shh cases](../../../bin/holdoutChannel/scores.csv) used the packed sources at their default time. Channel reached 913.4317, versus 913.4174 and 913.5844 for v38 and 913.4700 for v36d. Compared with the v38 average it scored −0.0692 (SE 0.1301) with nine wins, nine losses and seven ties. Link gain contributed +1.1409, token cost −0.3523 and risk −0.8579. The risk improvement on the calibrated screen did not repeat. Across the holdout plus four development panels, all 750 saved native outputs passed a second local scorer check and their points matched the logged values. See [verification log](../../experiments/arcflow/verified.log).

The new solver remains experimental. Retain original v38 as the recommendation. No new variant cleared the local threshold for a Codeforces custom run. No contest submission was made.

## Search experiments

See [the hypothesis log](../../experiments/arcflow/plan.md). All solver variants use the readable v38 original as their baseline. Equal-time panels used native C++23 at ROUTE_TL=2 and two original v38 runs plus v36d. Wide is 12 instances across three families with three seeds each. Dense is 36 instances across nine profiles. Those two sets use changes per case. For s00 through s03 panels each test represents one of 25 profiles, with changes per 25. These screens have high variance.

| Method | Observed result |
|---|---|
| Rotations through fixed islands | No improvement in 75 saved terminal orders, 982,405,314 iterations including skipped intervals. Improved deliberately damaged orders. |
| Fractional flow | On 75 saved orders, outgoing top-five recall rose from 79.17% to 84.77% then 85.78% after iterative pricing. Mean position error fell from 23.91 to 14.66 then 13.43. Wide top-five recall rose from 79.37% to 85.19%. Best static result on Wide +0.0148 (SE 0.0141) per case. |
| Temporary link bonuses | Best Wide +0.0068 (SE 0.0120), strongest bias −0.0351. |
| Growing chains from fractional links | The best feasible seed improved by 4.275 per case in 24 eligible s00 runs. Scheduling kept 72% of intended links. Full runs on s03 gained just 0.039 and 0.065 per 25 at normal and reduced initial temperature. |
| Soft precedence split at moving cuts | Three settings on Dense lost 0.052 to 0.103 per case. |
| Variable-length partition DP | For each independently rearranged span, retain the exposed final agent to charge the next junction. No improvements over the three sets of 25 saved routes in 305,496,305 window-admissible transitions. Several scans reached the time cap. On damaged orders, gained 7.15 on p03, 11.23 on p05 and 5.51 on p23. |
| Stochastic partition DP | Samples complete tilings with a weighted reservoir per DP state. Three schedules lost 0.034 to 0.345 per 25 on s01. |
| Nonlinear link charges | Compressing unusually bad links during annealing lost 0.1478 per case on Wide. Compressing only the best links gained 0.0084 (SE 0.0144). |
| Conditional placement | Link mass at each of the two candidate positions informs which endpoint to relocate. On s00 the best change was +0.0313 (SE 0.1661). In this retest the packed Channel solver was −0.2616 (SE 0.1791). |

## What selection can and cannot recover

In four native 25-case screens (cond25, gibbs25, flow25 and frag25) each case had six or seven scores including the controls. Taking the highest score on each input, after all results were available, would gain 0.590, 0.607, 0.765 and 0.659 respectively over paired original v38. Their average of +0.655 is below +1 even with the extra compute and hindsight. This limits a selector using these exact runs. A new search could find higher scores.

## Reproduction

Use the scripts under [research/experiments/arcflow](../../experiments/arcflow) from the project root. The two baseline files are unchanged. SHA-256 of the compact original is 490037f459df00f699e18c7605fae7f34ea7d75c75a654192a7b7dae2c9bacce. For the readable original it is 30079fa28fd5a097f52b5d568264dc2f1328be4afb95aa302052d83a534f0079.

- run.sh and tile.sh probe saved terminal routes. Set DAMAGE=1 to validate on perturbed routes.
- flow.sh and time.sh generate the prediction measurements. panel.sh, fragment.sh, freeze.sh, shape.sh, barrier.sh, gibbs.sh and tunnel.sh reproduce individual native probes.
- solver_channel.cpp uses the solver_timeflow.cpp from outer.py with AMP set to 0.7. screen.sh runs the calibrated comparison. Choose a fresh tag for a new run. The 400 raw measurements are in [scores.csv](../../../bin/cf_local/runs/channel100/scores.csv). Run breakdown.py channel100 for the profile-level attribution.
- check.sh packs the solver and compares fixed-clock builds. The output is 65,078 bytes with CRLF. The two examples and five modeled cases matched byte for byte and passed the scorer. Simulator peak memory was 44.83 MiB. A separate 497-agent run measured 43,925,504 bytes of maximum resident memory via /usr/bin/time -l.
- checkgcc.sh compiled the packed file under GCC 13.2.0 and 14.2.0 with both C++20 and C++23. The four successes are recorded in gcc.log.
- condition.sh evaluates the direction hypothesis. hindsight.py compares ideal selection on the four panels. verify.py rechecks full saved permutations using bin/scorer and decomposes the score updates. holdout.sh recompiles all three packed programs and runs both v38 controls with the default time setting.
