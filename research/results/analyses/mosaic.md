# Global solver experiments, 18 December 2026

**The +1.000 target remains open.** [Chronos](../../versions/chronos.cpp) gained 0.0825 per 25 on average across two 100-case comparisons, with a paired standard error of 0.0633. It gained 0.1318 on a separate set of 25. This falls short of both the requested improvement and the guide's earlier +0.300 threshold. Keep the existing contest entry. No browser invocation or contest submission was made for these builds.

## Equal-time results

The comparison used the native C++23 screen at 2.0 seconds, nine workers and the same 100 modeled inputs from s1217a, with four cases per profile. Each candidate is compared to the mean of the two original v38 runs in that batch. Scores, changes and standard errors are normalized to 25. Runs are paired by input. Win, loss and tie counts are over all 100 cases.

| Candidate | v38 mean | v36d | Score | Change ± SE | W / L / T |
|---|---:|---:|---:|---:|---:|
| [Mosaic](../../experiments/mosaic/mosaic100.log) | 900.1860 | 900.1292 | 900.1680 | −0.0180 ± 0.0750 | 42 / 40 / 18 |
| [ArcMarket, readable](../../experiments/mosaic/market100.log) | 900.0266 | 900.0627 | 900.1084 | +0.0818 ± 0.0976 | 49 / 32 / 19 |
| [ChainMarket](../../experiments/mosaic/market100.log) | 900.0266 | 900.0627 | 900.0509 | +0.0243 ± 0.0736 | 41 / 39 / 20 |
| [ArcMarket, packed repeat](../../experiments/mosaic/chronos100.log) | 900.2021 | 900.2177 | 900.1499 | −0.0522 ± 0.0710 | 38 / 42 / 20 |
| [Chronos, packed](../../experiments/mosaic/chronos100.log) | 900.2021 | 900.2177 | 900.2715 | +0.0695 ± 0.0905 | 46 / 35 / 19 |
| [ChronoChoice](../../experiments/mosaic/choice100.log) | 900.1502 | 900.1335 | 900.1890 | +0.0388 ± 0.0688 | 42 / 38 / 20 |
| [Chronos repeat](../../experiments/mosaic/choice100.log) | 900.1502 | 900.1335 | 900.2458 | +0.0956 ± 0.0881 | 37 / 38 / 25 |

The [four comparisons](../../experiments/mosaic/final.log) used the same 100 inputs. [Repeated measurements](../../experiments/mosaic/pooled.log) are averaged within input before computing SE. [ChronoChoice](../../versions/chronochoice.cpp) is a [time-specific extension](../../sources/unreleased/solver_chronochoice.cpp) of Chronos.

The [paired summary](../../experiments/mosaic/final.log) gives ArcMarket +0.0148 across its two screens. On the first packed comparison Chronos saved 0.130 from token cost, lost 0.051 from link quality and lost 0.010 from risk. Its lowest profile was p10 at −0.0452 per instance. Even an offline selector with all 19 outputs per case from the four comparisons, including eight v38 outputs, would gain only 0.877 per 25 over the mean of those eight v38 results. This calculation cannot rule out gains from generating better schedules.

The local scorer [independently validated](../../experiments/mosaic/rescored_final.log) all 1,900 outputs and reproduced their points. The 2.0-second setting is the configured time target. Peak wall times exceeded that target on some runs, including controls. The maximum across all four panels was 2.492 seconds. Real judge speed is unverified.

## Separate default-time cases

The first [25-case comparison](../../experiments/mosaic/shadowAM.log) on the shadow inputs gave 913.4950 and 913.2058 for original v38, 913.3640 for v36d, 913.4732 for ArcMarket and 913.2625 for Mosaic. ArcMarket gained 0.1228 with SE 0.1615. The difference between the two baseline totals was 0.2892.

The separate [Chronos comparison](../../experiments/mosaic/shadowclock_summary.log) scored **913.6706** against 913.6550 and 913.4228 for original v38 and 913.5363 for v36d. Its gain was +0.1318 with SE 0.1081 and 12 wins, 6 losses and 7 ties. This second comparison used the same 25 shadow inputs as the first. The sets of control outputs differ between runs.

