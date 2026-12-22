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
