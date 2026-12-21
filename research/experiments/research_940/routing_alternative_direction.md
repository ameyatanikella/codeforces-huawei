# A different direction for the 930 target: price the consequences of an edge

Research and experiments, December 9, 2026. Baseline: v3.1, official G++20 total 888.1459685. The 930 target needs +41.8540315 points, or +4.7125%. Local synthetic results are not official forecasts.

## Finding

The new connection is **relaxation sensitivity**: choose promising successor connections by the consequences of forcing them into a complete solution. This joins three ideas:

1. LKH candidate sets use the change in a relaxation bound when an edge is forced, rather than only its length.
2. Assignment dual prices express competition for a successor that can be used only once.
3. Weighted scheduling gives the minimum additional context cost caused by insisting that agent a is immediately followed by b.

These are materially different from spending more runtime on random subset repair or allowing temporary budget violations. The cheap ranking prototypes have not established a meaningful improvement. The detailed measurements below distinguish correct mathematics, exploratory gains, and fresh validation.

The production v3.1 source is unchanged. All prototypes are research programs, not submission files; some exceed the contest source-size limit.

## What the handoff changes about the research

The updated handoff and v3.2 notes say that budget-gated repair was not promoted. The later same-route selector comparison also matters: guided selection beat random selection, but the existing v3.1 phase beat the guided repair at equal time. Improving the selector alone therefore does not establish that repair deserves runtime.

The official CSV supplies scores, not the hidden inputs needed to measure an optimality gap. The handoff's proposed low-900 ceiling is not a proved upper bound. Conversely, nothing in these experiments establishes that 930 is attainable.

## Connection 1: global competition through assignment prices

The current preferred-successor list keeps at most 24 entries per agent, ranked by

\[
w_{ab}=S_{ab}-0.002\widehat{Q+G}R_{ab}.
\]

This values individual connections. Many agents can all rank the same successor first, even though a route can give that successor only one predecessor.

The solver already solves a maximum-weight assignment to construct a cycle-cover seed. Reuse that solve's dual potentials. For its minimization formulation with costs -w, Hungarian potentials u and v give reduced costs

\[
r_{ab}=-w_{ab}-u_a-v_b\geq0.
\]

For a fixed source a, sorting by smallest reduced cost is equivalent to sorting by largest w_ab + v_b. The destination price corrects for global competition. No second cubic assignment solve is required.

A reduced cost is a lower bound on the assignment objective deterioration from forcing an edge. It is not generally the exact deterioration, and it is not LKH's 1-tree alpha-nearness. The experiment transfers the sensitivity principle to the directed assignment relaxation.

Three variants isolate the mechanism: precedence-closure filtering with the old ranking; filtering plus dual ranking; and an interleaved raw/dual list. The preferred list stays capped at 24 and the existing search schedule stays in place. Exact move feasibility and budget checks remain active.

## Connection 2: exact relaxed cost of adjacency

Write p_i = O_i and w_i = PIN_i. The context cost is

\[
C(\pi)=C_0+\sum_{i\text{ before }j}p_iw_j,\qquad
C_0=L_0\sum_iw_i+\sum_i O_iPOUT_i.
\]

Ignoring windows and precedence, Smith ordering minimizes this cost. Its value is

\[
C_{\min}=C_0+\sum_{i<j}\min(p_iw_j,p_jw_i).
\]

Now require a immediately followed by b. Contract them to one job with processing amount p_a+p_b and weight w_a+w_b, retaining the internal cost p_aw_b. Smith ordering of the contracted instance is optimal for this relaxed adjacency requirement.

The extra cost is exactly

\[
\begin{aligned}
\Delta C_{ab}={}&p_aw_b-\min(p_aw_b,p_bw_a)\\
&+\sum_{k\notin\{a,b\}}\bigl[\min((p_a+p_b)w_k,p_k(w_a+w_b))\\
&\hspace{35mm}-\min(p_aw_k,p_kw_a)-\min(p_bw_k,p_kw_b)\bigr].
\end{aligned}
\]

This is nonnegative. It is the exact cost increment in the relaxed scheduling problem, and C_min + Delta C_ab is a lower bound for a constrained route containing a→b. It is **not** the cost change of inserting that edge into the current route. Adding these penalties over all route edges would double-count interactions.

An implementation computes all penalties in O(N² log N), using Smith-sorted prefix sums and binary search for the merged job's position. It handles zero prices and zero outputs without division. Exhaustive verification compared 5,966 forced arcs over 250 cases and 1,514,852 permutations, with ASan/UBSan enabled; every value matched enumeration.

