## What changed

I used v39b as the starting point for the new files because its source matches the higher of the two judge reports. Original v38 remains the primary benchmark. Both programs replace the usual large-instance construction, retain the search and finishing code from v39b, and move the start of the cooling schedule. They reserve the older budget-repair paths for difficult starts.

- [Altitude](../sources/solver_altitude.cpp) creates six possible orders by inserting jobs between existing partial prefixes and suffixes. It scans each completed order for profitable single-agent insertions, then begins the main walk 15% into its schedule.
- [Updraft](../sources/solver_updraft.cpp) creates three such orders. During each improvement pass it samples longer ordered groups of agents and scans their legal placements. The walk begins 29% into its schedule.

Each insertion evaluates additional link quality and risk, together with the extra token cost determined by the agents already placed. The prefix and suffix tests check the current partial order. They cannot guarantee a future gap for every remaining agent. The deadline scheduler repairs an incomplete embedding and the solver checks complete orders before scoring. Both versions retain the time limits and memory layout of the reference search.

### Starting scores and final scores

On the [second pilot panel](../experiments/altitude/start2.seed), the six-order prototype improved the mean opening score from 27.1325 to 30.1730 and reduced average setup time from 51.8 to 34.4 ms. The final gain over the two v38 controls was only 0.1010 per 25. On the [third panel](../experiments/altitude/start3.seed), this version gained 0.1597 per 25. The stronger group relocation prototype started at 30.0752 against 27.2869 and gained 0.2520 per 25. These were exploratory builds. The packed builds restore the reference fallbacks for difficult budgets. The development cases include the pilots.

### Other experiments

| Search change | Observed result |
|---|---|
| [Cycles of displaced groups](../experiments/altitude/moves.log) | Short, price-balanced exchanges gained 0.053 per 25. Unrestricted substitutions lost 0.818. |
| [Whole-state history](../experiments/altitude/returnall.log) | Checked cost, gain and risk before charging a return. A strong penalty lost 0.282 per 25. The first diagnostic crashed after taking a rejected repair beyond depth zero. The corrected version rejects it immediately. Neither packed solver includes this experiment. |
| [Predecessor sampling](../experiments/altitude/directions.log) | Five choices for the direction and price of a repair failed to beat v39b on the 12-case pilot. |
| [Variable repair width](../experiments/altitude/fast.log) | Shorter early repairs increased the number of proposals by about 26% and lost 0.026 per wide case. |
| [Separate temperatures for each agent](../experiments/altitude/heat.log) | Four of five combinations of local mobility estimates scored below the v38 pair mean on the wide cases. |
| [Dynamic prices](../experiments/altitude/arc1.log) | Updated a sparse directed assignment around the current route. All four options lost on the wide cases. |
| [Changing effective scheduling windows](../experiments/altitude/slack.log) | All but one setting lost. Temporarily shrinking wide windows by three slots gained only 0.038 per 25. |
