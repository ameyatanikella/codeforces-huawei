# Generating better starting routes

[Sundial submission source](../../versions/sundial.cpp) · [Readable Sundial](../../sources/unreleased/solver_sundial.cpp) · [Experiment notes](../../experiments/launch/plan.md)

**Sundial led the packed builds at +0.088 per 25, with a paired standard error of 0.059 across 200 unique inputs.** The measured advantage is too small to establish that it would improve the contest score.

The new starting-route generator uses a forward beam, a second order grown from both ends, and a feasible scheduling fallback. It retains the original v38 main search and final reconstruction, and includes the width-26 window solver. A separate experiment replaces the main annealing search for large schedules. None achieved the requested +0.5 or +1 point per 25. No browser test or contest submission was performed for these files.

## Packed cost-model comparison

| Set | v38 pair mean | v36d | Sundial | Change ± SE | Meridian | Change ± SE |
|---|---:|---:|---:|---:|---:|---:|
| [s1217a](../../experiments/launch/hullstart100.log) | 899.9642 | 900.0359 | 900.0082 | +0.0440 ± 0.0962 | 900.0412 | +0.0770 ± 0.1012 |
| [contrast100](../../experiments/launch/hullhold100.log) | 905.4737 | 905.4374 | 905.6057 | +0.1321 ± 0.0677 | 905.5380 | +0.0643 ± 0.0769 |
| [Combined](../../experiments/launch/combined_models.log) | 902.7189 | 902.7367 | 902.8070 | +0.0881 ± 0.0588 | 902.7896 | +0.0707 ± 0.0634 |

Sundial won 94 cases, lost 65 and tied 41 against paired original v38. Meridian won 90, lost 68 and tied 42. Independent rescoring on the [development set](../../experiments/launch/hull_verified.log) and [separate inputs](../../experiments/launch/hullhold_verified.log) covered 1,000 outputs. All were valid and the reported points matched. On s1217a, Meridian and Sundial peaked at 2.560 and 2.267 seconds respectively at the 2.0-second setting. On contrast100 their peaks were 2.012 and 2.010 seconds.

The changes in the Sundial score on s1217a came from +0.560 on token cost, +0.037 on risk and −0.553 on link gain. On contrast100 those contributions were +0.195, +0.359 and −0.422. A [separate cost fit for every job](../../experiments/launch/contours.log) achieved only +0.00079 per wide case in the best of five pilot settings.

## Separate full-time comparison

All 150 outputs in the [default-clock check](../../experiments/launch/fullclock_summary.log) passed the scorer. The shadow inputs were separate from both main panels, with no matching input hashes. The same shadow inputs have been used in previous projects. The mean of original v38's two totals, 913.2287 and 913.4255, was 913.3271.

| Solver | Total on 25 cases | Difference ± paired SE |
|---|---:|---:|
| Meridian | 913.5344 | +0.2073 ± 0.2238 |
| Sundial | 913.4790 | +0.1519 ± 0.1709 |
| Helix | 913.3632 | +0.0361 ± 0.1274 |
| v36d | 913.2682 | −0.0589 ± 0.1339 |

Across [225 inputs at both budgets](../../experiments/launch/allcases.log), Sundial gained 0.0952 per 25 and Meridian gained 0.0858. This mixed calculation weights every input equally. The 200-case comparison above remains the main estimate. A [paired 95% interval](../../experiments/launch/interval.log) for Sundial on that comparison is approximately −0.028 to +0.204 per 25, treating inputs as independent. It does not adjust for selecting among candidates or for the shared problem families. No local result can determine a rank in the contest.

## Helix comparison

[Packed Helix](../../versions/helix.cpp) · [Readable Helix](../../sources/unreleased/solver_helix.cpp)

The three control arms and candidates in each batch ran on the same inputs with a 2.0-second time target, native C++23 and nine workers. The reference is the mean of two original v38 results for each input. The first 100 inputs were used for development. The second 100 are distinct from the first panel and were used for earlier work in the repository. Some observed elapsed times exceeded 2.0 seconds. The longest Helix time was 2.476 seconds in the development panel and 2.007 in the second panel. These local measurements do not establish a judge score or rank.

| Set | v38 pair mean | v36d | Helix | Change per 25 ± paired SE | Wins / losses / ties |
|---|---:|---:|---:|---:|---:|
| [s1217a](../../experiments/launch/helixstart100.log) | 899.8612 | 900.0440 | 899.8179 | −0.0433 ± 0.1018 | 42 / 41 / 17 |
| [contrast100](../../experiments/launch/helixhold100.log) | 905.5133 | 905.4891 | 905.6252 | +0.1120 ± 0.1000 | 45 / 35 / 20 |
| [Combined](../../experiments/launch/pooled.log) | 902.6872 | 902.7666 | 902.7216 | +0.0344 ± 0.0714 | 87 / 76 / 37 |

