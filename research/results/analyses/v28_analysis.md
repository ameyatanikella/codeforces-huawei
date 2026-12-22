# Routing v28 | How much is left after v27b?

**The official reference is v27b at 911.7276417861.** The posted results beat v26b by 0.1900454807. Reaching 914 still needs 2.2723582139 points. The four new versions use the ordinary input, can run on unseen instances and have no case identifiers or contest-specific answers. None has been submitted.

**Keep v27b as the scoring submission.** v28 is the most promising experimental build, with +0.14777 in the three-seed comparison but −0.19463 on the further set of 25 generated cases. None of the four builds showed a repeatable advantage across both sets at full time. The contest selects the last positive submission, so an exploratory upload can replace a stronger entry.

The main finding is that the solver can repeatedly repair a broken connection and still choose a weaker overall order. The next experiment should preserve useful stretches of low-risk links while changing their placement to recover cost. A good acceptance test for that work is to beat the existing route on the complete score across fresh inputs, after charging for the time spent finding the rearrangement.

## What changed on the judge

All 25 rows passed. Average time was 4,570.2 ms, maximum time 4,750 ms and peak reported memory 18 MB. I left the compiler field unspecified for v27b. The confirmed compiler for v26b was GNU G++20. Test 15 took 2,156 ms and lost 0.04655 relative to v26b. Preemption could trigger an earlier wall-clock stop, but the judge report has no evidence that identifies the cause. All candidates retain the existing production timer and its wall-clock guard.

| Comparison | Gain | Wins | Losses | Ties |
|---|---:|---:|---:|---:|
| v27b over v26b | 0.190045 | 12 | 11 | 2 |
| v27b over v25 GNU G++20 | 0.466912 | 14 | 9 | 2 |
| v27b over v20 | 2.078670 | 20 | 4 | 1 |

The biggest gains over v26b came from tests 10 and 17, together worth 0.27209. Tests 6 and 19 lost 0.17540 between them. Choosing the highest historical result separately on each test would total 912.4866628523. Even this retrospective selection leaves 1.51334 points to 914. That comparison uses hindsight and measures only the gap.

The score formula gives a more useful target. If every case improved by the same change in log score, the required change would be log(914 / 911.7276417861) = 0.00248926. Holding everything else fixed, that corresponds to saving 0.24893% of the budget on every case, or reducing cumulative risk by 1.24463 per case. A few favorable random draws are unlikely to close this gap.

## What the local numbers can tell us

The supplied C++ scorer determines legality and points for a known input and order. The simulation has a separate task of estimating how unseen cases change. I compared the previous 50 modeled outputs with the newly posted judge differences for v27b versus v26b. The local estimate was +0.05081 and the actual difference was +0.19005. Per-case correlation was −0.342. Mean absolute error was 0.04937, worse than predicting a zero change at 0.03943. I used paired differences and fresh seeds for screening. I did not fit a new offset to the latest 25 scores or use local totals to predict a judge score.

## Three search changes

### v28 opens both sides of a weak connection

The objective used for comparison within one instance is

$$F = \log(Q+G)-C/B-0.002E.$$

For two adjacent blocks X and Y, let O be total output and P total input price. Changing XY to YX changes the cost by

$$\Delta C=O(Y)P(X)-O(X)P(Y).$$

All outside agents see the same total output. All jobs inside see the same prefix preceding the pair. The original request and output prices cancel. Only three directed links can change. This lets the search evaluate a long rotation from prefix sums and a few edge lookups.

After a provisional rotation, suppose the weakest new boundary is u → v. The earlier repair asks for a strong successor of u or a strong predecessor of v. Those choices miss a useful class of relocations. The best reason to move u may be that a strong predecessor elsewhere wants it. Moving v may be valuable because of the agent that would follow it. v28 tries up to three candidates of each kind after the first 30 probes, skipping illegal or redundant cuts. If an alternative is provisional, its credit still has to be repaid by the end of the chain.

A second change addresses a rotation rejected by the intermediate position penalty. Early exit in the old check can mean either a hard violation or an incomplete sum. From 46% of the annealing phase onward, a half-rate sample gets the full sum if needed. The search pays 35% of the intermediate charge when deciding whether to investigate a rescue. It charges the complete penalty in the rotation chain. Hard bounds, precedence tests and exact token costs remain in force when saving an answer. The exact objective determines the incumbent.

### v28b moves the empty position

