# v23 default-time verification

**All 25 local v23 orders were valid and finished under 5 seconds.** The largest elapsed time was 4.878118 s, leaving 121.882 ms on this machine. Peak resident memory across the 25 runs was 26.7344 MiB. A separate 500-agent test used 27.891 MiB. The 256 MiB memory limit had ample margin.

| Build | Valid within 5 s | Mean wall (s) | Max wall (s) | Max CPU (s) | Peak MiB | Local total |
|---|---:|---:|---:|---:|---:|---:|
| v20 | 25/25 | 4.8264 | 4.9171 | 4.7454 | 15.53 | 911.3327462578 |
| v22 | 25/25 | 4.8262 | 4.9179 | 4.7447 | 24.61 | 912.0229539450 |
| v23 | 25/25 | 4.7797 | 4.8781 | 4.7035 | 26.73 | 911.9063777762 |

v23 gained 0.5736315184 over v20 with 13 wins, 6 losses and 6 ties. It trailed v22 by 0.1165761688 with 9 wins, 9 losses and 7 ties. Neither difference establishes a reliable score advantage. These are local results on a previously used synthetic holdout. No submission was made. The best official run recorded in this project remains v20 at 909.6489713626. The latest recorded v22 total is 909.3234615371.

## Procedure

The interrupted benchmark had finished only eight complete cases before an 18-second harness timeout was reported for a v23 process. The workspace also disconnected. The cause could not be determined from the surviving log. The entire test was repeated from scratch. The earlier partial data are retained as `standard_interrupted.csv` and excluded from the totals.

All three C++20 builds were recompiled using Apple Clang 21 with `-O3 -march=native -Wall`. Each ran the sample once before timing. Six workers ran separate single-threaded processes, shuffling build order within each instance. No solver timer or random seed override was set. v23 targets 4.75 s of process time with an elapsed-time guard near 4.92 s. Timings include process launch and exit, excluding the external scorer. A per-process `wait4` call measured CPU time and peak resident memory. The first previously incomplete input, `shh_09_N387.in`, completed in 4.815571 s for v23. Its slowest input was `shh_23_N497.in`.

All 75 order hashes and all 75 sets of scores, gains, risks, costs and budgets were checked again against the supplied scorer. Each exit status was zero and each solver's standard error was empty. On `cost_500.in`, the separate v23 measurement took 4.822 s wall and 4.707 s CPU. Its cost was 1,279,658,679,424 against a budget of 1,297,106,054,108. The independent `/usr/bin/time -l` run reported 4.73 s and a valid order. macOS blocked its kernel clock-rate query, so the standalone memory measurement came from the child resource report. No Windows judge timing is inferred.

The submission has 64,820 bytes and 171 line feeds, or 64,991 bytes after CRLF conversion. The source was unchanged during verification. SHA-256 is `359df8d0322ad47253b3bf23ccde1c5d8726984462fc1d0618478fae7b6a0d4a`.

## Earlier two-second comparisons

| Fresh inputs | Count | Change vs v20 per 25 | Change vs v22 per 25 |
|---|---:|---:|---:|
| Four seeds per modeled scenario | 100 | +1.680 | +0.953 |
| No planted links | 40 | +1.020 | +0.427 |
| Controlled score components | 30 | +1.200 | +0.962 |
| Combined | 170 | +1.440 | +0.831 |

All 680 outputs across four builds passed. The combination of higher collaboration and lower risk outweighed an increased token penalty versus v20. Comparisons at the default timer and two seconds use different inputs, so their differences cannot be attributed to runtime alone.

The supplied scorer matched the independent small-case formula. The synthetic generator remains an unreliable predictor of judge changes. It predicted +0.960 for v22 relative to v20, whereas the official difference was −0.326. Across 150 historical per-case changes the raw model's mean absolute error was 0.08380. The wider generator gave 0.09538 and always predicting zero change gave 0.07780. Rolling component regressions returned 0.07793 and 0.07784. None justified a projection to 915. The archive contains the component analysis and the paired diagnostics.

## What changed in the algorithm

The solver reads one problem instance. It has no information about a preliminary test number, a historical score or a generator seed. It retains the feasible seeds, budget repair and small-instance search of v20. Its main new operations work on the positions and directed edges of the current order.

### Moving the blockers too

Suppose a promising move would change X Y to Y X. It fails when some member of X must precede a member of Y. For a small X, mark every member of Y descended from X. Call the marked subsequence D and the complement C. Try C X D. No vertex in D can precede a vertex in C, since that vertex in C would then also descend from X. Every other potentially inverted edge from X to C is excluded by construction. The reverse operation moves a small Y and its ancestors to the left. Both preserve the order inside each subsequence. A variant extends the mark along a persistent run and adds the required closure again.

The solver tries this after a rejected rotation with at most four vertices on the small side. It caps the marked subsequence at four. It recomputes the changed links and integer cost and updates the window penalties. This allows a single move to cross several precedence barriers. Independent checks reconstructed both the order and its cost. The proof above concerns precedence only. The other constraints still require separate checks.

### Scanning every possible insertion gap

For a block X with totals O(X) and P(X), remove it and consider each gap k in the remaining order. The part of token cost varying with the gap is

`tokens_before(k) × P(X) − price_before(k) × O(X)`.

This follows by adding the interactions of the block with its prefix and suffix. Including X in both prefix sums on the far side of the old location changes this expression by zero. Thus the search can price both directions without making a copy. The changing edge utility at a gap between u and v is the utility of u to first(X) and last(X) to v less the utility of u to v. All internal edges cancel. The score used for ranking uses the current derivative of log(Q + G).

