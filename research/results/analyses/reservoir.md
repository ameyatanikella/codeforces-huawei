# Searching without a cooling schedule · December 18, 2026

The [experimental single file](../../versions/reservoir.cpp) and its [readable source](../../sources/unreleased/solver_reservoir.cpp) use a new main search. The [first two prototypes](../../experiments/freeprefix/plan.md) replace both annealing and the saved-order reconstruction. Reservoir replaces the main annealing controller while retaining the original proposal and repair code, prefix reconstruction and final block search. The original feasibility fallback can still use annealing if the initial orders exceed the budget.

## What worked and what failed

The [prefix solver](../../sources/unreleased/solver_freeprefix.cpp) represents a partial order by its final job and the set of jobs already placed. A state tracks deadlines and the exact excess token cost committed over a lower bound that charges each flexible pair at the cheaper of its two orders. Choosing a job fixes its position relative to all remaining jobs. Competing prefixes are ranked by these costs and by estimated values of the remaining links. In one variant a random subset can move anywhere while the rest must retain their internal order.

The [quarter-by-quarter check](../../experiments/freeprefix/pilot.risk) explains a key weakness. On profile 10 the free prefix search had mean risk of 3.56 on the first 124 links, close to 3.44 for v38. It left risk of 11.72 in the final 124 links versus 3.71 for v38. Charging for lost options using [assignment prices](../../experiments/freeprefix/dual.py) did little to correct this. Prioritizing approaching deadlines recovered about 0.39 points per case on the 12-case pilot.

The [complete-path solver](../../sources/unreleased/solver_pricewalk.cpp) changed the optimization target after a stall by adding penalties to links with high estimated regret. It explored three-cut rearrangements and exchanges of separated blocks, kept precedence intact, allowed small temporary window misses and kept a separate feasible winner. Its best three-cut configuration distributed risk more evenly across the path. It still trailed on every wide-window case.

[Reservoir](../../sources/unreleased/solver_reservoir.cpp) maintains 64 balances. A trial can spend its assigned balance on a temporary loss in route quality. An improvement replenishes it with 98.6% of the gain after token charges and window penalties. After a successful transaction, the balance is pooled with a randomly chosen peer and the total is split again. The main search has no temperature parameter or Metropolis acceptance step. The extra token price falls over the first three quarters of the search. The final winner is chosen by the original feasible score. The build uses the [width-28 window solver](../../experiments/freeprefix/window28.inc) that was in the shared v39c source at build time. Its beam keeps up to 14,000 states. The earlier [width-26 test](window39.md) used a different solver. Both are now preserved separately.

## Pilot measurements

The following changes are **per instance** on 12 cases, four siblings each of p03, p10 and p23. They used two seconds, one default seed, two original v38 runs and v36d. All 684 scored outputs, including controls, were valid. The same cases were reused to choose settings, so these are exploratory results.

| Experiment | Difference vs v38 mean | Paired SE | Wins / 12 |
|---|---:|---:|---:|
| [Free prefixes](../../experiments/freeprefix/pilot.log) | −3.8601 | 0.1636 | 0 |
| [Deadline priority](../../experiments/freeprefix/priced.log) | −3.4669 | 0.2102 | 0 |
| [Whole-path penalties](../../experiments/freeprefix/walk.log) | −1.1745 | 0.1069 | 0 |
| [Separated block exchanges](../../experiments/freeprefix/exchange.log) | −1.3026 | 0.1448 | 0 |
| [Independent balances](../../experiments/freeprefix/balance.log) | −0.2289 | 0.0527 | 2 |
| [Pooled balances](../../experiments/freeprefix/trade.log) | −0.0516 | 0.0292 | 5 |
| [Pooled balances with extra token price](../../experiments/freeprefix/price.log) | −0.0088 | 0.0175 | 6 |
| [Wider screening for repairs](../../experiments/freeprefix/balance2.log) | −0.0123 | 0.0142 | 5 |

A [cost breakdown](../../experiments/freeprefix/trade.cost) showed profile 3 losing 0.574 per case to tokens, offset by 0.469 in link gain and 0.036 in risk. Restoring the extra token charge reduced that cost loss to [0.010](../../experiments/freeprefix/price.cost), but it also reduced link gains. The last two pilots were indistinguishable within the uncertainty. I chose the last variant for the full screen to check wider repair exploration, and restored randomized tie breaking in the final block search. The full screen includes the pilot inputs.

## Full comparison

The [100-case C++23 screen](../../experiments/freeprefix/reservoir100.summary) used two seconds per run on s1217a. All 500 outputs passed. The figures below are scaled per 25 cases against the mean of two original v38 runs. These are local measurements on the same inputs used for development.

| Build | Score per 25 | Difference | Paired SE |
|---|---:|---:|---:|
| Original v38 mean | 899.8622 | 0 | |
| v36d | 899.8348 | −0.0274 | 0.0930 |
| v39b | 900.0833 | +0.2212 | 0.0870 |
| Reservoir | 899.5246 | −0.3375 | 0.1096 |

Reservoir won 28 cases, lost 55 and tied 17 relative to the v38 mean. The [separate family comparison](../../experiments/freeprefix/summary.log) found +0.0050 per case on the 12 broad-window inputs and −0.0160 per case on the other 88. Profile 6 fell furthest, by 0.1085 per case. Lower token cost gained 0.205 per 25, offset by 0.292 lost to links and 0.251 to risk. The threshold of +1 was missed. Reservoir remains experimental. No new solver was sent to Codeforces.

v39b's local gain varies by run. Its previous two 100-input changes were −0.0041 with a simulated clock and −0.0836 with a 2-second clock in the width-26 comparison. The best recorded official result remains the stronger reason to keep v39b. The [two official totals and the rank check](window39.md) are separate from these local scores.

## Files and reproduction

The [packed build](../../versions/reservoir.cpp) has 64,757 bytes with CRLF. Its [SHA-256](../../experiments/freeprefix/reservoir.lock) matches the benchmark. The [compiler checks](../../experiments/freeprefix/gcc.sh) passed with GCC 13.2 and 14.2 under C++20 and C++23. Peak resident memory on the screen was 40.27 MiB. All [45 fixed-clock pairs](../../experiments/freeprefix/verified.log) were byte-identical and all sanitizer runs passed. The stress tests forced pruning through width 28 and verified bypass at width 29. A [default-clock run](../../experiments/freeprefix/p23.memory) on p23_s00 took 4.98 seconds, used 34,209,792 resident bytes and scored 36.0110695987. That leaves very little margin under the contest time limit.

Run the following from the repository root to reproduce the reported statistics with existing data.

```sh
python3 research/experiments/freeprefix/audit.py
python3 research/experiments/quarry/analyze.py reservoir100 detail
python3 research/experiments/window39/report.py
```
