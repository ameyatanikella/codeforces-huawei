# Pricing scarce positions and precedence gaps

## Question

Two jobs can both prefer the same rank because the ordinary slot curve optimizes the other jobs separately. If one of those jobs also unlocks many valuable successors, a low price for waiting can be misleading. A prerequisite moved later delays every downstream input that depends on it. The experiment reassigns some of that cost to the prerequisite and recomputes the entire placement curve before the walk.

[Correa and Schulz, Single-Machine Scheduling with Precedence Constraints](https://web.mit.edu/schulz/www/epapers/cs-mor-2005.pdf#page=3), p. 1007, eqs. 1–2, express weighted completion time using binary pairwise orders and distinguish the transitivity constraints involving a forced pair. Here job i has duration Oᵢ and weight Pᵢ. The difference between weighted completion time and the order-dependent part of the token bill is the constant sum of OᵢPᵢ. Real schedules also incur prices for entering with an initial context and for the output of each job. Those prices are independent of the order. Gain, risk, positional windows and budget make the scheduling special case insufficient on its own.

## Exact identity

Let Sᵢ be total previous output, tᵢ the zero-based position. For any direct prerequisite a before b, Sᵦ − Sₐ − Oₐ is nonnegative. Take a multiplier λₐᵦ ≥ 0. Give each job a signed rank multiplier hᵢ and let rᵢ be its latest allowed position for hᵢ ≥ 0 and earliest otherwise. Define P′ᵢ = Pᵢ + outgoing λ − incoming λ.

The variable bill equals the sum of four parts on every legal route.

1. Sum over ordered pairs i before j of OᵢP′ⱼ + hⱼ.
2. The constant sum of λₐᵦ Oₐ, less the sum of hᵢ rᵢ.
3. The nonnegative sum of λₐᵦ(Sᵦ − Sₐ − Oₐ).
4. The nonnegative sum of hᵢ(rᵢ − tᵢ).

Removing the last two terms and minimizing each free pair independently gives a lower bound. Fix pairs required by precedence or disjoint windows. At zero multipliers this is the sum of the cheapest pair orientations. For arbitrary multipliers the gap is exactly the sum of the last two terms plus the excess of every free pair above its minimum. This identity survives output lengths of zero without divisions by a job's output.

## Search

Start with zero multipliers. Use a gradually sharpened linear approximation to a step function for the probability of putting i before j. Compute the expected position and earlier output of each job with these pair proportions. Update the rank multiplier by a step proportional to the expected position outside its window, using the proximal update for the two slopes of the window. Increase the multiplier of each violated output gap, project to nonnegative values and adjust the input weights. Retain the iterate with the highest unsmoothed bound. These iterations are a heuristic for choosing multipliers. The lower bound itself needs no convergence assumption.

For incident pairs of a job u, sort the charge differences for placing v before u. Adding the next lowest difference and subtracting the slope hᵤ of its position slack gives the next entry in a convex array. Center each array at its minimum. Use the best sum at consecutive positions to price an adjacency. As in v36d these separate incident preferences can conflict. The resulting adjacency score is a proposal heuristic. The exact bound above applies only to the bill computed over all pairs. All actual orders are still charged the original prices.

## Test

Run ordinalpanel.sh from the neighboring v36 folder. The [implementation](ordinal.inc) is checked against [enumerated schedules](check_ordinal.inc) and a complete scan of each admissible adjacency position. Use two new draws per modeled family, seed 7318965158 and shuffle 524611. Compare with the exact v36d submission, the instrumented control and zero blending. Inspect the contribution of rank versus precedence, full versus partial slack, and short versus long price optimization. A higher bound is useful only if the final matched scores increase. Log the initialization time and reject schedules losing over 5% of repair entries.

## Results

The [reconstruction test](checkordinal.log) verified 23,794 schedules and 1,624,462 adjacency minima in both modes, including 46 instances with tighter bounds. All 850 [modeled runs](../../results/v37/ordinal37_primary.md) passed. The main configuration gained 0.0811 per 25 against v36d, close to +0.0836 with the price correction disabled. Removing precedence multipliers gave +0.2552, of which quality, tokens and risk contributed +0.0819, +0.1239 and +0.0495. Its family interval spans −0.1204 to +0.7436. The observed winner may be noise. Four update steps gained +0.2300 with −0.0315 on cost. The [component contrasts](ordinal37.log) did not show a reliable benefit from adding precedence prices. Use rank pricing as a separate control before trying more expensive bounds.
