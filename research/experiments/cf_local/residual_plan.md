# Optional diagnostic for level error after the first audit

The precommitted choice between the first physical model and the assignment model remains unchanged. The first independent score audit showed that, for v27b, the first physical distribution reduced mean absolute profile error from 1.6823 to .7134. However, a single profile contributed a bias of −7.74 and the total bias was −11.48. Its paired change estimates were also poor. This motivates testing whether a profile's mean historical score lies within the attainable range before choosing the physical parameters. All post-audit analyses are exploratory.

In the original training data, fit the mean level of v20 from archived historical v20 runs on the four siblings of every mix03 configuration. Freeze the order cost and quality for this estimate only. If a multiplier of the reference budget changes from b to s, an individual score A becomes

    A × exp((C/B) × (1 − b/s)).

The mean over the four predictions is a nondecreasing function of s. Use bisection over the original admissible parameter range [1.003,3.4]. Add a penalty for residual log error after the best feasible scaling. Include uncertainty from sibling variation. Do this for every profile in the same way, without any result after v26b. See fit.py for the original criterion and repeat penalties. Hold the resulting physical parameters fixed across all siblings. Never use a solved order to change the budget of a generated instance.

Use 100 new samples at seed 9530410141 and common execution shuffle 223117. Measure the three standard controls and v36, v36b and v36c on both this new distribution and the deployed one. Score each output as usual. Report profile errors, total bias and paired response error together. Avoid treating improved absolute level agreement as evidence for improved ranking. The model is an optional sensitivity test. Do not overwrite either locked distribution.

The later v36d test release is included in the two prospective checks along with v36c. Use their original compact files in the experiment directory. Neither new result enters fitting. All subsequent score comparisons preserve the originally chosen law, the separately fitted alternative and the conditions for each.
