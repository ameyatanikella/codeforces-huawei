# Pricing a link by its best reachable completion

[Weiss and Taskar, Structured Prediction Cascades](https://proceedings.mlr.press/v9/weiss10a/weiss10a.pdf#page=3), Section 3, use the maximum score attainable under a fixed local choice to guide pruning. A routing analogue scores each proposed link by the best complete path that includes it. The [previous local extension test](../v36/margins.md) asked whether an archived suffix could complete a newly explored prefix after the main walk. Here the path scores change the choices made during the walk itself.

For example, observe 1 2 4 3 and 2 1 3 4. Both visit the set {1,2}, so the prefix graph also permits 1 2 3 4. Give 1 → 2 and 3 → 4 gain 99, 2 → 4 gain 96 and 2 → 3 gain 75. Give 4 → 3, 2 → 1 and 1 → 3 gain 10, with other gains and risks zero and all agent costs identical. The two seen paths earn 205 and 119. The unseen path earns 273 even though the proposed 2 → 3 looks 21 units worse than 2 → 4.

## Computation

Periodically sample positions from the same live history and include the current order. Each recorded transition adds one agent to a prefix set. The job and the output of its preceding set determine its exact variable token charge. Include its current positional charge. Linearize quality with the slope of the current log score and include the risk term. If e emits u, let c(e) denote its token and window charge. The reward for consecutive emissions is w(u,v).

- F(e) is the largest score ending at e. Maximize F(d) + w(d,u) over the edges d entering its source and subtract c(e).
- B(e) is the largest remaining score following e. Maximize w(u,v) − c(f) + B(f) over the edges f leaving its destination and emitting v.
- For every link u → v take the largest F(e) + w(u,v) − c(f) + B(f) over consecutive transitions with these labels. Subtract this from the best complete score to obtain a regret.

The [implementation](credit_paths.inc) maps this regret to an exponential bonus on the existing preference list, recomputing from the current prices at each refresh. The history graph can contain routes with soft window violations or over-budget paths. The regret cannot establish infeasibility and never changes the true acceptance test. The [independent test](check_credit.inc) explicitly enumerates the small paths with ordinary bitsets and charges the price for each ordered pair. The [timing panel](../v36/creditpanel37.sh) compares the ordinary v36d, idle setup, direction, scope, number of observations, and reward for uncertain links.
