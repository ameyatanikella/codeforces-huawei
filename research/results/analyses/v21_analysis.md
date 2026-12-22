# Multi-Agent Collaboration Routing · v21

**910.365 projected on 25 tests** from 100 new synthetic cases, a gain of **+0.716** from v20's official 909.649. The projection is 4.635 short of 915. There is no official v21 result. I left both copies of v20 and the official CSV unchanged. No submission was made.

## Evidence for the choice

| Comparison | Cases | v20 per 25 | v21 per 25 | Raw change | Wins / losses / ties |
|---|---:|---:|---:|---:|---:|
| Fresh proxies, 2 s | 100 | 904.007 | 904.697 | +0.690 | 55 / 23 / 22 |
| tests3, hard and fp, 2 s | 73 | 1012.156 | 1012.599 | +0.443 | 39 / 18 / 16 |
| Reused proxy suite, default clock | 25 | 911.450 | 911.672 | +0.222 | 12 / 6 / 7 |

Every row compares both solvers on the same inputs with the same solver seed. The first row is the primary estimate. The other rows check different input distributions and clocks. The combined stress result includes a 0.062% drop on tests3 and gains of 0.084% on tests_fp and 0.111% on tests_hard. Totals from different family mixes are not directly comparable.

The fresh cases comprise four disjoint seeds for each of 25 modeled scenarios. The v21 solver never sees those scenario numbers. The four 25-case totals were as follows.

| Synthetic suite | v20 | v21 | Change |
|---|---:|---:|---:|
| hold5 | 904.302 | 905.252 | +0.949 |
| hold6 | 912.619 | 913.231 | +0.612 |
| hold7 | 895.356 | 895.326 | -0.030 |
| hold8 | 903.751 | 904.979 | +1.228 |

For each input I multiplied the corresponding official v20 points by the relative change in its paired local run. I averaged the four changes for each scenario and added their sum to 909.648971. The middle 95% of 10,000 resamples of the four inputs within each scenario gave a change of **+0.429 to +0.998**. This measures local sampling variation only. Family estimates, unknown generator parameters, judge time and the historical run-to-run noise of roughly ±2 points can dominate it. A gain of this size could disappear on the judge.

A first-order breakdown of the anchored change gives +2.610 points from collaboration, -2.833 from token cost and +0.938 from risk. These are the v20-weighted changes in log quality, −Cost/B and −0.002E, so they need not sum exactly to the score difference. On these new cases, collaboration and risk improved together, but the extra token cost consumed most of that gain. The pair-price term has room to improve. The current data support a modest improvement over v20 and give no evidence for a 915 average.

### Checking the evaluator first

I rebuilt the supplied scorer and compared its constraints and arithmetic with the statement. It scored the two sample orders 14.0714859355 and 0.1836316438. I retained its formula. The official CSV records points, time and memory. It contains neither private instances nor submitted orders. I therefore tested the model of the judge's inputs separately.

I compiled the five available versioned files from v15 through v20, plus the separate densegate variant of v17. Six binaries × three synthetic suites × 25 tests produced 450 valid results at the 2-second local budget. There is no v19 submission source. The v19 experiment directory contains research variants. The CSV has no official v18 or v19 entry. The quarter-duration v17 probe is not a full-duration version.

| Version | Mean local total | Official | Calibrated total | Error vs official | Raw → calibrated per-case MAE |
|---|---:|---:|---:|---:|---:|
| v15 | 906.700 | 907.141 | 906.498 | −0.643 | 1.922 → 0.108 |
| v16 | 907.141 | 906.805 | 907.118 | +0.313 | 1.939 → 0.055 |
| v17 | 908.010 | 907.486 | 908.054 | +0.567 | 1.919 → 0.052 |
| v17 densegate | 908.855 | 908.550 | 908.868 | +0.319 | 1.935 → 0.081 |
| v18 | 907.505 | — | — | — | — |
| v20 | 909.251 | 909.649 | 909.103 | −0.546 | 1.938 → 0.068 |

Each calibrated prediction uses the mean ratio of official to simulated scores of the other measured versions at that scenario. The v20 row uses only earlier versions. The earlier rows are leave-one-version-out diagnostics and can use later scores. The existing scenario profiles already use historical observations through v17 densegate. Holding out v20 therefore checks the change of solver on known scenario profiles. It cannot establish accuracy on new families. The large reduction in per-case error comes largely from calibrating the level of each scenario. For v20, positive and negative errors happened to cancel better in the raw total.

### Selection and checks

