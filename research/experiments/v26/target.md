
## How big a route change would close the gap

Write the log-score change on each case as

    log((Q+Gnew)/(Q+Gold)) + (Cold−Cnew)/B + 0.002(Eold−Enew).

A uniform log improvement of 0.0030015138 on all 25 cases scales 911.2607294460 to 914. That corresponds to any one of the following changes if the other two factors are fixed.

- A reduction in token cost of 0.300151% of the budget on every case
- A reduction of 1.500757 in cumulative risk per case
- A 0.300602% increase in Q+G on each case

The needed gain is 0.109571 points per case on average. A nonuniform combination is also possible. In that case the exact test is to sum the previous case score times expm1 of its log improvement. The score alone cannot identify which factor is limiting on a hidden instance. The uniform equivalents describe the size of the target and do not establish that every test has that much headroom.

## Reproducing the results

From the extracted archive run `bash research/experiments/v26/replay.sh`. It rebuilds v26 and v26b, checks the samples and small optima, verifies the saved default-time orders, recreates the mirrored inputs and checks the mapped scores. The `all` argument also redoes both move censuses, timing comparisons and the component experiment. The replay defaults to two workers. Use an isolated directory since rerunning experiments regenerates result files. Timed scores vary. The development scripts and raw screens are included for inspection. Their historical scratch inputs come from the v25 generators. Both posted official runs were added to the score history as groups of 25 tests. No submission was sent.