A single swap requires the two agents to fit each other's positions. Instead, select an agent x and temporarily leave its slot open. To fill the gap, ask the fixed neighbors for promising successors and predecessors. Move a suitable y there, leaving y's old slot open. Try to place x in this new gap or continue for up to six displacements. The rest of the permutation stays in place. A three-way cycle can therefore succeed where both intermediate swaps would have been rejected.

To keep prefix data valid, a copy of the route carries x as a placeholder. The variable cost incident on x at slot j is

$$I(x,j)=P_x\sum_{i<j}O_{\pi_i}+O_x\sum_{i>j}P_{\pi_i}.$$

For an open path subtract the change in this contribution and remove the two artificial links around x from the proposal estimate. This prevents a poor temporary slot for x from dominating the decision. The implementation corrects the prefix sums for the agent being displaced before applying the swap. It forbids revisiting a slot and checks the precedence constraints for everyone except the placeholder while the gap moves. The final placement checks both moved agents and the actual budget. Failure discards the copy. A move can retain earlier soft-window penalties elsewhere, and only a feasible incumbent is eligible for output.

The operator runs once per 256 iterations during the second half of the soft-window search. Its permissive randomized test exercised 66,000 attempts, including 17,664 accepted cycles moving at least three agents. Those counts test correctness under deliberately generous allowances.

A second instrumented run used the normal search rules at two seconds on 25 local inputs. Tracking the actual search explains why the two new operators should be judged separately.

| Move used in a completed chain | Completions | Feasible to feasible, strictly better | New records |
|---|---:|---:|---:|
| Opposite end of the weak boundary | 120,423 | 1,245 | 44 |
| Rescue following position rejection | 71,024 | 626 | 14 |
| Empty slot, at least three agents | 301 | 11 | 0 |

A chain can use both of the first two moves. No record-count sum represents a causal gain. In particular, one early step on a single local instance contributed 9.11 of the 9.40 points recorded during opposite-end repair. Most of that step could also be recovered later by the baseline. The very low count for positions suggests that the real difficulty is simultaneously finding good links on both sides of a displaced agent. Preserving the interior links of a moved block has been much more productive.

### v28c shares the initial route and the finish

For N at least 50, a feasible start and less than 20% of the budget already used, v28c splits the remaining annealing time equally. The first trajectory uses v28b. The second starts at the same initial route with a fresh incumbent, the next part of the random stream and the v28 move set. It clears the memory of failed repairs. The two winners are compared on the actual objective. The stronger one then tries compatible reordered intervals from the other before the ordinary archive pass and final optimization. Both runs share parsing, initial feasibility work and one finish. Smaller instances and late feasible starts use one pass.

### v28d isolates the position rescue

The fresh full-time comparison below reversed the initial ranking. I then ran a separate development screen of 55 inputs, with v20 and v27b as controls. Using only the position rescue gained 0.091 per 25, with standard error 0.199. Using only the opposite-end probes lost 0.178 with standard error 0.179. These results are too noisy to establish superiority. They do justify testing the cheaper, narrower change in isolation.

v28d restores the original v27b list of repair moves, keeps the sampled position rescue and removes repeated penalty scans. If a parent has already computed the exact window penalty for a provisional rotation, its chosen child begins on the identical order. It can use that integer unchanged. The same reuse applies to the first full calculation following an early rejection. The validation build independently recomputes any reused value and asserts equality. The production build omits this duplicate check.

## Confirmation on newly generated inputs

The first batch ran 170 inputs per build for 2.0 seconds. The second ran another 70 for 1.9 seconds. Input seeds were disjoint across these batches. In the first batch, the label holes denotes the byte-identical v28b compact file. All 960 outputs across v20, v27b, v28 and v28b passed. The table scales the mean paired gain to 25 cases. Standard errors group six generated siblings by modeled profile. The unplanted and control cases have independent input identifiers. These are exploratory comparisons after testing multiple development settings.

| Inputs | Cases | v28 vs v27b | v28b vs v27b | v28b standard error |
|---|---:|---:|---:|---:|
| Modeled profiles | 150 | +0.11901 | +0.15450 | 0.08238 |
| Unplanted | 60 | +0.12559 | +0.19082 | 0.17268 |
| Controlled | 30 | −0.00336 | −0.00738 | 0.24353 |
| Pooled | 240 | +0.10536 | +0.14334 | 0.07305 |

