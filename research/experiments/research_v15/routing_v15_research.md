# V15 research | Can a new search mechanism clear 914?

**Recommendation. Keep the current solver as the reference.** Moving a temporarily discounted link through the route gained **0.0626%** on a two-second holdout. The independent default-time comparison was **−0.0039%**. The most useful mathematical result was a tighter upper bound on all 48 development inputs. A gain of **0.7580%** is needed to reach 914 from the best recorded submission. None of the experiments establishes an improvement of that size. All new scores here come from local synthetic inputs.

## How large is the gap?

I recomputed the totals in `official_results.csv`. V13's repeat leads at **907.1241806318**, V14 scored **906.9214654262**, and the sum of the best result per test over the recorded submissions is **908.4030555759**. The deficits to the user-supplied 914 are 6.8758 and 5.5969 points, respectively. The last number compares against a hypothetical selection made after seeing the scores. It does not bound what a new solver can achieve.

For a fixed instance the score is proportional to the exponential of

\[
F=\log(Q+G)-0.002E-C/B.
\]

A uniform increase of 0.00755122 in F would take 907.1242 to 914. Holding the other terms fixed, this is equivalent to reducing risk by **3.776 units per case**, saving **0.7551% of budget B** per case, or raising **Q+G by 0.7580%**. These are separate scale comparisons. Gains can be concentrated on fewer inputs. If half of current points improve and the rest remain unchanged, the improving half needs roughly 1.516%.

The experiments use V14 as the code baseline since it includes V13's main search plus a final chain search. Reaching 914 directly from V14 needs approximately 0.7805%. No official inputs were available, and no submission was made.

## What survived equal-time comparisons?

All differences are changes in the sum of points relative to the corresponding V14 build. Hard and planted each contain 24 instances with 400 or 500 agents. The holdout uses new instance seeds, two solver seeds, and two seconds of process CPU per run. Results are averaged across solver seeds before comparison. The intervals are paired percentile bootstrap intervals from 20,000 resamples of instances within the two suites.

| Two-second holdout | Hard | Planted | Overall | 95% interval, overall | Wins |
|---|---:|---:|---:|---:|---:|
| Moving discounted link | +0.1528% | −0.0240% | **+0.0626%** | −0.0074% to +0.1340% | 27/48 |
| Same walk, no discount | −0.0045% | +0.0180% | +0.0070% | −0.0523% to +0.0645% | 28/48 |
| Adaptive risk exchange | −0.0269% | +0.0299% | +0.0021% | −0.0540% to +0.0582% | 26/48 |

The discount gained 0.0557% directly against the matched walk without it, with interval −0.0151% to +0.1266%. The hard-suite gains against V14 were +0.1587% and +0.1469% on the two seeds. The suite split is exploratory. The 24 hard instances use 12 parameter settings, and the 24 planted instances use four. These intervals describe variation across the tested instances, with limited coverage of generator families. They do not estimate uncertainty on the leaderboard.

**Independent check at the default limit.** I compiled the compact gap prototype, then ran it and V14 with the original default timing and seed 12345 on a third batch of 48 inputs. It won 29, lost 18 and tied one. Total points fell from 1,958.480 to 1,958.402, a change of **−0.0039%** with 95% interval **−0.0891% to +0.0759%**. Hard changed by −0.0058% and planted by −0.0022%. The early hard-suite advantage did not repeat. These runs changed both input seeds and budget, so they do not identify the cause. All 96 routes passed the scorer. The compact file is a reproducible experiment, and I would keep it out of the final submission.

## The strongest new idea borrows from statistical physics

