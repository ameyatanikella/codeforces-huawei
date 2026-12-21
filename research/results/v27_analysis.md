# Routing v27 and the path to 914

**Keep v26b with GNU G++20 as the official reference.** Its verified judge total is 911.5375963054. The two candidates are v27 and its faster implementation v27b. v27 gained 0.0574 per 25 on the full 170-case local comparison, was effectively tied on the 100 closest modeled cases, and lost 0.0539 on the 25 default-time cases. These results do not establish an improvement against v26b. v27b gained 0.0376 per 25 across a separate 70-case comparison, with a standard error of 0.1618. No new version was submitted.

The most useful change was distinguishing a single poor connection that can be repaired from a bad move overall. The solver can now explore a temporarily poor connection and remember unsuccessful repairs by their endpoints. The next hard problem is choosing repairs that preserve collaboration. On the modeled inputs, reductions in risk were nearly canceled by losses in gain. The experiments below separate that search problem from the mathematical cost bound and from compiler effects.

## How much needs to change

A uniform relative improvement of about 0.270% would take 911.5376 to 914. Holding the other terms fixed, this would require saving roughly 0.270% of the budget on every test, cutting cumulative risk by about 1.35 on every test, or increasing Q + G by about 0.270%. Some tests have very little flexibility. If gains are concentrated on the remaining cases, those cases have to contribute more. This calculation gives a scale for evaluating future changes.

## v27b implementation and timing

v27b keeps the same proposal and acceptance rules as v27. It changes four implementation details.

- A rotation copies the shorter block into a scratch buffer sized for the largest instance and shifts the longer block once.
- After a move, the prefix of position penalties only needs a serial rebuild inside the changed interval. When the old total was nonzero, later prefixes all change by the same signed amount. An all-zero prior total can mean the prefix buffer is stale. That case still triggers a full rebuild when a penalty first appears.
- If all propagated position windows cover the entire route, position penalties are identically zero. This permits skipping their maintenance. Precedence and budget checks stay active.
- The repair loop reads the packed gain and risk values from the same table used to evaluate the proposed rotation.

On 55 paired development cases with 1.5 seconds per process, mean main-loop iterations increased by 3.62%, with median +3.77%. The corresponding mean score change was −0.074 per 25, with a standard error of 0.177. Extra iterations change the timing of the cooling schedule and may produce different answers. The experimental acceleration on v26b had mean throughput +5.05% with a score change of −0.126 per 25. Holding the language mode at C++20 made the implementation comparison easier to interpret.

v27b passed a separate sanitizer run, all 80 small optimum comparisons, both Windows syntax checks and the C++17 and C++23 syntax checks. Its readable and compact builds had the same normalized local assembly. The source is 64,785 bytes, or 64,944 bytes with CRLF. Its SHA-256 is `66c74df49b1ba1849849edf0d4072f4781de6dc8e3dec2275925a958c9940a1d`.

A second comparison used 1.9 seconds per solver on another 50 modeled and 20 unplanted inputs. The 280 outputs from v20, v26b, v27 and v27b were valid. Compared with v26b, the v27b change was +0.0508 per 25 on modeled cases and +0.0045 on unplanted cases. The overall change was +0.0376 with a standard error of 0.1618. It won 28, lost 29 and tied 13. Its advantage over v27 in the same comparison was +0.1243 with standard error 0.1750.

Both confirmation batches included v27 and v26b. Pooled across 240 inputs, v27 gained 0.0153 per 25 with a standard error of 0.0802. Restricting that comparison to the 150 modeled cases gave −0.0765. The generator uses a separate seed for each batch, including when a stress-test file has the same name. The combined analysis keys each input by batch and groups modeled siblings by profile.

With elapsed time replaced by a deterministic counter in two test-only builds, v27 and v27b returned identical permutation hashes on all 55 inputs. This tests the implementation change at equal work.

For the default-time rerun I kept the same 25 inputs and timed v26b again alongside v27b. These totals should be compared within the rerun, since the main search is time-dependent.