On large instances, every 256th iteration scans the block's legal insertion range for its own windows and incident precedence edges. A table of Gumbel perturbations promotes alternatives that a greedy scan would discard. A normal move check evaluates the effects on displaced vertices and the budget. This is a heuristic drawing on categorical sampling. It makes no claim to sample a stationary distribution. An internal test detected that two extra boundary slots could enter the experimental scan. The ordinary move check rejected illegal proposals. The released scan uses the corrected bounds and was retested.

### Nested rearrangements and crossed cuts

A small parsing table holds the two best retained endpoint combinations for each interval of up to 24 consecutive groups. Two children can be concatenated in either order when the reversed join crosses no precedence edge. A label includes its first and last agent and the entire range of legal start positions. Joining two labels intersects the ranges after adjusting for length. The search also compares different group sizes. A final pass selects disjoint improving rearrangements separated by an unchanged group. This can accept a compound change even if an intermediate move would lose points. Pruning and the tangent approximation mean the parser does not solve the full problem exactly.

For separated blocks X M Y, replacing them by Y M X changes cost by

`det(V(M) + V(Y), V(X) + V(M))`, where `V(A) = (O(A), P(A))`.

The middle self-product cancels. Equal lengths of X and Y also leave every position in M unchanged. This identity was already used in v21. The new search ranks one crossed pair of cuts first, then looks for the second interleaving pair needed to reconnect a single chain. A separate rotation routine reuses a common cost slope for several possible third cuts. Risk stays directed in all operations.

The annealing controller compares accepted moves with the count of successors that actually changed in batches of 8,192 proposals. An immediate reversal counts as activity but leaves the same successor. History over 16 snapshots also identifies durable runs. Late in the search the solver can recombine parts of up to 64 saved peaks, run the parser and polish. Temporary window violations are allowed during search. Only feasible orders qualify for the recorded best solution. As in the baseline, finding a budget-feasible initial order on an arbitrary adversarial input is heuristic.

## Research and rejected approaches

- [Cherry on permutation parsing](https://aclanthology.org/W12-3125/) motivated a way to compose several block moves. The legal starting ranges and determinant charges are specific to this routing problem.
- [Kool, van Hoof and Welling on Gumbel sampling](https://proceedings.mlr.press/v97/kool19a.html) and [Liu on Metropolized independent sampling](https://www2.stat.duke.edu/~scs/Courses/Stat376/Papers/ConvergeRates/LiuMetropolized1996.pdf) informed the conditional gap experiment. Truncation, the reuse of noise and a subsequent feasibility filter change the sampling law.
- [A worm algorithm for the fully packed loop model](https://arxiv.org/abs/0811.2042) suggested carrying a temporarily damaged link through a sequence of moves. [Cuturi on optimal transport](https://proceedings.neurips.cc/paper/2013/hash/af21d0c97db2e27e13572cbf59eb343d-Abstract.html) suggested balancing competing link proposals by normalizing rows and columns. Neither experiment justified keeping it. I also screened region reheating, replica exchange, explicit third-agent prices and bidirectional candidate lists.
- The earlier research record in `research/experiments/v21/findings.md` identifies the pages examined in all 12 supplied papers and the [PARCO](https://github.com/ai4co/parco/tree/a118c704) policy, decoder and conflict handler. The closest connections are the boundary summaries in the AAMAS tutorial, asymmetric effects on neighbors in the scanned constraint paper and conflict handling when two actions need the same destination. The solver uses no trained model.

## Evidence map

The prototype is called `v23` in development runs through `controls.csv`, including `final.csv`, `full.csv` and `broad.csv`. That earlier version has the nested parser and crossed cuts. In the frozen confirmation it is named `proto`. The released solver is `v23` in `confirm.csv`, `standard.csv` and the final resource measurements. The numbered screens, including the earlier, wider gap scan, are exploratory. Their best settings are subject to selection bias. The frozen check uses fresh seeds. The default-time comparison uses a previously exercised set and is a runtime check.

The source in `versions/compact/v23.cpp` is the contest file. The readable version lives in `research/sources/solver_v22.cpp`. `v23.diff` compares it with the formatted v20 source. The archive also contains the original scorer, the measurement history, the generators, checks and raw comparisons. The 25 default-time inputs, all 75 scored orders and the separate 500-agent cost input are included. Other historical large input directories and binaries are omitted.

For the default-time comparison, use a fresh extraction on macOS and run `WORKERS=2 bash research/experiments/v23/default_time.sh` from its root. The recorded run used six workers. The script builds the programs and overwrites the local timing CSV with new measurements. To verify the original results without rerunning the timed search, compile the scorer and run these commands from the root of a separate fresh extraction.

```bash
export BINDIR="$(mktemp -d)"
g++ -std=c++17 -O2 scorer/local_scorer.cpp -o "$BINDIR/score"
cd research/experiments/v23
python3 verify_orders.py orders
```

From the root of a fresh extraction, run the following command to rebuild the submission, compare it byte for byte, compile all three primary solvers, score the samples, test the internal operations, enumerate the small inputs and recompute the diagnostics.

```bash
bash research/experiments/v23/replay-final.sh smoke
```

Omit `smoke` to regenerate the 170 inputs and compare the four solvers. The `all` option adds the 50-case historical stress test. Time-driven searches vary across runs and machines. Use one or two workers unless the machine has at least twice as many physical cores as workers.
