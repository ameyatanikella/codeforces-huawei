# How v43 chooses links

[Readable source](../../sources/unreleased/solver_v43.cpp) · [Diff from original v38](../../experiments/v43/relative_to_original.diff) · [Reproduction](../../experiments/v43/README.md)

The extra pass in [v42b](../analyses/v42b_analysis.md) improved one of 125 local routes. In v43, link selection changes during the main search. The [original v38](../../../versions/compact/v38_original.cpp) supplies the input reader, graph, initial orders, feasibility checks, move evaluation, acceptance rule and final search. A single core handles every route. v43 uses no case identifiers or judge scores in its logic.

## Placement costs

Consider moving agent u to a cut k in the current order. Write O(k) for the sum of output lengths before the cut and P(k) for the sum of input token prices. The part of u's bill that changes with the cut is

```
O(k) × input_price(u) − P(k) × output_length(u).
```

The contribution of u itself cancels when the cut passes its old position. v43 clamps proposed slots to a range estimated from the window and current positions of the direct predecessors and successors. It adds a charge for distance from that range and a smaller charge for moving away from the current position. When the range is empty it uses the current position as its anchor.

For each agent, subtract its minimum cost and store the smallest remaining charge in each of 16 bands of positions. Shift the bands by one slot for the receiving endpoint of an edge. For link u → v, take the cheapest sum over bands where the endpoints could meet. A wide band can conceal incompatible placements. These costs serve only to rank proposals. The [independent check](price.log) removed and reinserted individual agents and recalculated the whole bill. It tested 2,600 profiles and 108,120 pair charges, including the quantization error and capped charges.

## Competition for endpoints

A tempting edge may require taking the only good successor of another agent. v43 estimates that competition with six alternating row and column updates on a nonnegative matrix of possible joins. Start from v38's endpoint prices. The exponent of each matrix entry uses the link's quality less risk, placement costs, a discount for keeping the current link, and the two existing endpoint prices.

```
K[i,j] = exp(clipped_net_reward[i,j] / temperature)
a[i]   = 1 / (0.05 + sum_j K[i,j] × b[j])
b[j]   = 1 / (0.05 + sum_i K[i,j] × a[i])
```

The implementation drops scaled values below −14 and caps them at 10. The 0.05 offset allows unused capacity at the ends of a path. Starting with b equal to one, these updates estimate how much demand there is for each endpoint. The price changes by −0.8 × temperature × log(scale). A small scale makes a contested endpoint more expensive. The [reference calculation](assignment.log) used a transposed matrix and separate loops, checking 24,480 endpoint prices.

On routes with at least 50 agents during the soft-window phase, the first update becomes due at 12% of the walk. The next is due 25% of the walk after each update, stopping before 92%. The solver refreshes incoming and outgoing lists and their proposal tables. This is an approximate matching calculation. It does not enforce a connected path or replace the scorer. A later move still has to meet the normal checks to become the saved answer.

## Other approaches tried

* A population of two to four routes shared proposal history. A child inherited the order of the agents in a receiver interval from another route. At each exchange the solver charged positions at current prices and could copy a leading route over a weak one. The three population settings on the first screen each lost to the control.
* An ejection chain kept a run outside the current partial order. It could insert that run at a gap or displace a different run and keep going. The exact move check [replayed 1,800 small and 1,800 large chains](ejections.log). It checked 52,590 closing placements and 51,883 open placements on the small cases. The base variant made 3,111 accepted multi-step moves on the 25-case screen, yet lost 0.1394 points per 25 to original v38.
* A separate experiment adjusted prices for the capacities of the 16 bands. It ranked links by the overlap of the resulting slot distributions. [Independent calculations](transport.log) verified the placement profiles and overlap penalties. This method stayed separate from the frozen candidate.
