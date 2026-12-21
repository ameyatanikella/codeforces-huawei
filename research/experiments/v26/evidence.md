# What blocks the next gain

## Official results

I recorded the two new 25-test runs as v25 based on the submission sequence. The pasted results identify compiler modes but omit source hashes. Both runs have 25 OK verdicts, a maximum of 4,750 ms and at most 17 MB.

| Version | Official points | Δ vs v24 | Gap to 914 |
|---|---:|---:|---:|
| v20 | 909.6489713626 | −1.4319692990 | 4.3510286374 |
| v24 | 911.0809406616 | 0 | 2.9190593384 |
| v25 G++20 | 911.2607294460 | +0.1797887844 | 2.7392705540 |
| v25 G++23 | 911.1534065965 | +0.0724659349 | 2.8465934035 |

G++20 led G++23 on 13 cases, trailed on 11 and tied once. Its advantage of 0.1073 is smaller than the paired standard error of 0.2452. The compiler effect is unresolved. Even the sum of the highest observed score per case over the whole CSV is only 912.0248159488. That hindsight calculation is a ceiling for selecting among recorded results only. It places no upper bound on a better algorithm.

The prior simulator estimated +0.10477 for v25 against v24. Across cases its predicted changes correlated −0.365 with G++20 and −0.430 with G++23. Mean absolute prediction errors were 0.04510 and 0.05476 per case. Predicting no change gave smaller errors of 0.03946 and 0.04731. The total looks plausible because errors cancel. I used the simulator to compare solvers on identical inputs and withheld a new set for confirmation. I did not adjust the individual families to fit either posted run.

## Measuring the local optima

I used 25 saved outputs each from v20 and v25 on the same synthetic holdout inputs. The source data are in the prior folder in the evidence archive. These previously scored local routes make the search space observable. The official inputs and orders remain unknown.

| Legal moves on the saved orders | v20 | v25 |
|---|---:|---:|
| Single rotations checked | 517,916 | 510,253 |
| Separated block exchanges checked | 1,474,299 | 1,454,960 |
| Routes with an improvement in either set | 1 | 0 |
| Sum of the best single improvements | 0.003126 | 0.000000 |
| Second-rotation probes at a new boundary | 550,654,509 | 533,402,079 |
| Routes improved by a linked pair | 5 | 3 |
| Sum of the best paired improvements | 0.022739 | 0.010857 |

For each legal rotation I enumerated second rotations that cut at least one of its three new boundary positions, including the ends of the route. Both steps had to be legal. The probe count includes duplicates when multiple boundaries coincide with the second move's cuts. It also includes candidates later excluded by a bound or by the budget or precedence tests. The paired maximum is for one such combination per route. It excludes pairs with an illegal intermediate step, unrelated cuts, longer chains and repeated improvement to convergence. This result applies only to the listed neighborhoods on the saved local routes.

### Which intervals can be discarded exactly

At four ordered boundaries i < j ≤ k < l, write the interior as X M Y. The exchange puts Y M X in its place. X shifts right by l−j, Y shifts left by k−i, and M shifts by (l−k)−(j−i). A range minimum of available position slack checks each shift. The earliest successor of X outside X must be at or after l. The latest predecessor of Y before Y must be before i. Those are the only reversed block pairs in a previously feasible order. Taking j=k gives a rotation. The checker evaluates changed links at the applicable three or four cuts and tests the integer budget. It uses the concavity of log quality to skip candidates that cannot win and checks every new record by rebuilding the order. All reported holdout cases have positive quality.

### What the geometry saves

For a block X let O(X) be total output and P(X) the sum of input prices. The fixed request and output charges cancel between orders. A rotation X Y → Y X changes cost by O(Y)P(X) − O(X)P(Y). More generally let p(t) be the prefix vector of output and price at cut t. The cost change at three increasing cuts i,j,k is the negative signed double area of the triangle p(i),p(j),p(k). Translating the three points together leaves it unchanged. An unchanged prefix before a local move is irrelevant, and an unchanged suffix sees exactly the same total tokens. Reversing the whole order and swapping output and input-price coordinates preserves the variable pair cost when the directed links and constraints are also reversed. Reversing an order alone has no such guarantee.

There is another useful invariance. Add a dummy vertex to close the path and assign zero to its true links. Every vertex now has exactly one incoming and one outgoing link. Subtracting arbitrary row and column prices from a linearized link score changes every complete route by the same constant, provided the dummy links are charged too. The prices matter on a partial route because a missing link leaves two endpoints free. That is the reason to value a damaged link using the alternatives it displaces. The actual log objective remains nonlinear.

