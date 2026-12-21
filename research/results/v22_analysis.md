# Multi-Agent Collaboration Routing • v22

**The 915 target remains open.** Across 325 fresh synthetic instances v22 gained 0.921 points per 25 over v20 and 0.098 over v21. Against v20 it won 205, lost 55 and tied 65. Against v21 it won 129, lost 127 and tied 69. The evidence supports a modest local gain over v20. It does not establish a win over v21 or a score on the private tests.

## Why the earlier projection failed

The 25 posted results sum to 908.9615919770. v20 scored 909.6489713626. v21 won 9 tests, lost 15 and tied one. All 25 were valid. The largest drops came on tests 10, 2 and 5. The previous forecast of 910.365 overestimated the total by 1.403 points. I put too much confidence in matching the score levels of old versions. The decisive question is whether the model can predict the change between versions.

The scorer uses the statement's integer cost and correct exponential factors. The posted data contain scores, times and memory. They do not contain the private matrices or routes. The official measurements have been added to the results CSV. The scorer is unchanged.

| Version | Earlier mean synthetic total | Official total |
|---|---:|---:|
| v15 | 906.700 | 907.141 |
| v16 | 907.141 | 906.805 |
| v17 | 908.010 | 907.486 |
| v17 densegate | 908.855 | 908.550 |
| v18 | 907.505 | unavailable |
| v20 | 909.251 | 909.649 |

The preceding calibration ran 450 outputs across three synthetic suites. There was no v19 submission source or official score. The previous v21 forecast used a different set of four fresh proxy suites. Its 25 predicted changes had a correlation of −0.249 with the 25 actual changes. The mean absolute error per change was 0.0860. Predicting no change gave 0.0600. I retired that forecasting rule. The archive includes the measured rows and a script to reproduce the error analysis.

Average official runtime dropped from 4,532 ms to 4,231 ms. The per-test correlation between v21 runtime and its improvement was only 0.096. Giving v20 3.5 times the usual local time on a 36-case diagnostic gained only 0.113% in mean log score. That result is specific to the diagnostic. Speed alone has weak support as an explanation of the gap.

## Frozen comparison

Every row uses matched inputs and the same solver seed, with randomized arm order. Totals are the average score on that set multiplied by 25. The first three rows use fresh input seeds, two seconds per process and up to eight workers. The final row uses a separate, previously used 25-case set with the default timer. Its absolute total has a different baseline.

| Cases | n | v20 | v21 | v22 | v22 − v20 | v22 − v21 |
|---|---:|---:|---:|---:|---:|---:|
| Four siblings per modeled scenario | 100 | 908.599 | 909.226 | 909.401 | +0.802 | +0.175 |
| Two alternate profiles per scenario | 50 | 934.970 | 935.536 | 935.570 | +0.601 | +0.034 |
| Wider parameter shifts, N from 300 to 500 | 50 | 826.232 | 827.157 | 827.046 | +0.814 | −0.111 |
| First fresh set | 200 | 894.600 | 895.286 | 895.354 | +0.755 | +0.068 |
| Default timer | 25 | 911.004 | 911.582 | 911.884 | +0.880 | +0.302 |

On the 100 primary proxies, v22 recorded 58 wins, 17 losses and 25 ties against v20. Relative to v21 there were 37 wins, 37 losses and 26 ties. Grouping the four siblings at each scenario into one observation gives a descriptive interval of +0.360 to +1.244 against v20 and −0.189 to +0.539 against v21, using 2.064 standard errors. The interval describes variation across the 25 modeled scenarios. It excludes the unknown mismatch with the real generator and any judge noise. No official points can be inferred by adding these gains to the old result.

| Mean log-score change × 100 on 200 fresh cases | Quality | Token cost | Risk | Total |
|---|---:|---:|---:|---:|
| v21 vs v20 | +0.111 | −0.209 | +0.174 | +0.076 |
| v22 vs v20 | +0.027 | −0.043 | +0.100 | +0.084 |
| v22 vs v21 | −0.084 | +0.167 | −0.074 | +0.008 |

The token penalty shrank by about four fifths compared with v21. The price was lower gain and more risk than v21. In the wider parameter shifts, those losses outweighed the savings. All 675 orders from the first fresh set and default comparison passed the supplied scorer. Seeds for the 200 new inputs were fixed before scoring. The profile generator itself was fitted historically, and its sizes are estimates. Neither the scenario index nor the historical scores are available to the executable.

