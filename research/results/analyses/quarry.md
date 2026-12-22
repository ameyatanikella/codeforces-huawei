# Reusing v36c's 3,840 saved routes

## Full screen on the development cases

The local target is **+1.000 per 25** relative to the mean of two original v38 runs. This [100-case screen](../../experiments/quarry/final100.log) used all four siblings per profile in s1217a, including cases seen during development. The [execution log](../../experiments/quarry/quarry100.log) compares each build to the first v38 run. The differences below use both controls. All 600 outputs passed.

| Packed build | Per 25 | Difference from v38 mean | Paired SE | Wins / losses / ties |
|---|---:|---:|---:|---:|
| Original v38, two runs | 900.2072 | 0 | | |
| v36d | 900.2720 | +0.0648 | 0.0848 | 44 / 38 / 18 |
| v36c | 900.3503 | +0.1431 | 0.0930 | 47 / 36 / 17 |
| Quarry | 900.2781 | +0.0709 | 0.0923 | 53 / 28 / 19 |
| Strata36 | 900.4427 | +0.2355 | 0.0786 | 51 / 31 / 18 |

Strata36 beat the first reference run by 0.3094 and the second by 0.1616. Its gain over v36c alone was 0.0924 with SE 0.0976. Compared with the v38 mean, it gained 0.146 from links and 0.127 from risk, losing 0.038 to token cost. Grouping results by profile increases its SE to 0.1069. The weakest profile was p19 at −0.0177 per case. Even a hindsight choice of the highest score among all six full-time outputs for each input only earned +0.6622 on this set. That figure bounds selection among these saved outputs alone.

The main screen used native C++23 on this Mac with the local calibrated judge simulator. It periodically recalibrated to account for host load. The full screen reports per-case paired standard errors scaled to 25. These local values cannot establish a contest rank.

## Independent inputs and pooled results, December 18

All 600 outputs in the [second screen](../../experiments/quarry/contrast100-final.log) passed. The 100 inputs were disjoint from the development run by input hash. The paired v38 mean was 905.7558 per 25. This timing run overlapped a separate v39b benchmark, so CPU contention adds uncertainty despite periodic calibration.

| Build | Difference from v38 mean | Paired SE | Wins / losses / ties |
|---|---:|---:|---:|
| v36d | +0.0458 | 0.0928 | 43 / 33 / 24 |
| v36c | +0.1024 | 0.1013 | 44 / 34 / 22 |
| Strata36 | −0.0051 | 0.0777 | 33 / 42 / 25 |
| Contrast36 at 4.50 seconds | −0.0335 | 0.0739 | 42 / 37 / 21 |

The [combined 200 inputs](../../experiments/quarry/pool.log) gave v36c +0.1228, v36d +0.0553 and Strata36 +0.1152 per 25. The new sampling method trailed v36c by 0.0076. None reached the requested +1 threshold. The three shorter builds each passed 14 address and undefined behavior sanitizer checks and compiled in both C++20 and C++23 on GCC 13.2 and 14.2. Logs are in the [verification directory](../../experiments/quarry/verified).

## Default-time comparison on 25 separate cases

The [shadow comparison](../../experiments/quarry/shadow.log) used unmodified release clocks and the older shh cases. Original v38 scored 913.2694 and 913.0538. Its mean was 913.1616. Packed v36c scored 913.3059 (+0.1443), Quarry 913.2696 (+0.1080), and Strata36 912.7063 (−0.4553). All 175 outputs passed the scorer. Strata36's gain on the first screen did not carry over.

## What changed

I verified the [readable v36c](../../sources/solver_v45.cpp) against the [release hash](../../experiments/v36/v36c.lock.json). The [contest copy](../../../versions/compact/v36c.cpp) has the documented single extra space, verified with [identity36c.py](../../experiments/v36/identity36c.py). All three new readable programs contain the complete v36c Trellis and Flow implementations byte for byte. The variants change what goes into the archive or how later orders are generated. The original files are untouched.

