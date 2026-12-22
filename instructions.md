# Mandatory starting point for future routing work

**Start from original v38 on GNU G++23.** The [leading submission](https://codeforces.com/contest/2291/submission/402522968) scored 912.874. Preserve [the compact baseline](versions/compact/v38_original.cpp) and [the readable original](research/sources/solver_v50.cpp). Work in a new, unused file. Include original v38 as the primary baseline and v36d as a secondary control in every comparison. Only the user submits.

**Disregard everything after original v38**, including the revised `versions/compact/v38.cpp` and all later code, experiments, results and advice. Follow the [current handoff](research/docs/HANDOFF.md) and [AGENTS.md](AGENTS.md). The suffix `_original` matters.

Do not use v28, v28b, v28c or v28d as source material. Do not copy, port, tune or reimplement their changes. This includes their compact and readable sources, experiments, patches and evidence archives. Their judge scores in `research/results/official_results.csv` are historical records only.

Avoid the techniques introduced in this series, including opposite-end repair probes, reopening position-penalty rejections with a discounted charge, moving an empty slot through an ejection chain, splitting annealing into two trajectories and splicing their winners, directed successor-cycle inheritance, and carrying cached window penalties into repair continuations. Leave the v36d methods intact and pursue a different approach.

**The v29 experiment used the former v27b baseline of 911.727642.** Do not add per-call work to `chainStep` that cuts total `chainStep` entries by >5% or trades away token cost (`C/B`) for higher link-gain closure rate (which also causes the adaptive temperature controller to cool earlier). In `v29` (official 911.150804, −0.577 vs `v27b`), raising `chainStep` trials to 40/50 with coalition blocks and gain-based 2-link closing cuts gained +0.37 on `gen.py`-heavy synthetic sets (`rand`/fp) but dropped `chainStep` calls by 15–16%, bled −0.75 on `Cost`, and already lost −0.21 on default-time `shh` (with `shh_10_N497` predicting T10's −0.29 drop). Check for balanced gains in link quality, cost and risk against both original v38 and v36d on modeled profiles and default-time `shh` before promotion. A gain on `gen.py` random instances alone is insufficient.

---

# How to discover and test new routing algorithms

Use this guide when the solver is valid, another round of tuning has produced a small or inconsistent gain, and you need a new idea. It describes a repeatable research method for the Multi-Agent Collaboration Routing challenge. The worked examples come from the v25 to v26b experiments.

**Start by finding a decision the solver gets wrong.** Save the input, the order at that decision, the alternatives it considered, and an independently scored alternative that would have helped. Explain why the better alternative was missed. Design the smallest change that would expose it. Then measure how often the same situation occurs and what the change costs under the time limit.

A four-agent example can prove a failure is possible. A count over saved routes can show how often it occurs in a particular collection. Only a timed comparison on new inputs can tell you whether exploiting it improves the solver in practice.

## How to use this file

- For a new research cycle, work through steps 1–12. Each step names a concrete output. The table below offers starting points when you have no hypothesis yet.
- For a solver that has stopped improving, start with the four-agent experiment in step 4 and the neighborhood audit in step 5.
- For a convincing new idea with disappointing scores, use the decision table in step 10.
- For a new official result, use steps 1, 2 and 11. Record the run before changing the local model.
- For commands, evidence locations and a reusable experiment record, see the last three sections.

The steps are organized for reuse. The historical experiments overlapped. In particular, the lookahead prototype was already being tested when the full neighborhood audit was completed. The audit helped evaluate the direction of the work. The four-agent example below was constructed later to teach the method.

### How to generate hypotheses when the next idea is unclear

Start from one observed failure. Use the questions below to produce several explanations before committing to an implementation. Keep the explanations distinct enough that one inexpensive experiment could separate them.

| Question to ask | Concrete operation | Candidate insight |
|---|---|---|
| What can I make constant? | Give every agent the same output-to-price ratio. | The variable cost becomes order-independent. Any remaining failure must involve another factor or constraint. |
| What can I reverse? | Reverse one directed edge, then try reversing the entire instance consistently. | Separate a genuine directional preference in the data from bias introduced by the search. |
| Which loss is permanent? | Mark links deleted by a first move and links a second move could restore. | A bad intermediate score can conceal a repairable boundary. |
| Where does a hard decision become easy? | Fix two cuts, one endpoint or an entire prefix. | A conditional search may reduce to a short scan or a small dynamic program. |
| What information did I throw away? | Construct equal-scoring orders with different last agents, slack or available successors. | The same score can represent very different continuation opportunities. |
| Which restriction is expensive? | Run a diagnostic with one restriction relaxed, then check whether good routes can be repaired. | The cost of restoring feasibility may dominate the apparent advantage. Such diagnostic orders are ineligible as answers. |
| What would perfect selection buy? | Give an offline selector all observed candidates and let it choose the best after seeing the scores. | If even this optimistic value is small, generate different candidates before improving selection. |

For each promising idea, write a prediction about an intermediate quantity and a prediction about the final score. For example, a better repair ranking should find more profitable closures per second and raise the best feasible score by the deadline. If only the first prediction holds, inspect whether the extra closures are redundant. If neither holds, revisit the explanation before changing constants.

**Choose the next experiment by what its outcomes would change.** If the same next action follows from either result, design a more discriminating test. Prefer an exact small example or a replay on saved orders when either can answer the question without a large benchmark.

## 1. Turn the target into a measurable question

**Output — a baseline, a gap, and a definition of success.**

1. Identify the best verified official build, compiler mode, source hash if available, number of cases and score for each case. Keep uncertain version labels explicit.
2. Sum the reported points using decimal arithmetic. Keep separate rows for repeated runs and compiler modes.
3. Compute the gap to the target, the average gain required per case, and the gain required if only a fraction of the cases improve.
4. Compute a fictitious result by taking the best previously reported score on each case. This tests how much could be recovered by choosing perfectly among the results already observed.
5. Decide which result would justify developing the idea further. Define a separate, stricter standard for recommending a submission.

### Worked calculation

The two sets of results supplied after v25 were recorded as v25 based on their position in the submission history. The source hashes were unavailable. The G++20 total was **911.2607294460** and the G++23 total was **911.1534065965**. The difference of 0.1073 was smaller than its paired standard error of 0.2452. There was insufficient evidence to attribute the difference to the compiler.

| Question | Result | Consequence for research |
|---|---:|---|
| How far is 914 from the better run? | 2.7392705540 | Use this as the official gap at the time of the study. |
| What if all 25 cases improve equally? | 0.109571 points each | A small broad improvement could matter. |
| What if only five cases improve? | 0.547854 points each | A specialized method needs larger wins on the cases it can affect. |
| What if we could select the best recorded result on every case? | 912.0248159488 | Even perfect selection among recorded orders would leave 1.9751840512 points. |

The last number bounds only this historical selection exercise. A new search can find better orders. Recompute the table whenever new official results arrive.

**Decision.** If a proposed change only selects among existing outcomes, compare its best possible contribution with the gap before building it. If it can generate genuinely different orders, ask which decisions will change and how to observe them.

## 2. Check two different kinds of accuracy

**Output — a correctness check for known orders and a prediction error table for unseen inputs.**

### 2.1 Can the scorer evaluate a known order?

Read `scorer/local_scorer.cpp` and implement the same task independently using a different calculation. The supplied scorer accumulates the context from left to right. For a small-instance reference, compute token cost by summing contributions from ordered pairs instead. Step 3 gives that identity.

1. Generate a feasible witness order. Draw precedence arcs forward along it, choose intervals containing its positions and set the budget at or above its cost.
2. Include zero outputs, tied agents, asymmetric matrices, a one-agent case, a zero quality numerator, exact-budget feasibility and irregular ASCII whitespace.
3. For small sizes, enumerate all permutations. Check uniqueness, original intervals, every original precedence arc and the integer cost before computing points.
4. Compare the independent result with the supplied scorer for identical input and output bytes. Match cost, directed gain, directed risk, validity and points. Also test a duplicate, a trailing token, a reversed precedence arc and an over-budget order.
5. If a check fails, save the smallest failing input and output. Fix the disagreement before comparing search strategies.

The v26 and v26b checks each used 80 small inputs and three executables. In each comparison all 240 outputs were valid and attained the enumerated optimum within tolerance. That establishes a useful regression check for those inputs. It gives no optimality guarantee at 500 agents.

### 2.2 Can the local inputs predict a change on the judge?

For each historical transition with comparable data, calculate the official change and the local change on the corresponding modeled family. Average fresh local seeds within a family first. Compare the following quantities.

| Measurement | What it exposes |
|---|---|
| Difference between the two totals | Overall bias after errors cancel |
| Mean absolute error of per-case changes | Typical error in the direction and size of a prediction |
| Mean absolute error from predicting zero change | A simple benchmark any correction should beat |
| Correlation and sign agreement | Whether the model identifies the same difficult cases |
| Results by size and constraint family | Whether success depends on one generator assumption |

For the v24 to v25 transition, the local estimate was +0.10477 points. The observed G++20 change was +0.17979. That looks close in aggregate. Per-case correlation was −0.365, and prediction error averaged 0.04510 points against 0.03946 for predicting zero. The corresponding G++23 errors were 0.05476 and 0.04731. The model could easily send research toward the wrong cases.

When trying a correction, fit it only on older transitions and test it on later ones. Repeat with the cutoff moved forward. Compare against both raw simulation and the zero-change predictor. If a correction cannot beat them on withheld transitions, keep the model for paired experiments and report its forecasting limitation. Avoid learning a constant adjustment for each preliminary test ID. Fresh siblings can change which moves are profitable.

## 3. Rewrite the objective until a useful quantity cancels

**Output — a page of exact identities, their assumptions and a cheap test for each one.**

Use `P_i` for the input price, `O_i` for the output length, `C` for token cost and `A = Q + G` for the quality numerator. A move changes the route from state 0 to state 1. Define every delta as new minus old. Use zero-based positions and half-open intervals inside the solver. Convert contest positions when loading the instance.

### 3.1 Separate the score factors

For a valid order with positive quality, maximizing the score is equivalent within one input to maximizing

$$
F = \log(Q+G) - C/B - 0.002E.
$$

The exact log improvement for a move is

$$
\Delta F = \log(1+\Delta G/A) - \Delta C/B - 0.002\Delta E.
$$

Use `log1p` for a small ratio. When the original score is positive, the new score equals the old score times `exp(ΔF)`. A cost decrease produces a positive contribution. A risk increase produces a negative contribution. For zero quality, use the original scoring formula and its special rule when the upper bound is zero. Apply feasibility separately in every case.

The uniform log improvement required to turn 911.2607294460 into 914 is about 0.00300151. Holding two factors fixed, that corresponds to saving 0.300151% of the budget, reducing cumulative risk by about 1.50076, or increasing `Q+G` by 0.300602% on every case. Use these figures to assess scale. Individual cases can have very different margins.

### 3.2 Expand the cost into pairs

Write the cost as

$$
C =
L_0 \sum_i P_i + \sum_i p_i^{out} O_i
+ \sum_{h<k} O_{\pi_h} P_{\pi_k}.
$$

The first two terms are fixed. In the third term, only pairs whose relative order changes can affect the difference. This gives a practical discovery procedure.

1. Draw the old and new orders as sequences of blocks.
2. Mark each pair of blocks that reverses relative order.
3. For each reversal, subtract the old cross-block cost from the new one.
4. Collect common sums. Check whether one aggregate per block is sufficient.
5. Independently list all directed links that disappear or appear. Keeping a directed block intact preserves its internal links.

Let `O(X)` and `P(X)` be block sums. Rotating adjacent blocks X Y into Y X changes cost by

$$
\Delta C = O(Y)P(X)-O(X)P(Y).
$$

For example, take X with totals (6, 2) and Y with (2, 5). The old cross term is 30, the new term is 4 and the saving is 26. If the two vectors are proportional, the change is zero. Use exact integer products because a near tie in floating point can hide a one-unit budget violation.

For a separated exchange X M Y into Y M X, the reversed pairs are X–M, X–Y and M–Y. Expanding them and cancelling the M self-product gives

$$
\Delta C = O(M+Y)P(X+M)-P(M+Y)O(X+M).
$$

Here the plus sign denotes concatenation. Prefix sums make either cost calculation constant time. Copying the changed segment, checking constraints and rebuilding affected positions can still take longer. Measure these operations separately.

### 3.3 Look for a second interpretation

Let `p(t)` be the vector of cumulative output and input price strictly before cut t. Define `det(x,y) = x₁y₂ − x₂y₁`. For cuts `i < j < k`, the rotation cost is

$$
-\det(p(j)-p(i),\,p(k)-p(i)).
$$

This is the negative signed double area of a triangle. The geometric interpretation suggests three tests.

- Translate every prefix vector by the same vector. The determinant of the differences must stay unchanged.
- Fix two cuts. The cost of each candidate third cut is an affine function of its two prefix sums. Reuse its coefficients when scanning.
- Swap the output and price coordinates and reverse the order. The variable pair cost is unchanged. Step 7 shows how to extend the transformation to the rest of the instance.

**General method.** For each formula, ask which inputs can change without changing the result, which variables can be fixed to simplify a search, and which transformations preserve only part of the problem. Write one counterexample to any claim that needs extra assumptions.

## 4. Build the smallest example that defeats the current rule

**Output — a runnable example with a known optimum, an explicit trap and a way out.**

Before spending minutes on a large benchmark, make one question small enough to answer exactly. Here the question is whether accepting only immediately profitable block moves can leave a better route unreachable.

### A four-agent laboratory

Use four agents, no precedence edges, full windows, zero risk, identical output lengths and input prices, and a generous budget. Set every capability, output length, input price and output price to 1. With `L₀ = 1` every route costs 14. Use `B = 20`. Only the directed gain now affects which order wins.

Set gains on 1→2, 2→3 and 3→4 to 60. Set gains on 2→1, 1→4 and 4→3 to 75. All other gains are zero. The following self-contained Python example enumerates every permutation and every one-step member of the two move families.

```python
from itertools import combinations, permutations

start = (1, 2, 3, 4)
target = (2, 1, 4, 3)
gain = {(1, 2): 60, (2, 3): 60, (3, 4): 60,
        (2, 1): 75, (1, 4): 75, (4, 3): 75}

def G(order):
    return sum(gain.get(edge, 0) for edge in zip(order, order[1:]))

def rotate(p, a, b, c):
    return p[:a] + p[b:c] + p[a:b] + p[c:]

def neighbors(p):
    cuts = range(len(p) + 1)
    for a, b, c in combinations(cuts, 3):
        yield rotate(p, a, b, c)
    for a, b, c, d in combinations(cuts, 4):
        yield p[:a] + p[c:d] + p[b:c] + p[a:b] + p[d:]

one = set(neighbors(start))
middle = rotate(start, 0, 1, 2)
end = rotate(middle, 2, 3, 4)

assert len(one) == 15
assert max(map(G, one)) == 150 < G(start) == 180
assert (G(middle), G(end)) == (135, 225)
assert end == target and G(end) == max(map(G, permutations(start)))
print(len(one), G(start), G(middle), G(end))
```

The output is `15 180 135 225`. The first rotation changes 1 2 3 4 to 2 1 3 4. It creates the valuable 2→1 link and the worthless 1→3 link. The second rotation keeps 2→1 and replaces the weak boundary with 1→4. Even the best single move loses 30 gain units. The successful path begins by losing 45.

**The useful observation is which part of the loss disappears.** A strategy that just chooses the smallest immediate loss can miss this particular path. A strategy that examines the newly damaged link has a concrete reason to inspect it. A separate experiment must establish whether this behavior helps on real workloads.

### How to construct a new example

1. Set all factors except the suspected bottleneck to constants. For a cost-only test use constant gain and risk. For a risk-only test also make the token cost order-independent.
2. Pick a starting permutation and enumerate exactly the moves the baseline can make in one decision. Record the reachable set.
3. Pick a target outside that set. Award a moderate gain to starting links and a larger gain to target links. Keep all other links unattractive.
4. Enumerate the complete objective. Reject the example if any one-step move already solves the intended problem or the proposed target is suboptimal.
5. Enumerate two-step paths to the target. Record the first loss, the recovered links, and whether the intermediate state is feasible.
6. Add back one complication at a time. A single precedence edge, a narrowed interval or an exact budget can reveal which assumption made the mechanism work.

If a large failure is hard to explain, reverse the process. Delete agents, arcs and nonessential score differences while retaining the failure. Renumber identifiers, repair the windows and recheck feasibility after each deletion. Preserve the smallest case as a regression test.

## 5. Measure the value left in a neighborhood

**Output — an offline count of legal moves, the best available gain per route and a scored example.**

A neighborhood is the set of orders obtainable by one specified operation. A neighborhood optimum depends on that definition. Always state the move family and whether intermediate states must be legal.

1. Freeze a strong solver. Save the exact input and output of each run, including the seed, executable hash, elapsed time and scorer breakdown.
2. Rescore each saved order before exploring it. A score without the order cannot reconstruct the neighborhood.
3. Build an offline enumerator with a larger time budget than the contest solver. Begin with direct reconstruction of every candidate on tiny cases.
4. Derive safe filters. A filter is safe only if it cannot hide an improving legal move in the neighborhood being claimed.
5. Verify the fast enumerator against direct enumeration on small cases. Match both the number of legal moves and the best gain. A matching maximum alone can hide omissions.
6. For each starting route, retain its single best positive improvement, or zero. Sum those values across the set. Summing the gains of all mutually exclusive moves would overstate the opportunity.
7. If single moves leave little room, define a larger family and repeat. Count duplicates separately from unique routes when possible.

### Deriving the filters

At four cuts `i < j ≤ k < l`, let X, M and Y be the three successive blocks. To exchange X and Y, the shifts are `l−j` for X, `i−k` for Y, and `(l−k)−(j−i)` for M. A block shifted right by d positions needs at least d units of right slack at every agent. A range minimum checks the entire block. Use left slack for negative shifts.

A feasible starting route already satisfies every arc inside unchanged blocks. Inspect only arcs whose endpoints reverse their order. For this exchange, no successor of X outside X may occur before l, and no predecessor of Y outside Y may occur at or after i. The case `j=k` has an empty M and becomes a rotation. Check the budget using the exact integer delta.

For a positive numerator, concavity gives `log(1 + ΔG/A) ≤ ΔG/A` whenever the new numerator is positive. If the upper bound on the full improvement cannot beat the best verified move, skip it. Account for any possible reduction in penalties before applying such a bound. Use a conservative numerical margin and a direct fallback around zero. A shortlist of favorite links is a heuristic restriction and changes what the enumeration can certify.

### What the audit found

| Search on 25 saved local v25 orders | Count | Sum of best gains |
|---|---:|---:|
| Legal single rotations | 510,253 | 0 |
| Legal separated-block exchanges | 1,454,960 | 0 |
| Linked second-rotation probes | 533,402,079 | 0.010856885084 |

The third row starts from each legal first rotation and examines second rotations whose cuts include at least one boundary position created by the first. Both steps must be legal. The count includes duplicate probes and candidates later rejected. Three starting routes improved. This does not cover all pairs, temporarily infeasible paths, longer chains or repeated optimization to convergence. The saved inputs are synthetic. The judge's hidden orders were unavailable.

This result made a faster final sweep over the same moves a low priority. The same moves could still be useful earlier, when accepting one changes the trajectory.

### Recover a concrete witness

The strongest paired example in that audit came from `shh_10_N497`. Applying zero-based cuts (71, 72, 212) and then (191, 212, 213) to the intermediate order gave the following independently rescored values.

| Stage | Points | Cost | Gain | Risk |
|---|---:|---:|---:|---:|
| Saved order | 36.3504385131 | 918,718,653 | 37,027.095 | 43.700 |
| First rotation | 36.2986663305 | 918,514,280 | 37,030.940 | 44.526 |
| Second rotation | 36.3579768825 | 918,421,834 | 37,035.275 | 43.782 |

Cost fell and gain rose on the first move, yet the risk increase dominated both. The second move recovered 0.744 units of risk and left a net improvement of about 0.007538. The small example isolated a weak gain link. This example shows why a useful implementation must value the boundary using both directed gain and risk.

## 6. Translate outside research into a testable operation

**Output — a short record of the source, transferable mechanism, discarded assumptions, code change and failure test.**

Search for the mathematical structure. If the problem mentions agents, the useful literature may concern precedence-constrained scheduling, asymmetric tours, dynamic programming, assignment prices or search through temporarily incomplete states. The decisive question is what the algorithm must remember after changing a partial solution.

For every source you use, open the relevant pages or code. Record the page or function and answer five questions.

1. What decision does the original algorithm make?
2. What information does it retain to make that decision cheap?
3. What assumptions does that decision require?
4. Which assumptions fail for a mandatory, directed, budgeted permutation?
5. What is the smallest experiment that would show whether the transferred mechanism helps?

| Source inspected in this project | Transfer to try | What to measure or reject |
|---|---|---|
| Asymmetric Distributed Constraint Optimization Problems, PDF pp. 17–20 | Charge a proposed link for alternatives displaced at both endpoints. | Compare with raw link ranking at the same search time. |
| AAMAS tutorial Part I, slides 62–67 and 86 | Retain only boundary data needed to join partial solutions. | Construct two partial routes with identical summaries and different legal continuations. A counterexample exposes a missing state variable. |
| [PARCO conflict handling](https://github.com/ai4co/parco/blob/a118c704/parco/models/agent_handlers.py) | Identify the conflict when multiple predecessors want the same successor. Estimate the cost of displacing the current predecessor. | Require a single complete route. A high-scoring cycle cover can be disconnected. |
| [Glover on ejection chains](https://doi.org/10.1016/0166-218X%2894%2900037-E) | Follow the defect created by one move into the next move. | Measure how often an initially losing move leads to a profitable completed chain. |
| [Gambardella and Dorigo on sequential ordering](https://doi.org/10.1287/ijoc.12.3.237.12636) | Derive the precedence checks from the block pairs whose order changes. | Compare the resulting test with direct reconstruction on tiny directed acyclic graphs. |

These are design adaptations. Do not carry over a convergence or optimality claim after changing the objective, feasible set, pruning or time budget. The source-by-source trail for the 12 PDFs and PARCO is in `research/experiments/v21/findings.md`.

**A practical novelty check.** Search the previous experiment notes and source diffs for the same decision rule under other names. Compare the state retained, the allowed moves, the ranking function and the acceptance rule. Describe the change precisely. An idea can be new to this solver even when its mathematical ingredients are well known. A local gain alone does not establish a new result in the literature.

## 7. Use symmetry to generate tests and candidate algorithms

**Output — a transformation, a proof of what it preserves and a fair comparison of ways to use it.**

There are two useful kinds of symmetry here. One changes the representation of the whole instance. The other changes how a partial route is evaluated while leaving the comparison of complete solutions intact.

### 7.1 Reverse the problem exactly

For an old pair i before j, the variable cost is `O_i P_j`. In the reversed order j precedes i. If output and input price swap roles, its new pair cost is `P_j O_i`. The two values agree.

To turn this observation into a test, specify every part of the mapping.

1. Reverse the order.
2. Swap the output and input-price columns.
3. Transpose gain and risk separately.
4. Reverse each precedence arc.
5. Reflect every one-based window `[l,r]` to `[N+1−r,N+1−l]`.
6. Preserve capabilities. Verify the order-independent part of cost and the budget.
7. Apply the transformation twice. Check that the original data and order return.

There is a trap in step 6. The fixed charges generally change when the resource columns swap. An original output of zero or greater than 10,000 also makes an invalid new input price. For the experiment, generate both columns in 1 through 10,000 and set every output price equal to `L₀ = 1,500`. The fixed cost then becomes `1,500 × Σ(O_i + P_i)` in both orientations. Keep B unchanged. Never silently clip the resources of an existing instance and then call it equivalent.

Run the solver separately on each orientation. Reverse every resulting order and score it on the partner input. Require equal integer cost, gain, risk and points to scorer precision. All 250 mapped outputs passed this check. The two searches may still discover different orders because their proposal rules and tie breaking are directional.

Now ask whether the representation is useful under the actual budget.

| Policy for v26 on 25 paired inputs | Time allowance per base input | Local total |
|---|---:|---:|
| Mean result of one full search over the two orientations | 1.85 s for either orientation | 958.29318 |
| Keep the better of two full searches | 3.70 s | 958.86377 |
| Keep the better of two half searches | 1.85 s | 957.77435 |

The extra full run exposed different solutions. Under equal time the split lost 0.51883 points. Keep the transformation as a correctness test. Reconsider a two-direction portfolio only if a new way to share computation changes the equal-time result. These totals belong to a separate synthetic set.

### 7.2 Change link prices without changing a complete comparison

Close the path with a dummy vertex. Give the two links touching the dummy zero true benefit. Every vertex now occurs once as a source and once as a destination. For any fixed matrix of linearized link values `W`, define

$$
W'_{uv} = W_{uv}-a_u-b_v.
$$

Every complete cycle loses the same total `Σa + Σb`, including the prices on dummy links. Rankings under that fixed matrix are unchanged. If you omit the dummy charges, the endpoints can change the total. If you replace the original gain matrix inside the logarithm, you have changed the nonlinear objective. Keep the transformation in the proposal calculation.

A partial route with a link left open has one free source and one free destination. The missing prices now depend on which endpoints are free. This gives a way to distinguish two partial routes whose current scores are similar.

**Discovery pattern.** Find a quantity that is constant on complete solutions. Remove one decision and calculate which terms cease to cancel. Those terms can suggest a compact description of what remains to be repaired. Verify the suggested ranking experimentally.

## 8. Turn the mechanism into one reversible search operation

**Output — a prototype, an otherwise comparable control and a test that proves failed attempts restore state.**

### Write one falsifiable hypothesis

> Some rejected moves owe most of their loss to one newly exposed directed link. Ranking provisional continuations by the estimated value of replacing that link should yield more good completed routes in a fixed time.

The failure test is equally important. If this ranking increases the number of completed chains but lowers the best feasible score at the deadline, the current implementation has failed its objective.

### Translate it into code

Use the readable `research/sources/solver_v50.cpp`. The worked example below used `solver_v26b.cpp`. Inspect `State`, `deltaBlock`, `precedenceBlock`, `WindowPenalty`, `edgePrices`, `chainStep`, `anneal` and `offerBest`. Compare the corresponding functions in the previous candidate before changing them.

1. **Select a first move.** Start with a rotation the ordinary search would reject but that falls within a bounded exploratory allowance. Limit the number of such attempts.
2. **Record the old state.** Save the cuts, integer changes, old window contribution and information needed to undo the move. Use a full snapshot in the test harness.
3. **Apply the rotation provisionally.** In v26b the production caller prechecks precedence. Enforce the budget and the configured limits on temporary displacement. Only eligible complete orders may update the saved answer.
4. **Locate the damaged boundary.** Inspect the newly formed internal links. A useful marginal value is `S_uv/(Q+G) − 0.002 R_uv` when the denominator is positive. Choose a weak new link to reopen.
5. **Generate both directions.** Try a different successor for its source and a different predecessor for its destination. Interleave them so a truncated candidate list does not repeatedly favor the same direction.
6. **Evaluate actual changes.** Price the directed links and token cost, apply the relevant window penalties and check the budget. Use the original random acceptance allowance for the entire chain. Repeatedly drawing fresh allowances gives long chains extra chances to accept losses.
7. **Rank unfinished alternatives.** For a losing candidate, estimate the largest difference between the combined endpoint prices and the marginal value of a newly formed link. Apply a bounded fraction of this estimate while selecting the next continuation.
8. **Remove the temporary credit.** Pass the actual cumulative change to the next level. A move may satisfy the annealer's acceptance rule with a small true loss. The best feasible answer can change only on an improvement in the original score.
9. **Stop or undo.** Stop when the acceptance rule succeeds, the depth limit is reached or no continuation qualifies. Undo every failed branch in reverse order. Rebuild and compare against the snapshot in tests.

A compact way to keep the accounting straight is to track three quantities separately.

| Quantity | Purpose | Where it may be used |
|---|---|---|
| Exact route data `(C,G,E)`, positions and constraint state | Determine the actual route | Feasibility, final score, rollback |
| Accumulated search change with temporary penalties and one random allowance | Decide whether to accept a trajectory | Search state only |
| Search change plus bounded estimate of the value of reopening a link | Choose which losing continuation to examine | Candidate ranking only |

The v26b implementation uses up to 30 trials per level and, late in the search, up to nine linked rotations. These are recorded settings. Re-estimate their usefulness when the instance distribution or cost per trial changes. Its repeated-state check uses the integer cost, gain and risk triple. Two distinct permutations can share a triple, so this pruning can discard a useful continuation.

### Derive a competing repair and be willing to remove it

Suppose exchanging X and Y puts predecessors from X after successors from Y. Immediately after the exchange, let `Xmin,Xmax` be the extreme positions of all offending predecessors and `Ymin,Ymax` the extremes of all offending successors.

A second rotation with cuts `a < b < c` reverses exactly the relations between the two blocks `[a,b)` and `[b,c)`. It fixes every broken arc precisely when

$$
a \le Y_{\min}, \qquad Y_{\max}<b\le X_{\min}, \qquad X_{\max}<c.
$$

Every offending successor must be on the left and every offending predecessor on the right before that second rotation. Check for newly broken arcs separately. Recheck the windows and budget. These inequalities are exact for repairing the existing violations. Searching only 16 proposed triples, as v26 did for selected conflicts, is a heuristic.

The condition agreed with direct reconstruction in 606,227 small checks. That established correctness of the test. The timed component comparison later favored disabling this entry point. v26b retained the existing precedence-preserving moves. This is an example of a useful mathematical result that did not earn time in the selected solver.

## 9. Test the discovery at increasing levels of cost

**Output — a trace connecting the mathematical claim to a timed score difference.**

| Stage | Experiment | Evidence needed before moving on |
|---|---|---|
| Identity | Compare the formula with direct reconstruction. | Exact integer agreement, including sentinel and boundary cases. |
| Reachability | Enumerate tiny cases and retain a witness. | A better legal order that the original decision rule can miss. |
| Frequency | Inspect saved strong routes and earlier snapshots. | A count of opportunities, their sizes and where in the search they arise. |
| Implementation | Force success, failure, deepest recursion and undo paths. | State agrees with an independent rebuild after every attempt. |
| Development | Compare multiple candidates on the same inputs and budget. | A plausible mechanism, throughput and failure profile. |
| Confirmation | Freeze choices and run on unused seeds. | Paired effects by family, uncertainty and regressions. |
| Release | Run the actual compact source at default time. | Valid output, source fit, time and memory margin, reproducible results. |

### What to log

Keep logs outside the required contest output. For a profiling build, log the instance, source hash, seed, elapsed time, search phase, operator, proposals, rejected-by-reason counts, trials per second, successful closures by depth, deepest failure, best feasible score and separate cost, gain and risk. Count how often each accepted move improves the incumbent. Sample expensive diagnostics and measure the overhead of logging.

For rollback, compare permutation, inverse positions, both prefix arrays, integer cost, gain, risk, the affected window entries and every active penalty prefix. Recheck every precedence edge. Verify that the saved incumbent remains feasible after both accepted and rejected attempts. A final valid permutation can conceal a temporary accounting error that biased the search.

For a rotation `[a,b) [b,c)`, the inverse cuts are `(a, a+c−b, c)` in the new order. Test the inverse at the first and last positions, with a one-agent block, with equal lengths and with nearly equal cost ratios.

### Keep the comparisons fair

- Compile all binaries before starting the timer. Use the same toolchain and flags for the controls and candidate. Record the actual compiler reported by `g++ --version`. On the development Mac this command selected Apple clang 21.
- Include original v38 and v36d. In the v26 study v20 served as the project control and v25 as the recent benchmark.
- Use identical inputs and solver seeds across builds. Randomize execution order within each case. Reusing the seed improves comparability even though programs can consume random draws differently.
- Keep workers at or below half the physical cores. Run no competing CPU-heavy jobs. Record wall time, process CPU time and peak resident memory separately.
- Use about two seconds for development on this Mac as a judge-speed approximation. Confirm with the unmodified time limit and no seed override. A default-time check and a shorter screen answer different questions.
- Keep invalid output, timeouts, crashes and memory failures in the ledger. They score zero. Diagnose them before recommending the source.
- Reserve untouched input seeds before selecting settings. If you choose a feature based on the confirmation results, treat those results as development evidence for that feature and obtain another fresh comparison.
- Compare one change at a time when measuring causes. Also test the final combination. Features can interfere by competing for the same five seconds.

## 10. Diagnose a disappointing result before tuning

**Output — one explanation that can be contradicted by the next experiment.**

First identify where the opportunity vanished. Use the same inputs and compare snapshots taken at the same fraction of the allocated time.

| Symptom | Discriminating experiment | Next decision |
|---|---|---|
| The solver proposes almost no useful moves. | Enumerate the permitted family offline at several snapshots. | If the opportunity exists, improve candidate generation. If the family is exhausted, change the reachable orders. |
| A profitable compound move exists, but the first move is rejected. | Replay the witness and mark the first gate that blocks it. | Test a bounded continuation through that gate with explicit rollback. |
| A strong new link makes the final order worse. | List every removed link and both cost and risk changes. | Price the displaced alternatives or change which boundary gets repaired. |
| A technique wins at a fixed proposal count but loses at a fixed time. | Measure proposals per second and time spent in feasibility checks, copying and ranking. | Reduce the work per trial or call it less often. Use elapsed-time performance for release decisions. |
| Many accepted moves have little lasting effect. | Compare successor arrays at the start and end of each batch. Count changes that survive. | Test whether inverse moves are consuming the budget. Check the damage caused by pruning legitimate ties. |
| A representation passes every invariance check but scores differently. | Map the returned order back and rescore it. Then measure paired orientation runs. | A failed mapping indicates a bug. A correct mapping with unequal optima found indicates search sensitivity. |
| An early screen looks exceptional. | Freeze the exact setting and run a new set of seeds. | Report both results. Treat the strongest setting chosen from many trials as exploratory. |
| Total score rises while a family declines. | Decompose paired changes into score factors and inspect the family sample size. | Form a hypothesis using a property observable in the input. Verify it on fresh families before adding a branch. |

### How the work developed in this project

The order of these experiments matters because later evidence changed the recommendation.

1. **Test broader moves.** All six four-cut extensions in the first 35-case screen lost to v25. Favoring two strong links in a triangle gave mixed results. This reduced the priority of adding more raw proposals of those forms.
2. **Change how partial routes are valued.** An early continuation-credit variant gained about 0.39 per 25. One later setting gained 0.873 on a 35-case screen. That large number was a reason to repeat the test.
3. **Measure the remaining local opportunity.** The exact audits in step 5 found essentially no gain in polishing those saved routes with the covered moves. This supported continuing work on the trajectory.
4. **Test direction, depth and branching.** A 72-input comparison reduced the most promising observed gain in that screen to about 0.277 per 25. Following several descendants increased work. The selected chain follows one continuation per level.
5. **Test the precedence extension.** The mathematics allowed a cheap check for repairing all existing conflicts. Its development gains varied considerably. Freeze a build containing it so it can be compared fairly.
6. **Remove components individually.** A comparison on mirrored pairs favored disabling the new precedence repair. Freeze that configuration and rerun it on independent inputs.
7. **Confirm and package.** The independent 70-input comparison favored the disabled version, called v26b. A full default-time run gave a much smaller advantage over v25. Preserve the distinction between those findings.

The 87 development settings in 15 groups used overlapping inputs. They are a record of the search for a hypothesis. Treating them as independent confirmation would overstate confidence.

## 11. Quantify the result and explain where it came from

**Output — a paired table, an uncertainty estimate, a component breakdown and a short decision.**

For each case t, compute `d_t = candidate_points − control_points`. When the intended mix weights all tested cases equally, the estimated change per 25 cases is `25 × mean(d_t)`. Use explicit weights if the test mix differs from the intended scenario mix. Keep the raw total for actual 25-case runs.

1. Pair the same instance and seed across the two builds. Record wins, losses and ties. Inspect the largest positive and negative differences.
2. For independent cases, report `25 × sample_sd(d) / sqrt(n)` as a paired standard error. With siblings, repeated seeds or mirrored instances, group dependent observations first. For a bootstrap, resample whole groups with replacement, preserve the intended weights and recompute the paired statistic. State how groups were defined.
3. A local interval reflects the sampled inputs and runs. Compiler changes, inaccurate generators and unknown judge conditions can add uncertainty outside that interval.
4. Compare the score components. When both scores s₀ and s₁ are positive, define `w = (s₁−s₀) / log(s₁/s₀)`, with `w = s₀` at equality. Multiply the changes in log quality, negative cost fraction and negative risk penalty by w. The three contributions sum to the point change. Use `log1p` near equality. Handle zero scores and invalid attempts separately.
5. Record whether the effect replicated, which conditions matter, and what remains unknown. Keep different test collections in separate rows.

| Comparison | Cases | Change per 25 | Interpretation |
|---|---:|---:|---|
| v26 vs v25, first fresh set | 170 | +0.2802 | Mixed families. The modeled subset alone gained 0.0805. |
| v26 vs v25, first default-time run | 25 | −0.2399 | Early improvement did not carry through clearly. |
| v26b vs v26, independent follow-up | 70 | +0.2523 | Disabling the new precedence repair helped on average. |
| v26b vs v25, same follow-up | 70 | +0.3516 | A reason to test the candidate further. |
| v26b vs v25, second default-time run | 25 | +0.0392 | Nine wins, nine losses and seven ties. The paired interval included zero. |

In the second default-time run, v26b gained 0.1525 points from lower token cost and lost 0.0355 from quality and 0.0779 from risk, with rounding. The paired 95% bootstrap interval for the total difference was −0.2143 to +0.2867. This supports a narrower statement than “we gained 0.35 on the judge.” The candidate passed verification and was competitive locally. Its official performance remained unknown.

## 12. Release the candidate and preserve the discovery

**Output — a reproducible build, a decision record and the next unresolved question.**

- Keep the readable implementation, the compact source, the compaction script, the diff against the control and hashes. Preserve the prior submission. Work in a new version or experiment directory.
- Verify that both the byte count and bytes plus line feeds are at most 65,536. Check the last line ending when calculating the CRLF size. Preserve includes, compiler directives and platform branches.
- Compare normalized assembly where practical. Also run differential checks on samples and exact small cases. A time-driven solver can legitimately return different large orders between runs.
- Run the compact build at default time with the controls. Check every saved order with the supplied scorer. Record the slowest run and peak memory against 5 seconds and 256 MB. Keep a timing margin for the judge.
- Save failed ideas with their settings and reasons for stopping. Retain generators, seed lists, raw measurements, scorer output, exact witnesses and replay instructions. Test a clean extraction.
- Record official results only when supplied. The user submits.

For reference, v26b measured 64,790 bytes and 154 line feeds, or 64,944 bytes with CRLF. In the second default-time run it reached 912.8673747069 locally, used at most 25.7812 MiB and finished its slowest case in 4.815354 seconds. The corresponding v25 control reached 912.8282130165. These are local scores.

**Choose the next question from evidence.** One unresolved question is whether weak links found early in an unsuccessful move survive long enough to predict a later escape. A low-cost test would save matched snapshots at several fractions of the run, record the first rejected move and its exposed links, and compare the best legal closure found by a wider offline search. Compare recoverability with the current credit estimate and with the raw immediate loss. If the estimate cannot rank recoverable moves better than the simple baseline on fresh snapshots, revise the ranking before increasing depth. This is a proposed experiment.

## Commands to reproduce the work

Run these from the project root in Bash. The first block creates a temporary directory and leaves the submitted sources and historical results alone. It uses one benchmark worker and compiles every executable before timing. The four small inputs only check the procedure. A selection experiment needs a larger, fresh and representative set.

```bash
set -euo pipefail
export BINDIR="$(mktemp -d /tmp/routing-study.XXXXXXXX)"
export WORKERS=1
unset ROUTE_TL ROUTE_RNG LOG DOSE
g++ --version
g++ -O2 -std=c++17 scorer/local_scorer.cpp -o "$BINDIR/score"
for arm in v20 v25 v26b
do
  g++ -O3 -march=native -Wall -std=c++20 \
    "versions/compact/$arm.cpp" -o "$BINDIR/$arm"
done
for arm in v20 v25 v26b
do
  "$BINDIR/$arm" < research/tests/ex/ex1.in > "$BINDIR/$arm.out"
  "$BINDIR/score" research/tests/ex/ex1.in "$BINDIR/$arm.out"
done
python3 research/experiments/v26/bench.py "$BINDIR/screen.csv" \
  2 v20,v25,v26b 12345 research/tests/tests/{cost,prec,rand,risk}_060.in
python3 research/experiments/v26/stats.py "$BINDIR/screen.csv"
wc -lc versions/compact/v26b.cpp
printf 'Results saved in %s\n' "$BINDIR"
```

For a new solver, add its executable and name to both loops and the benchmark list. The historical benchmark harness requires the labels `v20` and `v25`. Its summary script sorts names and treats the last as the candidate. Check the printed ordering or change a copy of the script to use explicit names. For the real default-time test, clear both environment overrides. The harness's `full` option still sets the solver seed. See `default_b.py` for how the release run avoided both overrides.

The archive contains prior route files and mapped orders that the workspace scripts may otherwise expect under temporary paths. Run the following in a fresh extraction. The optional `all` mode repeats the longer timing runs and rewrites result files in that extraction.

```bash
set -euo pipefail
study="$(mktemp -d /tmp/routing-replay.XXXXXXXX)"
unzip -q research/evidence/v26_evidence.zip -d "$study"
(
  cd "$study"
  shasum -a 256 -c SHA256SUMS > "$study/checksums.log"
  WORKERS=1 bash research/experiments/v26/replay.sh
)
```

To rerun the long experiments, append `all` to the replay command in a new extraction. If the machine differs from the original Mac, record the compiler and use the local resource and timing tools. Expect different orders from time-limited search.
## Where to find the evidence

Paths below are relative to the project root. For the v26 files in the table, `E/` means `research/experiments/v26/`. In the evidence archive the saved permutations are under `E/prior/`, `E/orders/`, `E/orders_b/` and `E/mapped/`.

| Question | Source or program | Evidence to inspect |
|---|---|---|
| What does the scorer accept? | `scorer/local_scorer.cpp`, `E/oracle.py`, `E/oracle_b.py` | `E/oracle.csv`, `E/oracle_b.csv` |
| How good were historical predictions? | `E/audit.py`, `E/calctransfer.py` | `research/results/official_results.csv`, `E/transfer.log` |
| Which research mechanisms were examined? | `research/experiments/v21/findings.md` | Page references and PARCO source links |
| Are profitable moves still available? | `E/census.py`, `E/two.py`, `E/witness.py` | `E/census.csv`, `E/paired_census.csv`, `E/witness.log` |
| Did the invariants and undo operations hold? | `E/verify.cpp`, `E/invar.inc`, `E/condition.inc` | `E/check.log` |
| Which settings failed? | `E/b1.py` through `E/b15.py` and matching shell scripts | `E/development.log` and raw screen CSVs |
| Does reversing the instance help? | `E/mirror_make.py`, `E/mirror_audit.py`, `E/split.py` | `E/mirror.log`, `E/split.log` |
| Why choose v26b? | `E/followup.py` and the diff of `E/release.cpp` against `E/release_b.cpp` | `E/comparison.log`, `E/bcheck.log` |
| What was verified at release? | `E/pack.py`, `E/pack_b.py`, `E/replay.sh` | `research/results/analyses/v26_analysis.md`, `research/results/scorecards/v26b_default_time.csv` |

The runnable archive is `research/evidence/v26_evidence.zip`. The analysis report contains the detailed build results. Use the notes and diffs to avoid repeating earlier experiments under different names.

## Reusable experiment record

Copy this form into a new research note **before** screening a proposal. Complete the last four rows after measuring it. A future reader should be able to tell what observation justified the next experiment even if the idea failed.

| Field | What to record |
|---|---|
| Research question | Which concrete decision might be losing points? |
| Baseline | Version, hash, compiler, flags, solver seed, time allowance and reference score |
| Observation | Input, saved order, stage of search and the smallest reproducible failure |
| Proposed explanation | Which cost, constraint, interaction or missing state could explain it? |
| Competing explanation | What simpler cause could produce the same observation? |
| Derivation | What cancels, what must be recomputed, and which assumptions are needed? |
| Intervention | The smallest code change that alters the suspected decision |
| Control | How to disable just that change while preserving timing and other settings |
| Prediction | Expected direction, likely affected families, proposed mechanism and possible cost |
| Failure test | What result would make you reject, revise or postpone this idea? |
| Measurement plan | Development and untouched seeds, controls, clock, workers, exact checks, family weights |
| Observed result | Paired score change, uncertainty, wins/losses/ties, worst regression, time and memory |
| Mechanism check | Did the predicted intermediate behavior change? What did the component comparison show? |
| Decision | Keep, narrow, revise, defer or discard. Separate exact findings from empirical ones. |
| Reproduction and next question | Commands, artifacts, known limitations and the one result that would change the decision |

A discovery is useful when someone else can reproduce the observation, explain the mechanism, state where it fails and design the next decisive test. A negative result can meet all four conditions.