The difference is within measured noise. On contrast100, v39b scored 905.4719. Choosing the best of Helix and v39b with advance knowledge of the score for every input would have produced +0.3932 per 25. This ignores the cost of running two solvers and bounds only those particular outputs.

The scorer independently verified [400 outputs](../../experiments/launch/helix_verified.log) and [500 more](../../experiments/launch/hold_verified.log). [Fixed-work comparisons](../../experiments/launch/equal.log) matched all 27 output pairs byte for byte. The compact file occupies [64,999 bytes with CRLF](../../experiments/launch/pack.log). Offline GCC 13.2 and 14.2 both compiled G++20 and G++23. The [sanitizer run](../../experiments/launch/san.log) covered two examples and ten modeled inputs.

## What transferred to the final score

The forward beam keeps 12 distinct set-and-endpoint states per step, with the number of unfinished prerequisites, a deadline histogram and a per-job cost of choosing that job now. Each choice fixes the order of every pair involving that job and an unplaced one. The cost model charges the excess above the cheaper direction of each avoidable pair. One-step lookahead checks the strongest successor links that could be available next. The second constructor alternates a start and finish position, charging the same pairwise regret, while protecting the first saturated deadline or release. Complete routes are checked for order, windows and budget before comparison.

The [starting-route measurements](../../experiments/launch/starts.log) below are per case on 12 wide-window inputs. The baseline was remeasured in each batch. The diagnostic using a previously solved route is excluded from candidate results.

| Method | Average at handoff | Final change against paired controls |
|---|---:|---:|
| Original instrumented start | 26.4674 | +0.0223 |
| Previously solved v38 route, extra work | 36.7994 | +0.0380 |
| Contract promising paths at their best common slot | 29.7635 | −0.0213 |
| Grow from both ends then contract | 30.5435 | −0.0206 |
| Forward beam with lookahead | 29.8431 | +0.0386 |
| Close a chain of weak links | 33.9925 | +0.0016 |
| Binary subdivision and nested block swaps | 30.1523 | −0.0236 |

Using a complete v38 answer to start the search raised the opening score by 10.332 points. Only 0.0158 remained at the finish relative to the instrumented control. The most productive initializer in the 12-case pilot, the forward beam, gained only 0.0163 ± 0.0664 per 25 on the 100-case development screen. Other full-screen changes were +0.0104 for both beam directions, −0.1124 for longer chain reconstruction and −0.0555 for bidirectional growth with contraction.

## Other tests

The [nested block search](../../experiments/launch/chart.inc) represents a schedule as a binary tree of intervals. Each split orders the children in either direction if dependencies permit. Partial answers retain their first and last jobs and allowed starting positions. Four extra-time configurations [failed to improve](../../experiments/launch/parsecheck.log) any of 25 saved v38 solutions. The label exact in that log refers to the zero-noise configuration. It also prunes states and does not certify optimality.

[Refreshing all three link estimates](../../experiments/launch/hintwide.log) cost more than it recovered. [Local acceptance thresholds](../../experiments/launch/zonetwo.log) showed no convincing gain after correcting an invalid index used only in this diagnostic for swaps. [Repeated regrouping](../../experiments/launch/tileswide.log) also lost points.

[Forge](../../experiments/launch/forge.py) replaces the annealing loop for orders of at least 50 jobs. It visits every seam in randomized order, credits one unclosed connection, continues a sequence of rotations, and rolls back to the highest scoring close. It uses a bounded loss threshold and short-term memory. Its best [wide-case screen](../../experiments/launch/forgewide.log) lost 0.2314 per case. [First closure and periodic reconstruction](../../experiments/launch/sprint1.log) lost at least 0.2822 per case. The solver kept the common input, scoring, state, prefix reconstruction and final cleanup.

## Fitting the token cost of starting a path

[Sundial](../../versions/sundial.cpp) and [Meridian](../../versions/meridian.cpp) generate multiple full legal starts. Their placement model starts from a feasible order. Adjacent ranges are pooled when their ratio of output tokens to input prices is decreasing. On that fitted curve the insertion bill of job u at k is the cumulative output through k times the input price of u, less the cumulative input price through k times the output of u. The latter term drops a constant that is independent of k.