| Build | Local points on 25 | Maximum wall seconds | Peak MiB |
|---|---:|---:|---:|
| v20 | 911.5336331397 | 4.827987 | 17.11 |
| v26b | 912.6729020224 | 4.776947 | 26.16 |
| v27b | 912.7250840362 | 4.771094 | 27.13 |

All 75 outputs were valid, independently rescored and under five seconds. v27b gained 0.0521820138 against v26b with 10 wins, eight losses and seven ties. A paired bootstrap interval of −0.371 to +0.469 includes zero. Lower cost added 0.279 and lower risk added 0.528, while weaker collaboration cost 0.755. The v26b control alone moved by 0.1314 between the two timing batches, more than the observed advantage. The local total of 912.7251 should not be read as a judge forecast.

## v27 release checks

The 170 fresh cases used two seconds per solver as an approximate judge-speed experiment on this Mac. Each of 510 outputs passed the supplied scorer. Changes are scaled to 25 tests, with v26b as the baseline. The four synthetic siblings of a profile are grouped for uncertainty estimates.

| Fresh cases | Count | Change vs v26b | Change vs v20 | Wins / losses / ties vs v26b |
|---|---:|---:|---:|---:|
| Modeled profiles | 100 | −0.0095 | +1.7033 | 38 / 35 / 27 |
| Unplanted | 40 | +0.2483 | +3.0016 | 19 / 21 / 0 |
| Controlled | 30 | +0.0258 | +2.5317 | 14 / 12 / 4 |
| All | 170 | +0.0574 | +2.1550 | 71 / 68 / 31 |

The standard error for the combined comparison was 0.0960. For the closest modeled cases, the 95% bootstrap interval was −0.187 to +0.170 points per 25. The changes in the collaboration, cost and risk factors contributed −0.3156, −0.0345 and +0.3406 respectively. The three contributions sum to the score difference using logarithmic mean weights. The estimate of a general advantage remains weak.

The separate default-time check removed all timing and seed overrides. The wall times include startup. All 75 outputs were saved, hashed and rescored. All finished under five seconds.

| Build | Local points on 25 | Maximum wall seconds | Peak MiB |
|---|---:|---:|---:|
| v20 | 911.7344126078 | 4.779730 | 14.69 |
| v26b | 912.5415247576 | 4.739633 | 24.00 |
| v27 | 912.4875797799 | 4.740886 | 25.02 |

v27 won six comparisons with v26b, lost twelve and tied seven. The total change was −0.053945. The 95% bootstrap interval ran from −0.457 to +0.417. Collaboration contributed −0.9307, lower cost added 0.5319 and reduced risk added 0.3448. A separate 500-agent cost test measured 25.22 MiB via process accounting. The platform's time utility printed wall time but could not read the kernel clock rate, so memory values come from process resource usage.

The compact file has 64,836 bytes and 151 line breaks. At 64,987 bytes with CRLF it fits the 65,536-byte submission limit. The readable and compact C++20 sources produced matching normalized local assembly. Syntax checks covered C++17, C++23, the mock Windows clock and the Windows branch. The actual Windows toolchain was unavailable. The SHA-256 of the submission is `7a91d7b59e82f3a6c6c0aa72624c479d5bf6bfbc9233410211bdbaad1c8e9e8c`.

Address and undefined-behavior sanitizer checks covered the internal moves, accepted chains and rollbacks, plus a smoke suite with 60 valid outputs across three builds. The internal harness recorded 73,121 accepted attempts, 105,140 rejected attempts including precedence prechecks, 1,200 small dynamic program comparisons and 858 checks of nested rearrangements. A separate 80-instance enumeration found the optimum on every small case for all three builds. The independent score formula and supplied scorer agreed within tolerance.

## How v27 changes the search

Write the variable part of the objective in log units as log(Q + G) − C/B − 0.002 E when Q + G is positive. Consider two consecutive nonempty blocks X and Y. Swapping them keeps all internal directed links. At most three links change. Let O(A) sum output tokens in block A and P(A) sum input prices. Exact cost change is

$$
\Delta C=O(Y)P(X)-O(X)P(Y).
$$

