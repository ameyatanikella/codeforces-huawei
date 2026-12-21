# v34 • Testing a new search against v27b

**Keep v27b as the competition reference.** v34 lost on both independent panels, including all four groups at the normal time setting. The best reported preliminary total is still 911.7276417861 for v27b. Reaching 914 requires another 2.2723582139. There is no Codeforces result for v34. No submission was made.

The experiment started from the readable v27b source, verified against its original release. The v27b competition file remained byte-identical. v34 was frozen before evaluating the new inputs. v33b and v33c ran only as historical controls. The prior solver changes were excluded from the new build.

## Results that determine the decision

Positive values favor v34. All effects are measured in points per 25 local cases, relative to v27b on the same inputs. The interval is a paired bootstrap over the 25 estimated generator profiles.

| Stage | Cases | Wins / losses / ties | vs v27b | vs mean of two v27b seeds | 95% interval vs v27b |
|---|---:|---:|---:|---:|---:|
| Selected development setting, 1.90 s | 50 | 22 / 21 / 7 | +0.419 | — | Selection data |
| Frozen candidate, 2.00 s | 100 | 30 / 49 / 21 | −0.328 | −0.210 | [−0.626, −0.026] |
| Frozen candidate, default time | 50 | 18 / 20 / 12 | −0.241 | −0.068 | [−0.501, −0.010] |

The development gain was the highest among several settings tried on reused inputs. Its reversal illustrates the cost of choosing a winner on a small sample. The same v27b executable with a different seed also lost 0.346 per 25 on the full-time panel. That comparison shows why the bootstrap interval alone is insufficient to attribute the loss to the algorithm. Each seed was run once on each case. Comparisons against the two-seed average also failed to show an advantage.

| Profile group | 2-second change | Default-time change | Default-time cases |
|---|---:|---:|---:|
| Earlier fitted generator | −0.479 | −0.188 | 13 |
| Alternative fit and size | −0.469 | −0.181 | 12 |
| No planted links | −0.170 | −0.236 | 12 |
| Directed chain stress | −0.194 | −0.354 | 13 |

### What changed in the score

| Budget | Collaboration contribution | Token cost contribution | Risk contribution | Total |
|---|---:|---:|---:|---:|
| 2 seconds | −0.347 | −0.086 | +0.104 | −0.328 |
| Default | −1.230 | +0.324 | +0.665 | −0.241 |

The full-time result points to a specific problem. The search broke valuable collaborations while finding cheaper, safer routes. The lost quality outweighed both savings. The quality effect was negative in every full-time group. The data cannot tell us whether the official test generators respond the same way.

The decomposition is exact up to scorer rounding. For scores p and q, take the multiplier (q − p) / log(q / p), using p for a tie. Multiply each change in log quality, negative bill divided by budget and negative 0.002 times cumulative risk by that multiplier. The three terms sum to q − p. In the CSV the quality term is obtained by subtraction.

## Why the benchmark changed

The old standard set predicted the sign correctly on **four of seven** available historical transitions between measured versions. The average absolute error was 0.398 points per 25. The analysis used each version's contemporaneous control, the G++20 result for v25, and no v28 files. These seven transitions are a small, selected history. They do not estimate a general success probability.

The new process is designed to reject weak evidence before trying a submission. It cannot infer the judge's hidden cases from aggregate scores. To check that limitation, the 2-second panel included older builds with known official outcomes.

| Comparison vs v27b | Reported judge change | New local change | Local 95% interval | Per-profile correlation with judge change |
|---|---:|---:|---:|---:|
| v20 | −2.079 | −1.448 | [−2.062, −0.917] | 0.493 |
| v33b | −0.399 | +0.099 | [−0.205, +0.415] | 0.084 |
| v33c | −0.430 | −0.015 | [−0.224, +0.191] | 0.222 |

The new benchmark distinguished the larger v20 gap. v33b still looked slightly favorable by its mean, and v33c was almost tied. Neither version passed even the first uncertainty check. The new decision rule would have withheld both. This is a retrospective check made with the results known. The uncertainty bands describe the **local** groups, and do not cover every reported judge result. Do not translate a small positive local mean into a predicted leaderboard score.

