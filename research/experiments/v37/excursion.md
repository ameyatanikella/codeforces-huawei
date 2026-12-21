# A single search with thermal excursions

The [distance study](../../results/v37/headroom.md) found long cycles of changed links between competing answers. Requiring every change in a long sequence to be favorable is too restrictive. Allow many proposed changes to be evaluated as a whole, retaining a single evolving assignment. Save just the starting permutation. No agreement between two separate solutions is required.

The [implementation](excursion.inc) changes temperature across a trial and compares the resulting route to its starting point. An endpoint decision first raises the temperature by a factor of 1.54 for 28% of the trial, then lowers it to .78 of the starting temperature. The default trial lasts 8,192 proposals. An alternative uses a geometric rise to 1.54 and a symmetric fall back. A second alternative executes the temperature cycle and accepts the result unconditionally. The disabled build never opens a trial. A separate arm keeps the same temperature and still decides whether to retain the net change.

## Comparison

For every checkpoint j use the same evaluation Fⱼ from the original log quality, true token bill at the starting price, true risk, and the starting coefficient times the full current window charge. The ordinal position multipliers are fixed within a trial. All intervals are powers of two dividing 65,536, and the outer decision precedes any multiplier refresh. The actual proposals keep their existing adaptive parameters.

Let β be the starting inverse temperature, βⱼ the value applied to transition j. The endpoint score is β(Fₘ−F₀). The path statistic is

    sum over j from 1 to m of (β−βⱼ)(Fⱼ−Fⱼ₋₁).

Collecting terms by F gives the sum of adjacent temperature changes times the intervening checkpoint scores, including the initial and final transitions to or from β. The [independent test](check_excursion.inc) computes this second expression directly and verifies every restoration against a complete recomputation. An exponential draw scaled by the square root of agent count controls decisions on a net loss.

The search rebuilds state and charges from the original permutation if the trial is discarded. Valid records and observed history remain available on either outcome. No intervention modifies an actual score. An unfinished trial at the wall deadline takes the original legalizing exit. These implementation choices and the proposal asymmetries preclude a claim of exact sampling.

## Panel

Use excursionpanel37.sh in the neighboring v36 folder. New seed 4729103689, shuffle 731581, two draws for each of the 25 profiles. Compare against the submitted v36d and the disabled implementation. The temperature-only and decision-only controls distinguish simple variation in heat from the ability to leave a successful trial in place. Record the number of endpoint changes, changes exceeding 20 links, net temperature-scaled gains and losses, and throughput of chainStep. Reject a setting that fails the repair-rate test or buys gain by giving up too much token economy. A useful intervention must improve the completed legal orders.

## Findings

The [two reconstruction runs](checkexcursion.log) agreed on 2,232 paths including 880 restorations. All 850 [timed results](../../results/v37/excursion37_primary.md) passed. The main test lost 0.0362 per 25 against v36d. It received 99.39% of the instrumented control's repair calls. Raising the time spent on excursions to every opportunity lost 0.40138 against the main setting with an adjusted paired p value of 0.01285. A shorter excursion had an observed +0.1703 advantage over v36d, with a broad family interval from −0.1505 to +0.5571. These results do not support routinely interrupting the walk.