This determinant is unchanged when the whole interval moves in the route. All initial request charges, output charges and cross terms with the rest of the permutation cancel. The solver uses 64-bit integer prefix sums. The three changed links expose a second opportunity. Two can be valuable while the third drags the total far below the usual acceptance threshold. The next swap can destroy that third link without giving up the first two.

1. **Estimate what a broken link might recover.** The inherited continuous prices estimate the opportunity value of an outgoing endpoint and an incoming endpoint. For a link from x to y, compute the two prices minus its current marginal value, S(x,y)/(Q + G) − 0.002 R(x,y). The maximum of the three differences estimates how much one replacement might recover. It is a ranking heuristic. It gives no guarantee that a replacement is feasible.
2. **Apply the estimate before discarding the first move.** v26b used the estimate inside a repair chain. v27 also uses it to decide which losing moves deserve a chain in the first place. From 63% of the annealing pass until position penalties close, half the random masks are eligible. A cheap deficit cap limits how many estimates are evaluated. A move that falls short even with the estimate is dropped.
3. **Remember the specific join that failed.** After the exchange, the last agent of Y points to the first of X. Different choices of the middle cut can create this same directed join. If a recursive continuation fails, cache that endpoint pair. For 17 batches of 1,024 iterations, lower the ranking of a provisional continuation creating that pair by 0.6 times the search scale. Batching makes the actual lifetime range from about 16,385 to 17,408 iterations. Moving both blocks together preserves the identifier even when their position numbers change. A different context can succeed, so the entry expires and a directly acceptable move bypasses the penalty.
4. **Settle the full transaction.** Continue one promising branch per level, with at most nine rotations including the first and last. The extra opportunity value never pays for an accepted move. Carry the original random draw through the sequence, apply the scheduled token price and position penalties, and undo failed moves in reverse order. The annealer may accept a loss. The best answer is compared using the original objective and requires hard feasibility.

No model files, graph libraries, external data, test indices or stored judge scores are needed by the solver. It uses one CPU thread. The initial solution search remains heuristic on large instances. Existence of a feasible order in the statement does not imply this algorithm will always find it.

## Experiments that changed the design

I recorded 62 settings across 13 groups. Development cases overlap, and every group includes v20 and v26b controls. The final pair of changes gained +0.616, +0.309 and +0.253 points per 25 on three screens of 35, 35 and 55 inputs. These figures describe selection runs and include timing noise. They should not be combined with the fresh confirmation results.