- The first candidate projected 910.227 on a different set of 100 new cases. Its better collaboration and lower risk came with a substantial token-cost increase. That result motivated the pair-price experiment.
- A comparison on 147 development instances with seed 34289 favored the new price by 0.193 ± 0.114 points per 25 over that first candidate (one paired standard error). The directional improvement was present in both the 75 modeled cases and the other 72. The advantage of this component alone remains uncertain. I froze it before scoring the four primary suites.
- The compact submission is 64,897 bytes over 112 lines, or 65,009 bytes with CRLF. The readable and compact builds produced identical Apple Clang assembly after normalizing the filename and comment spacing. The Windows timing branch received a syntax check only.
- A dedicated run on N=500 took 4.734 s and peaked at 28.812 MiB. The longest of 25 default-clock runs took 4.907 s. macOS blocked clock-rate access for `/usr/bin/time -l`, so isolated child resource usage supplied the peak memory measurement. Neither limit is guaranteed on other machines.
- The sanitized test program compared 84,727 rotations and 102,922 exchanges against full recomputation. It also checked 1,200 dynamic-program outcomes against exhaustive enumeration in restricted neighborhoods with constant gains. All passed. A stale sentinel found in the repeated-instance harness was explicitly reset before the final checks. The sanitizer smoke suite returned 40 valid control and candidate outputs.
- An independent end-to-end test enumerated all orders on 80 instances with N from 1 to 8. Both solvers matched the optimum to tolerance on all 80. It checked mixed whitespace, zero gains or output, maximum prices, binding budgets, precedence and the single-agent zero-quality case.
- Budget repair for large instances is heuristic. A guarantee that a feasible solution exists does not prove the solver will find one before the deadline. No benchmark result establishes global optimality.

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

### 5. How expensive is a particular link?

The cheapest unconstrained order sorts by increasing O/pin, with zero-output agents first. For each pair this order realizes the smaller of the two possible products. Let H(o,p) be the sum over agents k of `min(o × pin[k], O[k] × p)`. Contracting u followed by v into an indivisible job gives the following exact extra cost in that relaxation.

```
H(Ou + Ov, pu + pv) - H(Ou, pu) - H(Ov, pv)
+ max(0, Ou × pv - Ov × pu)
```

The self terms in H cancel. The last term fixes the internal direction. Sorted prefix sums and binary search evaluate the formula for all ordered pairs in O(N² log N). It was checked against exhaustive enumeration on 672 ordered pairs, including zero outputs. Windows and precedence can already force expensive inversions. This quantity therefore need not equal the additional cost of that link under the real constraints. v21 uses 30% of its budget-normalized value for proposal pricing only. Final acceptance into the incumbent always uses the original objective.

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

## Reproducing the comparison

All paths in this note are relative to the project root or to the unzipped evidence directory. The submission is `versions/compact/v21.cpp`. The readable source is `research/sources/solver_v20.cpp`. They use standard C++20 and the same search logic. Compiling on the target toolchain remains advisable.

```sh
g++ -O3 -march=native -std=c++20 -Wall versions/compact/v21.cpp -o solver21
g++ -O2 -std=c++17 scorer/local_scorer.cpp -o score21
./solver21 < research/tests/ex/ex1.in > example21.out
./score21 research/tests/ex/ex1.in example21.out
cd research/experiments/v21
python3 calibrate.py
python3 report.py blind.csv stress.csv full.csv
python3 audit.py blind.csv blind
WORKERS=2 bash replay-final.sh
```

Use `bash replay-final.sh smoke` for just compilation, sample scoring, byte parity and exhaustive checks. The full script regenerates the blind inputs and interleaves the two solvers, preserving the original measurements. Set WORKERS to at most half the physical core count. The recorded run used eight workers on 18 physical cores. Python versions and timer jitter can change synthetic inputs or the last search iteration. The benchmark supplies ROUTE_TL=2 and ROUTE_RNG=12345. With those unset, the solver uses its normal contest clock and seed 12345. The default targets 4.75 s CPU with a 4.92 s elapsed-time guard. Clock checks occur at intervals, so this leaves limited margin.

The original calibration runs are in `replay.csv`. The per-version predictions are in `calibration.csv`. The predictor in `audit.py` reads a new paired result with v20 as the control, including two-digit scenario numbers in the filenames. It anchors each relative improvement to the recorded v20 score for that scenario. `blind_paired_v21.csv` has the input-by-input breakdown. The archive includes the generator, its scenario parameters, the scorer, both solver versions, the final build scripts, the oracle tests and the recorded comparisons. The development scripts are retained as experimental records. Some rely on additional project directories. Only the final comparison is designed to run from this archive alone. It does not include third-party PDFs or the large generated inputs.

Experiments 1–17 were screens on reusable development cases. In round 5 a precedence test was corrected. Only `fix5.csv` counts for that round. The `v21` arm in rounds 14–18 and `freeze1/` refers to the first candidate. The `rank` arm in round 18 is the readable final candidate. That round used a new solver seed on familiar instances. The final `blind.csv` is the test of the compact build on unseen inputs. The 25 default-clock cases and the stress tests measure behavior under different conditions. Do not add those gains to the blind result. All estimates concern a 25-case equivalent. The actual 100 final cases remain unseen.

Submission SHA-256 `54d6b84944680a6ee70f5fe48d037992b962f5b83977e8a2aac53708c515aac3`
