# Link persistence experiment

The unchanged v36d submission is the reference. A build with the more conservative v37 wall guard and counters isolates the effects of policy changes. Replay earlier admissible training sequences in v36/train121.sh and hold out all 64 paths from the eight available families after 14. The observed label for an edge at each of four snapshots is that both end orders, from separate random seeds on that input, lack it. Detecting a missing edge cannot establish that trying to break it helps.

In the first diagnostic, seven training rows had a negative feature outside the intended two-unit range. When a job cannot follow any job with legal windows, a temporary window violation can still place it second in a link. Its extreme sentinel price was entering the fit as an ordinary observation. Cap the feature at both ends for estimation and inference and require finite input with magnitude at most two. The former run is saved in train121_original.log. The new log is training.log. The optimizer now reaches a gradient norm below 2e−8 for all fits. Exact enumeration confirmed 103,194 outcomes and 4,800 derivatives in the probability algorithm.

| Ranking | Precision in top tenth | Difference from old ranking |
|---|---:|---:|
| Largest immediate loss | 62.03% | 0 |
| Fewest recent repeats | 79.24% | +17.21 pp |
| Individual logistic fit | 80.24% | +18.22 pp |
| Marginal from chain model | 79.37% | +17.35 pp |

The extra variables added little to raw frequency for a ranking on recorded trajectories. The chain model reduced joint log loss from 0.3221 to 0.3094 but weakened top-tenth precision by 0.87 points. Keep that distinction in the live test.

In risk37.sh use fresh independent cases, seed 1736294085, order 391857, two draws per family. Include the four previous v36 versions, v27b and v20. Use the same observation counters on the v36d controls and on the new policies. Model updates happen every 8192 attempts, after the first 18 percent and only when at least two observations are present. Unmodified acceptance and feasibility checks apply. Keep all failures at zero.

| Arm | Operation |
|---|---|
| watchearlier | v36d with the new wall guard |
| watchrotary | v36d |
| watchmatch37 | v37 |
| ra | No action after calculating probabilities |
| rb | Rank the weakest tenth |
| rc | Construct the runs that move together |
| rd | Both decisions |
| re | Both with noisy run sizes |
| rf | Both with pair interactions |
| rg | Partial change to the weakest tenth |
| rh | Frequency-only ranking |
| ri | Both and a new active set |
| rj | Estimate the weakest links without history terms |
| rk | Both decisions with an incentive to free stable links |
| rl | Move longer runs by reducing the break fraction |

Use separate paired comparisons for each intervention and the predeclared contrasts in risk37.sh. Report accepted repairs, total entries, and scores before and after the two final optimizers. Validate any selected candidate anew in compact form.

## Outcome relative to the submitted v36d

In [the matched comparison](../../results/v37/risk37_primary.md), each of the 11 policies using the predictions scored below v36d. The closest, re, was −0.0220 per 25 with 95% interval −0.2457 to +0.1829. The diagnostic ra, whose predictions had no influence, was +0.1311 with 95% interval −0.1275 to +0.4225 and tied on 12 of its 50 cases, winning 19. This is a useful check on how much variation to expect even without changing the choice rule. The effect of using both predicted choices compared with computing scores alone was −0.2764, including −1.0699 from quality, +0.7279 from cost and +0.0656 from risk. A classifier identifying disappearing links well on saved paths has not justified steering the live solver. All 1,100 outputs passed.