| Candidate | Source | CRLF bytes | How it generates routes |
|---|---|---:|---|
| [Quarry](../../versions/quarry.cpp) | [Readable](../../sources/unreleased/solver_quarry.cpp) | 64,900 | For each batch of 32 saved routes, measure which links are associated with higher scores after allowing for window violations. Use the evidence to rank subsequent proposals. Reduce the weight of rare observations and let older evidence expire. |
| [Strata36](../../versions/strata36.cpp) | [Readable](../../sources/unreleased/solver_strata36.cpp) | 64,903 | Before undoing a failed multistep exchange, remember its most promising intermediate order. Allow one such order in alternate archive slots, keeping ordinary snapshots in the others. |
| [Contrast36](../../versions/contrast36.cpp) | [Readable](../../sources/unreleased/solver_contrast36.cpp) | 64,915 | Combines both approaches. When a discarded order gives a different successor, favor the successor from the accepted snapshot on the next round of proposals. |

All three variants keep v36c's acceptance test, rollback logic, exact route validator and final selection. A snapshot can temporarily miss a window. The recovered output must satisfy all windows, precedence, uniqueness and budget constraints. Neither implementation splices routes from separate searches.

## Diagnostic evidence

On the [25-case audit](../../experiments/quarry/metrics.log), 24 inputs reached the prefix stage. The smaller input uses v36c's small-instance path. Only 11.2% of stored prefix memberships were distinct on average within each length. Among those distinct states, 83.7% were reachable. The original reconstruction reached the last position on all 24 inputs. Repairing snapshots raised reachability to 99.8% and [lost 0.464 per 25](../../experiments/quarry/early.log) against the v38 mean. The archive could recover useful segments from orders that were infeasible as a whole.

The [same-walk replay](../../experiments/quarry/identical.log) kept the entering order and trajectory fixed while varying the 3,840 rows used for reconstruction. It captured up to 15,360 intermediate orders per case. Standard reconstruction earned 0.7916 across this 25-case panel before the final search. Keeping only the last 3,840 lost 0.4639 of that gain. The best alternative, combining merit and prefix novelty, added 0.0135 with paired SE 0.0135. This used extra time after the regular search and measured the reconstruction step alone. No replay is included in the packed programs.

I also replayed [eight ways of retaining failed repairs](../../experiments/quarry/depth25.log) on a second fixed set of walks. Replacing alternate rows as in Strata36 gained on one input, lost on three and tied on 20. The change inside reconstruction was −0.0177 across the 25 cases, including one small case that did not use it. The best setting replaced redundant prefixes and gained just 0.0076. This test isolates the archive's effect. It gives little reason to attribute the full timed improvement to the archived repairs themselves.

## Development screens

The [experiment plan](../../experiments/quarry/plan.md) records the hypotheses. Each result is paired with the mean of two original v38 controls. Every run includes v36d and exact readable v36c. Native C++23 screens used two seconds, common inputs and seeds, randomized solver order within cases, and nine workers. The wide-window screens used all 12 modeled siblings of profiles 3, 10 and 23. Their numbers are points **per case**. Other pilots used one sibling from each of 25 profiles. They are exploratory comparisons with reused inputs.

