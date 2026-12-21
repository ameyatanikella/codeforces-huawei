# Counting how many groups cross a cut

[Elizalde, The X-class and almost-increasing permutations](https://arxiv.org/pdf/0710.5168#page=2), Definition 2.1, limits how many entries from beyond each prefix can appear inside it. Their count equals the number of earlier entries still missing. An agent can move hundreds of slots while this quantity stays small. The change from 1 2 3 4 5 6 to 6 2 3 4 5 1 has height one and maximum displacement five.

## Observations on saved orders

Take the 646 verified local improvements over archived starting orders used in [the earlier coverage study](../v36/support120.md). Count each distinct improvement once and weight by its actual gain. Let a piece be a maximal run of consecutive original positions still together in the changed order. Replacing each run by its rank in the original gives a permutation of those pieces. For each threshold, count what share of the gain is reachable when the entire permutation respects that threshold.

| Threshold | Crossing agents | Crossing pieces | Maximum piece displacement | Maximum agent displacement |
|---:|---:|---:|---:|---:|
| 1 | 0.12% | 1.26% | 0.09% | 0.02% |
| 2 | 1.24% | 12.01% | 0.16% | 0.02% |
| 4 | 14.32% | 82.05% | 1.22% | 0.02% |
| 6 | 43.22% | 100.00% | 3.17% | 0.24% |
| 8 | 74.21% | 100.00% | 6.33% | 0.32% |

The [measured pieces](almost_layout.csv) are known after seeing each changed order. The algorithm must guess cuts before solving. These numbers describe a class of permutations and are optimistic for a solver whose own partition can differ. In particular, the observations come from other bounded searches. They do not imply the global optimum has low height.

## Regional search

At a step choosing the next piece after k pieces, let A contain the unused pieces. Count their intersection with original ranks 0 through k. Subtract one if the proposed piece lies in this range. The result is the height after the proposal. One bit intersection and population count suffice per parent. Admit missing earlier pieces even if the outgoing preference list omitted them. A cap and a ranking price control expansion into high crossings. Check deadline, precedence and full token cost as in the ordinary regional search. [heightpanel37.sh](../v36/heightpanel37.sh) exercises the formula against direct counts and the identity relating the accumulated height to half the total absolute displacement. Compare these settings for the same 325 ms on each archived start.

## Additional prefix sets during the history search

Let P be the incumbent prefix at slot k. Any recorded prefix S from this single trajectory has a deficit L = P ∖ S and surplus R = S ∖ P. They have the same size. For each cut, build small lists of distinct deficits and surpluses by size. Combine one of each with equal sizes to form (P ∖ L) ∪ R. Each proposal has exactly k jobs. This can produce a previously unseen prefix. Original sets remain in the graph.

The incumbent and sampled prefixes all satisfy prerequisites. Left-to-left dependencies hold because membership on the left is inherited from one ideal. Right-to-right dependencies hold by the other ideal. A dependency from the right to the left contradicts P being an ideal. Only a missing left job required by a selected right job can break feasibility. Check every such edge before admitting the set. The existing graph checks each time window when it advances one slot and verifies the entire schedule and true score before commitment. Capacity and time can prune alternatives. The matching hashes serve only to suggest candidates.

For example, use 1 2 3 4 as the reference and 1 3 2 4 and 4 2 1 3 as samples. At slot two the first sample lacks 2. The second brings 4 forward. Together they permit the new set {1,4}. Then 1 4 2 3 becomes reachable. Its three-position set already occurred. The scores in [the reconstruction test](check_zip.inc) make it the unique best ordering. Compare with the ordinary v36d graph on the same saved trajectories, counting its extra cells, time, improvements and overflows. Use [zippanel37.sh](../v36/zippanel37.sh) and [the implementation](zipper.inc).
