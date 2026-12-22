# Routing v26b and the gap to 914

**v26b is the candidate I would test next.** Keep v25 as the official benchmark. Its best reported score of 911.2607294460 leaves a gap of 2.7392705540 to 914. No v26 or v26b submission was sent. v26b gained 0.3516 per 25 in a fresh 70-input comparison and 0.0392 on the default-time set. The default-time difference is well within the uncertainty. These findings do not establish an official score of 914.

**Where the next gains need to come from.** Across 25 saved v25 routes, every legal single rotation and separated block exchange failed to improve the score. Even the best linked pair of legal rotations per route added only 0.010857 in total. This points to changing which routes the search reaches before it settles. The proposed change ranks an intermediate route by the value of the weak link that the next move can replace. It carries the true deficit through up to nine rotations. Only the final, uncredited score can earn an improvement.

On one saved 497-agent route, the most valuable legal pair began by losing 0.051772 points. It improved both collaboration and cost but added 0.826 risk. The second rotation recovered most of that risk and left a net gain of 0.007538. A rule that accepts only individually profitable moves would miss this sequence.

| Local example | Points | Token cost | Collaboration | Risk |
|---|---:|---:|---:|---:|
| Saved route | 36.350439 | 918,718,653 | 37,027.095 | 43.700 |
| First rotation | 36.298666 | 918,514,280 | 37,030.940 | 44.526 |
| Second rotation | 36.357977 | 918,421,834 | 37,035.275 | 43.782 |

The diagnostic used zero-based half-open cuts (71, 72, 212) followed by (191, 212, 213) on the intermediate order. The witness.py script reconstructs all three orders and checks their scores. The example demonstrates the search barrier. The witness is independent of the timed solver runs.

## Selecting v26b

The first implementation, v26, added a way to repair temporarily reversed precedence edges. An experiment on 25 pairs of mirrored inputs found that disabling this feature gained 0.426 points per 25 over v26 on average. I then held the choice fixed for a second check on 70 new inputs. v26b retains the lookahead, the alternating proposal directions and the repeated-state check. It disables entry into the new precedence repair routine. The previous solver's existing precedence-preserving moves remain available.

Each 1.9-second run used the same inputs for v20, v25, v26 and the build with repair disabled. All 280 outputs were valid. The standard errors below group the two modeled siblings of each profile and use the independent unplanted inputs as separate units.

| Follow-up inputs | Cases | v26b vs v20 | v26b vs v25 | v26b vs v26 | Standard error vs v25 | Wins / losses / ties vs v25 |
|---|---:|---:|---:|---:|---:|---:|
| Modeled | 50 | +1.4872 | +0.2756 | +0.1346 | 0.1181 | 24 / 14 / 12 |
| Unplanted | 20 | +3.0374 | +0.5415 | +0.5464 | 0.3769 | 13 / 7 / 0 |
| Combined | 70 | +1.9301 | +0.3516 | +0.2523 | 0.1361 | 37 / 21 / 12 |

These results describe a separate set of inputs from the first 170 cases. I completed the summary from the saved, validated CSV after the shell wrapper stopped between the benchmark and summary. Every input had one output from all four arms. I used the label noRepair for the component experiment and packaged that configuration as v26b. The release and experimental binaries had the same normalized assembly on Apple clang 21. The code is 64,790 bytes, or 64,944 with CRLF. Its SHA-256 is `032bf71cf209035d7dd3119c869e04049f81d3865bcd726ba28006ace684cf18`. The C++20 build, mock Windows branch, sanitizer smoke comparison and 80 small optimum checks all passed.

### Second default-time comparison

All four solvers ran on the same 25 local default-time inputs. The first comparison is reported separately below. Use the controls from this run for comparisons with v26b.