Across the pooled inputs v28b won 106, lost 91 and tied 43 against v27b. v28b exceeded v28 by 0.03798 with a standard error of 0.07742. In batch two alone that gap was −0.0013. There is no clear winner between them based on these shorter runs.

The log-score decomposition uses the logarithmic mean of the two point values as an exact conversion factor from changes in log score to changes in points. Relative to v27b, v28b gained 0.19862 from risk and 0.05785 from cost, and lost 0.11313 from collaboration. On the unplanted subset, it gained 0.44978 from cost but lost 0.52000 from risk. The most important remaining problem is to lower cost while preserving low-risk edges.

## Time, diversity and the best feasible route

I measured v28b across four seeds at two time limits and a longer run using the first seed, on each of 25 local inputs. The normal-run row averages the four scores per input. The best-of-four rows select a complete legal order on each input. These are separate processes with timer overrides, so the nominal budgets exclude process startup.

| Strategy | Nominal budget per input | Local total |
|---|---:|---:|
| Single short run, mean | 1.1875 s | 911.69689 |
| Four short runs, take best | 4.75 s | 912.67644 |
| Single normal run, mean | 4.75 s | 912.73972 |
| Four normal runs, take best | 19 s | 913.36355 |
| Single long run | 19 s | 912.80117 |

The two 19-second measurements are diagnostics outside competition limits. Four normal runs beat one long search by 0.56239, while four short runs lost 0.06328 versus one normal search. That last difference has a paired bootstrap interval of [−0.35878, +0.23025]. This motivated the two-trajectory test. It also makes a fourfold raw speedup a weak bet if all additional effort goes to just one trajectory.

## Full-time verification

The initial checks each timed 75 processes on the same set of 25 simulated inputs, including startup. Each row is a separate timed batch. The last row is a follow-up after the fresh comparison. Compare within a row because even repeated runs with the same random seed diverge when a clock controls the search. The intervals resample 25 input-level paired differences with replacement.

| Batch and candidate | v27b | Candidate | Paired change | 95% bootstrap interval |
|---|---:|---:|---:|---:|
| A · v28 | 912.65694 | 912.81129 | +0.15436 | [−0.155, +0.505] |
| B · v28b | 912.79874 | 912.54163 | −0.25711 | [−0.761, +0.236] |
| C · v28c | 912.65702 | 912.85272 | +0.19569 | [−0.204, +0.594] |
| D · v28d | 912.84572 | 912.76692 | −0.07880 | [−0.486, +0.312] |

In the first full-time v28 run the cost term gained 0.629, the quality term gained 0.046 and risk lost 0.521. v28b also saved cost, worth 0.424, but gave back 0.499 from risk and 0.183 from quality. v28c gained 0.841 from cost and 0.140 from risk but lost 0.785 from quality. Its 12 wins, 7 losses and 6 ties gave it the strongest point estimate in these three batches.

I also ran v27b, v28 and v28b together with the production timer and three random seeds. Each row uses exactly the same instances and seed across the three builds. All 225 orders passed and the slowest process took 4.932 seconds.

| Seed | v27b points | v28 change | v28b change |
|---|---:|---:|---:|
| 12345 | 912.46320 | +0.11006 | +0.12547 |
| 20264 | 912.43300 | +0.26566 | −0.10036 |
| 28183 | 912.70179 | +0.06758 | +0.17737 |
| Mean | 912.53266 | +0.14777 | +0.06749 |

In the three-seed comparison of v28 to v27b, 13 inputs improved on average, 6 declined and 6 tied. The paired 95% interval after averaging the seeds within each input is [−0.02531, +0.35632]. The v28b interval is [−0.19001, +0.35701]. Repeating the same local inputs helps measure run-to-run variability. The trials do not provide 75 independent samples of the hidden distribution.

### Check on 25 further generated inputs

I froze v28, v28b and v28c before generating a new input for each of the 25 modeled profiles. All 100 full-time orders passed the scorer and wall-clock limit. The v27b control scored 907.85017. This set has a different absolute level from the original 25. The paired differences are what matters.

| Candidate | Quality effect | Cost effect | Risk effect | Total vs v27b | Wins / losses / ties |
|---|---:|---:|---:|---:|---:|
| v28 | −0.39533 | −0.06147 | +0.26217 | −0.19463 | 6 / 12 / 7 |
| v28b | +0.41940 | −0.68823 | +0.05334 | −0.21550 | 6 / 13 / 6 |
| v28c | +0.32555 | −0.36898 | −0.29432 | −0.33774 | 6 / 12 / 7 |