The model subtracts each job's best attainable placement cost within its window. It computes the cheapest consecutive placement of u and v by minimizing the sum of their two adjusted bills at k and k+1. The result changes both the shortlist of promising links and the search for good starting routes. The final objective uses the original data. [Readable Sundial](../../sources/unreleased/solver_sundial.cpp) fits this model once. [Readable Meridian](../../sources/unreleased/solver_meridian.cpp) uses a smaller coefficient and refits it at 22%, 50% and 78% of the main search if the soft-window search is active. Their comparison changes both coefficient and refresh frequency.

An [offline comparison of five starting procedures](../../experiments/launch/selection.log) measures the value of selecting by the opening score. Picking the highest-scoring opener on each development input lost 0.0416 per 25 versus the four-run v38 reference. Choosing after seeing every final score would have gained 0.5216. This latter figure requires five full runs per case and does not meet the time limit. These opening procedures differ in processing time and some use a different search schedule.

The [extra validity tests](../../experiments/launch/valid.log) on Helix passed all 123 inputs using a shortened 0.28-second target. Default-time Helix took 4.69 seconds on both [p23](../../experiments/launch/p23_s00_N497.rss) and [p13](../../experiments/launch/p13_s00_N497.rss), with peak RSS of 43,761,664 and 40,927,232 bytes. The contest limit is 5.0 seconds and 256 MB. The runtime on Codeforces has not been measured for these files.

Early score proved to be a poor predictor. Among five experiments and the 99 cases with complete logs, selecting on the first score gained 0.014 relative to selecting uniformly. The gain at 40% of main search was 0.090, at 60% was 0.207 and at 80% was 0.340, all normalized to 25 with the one missing input assigned zero deviation. The [comparison](../../experiments/launch/correlations.log) uses the current search score, which can include a route that still needs repair. This is a diagnostic, since it charges no time for the other four solvers.

## Temporary transaction weights

The [pilot](../../experiments/launch/weightwide.log) for a second early search rule gained 0.0405 per wide case with nine wins on 12 inputs. The solver temporarily damped the influence of larger jobs on both sides of each pairwise token charge. It preserved a separate feasible solution under the true charges and restored the exact inputs by 45% of the main search. Only complete solutions with the original data contribute to the score.

The [100-case development comparison](../../experiments/launch/etaprice100.log) measured −0.1542 ± 0.1024 per 25 for [Ember](../../sources/unreleased/solver_ember.cpp), and −0.0907 ± 0.0963 for [Fireline](../../sources/unreleased/solver_fireline.cpp), which adds the Sundial cost model. Neither earned promotion. [Rescoring](../../experiments/launch/price_verified.log) covered all 500 outputs. [Fixed-work validation](../../experiments/launch/stageeq.log) matched 27 pairs per build. These two sources remain experimental.

## Additional validation and reproduction

- [Sundial and Meridian size checks](../../experiments/launch/hullpack.log) gave 65,000 and 64,993 bytes with CRLF. They compiled with GCC 13.2 and 14.2 under G++20 and G++23. [Equivalence tests](../../experiments/launch/hullequal.log) matched 27 pairs each. The [Sundial sanitizer run](../../experiments/launch/san-sundial.log) and [Meridian sanitizer run](../../experiments/launch/san-meridian.log) each passed 12 inputs. [Sundial](../../experiments/launch/sundial-valid.log) and [Meridian](../../experiments/launch/meridian-valid.log) passed 123 shortened validity tests each.
- On p23 and p13 at the default clock, Meridian used 4.69 seconds in both runs and at most 47,628,288 bytes RSS. Sundial used 4.69 and 4.71 seconds and at most 48,037,888 bytes RSS. These two local runs per file cannot rule out a time limit failure.
- The [hashes](../../experiments/launch/hashes.txt) identify the packed builds and the original v38 control. The [builder](../../experiments/launch/freeze.py) starts with the readable original, installs the constructors, removes unused initializers and adds the narrower-case dynamic program. The [packer](../../experiments/launch/pack.sh) creates the compact source and compiles it. Development generators are in the [experiment directory](../../experiments/launch). Each new timed panel needs an unused tag.

Run from the project root. Each comparison includes both original v38 runs and v36d automatically.

```sh
D=research/experiments/launch
bash "$D/confirm.sh" repeat_launch_dev meridian sundial
bash "$D/separate.sh" repeat_launch_hold meridian sundial
python3 "$D/verify.py" repeat_launch_dev
python3 "$D/separate.py" repeat_launch_hold
python3 "$D/combine.py" repeat_launch_dev repeat_launch_hold
bash "$D/test.sh" repeat_default shadow helix:helix meridian:meridian sundial:sundial
python3 "$D/summary.py" repeat_default
```
