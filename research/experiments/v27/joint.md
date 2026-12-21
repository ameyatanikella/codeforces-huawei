## A stronger way to charge for adjacency

A second cost argument uses a shared constraint. For every adjacent pair u then v, any third job k must occur either before **both** or after **both**. Optimizing the slots of u and v independently can give incompatible choices about k. This matters even when the pair itself has an ideal Smith ratio.

Start with a constant C₀. Add the fixed request and output charges. For each unordered pair add its cheaper orientation, unless precedence or disjoint windows force a particular orientation, in which case use that cost. Write E(u,k) for the additional cost of putting k before u and L(u,k) for the additional cost of putting k after u. Use a prohibitive value for a forbidden choice. The extra charges are nonnegative. Define

$$
R(u,v)=2L(u,v)+
\sum_{k\ne u,v}\min\{E(u,k)+E(v,k),L(u,k)+L(v,k)\}.
$$

Add a dummy vertex 0 to join the two ends. Use R(0,v) equal to the sum of L(v,k) for all other k, since the first agent precedes everyone. Similarly, R(u,0) sums E(u,k). On a route including the two dummy links,

$$
 C \;\ge\; C_0+\tfrac14\sum_{u\to v}R(u,v).
$$

To see where the quarter comes from, assign each agent the sum of the actual excess costs on all its incident unordered pairs. This counts every pair twice. Then sum both endpoint totals over the directed links including the dummy. That counts every pair four times. Each R replaces choices about third agents by the best shared orientation, so it can only reduce that sum. The argument does not require symmetric gain or risk.

For a numerical upper bound on the score, choose y equal to Q + G of a positive-scoring reference order. Use the tangent inequality for log at y. Give each real link the weight

$$
S(u,v)/y-0.002 R_{\rm risk}(u,v)-R(u,v)/(4B).
$$

Dummy links have only the last term. Maximize the sum by a bipartite assignment with one incoming and one outgoing link per vertex, permitting disconnected cycles. If the assignment total is A, a numerical upper bound in points is

$$
(100 y / U)\exp\{ A+(Q-y)/y-C_0/B\}.
$$

The assignment relaxes global feasibility. Its gap includes the cost of ignoring connectivity and incompatible choices across distinct pairs. It does not measure the gain achievable in five seconds. The diagnostic uses floating-point arithmetic and is intended for comparative analysis.