v28b and v28c both improved collaboration while increasing token cost by more than the collaboration gain was worth. Only three of the 25 routes for each reduced both risk and cost compared with v27b. v28 reduced both on five. This is why looking at the largest in-run record changes or the best observed total can give a misleading recommendation.

The follow-up timed v27b again against v28d on the same further inputs. All 50 runs passed. v28d scored 907.58019 against 907.85677, a change of −0.27658 with 6 wins, 12 losses and 7 ties. It gained 0.25781 from risk but lost 0.51145 from quality and 0.02294 from cost. The isolated rescue did not resolve the regression.

For an equal-weight summary, first average all full-time repetitions within each original input. Pair that with the case at the same index on the second set and resample whole profile pairs. The resulting intervals describe these experiments only. The follow-up choice of v28d used the earlier comparison, so its result on the reused sets is exploratory.

| Candidate | Original average | Further inputs | Equal-weight change | 95% bootstrap interval |
|---|---:|---:|---:|---:|
| v28 | +0.14941 | −0.19463 | −0.02261 | [−0.171, +0.123] |
| v28b | −0.01366 | −0.21550 | −0.11458 | [−0.225, −0.008] |
| v28c | +0.19569 | −0.33774 | −0.07102 | [−0.383, +0.212] |
| v28d | −0.07880 | −0.27658 | −0.17769 | [−0.438, +0.077] |

## Why exact inheritance of directed edges stayed experimental

I tested a method related to [Merlevede and Troein, Perfect Edge-Transmitting Recombination of Permutations](https://arxiv.org/abs/2005.01113). Add a dummy vertex to turn each route into a cycle. Let A and B be the resulting successor permutations. Choosing a successor from B at u displaces the outgoing edge at the unique node whose A successor is B(u). Consequently the whole cycle of A inverse composed with B must be inherited together. An odd number of selected even-length components flips the permutation sign and cannot give a single cycle of the required length. The code discards these masks, checks connectivity and tests actual windows, precedence, cost and points on the remaining children.

A small exhaustive check compared 336 parent pairs, 22 of which allowed a new compatible child. On the 75 saved pairs across v20, v27b and v28, the experiment improved on the stronger parent in 9 pairs, adding 0.04380 points summed over all pairs. The existing interval splice improved 14 pairs and added 0.13093. The pair sums reuse cases and cannot be added to a contest score. The new inheritance method is absent from every candidate. The moving-gap design also drew on the general idea of [relaxed tours and path ejections](https://www.sciencedirect.com/science/article/pii/S0377221797002889).

## Verification and reproduction

All four candidates were compiled locally with Apple Clang 21, C++20, -O3 and native ARM64 instructions. C++17 and C++23 syntax checks and a mock Windows timer check passed. The readable and compressed sources for each candidate produced identical normalized assembly on this machine. These checks cannot measure GNU compiler performance on a Windows judge. GNU G++20 is a reasonable first submission choice based on the confirmed v26b run. There is no demonstrated advantage for G++17 here.

Each build passed address and undefined-behavior sanitizer checks, including the rotation tests, 1,200 small dynamic-programming comparisons and 843 nested rearrangement checks. The separate parser and score checks compared 80 small cases against exact enumeration, including zero gains and tight budgets. The 240 results per check count the candidate and both controls. The additional smoke tests include the statement examples, one- and two-agent boundaries and several 500-agent families.

| Submission | Bytes with LF | Bytes with CRLF | SHA-256 prefix |
|---|---:|---:|---|
| v28.cpp | 64,786 | 64,957 | 7cf78af11745694c |
| v28b.cpp | 64,748 | 64,997 | c3104642b368c26d |
| v28c.cpp | 64,711 | 64,998 | 07b4e2bef45180fb |
| v28d.cpp | 64,816 | 64,980 | efb2ae88ab84ee27 |

The bundle contains 900 complete orders for independent rescoring. These consist of 300 initial full-time orders, 225 full-time repeats, 225 time-scaling diagnostics, 100 fresh full-time orders and 50 follow-up orders.

The compact files use compiler-expanded aliases to fit the submission size. Use the readable sources for editing. The supplied scorer is included alongside raw score records and solver outputs in the evidence archive. Start with research/experiments/v28/README.md. Local validation cannot prove feasibility on every promised input. The fallback search for a budget-feasible order remains heuristic on large cases.