[Chronos](../../experiments/mosaic/clock_peak.log) and [ArcMarket](../../experiments/mosaic/arc_peak.log) each ran in 4.67 seconds on p23_s00_N497 at the local default budget, using 70,893,568 and 42,024,960 bytes of peak resident memory respectively. [AddressSanitizer and UndefinedBehaviorSanitizer](../../experiments/mosaic/sanitize.log) found no issue in two examples and ten modeled inputs with the readable Chronos solver. Each of those outputs passed the scorer.

## Algorithms

The [experiment plan](../../experiments/mosaic/plan.md) records the motivation and tests for each of 18 search ideas. The [builder](../../experiments/mosaic/build.py) checks that the reference source still matches the readable original. The standalone solvers share the original input, state, starting-order feasibility machinery and final local cleanup. Each has a new main global search. The stronger hybrids retain the original annealing and repair primitives.

| Standalone search | Main operation | Best change per wide case |
|---|---|---:|
| [Tile](../../sources/unreleased/solver_mosaic_tile.cpp) | DP over all segmentations of the schedule into adjacent two-block rotations. Preserve the previous tail, charge the exact change in token cost and use random link scores for exploration. | [−5.045](../../experiments/mosaic/tilewalk.log) |
| [Split](../../sources/unreleased/solver_mosaic_split.cpp) | Assign variable-length groups to two ordered tracks. Charge each reversed job pair once. Prune to one state per endpoint pair and emitted length. | [−5.662](../../experiments/mosaic/splitwalk.log) |
| [Bisection](../../sources/unreleased/solver_mosaic_treecut.cpp) | Recursively partition a weighted graph by balanced cuts. Price pairwise order regret and separated links. Repair to a topological schedule and optimize small groups by subset DP with a linearized gain term. | [−4.903](../../experiments/mosaic/treewide.log) |
| [Chain construction](../../experiments/mosaic/seed.inc) | Build compatible directed paths from joint link estimates. Decode paths while respecting the earliest forced deadline cut, then reoptimize. | [−4.345](../../experiments/mosaic/decoder.log) |

The wide screen has four instances each of p03, p10 and p23. All per-case changes use the mean of two matched v38 runs. The standalone variants failed on every wide input. The parameters for the standalone sources remain configurable, so their default is not always the best pilot setting.

### What helped

[ArcMarket](../../sources/unreleased/solver_arcmarket.cpp) assigns a value to making two links incident on the same job. It considers the predecessor, center and successor together. It checks precedence, intervening jobs and a common interval for all three. It estimates the opportunity cost of each link by comparing the best compatible pair using that link to the best pair excluding it. A damped iteration transfers information between endpoints. The resulting link preferences influence the search proposals. [ChainMarket](../../sources/unreleased/solver_chainmarket.cpp) also uses those estimates to build a starting order.

[Chronos](../../sources/unreleased/solver_chronos.cpp) uses a different graph. Each edge has one state per candidate time and the option to be absent. Vertex updates couple a job's two links at one position. Forward and backward maxima propagate pressure from precedence constraints. A price on occupied positions reduces congestion. A smoothed token estimate comes from a feasible schedule that prioritizes high input price per output token. This relaxation can suggest conflicting assignments. The candidate is scored only as a complete feasible permutation.

On 9,047 links from 24 saved v38 routes, the [timing diagnostic](../../experiments/mosaic/chronorank.log) raised top-five coverage from 79.14% to 83.65% with the 16-neighbor setting. Its mean position error was 14.62 slots. The local scorer remains the measure of success. The ranking diagnostic uses a static blend, while the search adjusts the rankings as the current route changes.

### What fell short

