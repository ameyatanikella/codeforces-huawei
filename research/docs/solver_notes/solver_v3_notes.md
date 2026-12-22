# Routing solver v3

The submitted v2 result is **869.3617584119**, with valid outputs on all 25 preliminary tests. Reaching 1,000 requires another 130.6382415881 points, a 15.027% increase. The v3 source is a tested candidate for the next submission. Its official score is unverified, and the measured local gains are much smaller than that target.

## Changes

The new search enumerates directed three-edge exchanges that move two adjacent route fragments past each other. A dynamic program chooses several disjoint exchanges with an unchanged agent between them. Their edge and token-cost changes can be added without interaction. Precomputed precedence limits and position slack rule out illegal exchanges cheaply. An arc-penalty phase encourages exploration around a local optimum. The solver retains the best feasible route measured by the original scoring function.

The schedule spends more time on the initial annealing run and then applies these exchanges. It retains the existing feasibility construction, small-instance enumeration, subset budget repair and final local improvement. Experiments with parent recombination, beam search, fragment annealing and joint reinsertion had mixed local results.

The default stopping rule permits 4.55 CPU seconds and imposes a 4.80-second wall-clock cap within the algorithm. Setting ROUTE_TL explicitly selects a wall-clock budget, allowing direct comparison with v2. Input parsing and seed construction count toward the budget. Local runtime measurements include process overhead.

## Paired comparison

Both solvers used the same 25 previously unseen synthetic instances, seed 12345 and explicit ROUTE_TL=4.3. Two processes ran at a time, pairing v2 and v3 for each input. The cases include clustered gains, layered precedence, correlated gain and risk, sparse high-gain edges and smooth interactions, at sizes 36, 86, 160, 310 and 500. These families are locally constructed stress scenarios.

| Solver | Total points |
|---|---:|
| v2 | 858.808993 |
| v3 | 860.340963 |
| Change | +1.531969 |

V3 improved 15 cases, regressed on 5, and tied on 5. All 50 paired outputs passed the supplied scorer.

## Default settings

The exact delivered source also completed three 25-instance suites using its default timer.

| Synthetic suite | v3 points |
|---|---:|
| New stress families, unseen seed | 859.444557 |
| Earlier suite 3 | 988.702092 |
| Earlier holdout, seed 20261210 | 1015.362220 |

All 75 outputs were valid. The longest observed wall time was 4.903 seconds. These totals cannot determine an official preliminary score.

AddressSanitizer and UndefinedBehaviorSanitizer completed randomized verification of 254,205 move deltas and feasibility predicates, 110 list schedules, and 24 seven-agent exhaustive optima. The new exchange search was checked on these randomized valid routes. Both published examples and the single-agent and maximum-size stress cases passed. Compilation used Apple Clang in C++17 mode. GNU G++17 7.3 on the judge has not been tested locally.

The source reads one instance from standard input and prints one permutation. Submission remains under the user's control. The official target remains unmet until a judge result establishes it.