The tested heuristic ranks candidates by

\[
w_{ab}-\eta\,\widehat{Q+G}\,\Delta C_{ab}/B,
\]

with eta=1, eta=0.25, and a raw/cost interleaving. This use of a lower bound as a ranking penalty is a hypothesis, not an exact reformulation of the scoring function.

## Connection 3: use bounds to ask where headroom exists

For any positive tangent point t,

\[
\log(Q+G)\leq\log t-1+(Q+G)/t.
\]

Let A_t be the maximum assignment weight using edge weights S/t - 0.002R and one dummy node to close a path. Every feasible route maps to a feasible assignment. Thus

\[
F(\pi)\leq\log t-1+Q/t+A_t-C_{\min}/B,
\]

where F is the log objective before its constant normalization. For a route forced to contain a→b, the corresponding assignment reduced cost r_ab and the scheduling adjacency penalty strengthen this to

\[
F(\pi\mid a\to b)\leq\log t-1+Q/t+A_t-r_{ab}-(C_{\min}+\Delta C_{ab})/B.
\]

Here r is in the normalized S/t - 0.002R units. The two penalties can be added in this bound because they bound distinct terms of the same route's objective. This does not justify summing adjacency penalties across edges.

If the edge-specific bound is below the incumbent objective, that edge cannot improve the incumbent. This is a mathematically justified elimination criterion. The included floating-point probe measures its usefulness; it is not a formal numerical certificate and does not prune production search. It uses t=Q+G of a saved baseline route. Ignoring windows and precedence in the cost relaxation can make the bound very loose.

## Experiments

All timed screens use N=500, ROUTE_TL=1.1 seconds and the supplied scorer. Ten families cover loose/tight budgets, sparse gains, anti-Smith gain chains, correlated risk, dense precedence, narrow windows and their combinations. Development inputs use generator seeds 940100/940101 and solver seed 12345. Fresh validation uses generator seeds 940200/940201 and solver seeds 12345/4242. Each input is generated before its screen starts. Solver processes run sequentially; arm order is shuffled deterministically within each case.

All comparisons are paired within their own screen; totals from different screens must not be directly subtracted. A disabled-feature binary is included to expose timing and code-layout variation. The development screens are exploratory; two small verifier builds overlapped portions of them, so the separate validation runs are the stronger evidence. Validation has no overlapping benchmark or compilation workload launched by this research.

| Variant | Screen | Total change vs v3.1 | Wins / losses |
|---|---|---:|---:|
| Separated blocks | Development | +0.134% | 10 / 10 |
| Three cooling periods | Development | -0.504% | 4 / 16 |
| Blocks + cooling | Development | -0.268% | 8 / 12 |
| Closure filter only | Development | +0.241% | 6 / 14 |
| Assignment dual ranking | Development | +0.277% | 12 / 8 |
| Raw/dual mixture | Development | +0.125% | 10 / 10 |
| Adjacency-cost ranking, eta=1 | Development | -0.027% | 12 / 8 |
| Adjacency-cost ranking, eta=0.25 | Development | +0.076% | 11 / 9 |
| Raw/cost mixture | Development | -0.005% | 10 / 10 |
| Disabled-feature control | Fresh validation | +0.107% | 23 / 16 |
| Closure filter only | Fresh validation | -0.130% | 19 / 21 |
| Assignment dual ranking | Fresh validation | +0.094% | 23 / 17 |

Development comparisons have 20 paired runs each. Fresh validation has 40 paired runs (20 inputs, two solver seeds); the disabled control also has one tie. Across the four screens, all **460 output permutations** passed the supplied scorer.

The fresh dual result is +0.0938% versus the original binary, but **-0.0131% versus the disabled-feature control**. A 10,000-resample bootstrap clustered by input, keeping both solver seeds together, gives an illustrative 95% interval of **[-0.241%, +0.244%]** for the latter comparison. This interval describes these synthetic inputs; it does not quantify official-test uncertainty.

Additional correctness checks passed: 300 random assignment problems against 2,135,620 exhaustive assignments (optimal objective, dual feasibility and complementary slackness), and 3,550,714 forced-edge upper-bound comparisons across 513,058 routes on 80 small cases. These harnesses used ASan/UBSan.

The bound probe on 20 fresh inputs eliminated **zero edges**. Its score upper bounds were 23.1% to 100.5% above the baseline scores: these are loose upper limits, not available gains. Outside the correlated-risk family, 88.6%–100% of saved baseline route edges already belonged to the original top-24 candidate lists. Coverage does not prove candidate selection is optimal, but it weakens the case for expecting a large improvement from simple reranking.