### Reusable procedure

1. Generate and hash all inputs before selection. There are 50 development, 100 short-run evaluation and 50 full-time evaluation cases, each with a different seed and file hash. They range from 30 to 500 agents. Each estimated profile appears twice, four times and twice, respectively. Generator settings are hypotheses about relevant behavior. Neither the agent counts nor the families of the hidden tests are known.
2. Keep one earlier fitted family per profile. Draw an alternative from a different fit when available. For the two missing alternatives, vary the windows and precedence and remove planted edges. Add separate unplanted and directed-chain stress cases. Vary agent counts within the estimated ranges outside the old generator. All 25 profiles receive equal total weight within a panel.
3. Freeze the candidate source, scorer setup, controls, manifests and interpretation rules. Shuffle the inputs and the order of the builds within each input. Use v20, default-seed v27b and alternate-seed v27b as controls. The primary comparison always uses the default seed. Compare against the average of both seeds as a sensitivity check.
4. Keep all ties. An invalid order, timeout or crash counts as zero. A host interruption during a valid run triggers one retry of the whole input across every arm. Both sets of results remain available. This affected one development comparison. Neither frozen test panel required retries.
5. Average differences within profile. Resample all 25 profile clusters with replacement 12,000 times. Check the result after dropping each profile separately. Require an advantage at both time budgets, lower interval endpoints above zero, no single profile driving the result, and clean validity and timing before recommending a submission. The rule is recorded in gate.md.
6. Allocate a new independent seed stream for future changes. The archive contains a command-line runner for a new standalone C++ file. Its preparation and analysis were checked using a renamed candidate. The full v34 evaluation used the six-arm and four-arm scripts in the archive.

## Search mechanisms investigated

### 1. Simultaneous cyclic transfers of disjoint fragments

This alternative represents the route by intervals. A directed edge from one interval to another proposes replacing the latter with the former. Intervals may have different lengths and one may have zero length. An untouched agent between selected intervals keeps the new boundary links distinct. A cycle can change several distant parts of the route at once without requiring each intermediate transfer to be a valid permutation.

A sparse graph ranks promising transfers by new boundary gain, risk and the first-order bill of moving a block across the current output and price prefixes. The search limits the number of outgoing choices and prunes partial paths, so its neighborhood coverage is incomplete. Before evaluating a closed cycle, account for the interactions between all changed blocks.

For a slot j in route order, let ΔO and ΔP be incoming minus outgoing output and price totals. Let P_old be that slot's original sum of prices. The correction to the prefix estimate is the sum over slots of

    (sum of earlier ΔO) × ΔP − ΔO × P_old.

The first term accounts for interacting transfers. The second removes the original slot's own price from its suffix interaction. The implementation reconstructs candidates that survive this filter and checks the full score, precedence, budget and intervals. The proof of this correction applies to the cost estimate. Candidate ranking and filtering remain heuristic.

I tried four settings on the same 50 saved v27b development routes, up to 0.2 seconds per route per setting. The largest observed improvement was 0.000644 points on one case. The best setting averaged only 0.000322 per 25. The prototype is in loop.inc, probe.py and measure.py. v34 excludes this operator.

### 2. Search with temporary link penalties

If an agent keeps the same successor at successive observations, its link may be trapping the route, or it may be genuinely excellent. To distinguish those possibilities experimentally, I tested penalties based on age, price, displacement and alternative links. The selected version ranks links by persistence with randomized tie breaking. During the main search for N of at least 50, while soft window search is active, it observes the route every 131,072 attempts between 52% and 91% of annealing. It replaces the previous marked set with approximately 6% of the route's links. An agent with no current successor is skipped at that observation.

The temporary penalty is encoded in the two internal risk tables. The maximum extra risk is 350 thousandths, so a marked risk is at most 1,350 thousandths. The solver removes those charges before saving the risk of an incumbent and restores both tables before closing this phase. The penalty is a search device only. The route submitted to the scorer always uses the original problem data.

