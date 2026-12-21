## 104. Which job should move to make a desired link?

### Exact geometry

Suppose u is currently at a and v at b. The desired link is u followed by v. For a < b, moving v alone places u at a and moving u alone places u at b−1. For b < a these locations are a−1 and b. In either case their sum is a+b−1. If both positions coincide, there is no directional choice. Otherwise the first position lies higher precisely when a+1>b. Therefore a previous position k of u as the first job in this pair favors the first alternative when

    (2 k + 1 − a − b)(a + 1 − b) > 0.

A zero product is a tie. The special case a=b+1 needs a separate tie check. An initial version incorrectly treated this as directional. It was caught by aim_identity.py before scoring, and the unused aimslots record remains separate. The corrected aimslotb generator passed all 314,721 exhaustive direction comparisons over lengths 2 to 34. The same test constructed 327,250 inverse placements. When b<a one rotation can place u at any requested k clamped into [b,a−1]. With the cut measured from v choose block length a−k. With the cut measured backward from immediately after u choose k−b+1. The main experiment tests this second use of a remembered rank separately.

### Statistical test

Use one of the two previously saved trajectories on each of 84 inputs with at least 200 jobs. Sample current positions at .21, .44, .63 and .83 of search and use up to 24 earlier observations spaced by 32,768 proposals. Only the analysis sees a separate solver seed as its target. For each link in that answer whose directional choice in the current order is meaningful, predict which of the two unit proposals meets closer to its position in the other answer. Exclude equal distance outcomes. No historical run contributes code to the solver.

Locate.py fits ridge least squares to the ±1 direction with penalty .015 times the sample count using entire input profiles on one side of an odd/even split. Compare sign accuracy on the other side. Reverse the split and the solver seeds for the second fit. Use raw input windows and an estimate of current gain to reproduce a simple current token and window choice. This proxy omits the propagation of precedence through the windows and the live gain. The full predictor adds normalized movement, dispersion, and the average position where this link met earlier. It does not require a link to have met. This assesses direction given a link found in a competitive order, and does not measure precision among arbitrary requested links.

| Validation groups | Choices | Token/window proxy | Position model | Difference by group ± SE |
|---|---:|---:|---:|---:|
| Even | 23,257 | 70.21% | 82.62% | 12.49 ± 1.56 percentage points |
| Odd | 23,056 | 67.96% | 81.64% | 14.60 ± 1.42 percentage points |

Direction_test.py applies the rounded mean and RMS approximation using one direction per group. It reuses the development data. All 46,313 choices gave 69.09% vs 82.17%, with a minimum improvement over the 21 groups of 7.03 percentage points. On 31,591 previously seen links, just taking one earlier position at random had 83.53% expected success vs 85.44% for the full rule. See locate.log, locate2.log, direction_test.log and cfstat/direction_check.csv. Accuracy is conditional on which links eventually appeared in the other run. Redundant proposals could be harmful even with better predictions.

### Intervention

In aim02 use 100 new inputs, seed 2457493043 and shuffle 431147. During a single search either update rank summaries every 32,768 proposals and use their predictions when refreshing the ranked candidates, or save one rank alongside the previous successors of a peak. Test both independently with common controls. Also test an inverted rule, turning off each feature family, and the exact inverse length request. The cheap form adds position metadata to an existing historical proposal without changing the probability of drawing one. Check the latter both in the older uncompressed instrumented solver and in statwalk's search. Record actual billed cost and risk in all comparisons. All proposal changes respect the usual legal checks, penalties and acceptance rule. Recheck the release directly because small changes in code generation can alter the timing and order.

The dry-run source registry retained the first proposal as aim01. Only aim02 uses the tie correction and proceeds to actual scoring.