## Additional matching experiment

After freezing v22, I tested a global assignment for ranking arcs. Adding a dummy endpoint converts a path to a cycle. Dropping connectivity allows disjoint cycles, so an optimal assignment supplies lower bounds on replacement costs in this relaxed problem. The expensive version estimates the return path using shortest paths on matched rows. The faster version charges the nonnegative reduced cost of an edge, capped at 0.004. The ranking remains heuristic for a real route.

The fast version gained 1.366 points per 25 over v20 in the selected 40-case development screen. It gained 0.650 over v20 in the separate 97-case confirmation, compared with 0.437 for v22 and 0.723 for v21. A fresh check used a second seed set of 75 primary proxies, 25 alternate profiles and 25 broader shifts. The promotion threshold was a gain of at least 0.25 point per 25 and two paired standard errors over the frozen candidate, with a positive result on the primary proxies, as well as passing the build and validation checks. The threshold is a development decision meant to limit selection noise. It has no official significance.

| Second fresh set | n | v20 | v21 | v22 | Matching variant | Variant − v22 |
|---|---:|---:|---:|---:|---:|---:|
| Primary proxies | 75| 905.013| 906.052| 906.184| 906.082| -0.101 |
| Alternate profiles | 25| 882.537| 883.577| 883.768| 883.418| -0.349 |
| Broader shifts | 25| 948.714| 949.766| 949.907| 949.827| -0.080 |
| All | 125| 909.258| 910.300| 910.445| 910.298| -0.147 |

The standard error of the overall paired difference was 0.147 points per 25.

Across the two fresh sets together, the frozen version changed the score by +0.921 per 25 relative to v20 and +0.098 relative to v21. The combined 325 cases have different family weights from the judge. All 1,100 solver outputs across those fresh sets were valid.

I kept the frozen version. The matching variant trailed it by 0.101 points per 25 on the second set of primary proxies. With just one official result for each source and no real test inputs, I would treat v22 as a candidate to evaluate. v20 remains the best measured submission. No forecast of 915 is supported by these data.

## What changed

v22 starts from the v20 route representation and budget repair. It retains v21's exchange of separated blocks and its idea of charging an arc for displaced alternatives. The main changes are a different way to price forced positions and a different family of ways to combine orders. No network, test index, training file or fitted instance parameter is used at runtime.

### Slot costs from a one-agent relaxation

For output length \(O_i\) and input price \(p_i\), total cost is

\[
 C_0 + \sum_{u\prec v} O_u p_v,\qquad
 C_0=L_0\sum_i p_i+\sum_i O_i p_i^{out}.
\]

The sum is over all ordered-by-position pairs. A zero output can be especially useful early. However, sorting by the ratio of output to input price ignores forced predecessors and release dates.

Fix agent \(u\) at zero-based position \(t\). Account for each forced predecessor or successor first. The code recognizes transitive precedence and disjoint intervals, including a shared endpoint where distinct agents cannot both run. For every remaining agent \(v\), charge the after-u option provisionally. Moving it to the left costs

\[
 d_{vu}=O_v p_u-O_u p_v.
\]

If \(b\) predecessors are forced, take the \(t-b\) smallest differences. Their prefix sum yields the cheapest incident pair cost \(h_u(t)\) in this relaxation. Differences are sorted, so the function is discretely convex. Other jobs can disagree on their positions in different agents' relaxations. This is why the resulting price is only guidance.

Subtract each agent's minimum to obtain \(f_u\). For a proposed link \(u\to v\), minimize \(f_u(t)+f_v(t+1)\) over shared feasible slots by binary search. The preprocessing costs \(O(N^2\log N)\) time and \(O(N^2)\) space. v22 charges 0.45 times that value divided by B when forming the candidate graph and 0.07 when refreshing a row. These are empirical search weights. The trial that selected those weights also changed the early token multiplier. The measured improvement cannot be attributed to one parameter.

### Using both directions