| Build | Raw local points | Valid | Under 5 s | Max wall s | Peak MiB |
|---|---:|---:|---:|---:|---:|
| v20 | 911.8558270700 | 25 | 25 | 4.8473 | 17.20 |
| v25 | 912.8282130165 | 25 | 25 | 4.8056 | 26.11 |
| v26 | 912.5552243396 | 25 | 25 | 4.8094 | 26.30 |
| v26b | 912.8673747069 | 25 | 25 | 4.8154 | 25.78 |

Against v25 the v26b result was +0.0392 points with 9 wins, 9 losses and 7 ties. The paired standard error was 0.1287.
Against v26 the v26b result was +0.3122 points with 13 wins, 6 losses and 6 ties. The paired standard error was 0.2506.

The paired 95% bootstrap interval for v26b minus v25 was −0.2143 to +0.2867 points. Lower token cost added 0.1525 points, while quality and risk lost 0.0355 and 0.0779 respectively. The slowest v26b run left 185 ms of local wall-time margin. Judge timing can differ.

## Original v26 comparison at two seconds

All 510 outputs from v20, v25 and v26 were valid. I used the same 170 inputs, one seed per solver and a shuffled order within each case. All solvers were compiled before timing with Apple clang 21 using C++20, optimization level 3 and native CPU tuning. The two-second run approximates the slower judge's search budget. Actual compiler and hardware effects remain unknown. All differences below are scaled to 25 tests. The 100 modeled inputs come from four new seeds for each of 25 synthetic profiles. The other 70 stress tests use different generators.

| Inputs | Cases | Δ vs v20 | Δ vs v25 | v26 wins / losses / ties vs v25 |
|---|---:|---:|---:|---:|
| Modeled profiles | 100 | +1.6610 | +0.0805 | 37 / 38 / 25 |
| No planted links | 40 | +3.5632 | +0.6845 | 29 / 11 / 0 |
| Controlled cost, gain, risk, roles and ties | 30 | +2.5051 | +0.4070 | 19 / 8 / 3 |
| All | 170 | +2.2576 | +0.2802 | 85 / 57 / 28 |

The pooled standard error for the v26 change over v25 is 0.1253. The estimated change was largest on unplanted instances. On the six controlled cases with many tied links, v26 lost 0.6828 per 25. Six cases do not support a robust family estimate. The gain on the closest modeled profiles was smaller than its standard error of 0.1778. No case-specific choices were made based on these held-out measurements.

### Contribution by score factor

I decomposed each paired score difference by multiplying each change in log quality, cost and risk by the logarithmic mean of the two scores. Summing the three columns reproduces the measured difference up to rounding. Intervals resample pairs of runs, clustering the four modeled siblings of each scenario. They do not capture generator mismatch or a change of compiler.

| v26 minus v25 per 25 | Quality | Token cost | Risk | Approx. 95% interval on total |
|---|---:|---:|---:|---:|
| Modeled | −0.115 | −0.063 | +0.258 | −0.312 to +0.375 |
| Unplanted | −0.686 | +0.232 | +1.139 | +0.253 to +1.132 |
| Controlled | +0.499 | −0.027 | −0.065 | −0.026 to +0.822 |
| Default time | −0.115 | −0.020 | −0.104 | −0.860 to +0.289 |

The most repeatable advantage in these runs is lower risk on the unplanted cases. Charging less for risk to chase higher collaboration would work against the largest observed gain in that group.

## First default-time verification for v26

All three builds ran with no time or seed override on each of 25 previously used synthetic inputs. The first attempt was interrupted before any result was recorded. I restarted the entire default-time comparison and rescored all 75 outputs, verifying their hashes, costs, gains, risks and point totals. I used six workers for this comparison and eight for the two-second comparison. Each executable used a single thread.

| Build | Local points | Valid under 5 s | Mean wall s | Max wall s | Peak MiB |
|---|---:|---:|---:|---:|---:|
| v20 | 911.3188868894 | 25 / 25 | 4.7614 | 4.7907 | 15.09 |
| v25 | 912.6928693433 | 25 / 25 | 4.7137 | 4.7379 | 25.80 |
| v26 | 912.4530166674 | 25 / 25 | 4.7142 | 4.7355 | 25.84 |