Prokof'ev and Svistunov's [worm algorithm in Physical Review Letters](https://pubmed.ncbi.nlm.nih.gov/11690196/) changes closed configurations by moving the ends of an open path. Glover's [alternating-path search in Discrete Applied Mathematics](https://www.sciencedirect.com/science/article/pii/0166218X9400037E) gives a complementary routing perspective. The algorithm here is a new optimization heuristic inspired by those ideas. Neither paper evaluated this contest.

A directed block rotation replaces three links. An excellent new connection may immediately create a bad one elsewhere. V14 prices all three at once. The experimental search carries one weak connection forward, then tries to repair it in the next step. This lets the algorithm cross an intermediate loss while continuing to track the complete route.

1. During the main search, pick a source from V14's high-regret set. Mark its outgoing link as the gap. The permutation always remains complete.
2. Propose a rotation that fixes that source's outgoing link. Mark the weaker of the two other new internal connections as the next gap. Skip a missing endpoint. Suppress immediate restoration of the displaced successor at that source.
3. Let \(w(a,b)=S_{ab}/(Q+G)-0.002R_{ab}\). Add \(w(\text{old gap})-w(\text{new gap})\) to the ordinary search delta for the internal move. This is a local approximation. The stored gain, risk and token cost stay exact.
4. After up to 128 proposals, apply an acceptance test to the complete end state under the current search weights. If rejected, restore the best intermediate prefix, including the starting state. Every feasible incumbent competes using the original score. The temporary discount never affects output scoring.

This runs every 512 ordinary iterations after 18% of the main anneal, for N ≥ 100 and fewer than 3N precedence arcs. The inner temperature is 0.72 times the current temperature. The moving gap averaged **0.938 accepted steps per excursion** versus **0.299 without discount**. About 9.32% and 9.02% of excursions respectively beat their starting search value at some point. Most of the extra mobility does not turn into durable gains. V9's ejection chain used an ordinary score during its search and kept the best prefix. Carrying a discount and sometimes retaining a worse end state are the key differences here.

## Crossover has a structural bottleneck

I generated four independent one-second V14 parents per input, producing six pairs on each of 48 inputs. For each pair I computed the best feasible child in several restricted families, including the option of retaining the better parent. All candidates face the exact cost, budget, positional windows, precedence and nonlinear objective. These are optimistic ceilings for the named families on these parents. They give crossover unlimited offline time.

| Child family | Pairs beating the better parent | Aggregate lift over the better parent |
|---|---:|---:|
| Either parent's directed links only | 24/288 | +0.00759% |
| Either parent's position for every agent | 25/288 | +0.00622% |
| Parental links or one new directed link | 39/288 | +0.01157% |
| Parental links or one two-cycle reconnection | 31/288 | +0.00942% |
| Best of the three link-based families | 43/288 | **+0.01249%** |

On the two disjoint pairs per input, two half-length runs selecting the better parent lost 0.0242% against one two-second run. Including the best of all three link-based families still lost 0.0102%, before charging a single microsecond for constructing the children. This says little about a full genetic algorithm with mutation, local search and population replacement, as in [Nagata and Kobayashi, INFORMS Journal on Computing](https://doi.org/10.1287/ijoc.1120.0506).

### Why the enumeration is exact

Close each path through a dummy agent. Let A and B be the two successor permutations. On every nontrivial cycle of \(A^{-1}B\), choosing one row from B forces the next row to come from B too, since its A destination was just taken. Each cycle therefore supplies one binary choice. Different cycles are independent for the assignment constraint alone. Connectivity, precedence, windows and token cost couple them again. This is the distinction missed by a simple component-by-component optimization. The approach builds on [Merlevede and Troein's edge-transmitting recombination preprint](https://arxiv.org/abs/2005.01113).

- **Strict links.** Of 178,260 assignments, only 2,659 were single paths. Just 793 were valid, including the parents. In 200 of 288 pairs there was no third feasible path. For position crossover, 23,467,860 of 28,969,392 assignments were valid, yet just 54 individual children beat the better parent. Feasibility alone cannot explain the plateau.
- **Exactly one new link.** Consider the union of the two parental matchings as a bipartite graph. Every connected component has the same number of sources and destinations. One outside link cannot move between components because that would leave an imbalance. Within a cycle of length m it must close one consecutive run of B choices, with A choices elsewhere. There are m possible starts and m−2 nontrivial run lengths. For q nontrivial cycles this gives \(2^{q-1}\sum_i m_i(m_i-2)\) assignments when q is positive. The new search covered **1,177,130,234** such assignments implicitly, pruning early returns, repeated vertices and window violations. Only 7,901 were valid.
- **Two-cycle repair.** Interchanging two outgoing destinations merges two distinct cycles or splits one cycle. To produce one tour from a disconnected parental cover by a single interchange, exactly two cycles are necessary. Removing the dummy leaves a path and a ring. I tried every rotation of that ring in every feasible path gap. This covered 69,270,034 reconnection attempts before window pruning. This family is narrower than unrestricted two-new-link crossover.

For independent verification I enumerated every permutation on 30 small instances, 277,344 permutations total. Counts and best scores agreed with the strict-link, single-new-link and two-cycle algorithms. The 288 pair comparisons reuse parents and inputs, so treat them as descriptive.

## Parallel tempering and adaptive decomposition

The [TSP study by Wang et al.](https://doi.org/10.1142/S0129183109013893) motivated the temperature ladder. [Katzgraber et al.](https://doi.org/10.1088/1742-5468/2006/03/P03018) emphasize travel between the ends of the ladder. [MacCallum et al.](https://pubmed.ncbi.nlm.nih.gov/29584433/) discuss adapting exchanges across more general objectives. I used a simple acceptance-rate controller and measured one-way end-to-end passages. All replicas shared a single processor budget.

After 30% of the main search, three copies evolve separately in blocks of 8,192 proposals. Temperature exchange varies inverse temperature. Risk exchange instead multiplies the risk penalty by \(1-\delta,1,1+\delta\). Neighboring states swap using the change in the sum of the two scaled search objectives, evaluated under both assignments. The spread adapts toward a 30% swap rate. Cooling, biased moves and memory make this an optimization heuristic without an equilibrium sampling guarantee.

| First screen, 1.35 seconds wall time per solve | Relative to V14 |
|---|---:|
| Fork only, no exchange | −0.1819% |
| Adaptive temperature exchange | −0.1867% |
| Adaptive risk exchange | −0.0762% |
| Periodically copy the strongest state over the weakest | −0.1169% |

Temperature exchanges succeeded 35.4% of the time, with median 37.5 one-way passages per instance. The fork-only result was similar. Splitting the budget appears costly in this design. Risk exchange reached 28.8% swaps and median 42.5 passages on holdout, with essentially flat points. This experiment did not test a long stationary ladder, hardware-parallel runs or all forms of decomposition.

A second diagnostic gave each input the best gain, best risk and cheapest cost independently across its four parents. Even that generally infeasible combination gained just **0.5435%** over the two-second reference on this set. Keeping gain and risk together reduced that to **0.2219%**. These numbers apply only to these four parents. A different generator of candidate routes could exceed them.

## A mathematical route forward | Charge adjacent links for the order they force

The [SIAM Journal on Optimization treatment of sequential ordering](https://doi.org/10.1137/0803002) models the path and precedence constraints. The [linear ordering formulation of weighted completion scheduling](https://www.sciencedirect.com/science/article/pii/S0166218X98001437) models the pair costs. The following inequality is my derivation connecting them for this scorer. I have not established novelty in the literature.

Write \(p_i=O_i\) and \(w_i=PIN_i\). Agent i preceding j contributes \(p_iw_j\). For each unordered pair take the smaller cost among directions still allowed by the precedence closure and propagated windows. Add these minima to the fixed input and output costs to form \(C_0\). Write \(d_{ij}\) for the excess of choosing i before j over that pair's minimum, and use infinity for an impossible direction.

If a route contains the link \(a\to b\), every other agent k must be before both or after both. Define its link charge by

\[
t_{ab}=\tfrac12 d_{ab}+\tfrac14\sum_{k\notin\{a,b\}}
\min\bigl(d_{ka}+d_{kb},\ d_{ak}+d_{bk}\bigr).
\]

Drop an alternative from the minimum if k cannot fit on that side of the adjacent pair. Rule out a link if neither side works or the two adjacent positions cannot fit. Dummy edges cost zero.

**Why summing these charges is safe.** For each minimum, substituting the side used by the actual route can only raise the charge. A nonadjacent pair contributes to at most four incident links, each charging one quarter. An adjacent pair contributes half to its own link and at most one quarter to each of two other incident links. Each pair therefore pays at most its actual excess. Hence

\[
C(\pi)\ge C_0+\sum_{ab\in\pi}t_{ab}.
\]

This avoids the double counting that would arise from summing full forced-adjacency penalties. A tangent to the log at any positive \(T\) now gives the upper bound

\[
F(\pi)\le \log T-1+Q/T-C_0/B+
\max_{X\ \mathrm{assignment}}\sum_{ab} X_{ab}
\left(S_{ab}/T-0.002R_{ab}-t_{ab}/B\right).
\]

The assignment can have multiple cycles. The offline calculation uses the same allowed links and the same tangent at the reference route's Q+G with and without the charge. All bounds are evaluated in floating point. On 30 tiny cases the integer inequality held for all 39,458 orders respecting windows and precedence, including those over budget. The numerical bound also cleared the exhaustive feasible optimum in every case.

| Development inputs | Upper bound above two-second scores without charge | With charge | Mean fraction of reference links in the maximizing assignment |
|---|---:|---:|---:|
| Hard | 18.906% | 14.677% | 43.01% → 46.36% |
| Planted | 5.702% | 5.271% | 72.13% → 72.68% |
| Combined | 12.141% | **9.858%** | 57.57% → 59.52% |

The bound tightened on **48 of 48** cases. Its remaining slack includes infeasible cycle covers and incompatible pair choices. It does not show that 9.858% more points are attainable. Link overlap is a retrospective diagnostic against an incumbent and cannot establish optimality.

**The timing test matters.** I then computed the entire charge matrix inside the solver's budget and tried three ways to use it in the main search. All three faded back to the original objective. On the 48 development inputs at 1.5 CPU seconds with seed 723, replacing up to 60% of the search cost term with charges changed points by −0.090%. Adding a fading threefold charge changed them by −0.049%. Replacing just V14's excess early cost weight with charges changed them by −0.081%. All 192 outputs were valid. The cubic table build and extra move arithmetic are included. Better bounds alone do not establish better search.

## The next V15 experiment

**Build a sparse search over new connectors, using the bound to prune partial assignments.** On hard inputs, a median 24.83% of the links in a two-second solution were absent from all four one-second parents. On planted inputs the median was 6.61%. This is a diversity diagnostic. It does not imply that all those links are improvements. It explains why a search limited to parent links plus a single repair is a poor bet.

1. Collect four well-separated snapshots from one search. Cut weak or disputed links, keeping the endpoints of 12–24 fragments. Allow fresh directed joins among all those endpoints. Include the incumbent joins so there is always a feasible fallback. This gives faraway agents a chance to change neighbors in the same move.
2. Treat fragments as jobs. Sum their output lengths and input prices, add the exact internal token costs, keep internal gain and risk fixed, and intersect each agent's shifted window to obtain allowed fragment starts. For an external agent or fragment to come after a fragment, account for its full position length. Recompute pair minima and charges on this reduced problem only. Refreshing a cubic table on 24 fragments costs 13,824 triple visits versus 125 million on 500 agents.
3. Solve the assignment upper bound. If it cannot beat the incumbent, discard that cut set. Otherwise branch on an offending subtour or incompatible join, forbidding at least one edge in each offending pattern across the branches. A connected assignment still needs exact windows, DAG, budget and nonlinear scoring. To keep searching after evaluating one connected path, branch to exclude that path too. Restricting joins or stopping on time limits the scope of any optimality claim. A numerical pruning implementation needs conservative rounding.
4. First measure the best feasible score obtainable from identical saved routes without charging runtime. Stop if even that optimistic comparison gives negligible improvement. Only then compare at equal total CPU against V14 and a control that spends the same time on its usual search.

This differs from V14's beam over consecutive positions. The proposed search works on distant pieces at once, prices the cost of joining them before a complete order exists and creates any number of new connectors. This specific branch-and-bound proposal remains untested. The inequality and the smaller crossover searches have been tested.

## Evidence and limits

The archive contains the generator settings, 240 reference permutations, the scorer, C++ implementations, raw comparisons, analysis scripts, tiny exact tests, and a compact experimental build. The inputs were regenerated with fresh seeds from the project's existing hard and planted families. The third test batch changes seeds again. All are synthetic. The reference build uses Apple Clang with C++20 and -O3. The judge's platform and actual test mix may differ.

I also tried a candidate-batch variant inspired by [Chen et al., Statistics and Computing](https://doi.org/10.1007/s11222-023-10300-9). It samples a subset of moves, perturbs their scores and picks a feasible continuation. Heavy scheduling interference affected this and the high-frequency walk screen. Their raw files are included for debugging. I excluded those screens from the conclusions and used process CPU for the main holdout. The compact experimental source is 65,068 bytes with CRLF. It and an address/undefined-behavior sanitizer build passed 14 smoke cases each. The file is included for research. No new version is recommended for submission.
