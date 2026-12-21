
## Algorithms

The [experiment plan](../experiments/mosaic/plan.md) records the motivation and tests for each of 17 search ideas. The [builder](../experiments/mosaic/build.py) checks that the reference source still matches the readable original. The standalone solvers share the original input, state, starting-order feasibility machinery and final local cleanup. Each has a new main global search. The stronger hybrids retain the original annealing and repair primitives.

| Standalone search | Main operation | Best change per wide case |
|---|---|---:|
| [Tile](../sources/solver_mosaic_tile.cpp) | DP over all segmentations of the schedule into adjacent two-block rotations. Preserve the previous tail, charge the exact change in token cost and use random link scores for exploration. | [−5.045](../experiments/mosaic/tilewalk.log) |
| [Split](../sources/solver_mosaic_split.cpp) | Assign variable-length groups to two ordered tracks. Charge each reversed job pair once. Prune to one state per endpoint pair and emitted length. | [−5.662](../experiments/mosaic/splitwalk.log) |
| [Bisection](../sources/solver_mosaic_treecut.cpp) | Recursively partition a weighted graph by balanced cuts. Price pairwise order regret and separated links. Repair to a topological schedule and optimize small groups by subset DP with a linearized gain term. | [−4.903](../experiments/mosaic/treewide.log) |
| [Chain construction](../experiments/mosaic/seed.inc) | Build compatible directed paths from joint link estimates. Decode paths while respecting the earliest forced deadline cut, then reoptimize. | [−4.345](../experiments/mosaic/decoder.log) |

The wide screen has four instances each of p03, p10 and p23. All per-case changes use the mean of two matched v38 runs. The standalone variants failed on every wide input. The parameters for the standalone sources remain configurable, so their default is not always the best pilot setting.

### What helped

[ArcMarket](../sources/solver_arcmarket.cpp) assigns a value to making two links incident on the same job. It considers the predecessor, center and successor together. It checks precedence, intervening jobs and a common interval for all three. It estimates the opportunity cost of each link by comparing the best compatible pair using that link to the best pair excluding it. A damped iteration transfers information between endpoints. The resulting link preferences influence the search proposals. [ChainMarket](../sources/solver_chainmarket.cpp) also uses those estimates to build a starting order.

[Chronos](../sources/solver_chronos.cpp) uses a different graph. Each edge has one state per candidate time and the option to be absent. Vertex updates couple a job's two links at one position. Forward and backward maxima propagate pressure from precedence constraints. A price on occupied positions reduces congestion. A smoothed token estimate comes from a feasible schedule ordered by input price per output token. This relaxation can suggest conflicting assignments. The candidate is scored only as a complete feasible permutation.

On 9,047 links from 24 saved v38 routes, the [timing diagnostic](../experiments/mosaic/chronorank.log) raised top-five coverage from 79.14% to 83.65% with the 16-neighbor setting. Its mean position error was 14.62 slots. The local scorer remains the measure of success. The ranking diagnostic uses a static blend, while the search adjusts the rankings as the current route changes.

### What fell short

| Experiment | Finding |
|---|---|
| [Multi-interval exchange](../experiments/mosaic/sweep.log) | Moving unequal-length blocks among distant sites gained only 0.00446 across 25 completed orders. Whole-route [rotations](../experiments/mosaic/tilescan.log) found the same gain. [4,441,850 split attempts](../experiments/mosaic/splitscan.log) yielded zero. These were extra-time diagnostics. |
| [Mosaic](../sources/solver_mosaic.cpp) | Project 3,840 saved orders from one walk onto shifted bands of 32 jobs in the incumbent. The pilot gained 0.233 on 25. Its [full screen](../experiments/mosaic/mosaic100.log) returned −0.0180 with SE 0.0750. |
| [Missing prefix levels](../experiments/mosaic/bridge.py) | Find pairs of nested recorded sets two jobs apart with disjoint partial hashes and decode the missing jobs. Over 24 eligible routes the extended DP added 7,829,786 states and found 0.07686 points beyond regular DP on identical inputs. [Total DP time](../experiments/mosaic/bridge_cost.log) grew from 0.812 to 5.720 seconds. This replay used extra time. |
| [Union and intersection](../experiments/mosaic/lattice_detail.log) | Prefix sets closed under prerequisites stay closed under union or intersection. Across 24 eligible routes the strongest of six ways of generating extra prefix sets gained only 0.00631 beyond ordinary reconstruction, with extra time. |
| [Reversal and batch rotations](../experiments/mosaic/tiledwide.log) | Reverse the schedule, exchange token lengths and input prices, preserve the constant bill and transpose links. This lost 0.018 per wide case. The best noisy batch rotation variant lost 0.003. |
| [Population](../experiments/mosaic/match1.log) | Compete complete descendants after a fixed number of steps. Keep one or more parents chosen by penalized score and link diversity. No direct route splicing. All five variants lost 0.092 or more per wide case. |
| [Late acceptance](../experiments/mosaic/delay1.log) | Compare current quality to earlier full schedules under current prices and a feedback margin. The best history-based variant lost 0.036 per wide case. |
| [Time labels](../experiments/mosaic/timedwide.log) | Without dependency and token feedback all four estimates lost. [With feedback](../experiments/mosaic/chronowide.log), the best gained 0.0266 per wide case. [Temporary objective changes](../experiments/mosaic/curvewide.log) gained at most 0.0110. |

These experiments reused the same development inputs. Standard errors describe variation in the paired differences. They do not account for selecting the best among many experiments. A separate [historical diagnostic](../experiments/mosaic/assess.log) found that perfect hindsight selection among 30 archived v38 results per identical input gained 0.919 per 25 over their mean. Those runs had mixed timing conditions. This measures just the saved choices and imposes no limit on future algorithms.