## Other direction tested: larger structural changes

A separated-block move exchanges two unequal-length blocks while preserving each block's internal order and leaving the intervening block between them. It changes four boundary arcs. Its exact context-cost delta uses block output and input-price sums; window shifts and precedence crossings are checked before application. ASan/UBSan verification passed 200,000 randomized moves, including 69,702 structurally feasible moves, against full order, cost, gain, risk and legality recomputation.

A second experiment split the main annealing phase into three cooling periods, resetting to the incumbent between periods. This modest reheating experiment is not a complete implementation of iterated local search with purpose-built kicks and local-optimum acceptance. Its negative result therefore rejects this schedule, not the broader ILS literature.

## Interpretation and next decision

**Keep v3.1. None of these variants supports a claim of reaching 930.** The new direction is technically valid but its inexpensive implementations have not earned promotion. The fresh control comparison is effectively a tie, and the relaxed cost bounds are too loose to prune.

The most useful follow-up from this work is a **constraint-aware cost relaxation**, before adding another ranking weight. The scheduling lower bound currently discards precisely the windows and precedence that keep the observed cost far above unconstrained Smith cost. A cheap first strengthening is to charge each mandatory ordered pair its forced cost, and each unordered pair its cheaper orientation. If i must precede j (through the precedence closure or hi_i < lo_j), use O_i PIN_j instead of min(O_i PIN_j, O_j PIN_i). This is a valid pairwise lower bound even when the locally cheapest choices for the remaining pairs cannot all coexist. Combine it with the adjacency bound using a maximum; simply adding their improvements can double-count the same forced ordering cost. This strengthened bound is a proposed next experiment, not implemented or benchmarked here.

That diagnostic would answer whether a coupled scheduling/assignment method has enough useful structure to justify its runtime. It still would not establish the optimum on the hidden official tests. An improvement must beat the incumbent under equal total runtime on fresh instances, then receive an official G++20 comparison before replacing v3.1.


## Sources and limits of transfer

- [Helsgaun, An Effective Implementation of the Lin–Kernighan Traveling Salesman Heuristic](https://keldhelsgaun.github.io/LKH/LKH/LKH-2.0/DOC/LKH_REPORT.pdf), section 4.1: alpha-nearness and candidate generation from relaxation sensitivity. The paper concerns symmetric TSP; the assignment and scheduling constructions above are our adaptation.
- [Smith, Various optimizers for single-stage production (1956)](https://doi.org/10.1002/nav.3800030106): the scheduling foundation. The forced-adjacency formula above is derived here and checked exhaustively, not quoted as a theorem from this paper.
- [Cook, Helsgaun, Hougardy and Schroeder, Local elimination in the traveling salesman problem (2024)](https://link.springer.com/article/10.1007/s12532-024-00262-y): reduced-cost elimination combined with combinatorial edge elimination. Its reported geometric TSP results do not transfer numerically to this constrained, directed, nonlinear objective.
- [Lourenço, Martin and Stützle, Iterated Local Search](https://arxiv.org/pdf/math/0102188), especially perturbation strength and double-bridge moves: motivation for structural perturbations. Our unequal-block move additionally handles this problem's context cost and constraints.
- [Skinderowicz, An improved Ant Colony System for the Sequential Ordering Problem (2017)](https://arxiv.org/pdf/1705.01076): precedent for combining annealing with precedence-constrained local search. This does not establish that a full ant colony implementation would beat the existing solver within five seconds.

No learning-based multi-agent policy is justified by the available data: these CSVs contain aggregate solver outcomes, not training trajectories or the hidden test instances. Here, the useful multi-agent connection is coordinated assignment of successors and the cost externality one agent imposes on all later agents.

## Reproduction

The accompanying evidence archive contains the exact development sources and build scripts, timing/scoring CSVs, configurations, metadata, saved output permutations, the baseline source snapshot, generator and supplied scorer source, verification harnesses and a SHA-256 manifest. Inputs are reproducible from the generator, family arguments and seeds; architecture-specific binaries are omitted. Original runner scripts retain their original absolute paths for auditability; adapt the workspace and project-root assignments before replaying elsewhere. Rebuilding a source does not reproduce wall-clock-stopped trajectories byte for byte.

Baseline SHA-256: `ba40a8e9270ca02fc467da65551ee33659e3e5d6b3218b867cd4d4e55ff5752d`.