v26 won eight cases against v25, lost ten and tied seven. Its deficit was 0.239853. Even choosing between these two orders separately on each input with perfect hindsight would give only 912.997888 on this local set. That comparison does not predict a judge total.

An extra 500-agent cost case used 24.219 MiB and took 4.698 seconds. The v26 order cost 1,277,961,808,174 against a budget of 1,297,106,054,108. A separate system timing run returned another valid order and reported 4.69 seconds. The operating system denied the clock-rate query from the time utility. Peak memory comes from per-process resource reports.

## Exact reversal experiment

I generated 25 additional inputs with outputs and input prices from 1 through 10,000. On each I set every output price equal to the request length, 1,500. The order-independent part of the cost was then 1,500 times the sum of all outputs and input prices. For the paired instance I swapped the two resource columns, transposed both directed matrices, reversed all precedence edges, and reflected every interval [l,r] to [N+1−r,N+1−l]. This preserves the budget and makes every order correspond to an equally scoring reversed order. All 250 full-run outputs retained their exact integer costs, gains, risks and points to the scorer's precision after mapping them to their partners.

This test distinguishes two questions. The reversed representation can lead a heuristic to new solutions. Reaching them requires search time, so I tested whether two shorter runs actually help.

| Solver | Average of full orientation totals | Best of both full runs, double budget | Best of two half runs, equal budget | Effect of splitting |
|---|---:|---:|---:|---:|
| v20 | 955.6121 | 956.2458 | 954.6134 | −0.9988 |
| v25 | 958.3612 | 959.0761 | 957.3554 | −1.0058 |
| v26 | 958.2932 | 958.8638 | 957.7744 | −0.5188 |

Both full searches ran for 1.85 seconds each. The equal-budget strategy kept the better of two 0.925-second runs. The split lost on 15 of the 25 base instances for v26. Its paired bootstrap interval was −1.029 to −0.009 points. I retained one full search. These local totals use different instances from the competition and cannot be compared with 914.

On the same 25 pairs, v26 averaged −0.0681 versus v25, +0.1094 versus v26 without the temporary credit, and −0.4257 versus v26 with the new precedence repair disabled. The approximate 95% intervals were [−0.596, +0.395], [−0.286, +0.483] and [−0.916, +0.038], respectively. I treated the two orientations as one statistical unit. The last difference motivated an additional comparison with independent seeds.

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

## How big a route change would close the gap

Write the log-score change on each case as

    log((Q+Gnew)/(Q+Gold)) + (Cold−Cnew)/B + 0.002(Eold−Enew).

A uniform log improvement of 0.0030015138 on all 25 cases scales 911.2607294460 to 914. That corresponds to any one of the following changes if the other two factors are fixed.

- A reduction in token cost of 0.300151% of the budget on every case
- A reduction of 1.500757 in cumulative risk per case
- A 0.300602% increase in Q+G on each case

The needed gain is 0.109571 points per case on average. A nonuniform combination is also possible. In that case the exact test is to sum the previous case score times expm1 of its log improvement. The score alone cannot identify which factor is limiting on a hidden instance. The uniform equivalents describe the size of the target and do not establish that every test has that much headroom.

## Reproducing the results

From the extracted archive run `bash research/experiments/v26/replay.sh`. It rebuilds v26 and v26b, checks the samples and small optima, verifies the saved default-time orders, recreates the mirrored inputs and checks the mapped scores. The `all` argument also redoes both move censuses, timing comparisons and the component experiment. The replay defaults to two workers. Use an isolated directory since rerunning experiments regenerates result files. Timed scores vary. The development scripts and raw screens are included for inspection. Their historical scratch inputs come from the v25 generators. Both posted official runs were added to the score history as groups of 25 tests. No submission was sent.