| Experiment | Finding |
|---|---|
| [Multi-interval exchange](../../experiments/mosaic/sweep.log) | Moving unequal-length blocks among distant sites gained only 0.00446 across 25 completed orders. Whole-route [rotations](../../experiments/mosaic/tilescan.log) found the same gain. [4,441,850 split attempts](../../experiments/mosaic/splitscan.log) yielded zero. These were extra-time diagnostics. |
| [Mosaic](../../sources/unreleased/solver_mosaic.cpp) | Project 3,840 saved orders from one walk onto shifted bands of 32 jobs in the incumbent. The pilot gained 0.233 on 25. Its [full screen](../../experiments/mosaic/mosaic100.log) returned −0.0180 with SE 0.0750. |
| [Missing prefix levels](../../experiments/mosaic/bridge.py) | Find pairs of nested recorded sets two jobs apart with disjoint partial hashes and decode the missing jobs. Over 24 eligible routes the extended DP added 7,829,786 states and found 0.07686 points beyond regular DP on identical inputs. [Total DP time](../../experiments/mosaic/bridge_cost.log) grew from 0.812 to 5.720 seconds. This replay used extra time. |
| [Union and intersection](../../experiments/mosaic/lattice_detail.log) | Prefix sets closed under prerequisites stay closed under union or intersection. Across 24 eligible routes the strongest of six ways of generating extra prefix sets gained only 0.00631 beyond ordinary reconstruction, with extra time. |
| [Reversal and batch rotations](../../experiments/mosaic/tiledwide.log) | Reverse the schedule, exchange token lengths and input prices, preserve the constant bill and transpose links. This lost 0.018 per wide case. The best noisy batch rotation variant lost 0.003. |
| [Population](../../experiments/mosaic/match1.log) | Compete complete descendants after a fixed number of steps. Keep one or more parents chosen by penalized score and link diversity. No direct route splicing. All five variants lost 0.092 or more per wide case. |
| [Late acceptance](../../experiments/mosaic/delay1.log) | Compare current quality to earlier full schedules under current prices and a feedback margin. The best history-based variant lost 0.036 per wide case. |
| [Time labels](../../experiments/mosaic/timedwide.log) | Without dependency and token feedback all four estimates lost. [With feedback](../../experiments/mosaic/chronowide.log), the best gained 0.0266 per wide case. [Temporary objective changes](../../experiments/mosaic/curvewide.log) gained at most 0.0110. |
| [Position-specific choices](../../experiments/mosaic/timedchoice.log) | For each possible change of endpoint, look up the graph value at its proposed time. Charge the lost value relative to the best possible time. Peak pilot improvement of 0.04053 on 12 wide cases, with 10 wins. |
 
These experiments reused the same development inputs. Standard errors describe variation in the paired differences. They do not account for selecting the best among many experiments. A separate [historical diagnostic](../../experiments/mosaic/assess.log) found that perfect hindsight selection among 30 archived v38 results per identical input gained 0.919 per 25 over their mean. Those runs had mixed timing conditions. This measures just the saved choices and imposes no limit on future algorithms.

## Files and reproduction

[Chronos](../../versions/chronos.cpp) is 64,928 bytes with CRLF and [ArcMarket](../../versions/arcmarket.cpp) is 64,937. Both fit the 65,536 byte limit. GCC 13.2 and 14.2 built both sources in C++20 and C++23 in offline containers. Fixed-clock checks on two examples and 25 modeled inputs gave [27 matches for Chronos](../../experiments/mosaic/parity2.log) and [27 each for ArcMarket and Mosaic](../../experiments/mosaic/parity.log). The standalone source checks included five inputs per build. The [hashes](../../experiments/mosaic/sha256.log) identify the original and candidate sources. Peak usage during the packed screen was 87.52 MiB for Chronos and 42.36 MiB for ArcMarket.

ChronoChoice uses 64,925 bytes including CRLF and passed the same four GCC builds. Its checks are in the [fixed-clock log](../../experiments/mosaic/parity3.log) and [source hashes](../../experiments/mosaic/choice_sha256.log).

Run from the workspace root with unused tags for new comparisons. The four archived comparisons already exist. Their logs can be regenerated using the final two commands without rerunning the solver.

```bash
D=research/experiments/mosaic
bash "$D/build.sh" v38 v36d chronos
bash "$D/test.sh" fresh_wide wide deep:chronos,DEGREE=16,PRICE=.9,STEPS=14
bash "$D/confirm.sh" fresh_packed chronos arcmarket
python3 research/experiments/quarry/equivalence.py chronos arcmarket
python3 "$D/report.py" mosaic100 market100 chronos100 choice100
python3 "$D/sanity.py"
```
