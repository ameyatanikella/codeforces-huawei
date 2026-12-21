# Research toward 930: coordinated neighborhood repair for collaboration routing

Prepared December 9, 2026. Baseline: `solver_v3_1.cpp`, SHA-256 `ba40a8e9270ca02fc467da65551ee33659e3e5d6b3218b867cd4d4e55ff5752d`.

**The most useful connection is between your routing problem, weighted single-machine scheduling, and resource-constrained dynamic programming, with neighborhood selection borrowed from multi-agent path repair.** The resulting direction is to select a related group of agents or fragments and optimize their placements jointly, preserving several cost/gain/risk tradeoffs. This addresses concrete restrictions in v3.1. I implemented and checked a small repair kernel, but its preliminary performance is nowhere near evidence of 930. The official baseline remains 888.1459685; the production source is unchanged.

The work reviewed the current and archived handoffs, version notes, calibration README, all seven sweep CSVs and their settings, official results, upper-bound code, supplied scorer, and the current solver. It also consulted the primary research sources linked below. Official inputs are unavailable. Conclusions about their internal structure remain hypotheses. The [current official statement](https://codeforces.com/contest/2291/problem/A) was accessible during this investigation and agrees with the supplied scorer on the objective and constraints.

**What the recorded results establish.**

| Version | Official points | Change from preceding recorded version |
|---|---:|---:|
| v0 | 858.9887395 | — |
| v2 | 869.3617584 | +10.3730189 |
| v3 | 882.8770110 | +13.5152526 |
| v3.1 G++20 | 888.1459685 | +5.2689575 |
| Target | 930.0000000 | **+41.8540315 required** |

The G++23 record contains only tests 1–24 and must not be compared as a full 25-test total. No new official submission was made in this investigation.

The remaining gap is 4.7125% of the baseline, or a uniform improvement of 0.0460485 in the log objective. If gain and risk were unchanged, that would require reducing cost by 4.60485% of B on every test. If cost and gain were unchanged, it would require reducing cumulative risk by 23.0242 on every test. If only quality changed, Q+G would have to rise 4.7125%. These are algebraic equivalents, not feasibility predictions; a combination can supply the improvement.

The five tests with the largest v0→v3.1 gains contribute 53.0% of the total historical improvement:

| Test | v3.1 points | Gain since v0 | Gain since v3 |
|---|---:|---:|---:|
| 10 | 35.0677020 | +4.9573306 | +0.7874396 |
| 23 | 34.0402424 | +4.1404525 | +0.6618211 |
| 6 | 37.2334694 | +2.3953116 | +0.2511674 |
| 15 | 42.9521962 | +2.0957134 | +0.4046049 |
| 2 | 42.7668144 | +1.8648195 | +0.3885647 |

Improving only those five tests would require another 21.79% on their combined scores. A broad improvement is therefore a more credible target. Under the hypothetical assumption that tests 3, 8, 9, 13, 20 and 21 remain unchanged, the other 19 need 6.0482% collectively. That grouping comes from the handoff and is not a proved classification: test 3 improved 0.4057 in the latest step.

The handoff's low-900s ceiling is not a mathematical bound. Repeated scores, including test 20's equal v3/v3.1 scores, establish stability rather than optimality. Earlier v0/v2 scores for test 20 were slightly lower. Memory-based N estimates depend on fitted assumptions and should not become hard-coded test-specific decisions. The cross-test standard errors in earlier notes describe variation between instances; they do not measure same-test run-to-run timing noise.

The seven calibration CSVs contain 212 rows: 138 at full local speed and 74 with shorter budgets. The historical failure to reproduce official improvement patterns remains a major limitation. A local total near the official total is insufficient evidence that the distributions match. As a thought experiment only, extrapolating the handoff's weak estimate of 2% improvement per doubling of compute would need roughly 5× compute for the remaining gap. That is not available within five seconds and is not a reliable forecast anyway.

**The structural connection, derived from the scorer.**

Write p_i for the input price and define

\[
C_{\rm fixed}=L_0\sum_i p_i+\sum_i p_i^{\rm out}O_i.
\]

Then the exact cost of a permutation is

\[
C(\pi)=C_{\rm fixed}+\sum_{h<k}O_{\pi_h}p_{\pi_k}.
\]

The variable part is a weighted-start-time scheduling objective. With processing times O_i and weights p_i, weighted completion time differs from it only by the constant sum_i p_i O_i. For two agents, placing a before b rather than b before a changes cost by O_a p_b−O_b p_a. Thus unconstrained minimum cost follows Smith's ratio order, decreasing p_i/O_i, implemented safely with cross products when O_i=0. This scheduling link is already exploited in your constructors; rediscovering it alone will not produce the needed gain. [Smith, 1956](https://doi.org/10.1002/nav.3800030106).

The adjacency gains and risks form a directed Hamiltonian-path problem with precedence and position restrictions. Its closest classical relative is the sequential ordering problem, rather than a geometric multi-robot path problem. The combined positive-score objective is

\[
F(\pi)=\log(Q+G(\pi))-C(\pi)/B-0.002E(\pi),\qquad C(\pi)\le B.
\]

The cost interaction matrix O_i p_j is an outer product. Although cost couples every earlier agent to every later one, the context needed to append the next agent is just L_0 plus the output-length sum of the already selected set. This is the crucial opportunity: a subset state contains enough information to compute exact future token costs. Generic quadratic assignment is harder; this special cost structure should be exploited directly.

The SOP literature provides precedence-aware local search, while resource-constrained shortest-path algorithms explain why several incomparable partial solutions may need to survive at the same state. A prefix with higher gain may also have higher cost and risk. Keeping just one weighted sum can discard the prefix that leads to the best feasible completed route. [Gambardella and Dorigo, 2000](https://doi.org/10.1287/ijoc.12.3.237.12636); [Boost's implementation documentation and its Irnich–Desaulniers reference](https://www.boost.org/doc/libs/1_50_0/libs/graph/doc/r_c_shortest_paths.html).

**Where the existing code restricts the search.**

These are heuristic tradeoffs, not evidence that the current output is incorrectly scored.

| Code location in the unchanged v3.1 source | Current behavior | Consequence |
|---|---|---|
| `deltaF`, lines 968–975 | Rejects upward budget crossings | Cannot traverse an infeasible intermediate route, even if a later move could compensate |
| `exchangePass`, around 1224 | Checks each exchange against the original budget | A move that requires savings from another exchange is filtered before joint selection |
| `exchangePass`, around 1258 | Falls back to a single move when the chosen batch exceeds B | Does not search alternative resource-feasible combinations of that batch |
| `mergeChains`, lines 1315 onward | One scalar label for each state | Loses alternative gain/cost/risk tradeoffs |
| `assignFragments`, lines 1391 onward | Linearizes cost around the current route; rejects direct precedence links between selected groups | Can misrank coordinated relocations and excludes related groups that require joint treatment |
| `frontierSearch`, lines 1467 onward | One scalar label, width 7 in the default schedule | Exponential neighborhood is restricted both by geometry and by scalarization |
| `main`, lines 1810 onward | Fixed phase boundaries; only 5% for the DP-neighborhood loop | Does not adapt effort to instance-specific operator productivity |

The gain linearization is an upper tangent:

\[
\log(Q+G_0+\Delta G)\le\log(Q+G_0)+\frac{\Delta G}{Q+G_0}.
\]

Maximizing that surrogate need not improve the true objective. Exact rescoring protects the incumbent, but cannot recover alternatives discarded during the DP. A wider neighborhood with the same single label does not fully address this issue.

**The concrete new repair kernel.**

Select k equal-length fragments occupying separated slots, with at least one fixed agent between slots. Keep their internal orders and all intervening agents fixed. Permute the selected fragments among their slots, while respecting position intervals and precedence both within and outside the group.

Let M be the subset already assigned, j=|M| the next slot, O(A) the total output length of a fragment, and W(A) its total input price. The context at slot j is

\[
T(M,j)=L_0+O(\text{fixed prefix and intervening gaps before }j)+\sum_{A\in M}O(A).
\]

Appending fragment A costs exactly T(M,j)W(A)+c_internal(A). Appending the fixed gap immediately after it adds

\[
[T(M,j)+O(A)]W(\text{gap}_j)+c_{\rm internal}(\text{gap}_j).
\]

Here internal cost includes token propagation within that fragment/gap and its output-token charges. The preceding and following fixed agents determine the changed gain/risk boundaries. Internal arcs of every fragment remain constant. Because the fixed separator determines the previous agent, **this particular neighborhood needs a subset mask but no last-fragment state**. Consecutive movable fragments without separators would require tracking the last fragment as well.

At the same mask retain nondominated labels (C,G,E). Label a safely dominates b when C_a≤C_b, G_a≥G_b and E_a≤E_b, because both have the same remaining fragments, position, context and fixed predecessor. At completion, rank feasible labels with the exact log objective. The incumbent route remains available separately.

With all nondominated labels retained, the method is exact within the chosen neighborhood. Their number can grow exponentially. With L capped labels per mask, transition generation is O(k·2^k·L), while straightforward pairwise dominance can add another factor L; it is a heuristic with a bounded label pool. The pilot uses k≤10, L=6, and preserves the cheapest label during truncation. Only the uncapped version has the neighborhood-optimality guarantee.

This repairs two restrictions together: it uses exact cross-fragment token costs and permits precedence links between selected fragments. The selected-set graph must remain respected through predecessor masks. It is a genuinely different subproblem from the current 48-fragment Hungarian approximation, though it searches fewer fragments per call.

**How multi-agent optimization informs group selection.**

MAPF-LNS2 repairs interacting agents jointly. The transferable principle is selecting the agents responsible for a conflict or obstruction; collision models and the reported robot benchmarks do not transfer to this contest. Here an obstruction can be a precedence dependency, an occupied desirable successor position, or a cost-increasing move needing another relocation. [Li et al., 2022](https://jiaoyangli.me/publications/LiAAAI22/).

A useful destroy group can start from an expensive or low-quality boundary. Add an agent that would improve that boundary, then agents whose placements it displaces and a bounded number of precedence blockers. Retain good internal arcs as fragments. Do not indiscriminately take the full transitive closure: a dense graph can consume the whole instance. If the related group grows too large, change the seed boundary or use a smaller legal fragment neighborhood.

BALANCE adapts both the destroy heuristic and neighborhood size with bandits. It suggests replacing the fixed schedule with a small adaptive operator portfolio. However, its longer-budget MAPF improvements are not a percentage prediction for this task. A 2025 reevaluation finds strong rule-based baselines and no clear overall advantage from existing learned selectors, including weaknesses in non-contextual bandits. Start with cheap rule-based selection and a small amount of forced exploration; use gain per millisecond and current budget slack, feasibility rate and stagnation as context. [Phan et al., 2024](https://arxiv.org/html/2312.16767v2); [Tan et al., 2025](https://arxiv.org/html/2407.09451v2).

A possible portfolio has three operators: related subset repair; coordinated relocation/4-opt of precedence-linked fragments; and the existing annealer/exchange search. These share one feasible incumbent and one total runtime budget. It does not imply parallel threads, external LLM calls, or dividing five seconds among several independent complete solvers.

**What I actually tested.**

The experiments are screening results, not official evidence. Twenty new N=500 instances use ten existing calibration configurations, two fresh generator seeds (930100 and 930101), solver seed 12345, and a 1.1-second internal wall-clock budget. Configuration families are base, slack 1.1, near-greedy-minimum budgets at 1.0 and 1.05, anti-Smith chains, sparse gains, gain-correlated risk, dense short-span precedence, narrow windows and interacting constraints. Each experiment randomizes arm order and runs solver processes sequentially. Compilation/verification overlapped the earliest random-subset screen; that screen is particularly unsuitable for precise timing conclusions. Process runtime reached about 1.42 seconds. These are reduced-time Mac experiments, not a calibrated judge emulator.

| Experiment | Baseline total over 20 | Variant total | Difference | Wins / losses |
|---|---:|---:|---:|---:|
| Soft budget penalty μ=1 | 681.024842 | 682.207211 | +1.182369 (+0.174%) | 13 / 7 |
| Soft budget penalty μ=10 | 681.024842 | 679.942730 | −1.082112 (−0.159%) | 10 / 10 |
| Random subset repair | 681.070147 | 680.699217 | −0.370930 (−0.054%) | 6 / 14 |
| Arc-guided subset repair | 681.804418 | 682.731310 | +0.926892 (+0.136%) | 10 / 10 |

The budget variant uses F−μ·max(0,C/B−1) for exploration and retains only feasible output incumbents. Budget rejection in its baseline diagnostic had median zero and maximum 0.617% of instrumented phase-1 delta evaluations, including temperature sampling and polish. Those counts are not exclusively structurally feasible proposals. The evidence does not support budget crossing as the primary bottleneck on these local instances. Official budget slack is unknown; low points alone do not prove the budget is binding.

For the subset experiments, only the existing 85%–90% phase interval is replaced. The random repair completed 77,341 calls with 8 accepted improvements; the arc-guided version completed 12,832 calls with 44 accepted improvements. Summed direct operator log improvements were 0.002454 and 0.016691 respectively. This supports investigating related group selection, but does not isolate its causal effect: random selection also tried fragments of length 1–3, while the guided prototype used single agents, and the two timed runs reached different incumbents.

The targeted total gain is roughly one cross-instance standard error of the mean difference. It is unconfirmed, and its 0.136% synthetic improvement cannot be extrapolated to 4.7125% official improvement. Different baseline totals in the rows reflect separate timed runs; their spread is a visible warning about search/timing variability. Do not select a submission from these totals.

All 140 timed outputs passed the supplied scorer. Separately, the uncapped repair matched exhaustive enumeration over **172,800 permutations across 60 small instances**, with AddressSanitizer and UndefinedBehaviorSanitizer enabled. Those checks cover exact cost, gain and risk accounting, fixed windows, precedence, budget and neighborhood optimum. They validate the kernel on those cases, not the complete large-instance performance or judge timing. The timed capped kernel also checks every proposed winning reconstruction against full cost, gain/risk and structural feasibility.

**Other research connections, ranked by applicability.**

| Source | Useful transfer | Limitation or overlap with existing work |
|---|---|---|
| [Gambardella–Dorigo SOP search](https://doi.org/10.1287/ijoc.12.3.237.12636) | Directed exchanges with precedence checks; population memory around strong local search | SOP-3-exchange is already close to v3; adding ants alone supplies no missing scheduling/resource model |
| [Ergun–Orlin DP neighborhoods](https://dspace.mit.edu/entities/publication/6d2b69ab-818e-4e59-a3aa-9ab97a29cf4c) | Search many coordinated changes through restricted state graphs | Already informs frontier/interleaving search; the next step needs richer labels or different state restrictions |
| [Salii, sequence-dependent SOP DP](https://doi.org/10.1016/j.ejor.2018.06.003) | Pending/selected-set-dependent transition costs fit token context particularly well | Publisher abstract was retrievable; full article was inaccessible. No detailed complexity or implementation claims are taken from inaccessible text |
| [Ropke–Pisinger ALNS](https://doi.org/10.1287/trsc.1050.0135) | Several complementary destroy/repair operators selected by historical performance | Success on pickup/delivery instances does not establish a five-second routing gain here |
| [Pacheco et al. exponential neighborhoods](https://arxiv.org/html/2107.05189v2) | Joint relocation of dependent services; precedence-aware restricted 4-opt | Pickup/delivery precedence is more specialized; directed gain/risk, arbitrary precedence and token costs need fresh derivation |
| [Vidal HGS/SWAP*](https://arxiv.org/abs/2012.10384) | Joint removal and reinsertion can escape in-place swap minima; preserve diversity around effective local search | SWAP* is inter-route CVRP; this problem has one order. Parent-prefix recombination was already weak in the archived experiments |
| [MAPF-LNS2, BALANCE, reevaluation](https://arxiv.org/html/2407.09451v2) | Related groups, adaptive sizes, careful accounting for proposal overhead | No spatial collision equivalence; learned policies and published relative gains are not directly transferable |

A generic swarm, reinforcement-learning policy, full CP-SAT/MIP rewrite, or another full independent population is a lower-priority use of the remaining budget. The most relevant literature repeatedly emphasizes effective joint neighborhoods and their efficient exploration. The archive already records mixed results for parent-prefix recombination, generic beam search and joint reinsertion; these should not be relabeled as new breakthroughs.

**A way to replace the guessed ceiling with a bound.**

The existing `bound.cpp` combines an unconstrained scheduling lower bound with a gain/risk assignment relaxation. It applies to supplied instances, not the unavailable official tests. A stronger valid cost lower bound can exploit forced pair orders:

\[
C_{LB}=C_{\rm fixed}+\sum_{i<j}
\begin{cases}
O_i p_j,&i\prec j\text{ is forced},\\
O_j p_i,&j\prec i\text{ is forced},\\
\min(O_i p_j,O_j p_i),&\text{otherwise}.
\end{cases}
\]

Forced orders may follow from transitive precedence or disjoint position intervals. This sums lower bounds on every pair's contribution; the remaining unconstrained pair minima need not be jointly attainable after constraints, so it remains a lower bound.

For any positive tangent point t,

\[
\log(Q+G)\le\log t-1+(Q+G)/t.
\]

Let A(t) be the maximum assignment-cover weight on the agents plus a dummy vertex, with real edge weight S_ij/t−0.002R_ij and zero dummy edges. Every valid Hamiltonian path extends to such a cover. Then

\[
F^*\le\log t-1+Q/t+A(t)-C_{LB}/B.
\]

Take the best of several t values. Safely forbid adjacencies contradicted by precedence, a mandatory intervening agent, or incompatible adjacent position windows. All pruning must preserve every feasible path. This can tighten the bound without assuming a particular solver is near optimal. If the sum of bounds for actual official inputs were below 930, the target would be ruled out; a bound above 930 would still not prove attainability. Current files cannot settle that question.

**Recommended next experiments, with decision gates.**

1. Preserve v3.1 and obtain repeated same-compiler official baseline results using the existing comment-only and seed variants. Estimate same-test noise directly. Do not treat across-test standard errors as timing-noise estimates.
2. Improve the related-group selector before increasing DP size. Follow alternative directed joins and a bounded number of displaced/precedence-linked agents; compare random and guided selection with the same fragment lengths, identical starting routes and equal iteration or time budgets. Log attempted groups, feasible alternatives, accepted exact gain, and selection versus repair time.
3. Test group sizes 8, 10, 12 and 14 with small capped Pareto pools and strict deadlines. Retain the current order externally. Allow optional overlapping/adjacent fragments only with the required last-fragment state and correct boundary accounting. Add lower bounds on remaining cost to prune safely. For move-combination DPs with signed cost deltas, do not reject a partial budget excess without allowing for later cost savings.
4. Add one genuinely complementary coordinated relocation or directed 4-opt operator. Jointly handle a dependency group rather than demanding that every constituent move be improving or independently feasible. Check all final constraints and the original objective before replacing the incumbent. Keep existing annealing as the control and fallback.
5. Only then replace the fixed 5% neighborhood phase with a small adaptive allocation, starting with simple reward-per-time selection and minimum exploration. Test it against the same operators under a fixed schedule; otherwise better moves and better scheduling are confounded.
6. Use fresh generator seeds for final local validation, repeat paired comparisons, retain per-family regressions, and test source size, maximum-size runtime and all constraint extremes before offering a submission candidate. Keep official per-test results separate from synthetic totals. A local +0.14% does not justify an official +4.71% claim.

The present standalone source is 64,865 bytes, only 671 below the recorded limit. The subset-repair experimental sources exceed that limit and are **research probes, not submission files**. Any production integration must remove unused code/comments or replace an existing component, then revalidate GCC20 compatibility and five-second timing. The original solver has not been edited.

The deliverable includes the exact experiment sources, generator/scorer references, raw CSVs, derived official per-test gap table, summary JSON and reproduction instructions. The next meaningful success criterion is a repeatable official improvement from a coordinated-repair candidate. **No method tested here establishes 930, and no honest numeric forecast of 930 is supported by the available data.** The research identifies a concrete, checked optimization connection and the remaining engineering problem: selecting larger useful interacting groups efficiently enough to outperform the existing search.