| Change | Cases | Unit | Difference vs v38 (paired SE) |
|---|---:|---|---:|
| [Exact readable v36c](../../experiments/quarry/reference.log) | 25 | Per 25 | −0.0608 (0.1377) |
| [Repair window misses](../../experiments/quarry/capture1.log) | 12 | Per case | +0.0310 (0.0234) |
| [Save the best recent sample](../../experiments/quarry/early.log) | 25 | Per 25 | −0.0018 (0.1670) |
| [Slide disjoint blocks](../../experiments/quarry/shifts.log) | 12 | Per case | +0.0103 (0.0243) |
| [Keep intermediate repairs](../../experiments/quarry/intermediates.log) | 12 | Per case | +0.0260 (0.0167) |
| [Feed reconstruction back during search](../../experiments/quarry/feedback.log) | 12 | Per case | +0.0293 (0.0208) |
| [Keep intermediate repairs](../../experiments/quarry/combined.log) | 25 | Per 25 | +0.0727 (0.1708) |
| [Combine feedback and intermediate orders](../../experiments/quarry/combined.log) | 25 | Per 25 | −0.1326 (0.1666) |
| [Use prefix turnover to select regions](../../experiments/quarry/turnover.log) | 12 | Per case | +0.0073 (0.0261) |
| [Learn link preferences](../../experiments/quarry/policy.log) | 12 | Per case | +0.0439 (0.0212) |
| [Learn link preferences](../../experiments/quarry/learn25.log) | 25 | Per 25 | +0.1072 (0.2746) |
| [Propose two consecutive joins](../../experiments/quarry/linked.log) | 12 | Per case | −0.0012 (0.0174) |
| [Train on tentative orders](../../experiments/quarry/contest25.log) | 25 | Per 25 | +0.2909 (0.1377) |
| [Favor accepted links over discarded alternatives](../../experiments/quarry/contest25.log) | 25 | Per 25 | +0.3243 (0.0749) |

The logged pilots are selected rows. They include controls and alternate settings. Source and logs are in [research/experiments/quarry](../../experiments/quarry). The local scorer produced the raw measurements under bin/quarry. Each experimental generator was constructed from the frozen readable v36c.

## Timing and portability

[The three default builds](../../evidence/v36c_candidates.zip) use the original v36c time target of 4.75 seconds. Each compiled on GCC 13.2 and 14.2 in both C++20 and C++23 modes. Warnings included compact formatting, an unused argument, and a bounds warning in the inherited lift function. In that branch the copied subsequence comes from positions a through b−1, so its size f is at most b−a. The destination starts at c−f, with c greater than b. No invalid output was observed. The [packed and readable checks](../../experiments/quarry/parity.log) and [Contrast36 check](../../experiments/quarry/contrast-parity.log) used a deterministic clock on both public examples and 25 cases, giving identical bytes for each of the 81 pairs.

On p23_s00_N497, the first native launches of [Quarry](../../experiments/quarry/quarry.memory), [Strata36](../../experiments/quarry/strata36.memory) and [Contrast36](../../experiments/quarry/contrast36.memory) took 5.06, 5.06 and 5.08 seconds including startup. Resident memory was below 43 MiB. The repeat times were 4.849, 4.815 and 4.808 seconds. This variability matters with a 5-second contest limit.

The [extra-margin copies](../../evidence/v36c_450.zip) change just the default time target to 4.50 seconds. The [local checks](../../experiments/quarry/retest.log) of these three copies took 4.923, 4.797 and 4.922 seconds respectively. Scores may change because the search is time-limited. These checks cannot guarantee judge timing.

## Reproduction

From the repository root, the following commands check identities, check the [archive contents](../../experiments/quarry/integrity.log), reproduce the comparisons on saved data, and report profile differences. These commands use the existing files under bin. New timed runs need unused tags.

```sh
python3 research/experiments/quarry/check.py
python3 research/experiments/quarry/integrity.py
python3 research/experiments/quarry/analyze.py quarry100 detail
python3 research/experiments/quarry/analyze.py contrast100 detail
python3 research/experiments/quarry/pool.py
```

The [first screen script](../../experiments/quarry/screen.sh) takes a run name as its first argument and uses s1217a. The [fresh screen script](../../experiments/quarry/fresh.sh) generates four siblings for each of the same 25 profiles with input seed 488936170. Both run the local scorer on every output. The [fixed-clock check](../../experiments/quarry/equivalence.py) builds only test binaries. It injects a counter into both readable and compact source copies under bin/quarry/tests and checks outputs byte for byte.