A row can suggest a successor or a predecessor. One of every four update periods prioritizes incoming links. For each proposed link the solver evaluates both directions of relocation. Prefix sums give the exact token differences for moving either single agent. Current predecessor and successor positions, counts of agents already on window boundaries, and losses of displaced links influence proposal order. Those hints can become stale. Feasibility and score checks use the actual changed order. The quick rotation kernel packs three edge gains into 19 bits and the three risks above them. In thousandths the maximum sums are 300,000 and 3,000, so no carry or overflow occurs in a 32-bit unsigned sum.

### Recombining routes without requiring common cuts

Take an incumbent A, a stored donor D, and any interval in A. Filter D to exactly those agents. This preserves internal precedence because D respects it. Every external agent stays on the same side of the interval as before. The outside therefore contributes exactly the same token products and only the two boundary arcs can change across the cut. Windows still require checking.

Expand the left boundary backward. For each right index k accumulate the pair differences caused by earlier members that the donor puts after A[k]. The update for an inversion of x and u is \(O_u p_x-O_x p_u\). A linked list in donor order supports deleting the rightmost member of A with a constant number of boundary changes. This lets the algorithm score a large family of intervals without rebuilding them all.

For a fixed linearization of log quality, compare leaving position l untouched against replacing each interval [l,r] and continuing at r+2. The untouched separator prevents double counting the boundary arc. The score surrogate uses \(\Delta G/(Q+G)-\Delta C/B-0.002\Delta E\). A proposed combination must improve the actual objective and pass the actual budget and order checks. Gains in the linearization alone cannot promote it. The search stores up to 128 snapshots, samples every fourth, and caps the interval width at 155. In the last 44-case development trial the selected configuration accepted at least one donor combination on 25 cases, with 60 interval replacements in total.

The main anneal uses 91.5% of the nominal limit. Donor recombination can run until 94.5%, then exchange, repair and polishing use the balance. Late phases can finish earlier. The search may temporarily relax windows. A hard-budget fallback is heuristic on large instances. A feasible order is guaranteed by the problem, but the solver is not a complete algorithm for finding one under an arbitrarily tight budget.

## What the offline bound says

Each true interaction contributes to exactly two incident costs. For any order with positions \(t_i\),

\[
 C/B\ \ge\ C_0/B+\sum_i h_i(t_i)/(2B).
\]

The first assignment matches each agent to a distinct slot at cost \(f_i(t)/(2B)\). Take feasible row and column duals of that assignment. The sum of dual prices is fixed across permutations. Split each cell's remaining reduced cost equally over the incoming and outgoing arc of that agent. For each directed pair, minimize the two endpoint shares over adjacent slots. Include a dummy node with the appropriate shares for the first and last slots. Every complete route is a directed assignment in this expanded graph. Dropping connectivity and allowing different arcs to choose inconsistent slots enlarges the feasible set.

Use the tangent \(\log x\le\log z+(x-z)/z\) at the measured positive quality z. Minimize the remaining link costs, including risk and negative linearized gain, by a second assignment. The result gives a numerical upper estimate on the objective. The standalone checker computes this with floating point and checks dual feasibility by minimizing each row against the computed column prices. It is separate from the submission.

The bound covered all 200 v22 scores in the first fresh set to tolerance. On the main 100 proxies, eight were within 0.01 point. The median gap was 4.55 points **per case**. Allowing incompatible slots and disconnected cycles makes that gap too wide to infer a reachable improvement on the remaining tests. The bound does not certify anything about unseen judge instances.

## Research trail and rejected ideas

The development logs include repeated inputs, several variants per input and parameter selection on the same results. They are useful for debugging mechanisms and cannot stand in for the fresh comparison. The archive includes the reading notes from v21, with page references for the 12 supplied PDFs, and the earlier calibration data.

