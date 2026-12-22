# Improving Multi-Agent Collaboration Routing

The subsequent Codeforces run scored **869.3617584119** across 25 valid outputs. This replaces any expectation drawn from the synthetic totals below. The official 1,000-point target remains unmet. The later revision and its measured results are documented in solver_v3_notes.md.

The official preliminary target is 1,000 points across 25 instances, or 40 points per instance on average. The reported official result for submission 401408247 was 858.989. The public standings snapshot consulted during this work showed 911.459 in first place. The score ceiling for the official inputs remains unknown. The results below belong to locally generated instances. [Problem and scoring rules](https://codeforces.com/contest/2291/problem/A?locale=en) · [Public standings](https://codeforces.com/contest/2291/standings)

## Paired benchmarks

Each row sums one run per instance. Both programs used the same inputs, compiler settings, 4.3-second internal time budget and random seed 12345. The local scorer accepted all 125 outputs from each program. The cases cover five families and sizes 10, 60, 150, 300 and 500. The suite named “Final holdout” used a new generator seed; its scores played no part in algorithm selection. All five suites share the same local generator, so their scores do not establish the distribution of official tests.

| Suite of 25 | Existing solver | New solver | Change |
|---|---:|---:|---:|
| Existing suite 1 | 1,020.883 | 1,024.248 | +3.365 |
| Existing suite 2 | 997.243 | 1,003.595 | +6.353 |
| Existing suite 3 | 983.778 | 985.868 | +2.089 |
| Generator seed 20261209 | 998.382 | 1,006.526 | +8.144 |
| Final holdout, seed 20261210 | 1,008.674 | 1,012.839 | +4.165 |

The following means show where the search changes paid off. Each family contributes 25 cases across the five suites.

| Generator family | Existing points per case | New points per case |
|---|---:|---:|
| cost | 31.764 | 31.957 |
| plant | 57.130 | 57.364 |
| prec | 26.106 | 26.108 |
| rand | 58.322 | 58.784 |
| risk | 27.036 | 27.111 |

## Research translated into the solver

**Budget-aware construction.** Running agent A before B adds a cross term equal to A’s output length times B’s input price. Reversing the pair exchanges that term for B’s length times A’s price. With precedence and windows removed, this gives Smith’s ordering by decreasing input price divided by output length. The new constructor charges the cost of every newly forced inversion when selecting its next agent, then weighs that cost against the gain and risk of the incoming edge. Several weights give it starting routes for both loose and tight budgets. [Smith, *Various optimizers for single-stage production*](https://doi.org/10.1002/nav.3800030106)

**Searching many legal reorderings in one pass.** The unit-job scheduling manuscript in the local checkout of `/Users/ameya/math` uses bounded descriptions of an interval and its boundary conditions. That idea informed how the new solver represents a partial route. The three-machine makespan theorem has a different objective. A closer algorithmic precedent is Ergun and Orlin’s work on retaining a restricted family of states in a traveling-salesman dynamic program. Here, a seven-fragment lookahead tracks which fragments have already been taken and which fragment ended the prefix. That state determines the next position and the accumulated token length. A second search splits a route into two chains and explores their feasible interleavings. Both searches enforce position windows and precedence while building the route. [Local manuscript, at the revision consulted](https://github.com/openai/math/blob/1581d4cbdd69a0faf34b2089614fe2a814316a6a/preprints/A-polynomial-time-algorithm-for-three-machine-unit-job-scheduling-September-24-2026/paper.pdf) · [Ergun and Orlin, *A dynamic programming methodology in very large scale neighborhood search*](https://doi.org/10.1016/j.disopt.2005.10.002)

**Protecting good consecutive pairs.** The new fragment-assignment move selects separated groups of equal length that have no direct precedence edges between groups. A minimum-cost assignment can then move entire groups among allowed positions, preserving all of their internal gains and risks. The search uses a local approximation to the log-quality and token-cost terms to propose changes. Before accepting a reconstructed route, the solver recomputes its complete score and integer cost and checks its constraints. Small instances with at most ten agents go through exhaustive enumeration with a time guard. When a starting route is over budget and there are at most 18 agents, a separate subset dynamic program finds a minimum-cost feasible ordering. Above that size, budget repair uses heuristics and can still fail.

## Verification

- Both published examples passed the supplied scorer, scoring 14.0714859355 and 0.1836316438. The zero-capability single-agent example constructed for testing scored 36.7879441171.
- Independently recomputing each route checked 248,558 proposed move deltas and feasibility decisions. AddressSanitizer and UndefinedBehaviorSanitizer completed this check. On 24 independently generated seven-agent problems, exhaustive enumeration agreed with both the best score and the minimum-cost budget repair. Another 110 generated scheduling checks returned structurally feasible routes.
- Two 500-agent stress cases passed. One used 5,000 precedence constraints, maximum lengths and prices, and a budget equal to the exact route cost. The other gave every route zero gain and zero capability, which makes zero points the correct score for every valid route.
- The slowest of the 125 benchmark runs took 4.322 seconds locally. A separate 500-agent planted instance used 16.8 MiB peak resident memory on Apple Silicon. The compilation used Apple Clang 21 in C++17 mode. Judge hardware and time-limited search can produce different results.

## Reproduce a 25-case score

From the workspace root, this shell example generates the final holdout, compiles the standalone solver and scorer, checks every output and sums the points. Changing the source file to `routing/solver.cpp` benchmarks the existing solver. The solver itself reads one instance from standard input, prints one permutation, and needs no test files.

```bash
set -eu
work=$(mktemp -d)
c++ -std=c++17 -O2 routing/solver_v2.cpp -o "$work/solve"
c++ -std=c++17 -O2 local_scorer.cpp -o "$work/score"
python3 routing/gen.py "$work/cases" --seed 20261210
for instance in "$work"/cases/*.in; do
    ROUTE_RNG=12345 ROUTE_TL=4.3 "$work/solve" < "$instance" > "$work/route"
    "$work/score" "$instance" "$work/route" >> "$work/results"
done
awk '/^points:/ {total += $2; n++} END {print n, "cases,", total, "points"}' "$work/results"
```

Source SHA-256: `fa3f851877a8aaecac976b3495eac68e8574e5e98239fec3f9669355dcb0ec43`.