## What v26 changes

The v25 solver already made chains of rotations. It tended to discard a partial route if the last new link was poor, even if the next rotation would remove that very link. The new rule gives a limited, temporary credit for opening one such link. It uses the estimated prices of replacing the outgoing and incoming endpoints, minus the current marginal benefit of the link. The credit ranks stalled continuations only. The next step receives the uncredited change and the original random acceptance threshold. A successful chain must pay for the whole change. The best stored solution uses the full log score. Rejected chains unwind in reverse order.

The solver interleaves outgoing and incoming proposals when both lists have the same size. It inspects up to 30 alternatives per level from at most five choices in either direction. Deeper search starts at 62% of the main annealing phase and can join nine rotations in one decision. A branch stops revisiting a cost, gain and risk triple already on that branch. This is a heuristic because different orders can share a triple. No official case ID, score, or seed controls these decisions.

### A precedence barrier that two rotations can cross

Suppose swapping adjacent blocks X and Y puts a required predecessor u in X after its successor v in Y. Immediately after the swap all such u positions are on the right and all such v positions are on the left. Let their position ranges be [Xmin, Xmax] and [Ymin, Ymax]. In a second rotation [a,b) [b,c), the relative order reverses only across the two blocks. Thus all broken edges are repaired exactly when

**a ≤ Ymin, Ymax < b ≤ Xmin, and Xmax < c.**

One must also rule out any newly reversed edge. That is a normal crossing check. The first infeasible state never becomes a saved answer. To bound work v26 attempts this after a subset of rejected proposals, when all conflicts share an endpoint on at least one side. It tests at most 16 second cuts suggested by the extrema and directed candidate lists. This explores feasible permutations with no need to assign an arbitrary penalty per violated precedence edge.

This is an extension of the path-preserving exchange idea in [Gambardella and Dorigo](https://doi.org/10.1287/ijoc.12.3.237.12636). The restricted neighborhood work of [Ergun and Orlin](https://doi.org/10.1016/j.disopt.2005.10.002) is relevant to combining local decisions under a fixed time budget. The boundary inequalities, resource checks and implementation here are specific to this solver. See the included v21 findings for the original review of the twelve attached PDFs and PARCO.

### How I chose the search

I screened 87 settings in 15 groups, including unsuccessful trials. Development inputs overlap across groups. All timed comparisons used v20 and v25 controls. Expanding four-cut chains, following two promising directed links without regard to block length, branching to multiple descendants and aggressively changing the temperature had inconsistent or negative results. In the 72-input screen the interleaved variant gained 0.277 per 25 over v25. Turning off the credit in the base configuration changed its result from −0.031 to −0.266. On separate development screens the interleaved version with precedence repair gained 0.601 and 0.053 per 25. These comparisons motivate testing it on fresh inputs. They do not isolate the effect of precedence repair. I kept a fixed depth schedule and limited repair attempts to avoid the cost of exploring every broken edge. The release uses an exact three-integer comparison for revisits in place of the development fingerprint.

### Implementation checks

The Apple clang 21 C++20 build produced identical assembly for the readable and compact sources after normalization of file names and comments. The submission has 64,820 bytes and 156 line feeds, or 64,976 bytes with CRLF. Its SHA-256 is `8ddf605dc08dd85dc2bc3440e059f8af992af333f820d041e4683d508bef2396`. The original v20 copies were compared. No previous version was replaced.

The independent formula and supplied scorer agreed on all 240 outputs from 80 small instances, including zero quality and irregular whitespace. Exhaustive permutation search confirmed each small optimum within tolerance. The diagnostic programs compared their single and paired move results against brute force on the cases with at least two vertices. The sanitizer comparison passed on 60 outputs with the candidate instrumented. An additional instrumented test verified the following properties.

| Internal check | Observed |
|---|---:|
| Prefix area, resource reversal and row/column cancellation | 17,339 |
| Conflict conditions compared with exact precedence reconstruction | 606,227 |
| Feasible pairs in those comparisons | 29,583 |
| Chain calls accepted / rejected | 94,494 / 89,452 |
| Accepted repairs starting from a blocked rotation | 16,920 |
| Successful chains reaching the last level | 1,817 |
| Small dynamic programming comparisons | 1,200 |
| Nested rearrangement checks | 879 |

These deliberately stressed tests rebuild the integer cost, gain, risk, permutation, positions, prefixes, precedence and active window penalties. Their acceptance rates do not describe the contest distribution. Adversarial budget feasibility is still heuristic.