### 3. Delayed acceptance

Starting at 53% of annealing, compare the present route against the one sampled 64 batches earlier. Each batch has 256 attempts, giving a delay of 16,384 attempts. Store the unmarked log quality minus risk, the bill divided by budget and the weighted position penalty separately. Apply the current global price and pressure to both snapshots. Each snapshot retains the per-agent window weights from when it was saved.

If the present route is better, allow spending up to that improvement, capped at 3.2 times the current temperature. The delayed allowance contributes one quarter of the acceptance allowance. The remaining three quarters use the inherited randomized allowance. This changes how the solver escapes stalled routes. It leaves the legal-output rules and final objective intact.

### 4. A controlled test of the two mechanisms

A development-only binary replaces the timer with a deterministic counter and stops at annealing exit. It runs the same 50 inputs with four feature settings. All 50 groups had identical prefix hashes immediately before the intervention, matching RNG state as part of each hash, and identical final iteration counts. Extra work per attempt is free under this comparison, so a timed comparison is still required.

| Change from the unmodified acceptance policy | Delta per 25 | Standard error | Wins / losses / ties |
|---|---:|---:|---:|
| Temporary link penalties only | +0.091 | 0.103 | 24 / 20 / 6 |
| Delayed acceptance only | +0.187 | 0.144 | 25 / 15 / 10 |
| Both mechanisms | +0.135 | 0.144 | 23 / 19 / 8 |

There is no compelling evidence that the two mechanisms help each other. The controlled test reused development inputs. The two independent timed tests determine the recommendation.

## Verification

- The original v27b competition source has SHA-256 66c74df49b1ba1849849edf0d4072f4781de6dc8e3dec2275925a958c9940a1d. The frozen v34 hash is 58ef5122f48c4bc0845f7b81dda29a788d01221ae67eb36d5e0eebec87fd7ff6.
- All 800 evaluation outputs, including 150 v34 outputs and the controls, passed the supplied scorer and an independent permutation, window, precedence, budget and score check. The independent implementation uses integers for thousandths and decimal arithmetic for the final exponential. It verifies hashes for inputs and outputs.
- All 150 v34 runs were under five seconds locally. The worst default-time v34 wall time was 4.883746 seconds. Peak v34 resident memory was 29.141 MiB. These are measurements on Apple Clang 21, ARM64, using C++20 and native optimization, with at most eight workers. Resource use was measured with wait4. The host denied the extra clock query for the separate time -l check. The corresponding 500-agent route passed the scorer.
- The compact and readable implementations produced matching normalized assembly. v34 is 64,828 bytes with LF and 65,028 bytes with CRLF. C++17, C++23 and Windows timing branches received syntax checks. No GNU compiler or Codeforces timing was available here.
- Sanitizer tests ran 149 times across 45 inputs. Assertions covered 4,342 penalty updates, 1,153 record improvements while marks were active and 38 forced early exits. The stress instrumentation shortens the observation period on some runs. An additional 80 small exhaustive cases matched the optimum for each of v20, v27b and v34. Small cases validate the inherited exact path.

## Sources and implementation notes

The cyclic transfer idea draws on [Thompson and Psaraftis, Operations Research, 1993](https://doi.org/10.1287/opre.41.5.935) and [Ahuja and colleagues on improvement graphs](https://dspace.mit.edu/entities/publication/59b6d770-cc26-491d-bc13-7206a0590927). The single-route cost correction, disjoint intervals and directed constraints are specific to this experiment. [Voudouris and Tsang, European Journal of Operational Research, 1999](https://doi.org/10.1016/S0377-2217(98)00099-X) motivated the temporary penalties. [Burke and Bykov, European Journal of Operational Research, 2017](https://ideas.repec.org/a/eee/ejores/v258y2017i1p70-78.html) motivated the delayed comparison. The particular hybrid, timing choices and outcomes are experimental.

If another design is attempted, measure how many persistent links can be replaced without sacrificing their directed gain. A link's age alone did not predict that it was safe to break. Keep the v34 holdouts as historical evidence and generate fresh evaluation streams.