- **Opening both ends of a chain.** I tried making the third cut follow a second desirable directed link. Testing more combinations usually reduced time for other useful moves. I also tested opening chains with four cuts and predicting a useful block length from the gap left behind.
- **Learning sequences.** I used the idea of adapting subsequent choices from [nested rollout policy adaptation](https://ijcai.org/proceedings/2011/115) and the [limited repetition variant](https://arxiv.org/abs/2401.10420). An experimental table updated a decaying estimate for a continuation after each success or failure. It shared values across steps with the same endpoint features. Across five settings in group 9 it ranged from −0.138 to +0.127 per 25. The simpler failed-join memory performed better in selection. This was a small conditional ranking model, with no neural autoregressive decoder or offline training.
- **Changing the token price while searching.** I tested a continuously varying multiplier on the token-cost term, returning to the exact price for the finish. On the full development mix, the sinusoidal settings ranged from −0.098 to +0.146. All three lost on that screen's modeled subset. v27 keeps v26b's existing early cost schedule.
- **Changing the first repair threshold.** Experiments that suppressed entire initial intervals after failures were weaker on the 55-input screen. The chosen memory applies only when ranking a partial repair. It leaves the first rotation available to generate other continuations.

In 35 diagnostic runs, the added first-move rule allowed 4,105,874 repair attempts that would have missed the original threshold. Of these, 114,317 closed a chain, 13,567 moved between feasible orders with a strict score increase, and 374 produced a new best score. At least one new record occurred on 28 of the 35 inputs. The failure memory demoted 2,788,892 provisional choices below the current comparison threshold. These counts are from a separately instrumented build. A record during a run does not prove the final route beats the control.

## Greedy cost calculation

With precedence and position constraints relaxed, minimizing token cost is a weighted completion time problem. Place smaller O/P ratios first, comparing cross products to avoid rounding. For two adjacent agents u and v, forcing u before v incurs the positive part of O(u)P(v) − O(v)P(u). This follows from the same exchange formula used for blocks. Sorting attains every pair's cheaper orientation at once. Initial request charges and output charges are fixed.

To force **immediate** succession u then v, treat them as one job with their summed length and price. For any job or composite X define

$$
H(X)=\sum_k |O(X)P(k)-P(X)O(k)|.
$$

The exact extra cost in the free-order problem is

$$
\max(0,O(u)P(v)-O(v)P(u))+
\frac{H(u)+H(v)-H(u+v)}{2}.
$$

The first term fixes the order inside the composite. The second term charges every outside agent for having to be before both or after both. This follows by writing the smaller of two costs a and b as (a + b − |a − b|)/2. Contributions from k equal to u or v cancel in the second term. Binary search on sorted ratios and prefix sums evaluates H in logarithmic time.

An initial experiment used the wrong sign for the first term. Exhaustive enumeration caught the error. I discarded group 2 and reran it as group 13. The corrected formula passed all 840 directed pair comparisons on 35 instances of sizes two through eight. The strongest corrected mixture was effectively tied with v26b at −0.009 per 25 on 35 cases. Large weights lost up to 0.581 points. A good free-order cost formula alone gives a poor reason to discard a high-gain directed link when many decisions are already forced. v27 keeps the existing constrained position prices.

## A stronger way to charge for adjacency

A second cost argument uses a shared constraint. For every adjacent pair u then v, any third job k must occur either before **both** or after **both**. Optimizing the slots of u and v independently can give incompatible choices about k. This matters even when the pair itself has an ideal Smith ratio.

Start with a constant C₀. Add the fixed request and output charges. For each unordered pair add its cheaper orientation, unless precedence or disjoint windows force a particular orientation, in which case use that cost. Write E(u,k) for the additional cost of putting k before u and L(u,k) for the additional cost of putting k after u. Use a prohibitive value for a forbidden choice. The extra charges are nonnegative. Define

$$
R(u,v)=2L(u,v)+
\sum_{k\ne u,v}\min\{E(u,k)+E(v,k),L(u,k)+L(v,k)\}.
$$

Add a dummy vertex 0 to join the two ends. Use R(0,v) equal to the sum of L(v,k) for all other k, since the first agent precedes everyone. Similarly, R(u,0) sums E(u,k). On a route including the two dummy links,

$$
 C \;\ge\; C_0+\tfrac14\sum_{u\to v}R(u,v).
$$

To see where the quarter comes from, assign each agent the sum of the actual excess costs on all its incident unordered pairs. This counts every pair twice. Then sum both endpoint totals over the directed links including the dummy. That counts every pair four times. Each R replaces choices about third agents by the best shared orientation, so it can only reduce that sum. The argument does not require symmetric gain or risk.

For a numerical upper bound on the score, choose y equal to Q + G of a positive-scoring reference order. Use the tangent inequality for log at y. Give each real link the weight

$$
S(u,v)/y-0.002 R_{\rm risk}(u,v)-R(u,v)/(4B).
$$

Dummy links have only the last term. Maximize the sum by a bipartite assignment with one incoming and one outgoing link per vertex, permitting disconnected cycles. If the assignment total is A, a numerical upper bound in points is

$$
(100 y / U)\exp\{ A+(Q-y)/y-C_0/B\}.
$$

The assignment relaxes global feasibility. Its gap includes the cost of ignoring connectivity and incompatible choices across distinct pairs. It does not measure the gain achievable in five seconds. The diagnostic uses floating-point arithmetic and is intended for comparative analysis.

The inequality passed 84,788 feasible permutations across 80 small instances. On the default set, the independent bound using C₀ and an assignment of links was 1055.4731. Including the shared-prefix terms brought it down to 1021.2648. Both were evaluated on the same inputs that gave v27 a total of 912.4876. Tightening this upper bound by 34.2083 leaves substantial slack. It is a diagnostic, with no implication of a 34-point gain in reachable score.

The first follow-up experiment tested the new prices directly in candidate ranking. Group 14 ranged from −0.120 to +0.021 per 25 against v26b on 55 cases. Group 15 also used them to pick which damaged link to repair. It ranged from −0.202 to +0.094 across four settings on 35 cases. Plain v27 scored +0.131 on that second screen.

Group 16 used the dual prices from an additional exact assignment to rank transitions. Its best setting gained 0.336 per 25 on a 35-case development subset, while plain v27 gained 0.433 in that same comparison. I kept all three shared-prefix variations in the research archive and left them out of the submission.

## Official results and the compiler choice

The 25 v26b rows came from the user's GNU G++20 submission. I summed the displayed decimals and kept the runs separate. All 25 v26b cases passed. Average reported time was 4,713.96 ms, maximum time 4,765 ms and maximum memory 17 MB.

| Official run | Points | v26b advantage | v26b wins / losses / ties |
|---|---:|---:|---:|
| v20 | 909.6489713626 | 1.8886249428 | 21 / 3 / 1 |
| v25 GNU G++23 | 911.1534065965 | 0.3841897089 | 15 / 9 / 1 |
| v25 GNU G++20 | 911.2607294460 | 0.2768668594 | 11 / 12 / 2 |
| v26b GNU G++20 | 911.5375963054 | — | — |

Combining all versions retrospectively by taking the best recorded score on each case gives 912.2918352743. This describes the archive. It says nothing about the best scores possible on those inputs. The gap from v26b to 914 is 2.4624036946, about 0.0985 per test.

I would keep GNU G++20 for the next judge comparison. With v25 the two standards differed by 0.1073 across 25 judge tests. The paired standard error scaled to a total was 0.2452. These are single runs, so neither the compiler effect nor run-to-run variability can be isolated. The solver stops on time, meaning a faster build spends most of the saved time visiting more permutations.

[Codeforces' published command lines](https://codeforces.com/blog/entry/121114) list both 32-bit and 64-bit G++17 environments. A 32-bit target is a questionable bet for a solver with 64-bit products, prefix sums and random-number generation. The contest menu determines what is actually available. The public table does not certify this contest's installed compilers or CPU.

I changed only the C++ language standard in a local v26b throughput experiment. All builds used Apple Clang 21 on ARM64 with optimization level 3 and native CPU tuning. Each build logged main-loop iterations at the end of the run. There were 16 larger development instances, two seeds, 1.25 seconds per process and randomized order within each pair of instance and seed. All 160 outputs, including controls, were valid.

| Standard | Mean iterations | Mean paired change vs C++20 | Median paired change |
|---|---:|---:|---:|
| C++17 | 13,704,440 | −0.115% | −0.544% |
| C++20 | 13,718,288 | — | — |
| C++23 | 13,839,536 | +0.732% | +0.078% |

These changes are smaller than their paired standard errors of 0.756% and 1.008%. Local Clang cannot establish Codeforces GCC throughput or points. The G++20 control also avoids changing the algorithm and compiler at once. Because the last positive submission counts, a compiler-only trial can replace a stronger result.

## What the local tests can tell us

The supplied scorer checks a proposed answer on a known input. A different program generates synthetic inputs from estimated profiles. Comparing these two roles prevents false confidence from a coincidental match. On the previous 50 modeled cases v26b's estimated change over v25 was +0.27562 per 25. The judge recorded +0.27687 in G++20. Despite this close total, the correlation of the 25 modeled changes with the actual changes was −0.398. Mean absolute error of 0.05238 per case exceeded the 0.04651 from simply predicting zero change. The G++23 comparison had correlation −0.074. No prediction correction was fitted to those 25 results.

The confirmation uses four new seeds at each of 25 modeled profiles. The case sizes and families in the generator are estimates. The independent tests cover unplanted directed graphs and controlled variation of cost, collaboration, risk, ties and role structure. They help detect regressions under different assumptions. All comparisons use the same instance for each solver. Confidence intervals resample whole profiles together, preserving dependence between synthetic siblings. The default-time set has been used in earlier rounds and serves as a regression check.
