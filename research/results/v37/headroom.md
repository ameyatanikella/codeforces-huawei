# What 915 requires

The stronger v36d result is 912.7236441376. Reaching 915 needs an extra 2.2763558624, or 0.09105 per case. The two v36d reports average 912.3977944302. That raises the required average improvement to 0.10409 per case.

Even choosing the best historical score separately for every official input would yield 913.6991937871 across the 56 recorded runs in [the judge log](../official_results.csv). At least 1.30081 points must come from orders that score above those existing per-case records. This is a statement about the observed data only. A new solver can produce different orders.

## How different are the stronger answers?

Choose the best complete result on each local input after scoring every treatment and control, including v36d. This gives an upper limit for choosing among the measured answers on that input. It gives no upper limit on a new algorithm. Each row uses different inputs, two per family. Points and component contributions sum to a change per 25 against v36d. In the last four columns, count each pair in proportion to its score improvement. A tie contributes zero weight.

| Screen | Cases | Hindsight | Quality | Tokens | Risk | Median changed links | Median largest cycle | Median largest shift | Pairs alone |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| work37 | 50 | +0.8958 | +0.149 | -0.349 | +1.095 | 122 | 73 | 181 | 0.0% |
| queues37 | 50 | +0.6264 | +0.044 | +0.372 | +0.210 | 112 | 50 | 187 | 0.0% |
| risk37 | 50 | +0.7630 | +0.678 | -0.009 | +0.094 | 95 | 51 | 145 | 0.0% |
| shuttle37 | 50 | +0.8572 | +1.023 | -0.495 | +0.330 | 113 | 70 | 159 | 0.0% |
| prices37 | 50 | +0.8529 | +0.389 | -0.564 | +1.028 | 95 | 63 | 187 | 0.0% |
| separator37 | 50 | +0.6241 | +0.677 | -0.269 | +0.217 | 105 | 57 | 183 | 0.0% |
| excursion37 | 50 | +0.7993 | +0.429 | -0.780 | +1.150 | 94 | 47 | 155 | 0.0% |
| patchroute37 | 50 | +0.7555 | +0.627 | -0.045 | +0.174 | 105 | 62 | 140 | 0.0% |
| ordinal37 | 50 | +0.9395 | +0.665 | -0.229 | +0.503 | 101 | 55 | 163 | 0.0% |
| reroute37 | 50 | +0.8159 | +0.266 | -0.001 | +0.551 | 99 | 51 | 268 | 0.0% |
| All | 500 | +0.7930 | +0.495 | -0.237 | +0.535 | 105 | 61 | 176 | 0.0% |

To compare two paths, close each with a dummy job. For every old edge, map its original head to the new head at that tail. This is a permutation of the heads. The last column counts the gain share whose nontrivial cycles all have size two, the exact reach of one simultaneous set of swaps at disjoint cut positions. A sequence of operations can of course reach farther. The measurement describes differences between completed paths. It does not imply every changed link is necessary, or that the solver must replace them in one step.

See the [per-input distances](headroom.csv) and [ordinary paired screens](exploration.md). Recompute with gap915.py after progress37.py in research/experiments/v36.