| Source | Test or design decision |
|---|---|
| [Gambardella and Dorigo, INFORMS Journal on Computing](https://iridia.ulb.ac.be/~mdorigo/Published_papers/All_Dorigo_papers/GamDor2000informs.pdf) | Studied precedence-preserving exchanges in the sequential ordering problem. Tested precomputed three-cut choices and crossing-arc checks. The submitted kernel checks the arcs that can cross in the wrong direction. |
| [Balas and Simonetti, INFORMS Journal on Computing](https://doi.org/10.1287/ijoc.13.1.56.9748) | Restricted order neighborhoods can be optimized by dynamic programming. The donor interval neighborhood here is a separate derivation. |
| [Whitley, Hains and Howe, GECCO](https://www.cs.colostate.edu/sched/pubs/gecco09tunnel.pdf) | Partition crossover suggests finding independent pieces of two parents. Directed links and token cost require explicit boundary charges. For this problem one untouched agent is a sufficient separator. |
| [Battiti and Tecchiolli, ORSA Journal on Computing](https://iaorifors.com/paper/22633) and [Voudouris, Tsang and Alsheddy, Guided Local Search](https://www.bracil.net/CSP/papers/VTA-GLS-Handbook2010.pdf) | Measured repeated visits and tried discouraging them. In the last fifth of one diagnostic, 67.7% of 274,573 accepted moves revisited a fingerprint of total gain, cost and risk within 524,288 attempts. An aggregate match need not be the same order. Banning returns or driving the search toward newly damaged links did not reliably help. |
| [Volgenant, European Journal of Operational Research](https://doi.org/10.1016/j.ejor.2004.09.015) | Evaluated an assignment relaxation and alternating-path replacement costs. The fast variant uses reduced costs only. The matching can contain multiple disconnected cycles. |
| [PARCO conflict handling](https://github.com/ai4co/parco/blob/a118c704/parco/models/agent_handlers.py), the attached asymmetric constraint paper, pages 17–20, and Graph Based Optimization, pages 6–7 | Multiple sources compete for the same destination. The implementation estimates displacement at both endpoints and periodically reverses which endpoint initiates a proposal. No learned network is involved. |
| Attached AAMAS tutorial, slides 62–67 and 86, and SALDAE, pages 4–6 | Boundary information passed between subproblems and recombination of two solutions suggested the donor filtering experiment. The ordered-pair cancellation and recurrence were derived for this task. |

The search also tested temporary precedence violations, dual relocations, adaptive heat, paired historical links, and choosing the cut by its deletion loss. None provided a consistent large gain in the screening runs. Detailed settings and raw scores appear in the numbered scripts and CSVs.

## Checks and reproduction

- The readable and compressed builds produced identical optimized machine instructions after normalization of source filenames in assembly. The submission has 64,806 bytes and 134 LF characters, or 64,940 bytes with CRLF. The preprocessor aliases are declared after system headers. Both copies of v20 and the v21 source are unchanged.
- The supplied C++ scorer and the independent objective matched on 240 outputs from 80 random instances with up to eight agents. All 240 matched exhaustive optima within tolerance. The offline upper bound covered those 80 optima too.
- The instrumented checks compared slot profiles with exhaustive subsets, donor recombination with 1,200 enumerations at constant gain, and 95,722 rotations and 103,039 separated exchanges with full route reconstruction. Invalid and valid proposals were both tested. The 40 end-to-end smoke runs, including the baseline, also passed. Sanitizers covered the internal checks and candidate smoke runs.
- On a 500-agent cost instance, the candidate used 22.516 MiB of peak resident memory and 4.751 s of elapsed time in a single-process measurement. The system denied the kernel clock-rate query used by the time utility. The memory value came from the child process resource report. The largest elapsed time across the 25 default candidate runs was 4.927 s. The nominal CPU target is 4.75 seconds with a 4.92-second wall guard. The Windows path passed syntax checks only. Local results cannot guarantee the judge's timing or memory.
- The adverse runtime check replayed 50 of the 100 main proxies. With 2.00 seconds for v20, 1.867 for v21 and 1.80 for v22, the candidate beat v20 by 0.731 points per 25 and trailed v21 by 0.417. This deliberately uneven comparison is a sensitivity check.
- The archive was extracted to a separate directory. Recompilation from that copy reproduced both sample scores, the 1,200 comparison checks, and all 240 exhaustive result checks.
- Extract the archive and run the following from its root in a fresh copy. The smoke option recompiles all three programs, scores the samples, checks the packaging and runs the small exhaustive tests. Omitting the option generates the 200 inputs and runs the full fresh comparison plus the offline bound. The option `both` includes the second comparison. Clock-driven searches can return different routes on rerun. The prior large development datasets and binaries are excluded.

```bash
bash research/experiments/v22/replay-final.sh smoke
```

The contest program reads one instance from standard input and writes only the permutation. No submission was made. Under the stated last-positive rule, v21 is still the system candidate if it is the most recent positive submission.
