# Ideas beyond the next version (arXiv search, 2026-12-12)

Companion to `V11_IDEAS.md`, which covers extensions of V10's link history. These change the method, the tuning or the
process instead. Problem recap: the cost term is a weighted-completion-time sum (each agent pays PIN × accumulated
context), the gain term depends on adjacent pairs (ATSP-like), plus a precedence DAG, position windows and a budget.
The 100 final tests are 4 siblings of each preliminary test, from families where gain, cost or risk dominates.

## A. Different solution methods

1. **Restricted decision diagrams / beam search with dominance, used to rebuild windows of the route.**
   Peel-and-Bound (arXiv 2302.05483, 2205.05216): restricted DDs give primal solutions, relaxed DDs give bounds; it closed 15 open
   TSPTW instances. Libralesso et al. (arXiv 1911.12427): iterative beam search with prefix-equivalence pruning (same visited set and
   same last node → keep the best) found new best-known SOP solutions.
   In our solver: not as a seed (our beam seed was neutral) but as an exact-ish rebuild of a 30-60 position window. Merge states
   with the same set and last agent; windows and precedence cut the state space. Also gives a bound on that window.
2. **Multilevel coarsening.** Walshaw (Oper. Res. 2002, multilevel TSP/LKH); CVRPTW coarsening (arXiv 2510.22329).
   Merge strongly linked pairs into meta-agents, anneal the small coarse problem (long-range moves are cheap there), expand and
   refine. Unlike freezing links, the hierarchy is a schedule: coarse first, fine last.
3. **Split the objective for bounds.** The cost part alone is 1|prec|ΣwC (Sidney decomposition is already in the seeds; LP
   2-approximations in arXiv 2309.12031); the gain part alone is an assignment/ATSP relaxation. A Lagrangian bound per instance
   says where headroom is (see D1).

## B. Tune per instance family

4. **Per-instance configuration.** ISAC: cluster instances by features, tune each cluster; or regress features → parameters
   (arXiv 2605.00572: −0.28% objective vs one global configuration on held-out instances, comparable to V10's whole local gain).
   V10 already switches on one feature (the shortlist test). Extend to 3-4 clusters (gain-, cost-, risk-dominated; window width;
   precedence density) and tune schedule fractions, temperature target, proposal mix and soft-window cap per cluster.
   Features are cheap to compute from the input. Main risk: fitting the local generator rather than the judge (D2 fixes that).

## C. Change how the solver code is written

5. **LLM-driven evolution of one function inside the fixed solver.** FunSearch on Hash Code (arXiv 2411.19744): a human
   greedy backbone with an evolved scoring function beat the rank-1 team in 5 of 8 qualification rounds; ~10,500 programs per
   2 hours; chains of 10-30 mutations. EoH (arXiv 2401.02051), ReEvo (arXiv 2402.01145) are cheaper variants.
   Candidates to evolve: the target chooser in `propose`, the acceptance-target schedule, the candidate ranking key.
   Fitness: a fast subset (e.g. 24 hard/fp instances at short TL), validated on held-out instances.
   Overfitting is real: an evolutionary-agent study on AtCoder heuristic problems (ALE-Bench, arXiv 2506.09050 and follow-ups)
   found 2 of 4 frameworks overfit on ≥30% of problems. Budget: thousands of compiles and runs.

## D. Process (makes every other idea cheaper to judge)

6. **Measure headroom per family.** For local siblings of each official test, run the `bound` tool plus 16× time / best of
   seeds. Official test 20 has scored 29.2809 in every version since v3 (probably optimal) and test 7 has stayed within 32.03-32.07; V10 moved 10, 23, 15, 2 most. Spend effort where the gap to the
   bound is largest.
7. **Calibrate the local bench to the judge.** There are 12 versions × 25 official tests of paired results. Regress official per-test
   changes on local per-family changes to get family weights. Example of the miscalibration: V10 was +0.28% locally overall but
   +0.61% officially, close to its hard/fp figure.
