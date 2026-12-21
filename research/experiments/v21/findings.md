## What changed in the search

v21 retains the v20 parser, graph propagation, scheduling seeds, small-instance routines, budget repair and an annealing trajectory. The move generator and the way it combines good orders have changed substantially. All phases run on one thread. The executable reads the instance alone. It uses no historical slot, file name, trained network or estimate of the generator seed.

### 1. Exact cost of exchanging two separated blocks

Write `V(X) = (sum O, sum pin)` for a sequence X. The order-dependent cost is the sum of `O[u] × pin[v]` over u before v. Every output cost and the contribution of the original request are constant. A move from X M Y to Y M X therefore changes cost by

```
ΔC = det(V(Y), V(X)) + det(V(M), V(X)) + det(V(Y), V(M))
   = det(V(M) + V(Y), V(X) + V(M)).
```

The middle self-term vanishes. Four prefix differences and two products suffice. The four link changes are two pairs of crossed cuts. Nothing inside X, M or Y reverses. Equal block lengths preserve every position in M. This lets the solver cross a region of tight windows without shifting that region. The proposal still tests crossing precedence arcs, moved endpoints and the budget.

### 2. Scarce incoming and outgoing edges

Each agent needs at most one predecessor and one successor. A highly ranked link can take away the only useful destination of a different agent. Four alternating passes estimate this loss from the best and second-best compatible outgoing and incoming alternatives. They guide the 24 candidate arcs, the preferred direction of a move and which weak edges to revisit. A 32-entry quantile table and a packed matrix speed up the proposal loop. The search can temporarily displace an agent slightly outside its interval. Only feasible orders may become the incumbent. The actual score uses every directed boundary and the integer cost.

### 3. Combining two routes in either direction

The search archives up to 96 snapshots. Given two precedence-respecting parents A and D, the placed set is the union of two prefixes. Every predecessor of a member is in that set. Consuming the next unused element from either parent preserves this property. Prefix lengths and the side of the last move determine the accumulated output and last agent, so a dynamic program can merge different histories. The implementation restricts the index difference to 72 to fit the time limit.

Reversing the order, transposing the links, mirroring the windows and exchanging O and pin preserves every ordered pair product. The reverse pass omits the constant base cost. It can find combinations missed by the forward pass. Either direction reconstructs a normal order for scoring.

### 4. Combining touching moves

A second dynamic program joins unchanged intervals, block rotations and separated exchanges. It records the last original endpoint after each completed prefix, so even two touching moves pay the shared link exactly once. The two programs use the tangent of log(Q+G) to guide the search and check the complete candidate with its actual budget and score. Pruning, a single linearized label, the time bound and the limited move sets prevent a global optimality guarantee.

## Research trail

All twelve matching PDF files opened locally, totaling 324 pages. For eleven I extracted the page text, then examined the relevant methods. The first was a scan. I rendered all 35 pages and inspected its algorithm pages visually. Page numbers below are PDF page indices. The right column describes my interpretation or an experiment. Several of the original problems allow dropping agents, changing the graph or using a learned model. Here every agent is mandatory.

| PDF and pages examined | Mechanism that informed the work |
|---|---|
| Asymmetric Distributed Constraint Optimization Problems, 17–20 | ACLS and MCS-MGM account for effects on neighbors. A new directed link displaces its previous user. Both sides enter the price estimate. |
| 0488, Distributed Optimization with Total Constraints Over Multi-Agent Networks Without Aggregator, 3–5 | Aggregating local resources on a tree suggested keeping summaries for groups of agents. Here the sufficient summary for cross-block cost is a pair of integers. |
| AAMAS tutorial Part I, slides 62–67 and 86 | DPOP passes utilities and reconstructs values. The recombination states retain the boundary information needed for exact continuation under the surrogate. |
| Graph Based Optimization for Multiagent Cooperation, 6–7 | Constrained edge and node marginals in the M-step motivated alternating updates at the two ends of a candidate link. The price update is heuristic. |
| Shorinwa et al., Distributed Optimization Methods for Multi-Robot Systems, 4, 7–8 | Consensus and dual penalties informed experiments with temporary price pressure. Continuous convergence results do not carry over to permutations. |
| Multi-Agent Collaboration via Evolving Orchestration, 4 | Trajectory reward suggested feedback between the best snapshots and the search operators. Frequent feedback was unconvincing. |
| 2608.12921v2, 4–6 | The edge-removal intervention motivated asking what alternative is lost when one incoming slot is occupied. There is no fitted causal model. |
| 2510.07799v2, 4–6 | Proxy-guided ranking in graph generation informed the separation of cheap candidate ordering and final scoring. |
| G-Designer, 5–6 | Sparse structures near an anchor suggested a small candidate graph augmented by observed links from earlier good paths. |
| 2502.10226v1, SALDAE, 4–6 | Paths between old and new coalition structures inspired a bridge between two archived orders. The union-of-prefixes recurrence is specific to this routing objective. |
| 3834-15752, A Multi-path Droplet Routing Protocol for Digital Microfluidic Biochip, 3–4, 6 | A cache of detours informed the alternate directed successor experiment in round 4. |
| Gu et al., Self-Reconfiguration Planning for Deformable Quadrilateral Modular Robots, 4–6 | The virtual candidate graph and subsequent dependency checks suggested separating cheap move screening from exact crossing-arc checks. |

### Other sources checked

I traced [PARCO's policy](https://github.com/ai4co/parco/blob/a118c704/parco/models/policy.py), [decoder](https://github.com/ai4co/parco/blob/a118c704/parco/models/decoding_strategies.py) and [conflict handling](https://github.com/ai4co/parco/blob/a118c704/parco/models/agent_handlers.py). The handler sorts competing actions, masks duplicates, substitutes actions and restores agent order. For a single chain the analogous conflict is two predecessors seeking one successor. Pricing displaced alternatives is cheap enough to use throughout the search. No weights or Python runtime are required. I did not train or benchmark the PARCO network.

- [Sidney, Operations Research, 1975](https://doi.org/10.1287/opre.23.2.283) on precedence and linear deferral cost, and [Congram, Potts and van de Velde, 2002](https://repub.eur.nl/pub/12330) on dynamic programming over combinations of scheduling moves.
- [Glover on ejection chains](https://doi.org/10.1016/0166-218X%2894%2900037-E) and [Rego, Gamboa and Glover on the asymmetric TSP](https://leeds-faculty.colorado.edu/glover/469%20-Traveling%20Salesman%20-%20Doubly%20Rooted%20Ejection%20Chain%20ATSP_Final.pdf) informed the experiments with directed exchanges and follow-up moves.
- [Partial neighbor search](https://probability.ca/jeff/ftpdir/PNSopt.pdf), [Prokof'ev and Svistunov on worm algorithms](https://pubmed.ncbi.nlm.nih.gov/11690196/) and [Boettcher and Percus on extremal optimization](https://doi.org/10.1103/PhysRevLett.86.5211) suggested sampling only some moves and following a weak link after it migrates. The search is heuristic and makes no claim of equilibrium sampling.
