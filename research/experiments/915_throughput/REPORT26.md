# Global search experiments against hyb3b2

Homebrew GCC 16.2, -O2 -std=c++23, two seconds of process CPU time per solve, including input, setup and all extra searches. Reference base24 was compiled from the verified readable hyb3b2 source hyb3b.cpp. See [REPORT23](REPORT23.md) for source equivalence. As in [REPORT24](REPORT24.md), clock22.py supplies the same process clock and timing logs for both builds. The local machine and compiler differ from the judge. This panel measures generated inputs and cannot predict an official total.

The development panel uses four inputs each from p02, p04, p06, p08, p10, p17 and p23 in newsearch23, specifically families on which the original constructive beam usually does not supply a warm start. The changes are enabled only on non-warm starts with N at least 50. The screen compares against the mean of two timed controls on each input, with seed 12345 and within-input order shuffled. Deltas sum the seven family means. SE is the square root of the sum of the within-family variances of those means. The results are not scaled to 25 cases.

The highest screen total within each experiment selects the unchanged binary and mode for confirmation. Confirmation uses new inputs, matching two seeds (12345 and 13256) against a separately timed control for each. The interval resamples inputs within family, averaging seeds first. Require positive results for both seeds and a positive 95% lower bound before a broad panel or submission build. Screening several variants makes raw development estimates optimistic.

## Recombination

| Mode | Strategy | Screen delta | SE | Wins / 28 |
|---|---|---:|---:|---:|
| 1 | Interleave an incumbent stream and an archived stream | +0.0746 | 0.0724 | 17 |
| 2 | Merge the two prefix orders with a randomized offset | +0.0786 | 0.0754 | 19 |
| 3 | Relink the incumbent to a donor by moving common runs to the front | −0.1763 | 0.0922 | 10 |
| 4 | Interleave and allow near-best jumps | +0.0262 | 0.0864 | 14 |
| 5 | Mix routes by sorting on weighted average position | +0.1145 | 0.0653 | 17 |

Modes 1 and 4 select a cyclic stretch of the incumbent, adopt the donor order for those jobs and run dynamic programming over every interleaving with the other jobs in incumbent order. The DP uses the local linearization of the log quality term and checks cross-stream prerequisites and windows. Any new answer still needs the real objective and full feasibility checks. Mode 3 tests legal intermediate routes along a path to the donor. In 28 solves the three strategies (1, 3, 4) improved the incumbent during 26, 74 and 38 batches respectively. Frequent immediate improvements did not guarantee higher final scores.

Modes 2 and 5 replace every fourth saved order with a mixed order. The existing prefix DP uses these orders as potential prefix sets and checks its final answer as usual. Mode 5 sourced about +0.112 of its screen delta from p23. The 42-input confirmation uses global26fresh, master seed 462917.

Mode 5 lost 0.033285 and 0.000215 across the two confirmation seeds. Its average was −0.01675 with paired 95% interval [−0.09612, +0.06293], 21 wins and 21 losses. The p23 result reversed to −0.02294.

## Scattered block reinsertion

This search removes five nonoverlapping runs, preserving their internal orders, and keeps the remaining jobs as one ordered chain. A state records how many chain jobs are placed, which runs are placed, and what ended the prefix. It optimizes interleavings across the route with a linearized log term, exact interaction costs and hard precedence and window constraints. The sum of costs and edge contributions internal to each run is constant. The reconstructed route must pass the original score, budget and validity checks. The new search runs during annealing with its CPU time deducted from the same total budget.

1. Select runs of at most three jobs by the approximate value of closing the gap after removal.
2. Include up to six jobs and favor runs beginning with a preferred successor of another selected run.
3. Start from the active route instead of the best legal one, favor removing window violations and allow the repaired route back into the walk if it beats the penalized active route.

| Mode | Screen delta | SE | Wins / 28 | Batches improving incumbent |
|---|---:|---:|---:|---:|
| 1 | −0.1110 | 0.0630 | 11 | 122 |
| 2 | +0.0370 | 0.0665 | 19 | 117 |
| 3 | +0.0266 | 0.0601 | 16 | 24 |

Mode 2 advanced to scatter26fresh (master seed 591643). Both 42-input confirmation panels have distinct SHA hashes from each other and from newsearch23 and holdout2212. The score estimates are conditional on the local CPU budget. Concurrent workspace activity was visible, so the runs should not be taken as isolated throughput measurements. The comparisons use shuffled job order, process CPU time and matching controls to reduce this effect.

On fresh inputs mode 2 gained 0.046576 on one seed and lost 0.037443 on the other. Its overall mean was +0.00457 [−0.07277, +0.08146], 21 wins and 21 losses. The six p23 inputs averaged −0.03920, compared with +0.051 on the development set. The change failed confirmation.

## Final-stage reinsertion

A separate GCC build leaves the standard search schedule unchanged and tries the two incumbent-based reinsertion methods after the existing polish loop. This consumes only the residual budget before TL minus a three-millisecond margin, with at most 200 trials and only for N ≥ 50. The before/after measurement converts the internal exact log objective to points via 100 exp(F) / U. The executable also runs against separately timed base24 for comparison on sibling zero of each of the 25 holdout2212 profiles. This panel has been used in previous studies and serves as a diagnostic only.

Across all 25 inputs, 3,939 attempts yielded zero direct improvements. The separate timed total was −0.01502 versus hyb3b2. The same-run check shows the last stage did not change any answer.

## Decision and reproduction

Keep hyb3b2. All 722 outputs passed the independent scorer. No new submission file was released. The log samples elapsed time just before printing the order, rounded to milliseconds. No sample exceeded 2.000 seconds. There is no judge result for these experiments.

Recompute summaries in this directory with the following commands.

```sh
python3 stats24.py global26dev
python3 paired26.py global26hold 5
python3 stats24.py scatter26dev
python3 paired26.py scatter26hold 2
python3 metrics26.py global26dev global26hold scatter26dev scatter26hold
python3 end26.py finish26dev
```

The generators are global26.py, scatter26.py and finish26.py with the corresponding .inc files. global26.sh, confirm26.sh, scatter26.sh, checkscatter26.sh and finish26.sh document the execution order and exact compilation and runner arguments. The shell scripts wait for preceding CSVs. Use unused output stems on any rerun.
