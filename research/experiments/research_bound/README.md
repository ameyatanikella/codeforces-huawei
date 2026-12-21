# Window-aware Lagrangian bound (2026-12-13)

`lbound` computes an upper bound on the points any valid route can score for one instance. The aim was to learn how far V17 is from optimal on the hard and planted development families, which earlier bounds could not show.

**Result.** The new bound is about three times tighter than the separate bound used since V15. It still cannot settle whether 914 is reachable:

| Family (24 inputs each) | Old separate bound above V17 | New bound above V17: median (range) | V17 32 s vs normal time |
|---|---:|---:|---:|
| Hard | 17.1% | **5.4%** (2.3% to 10.0%) | +0.24% |
| Planted | 4.8% | **1.9%** (0.75% to 3.2%) | +0.20% |

"Above V17" compares the bound with the better of two V17 runs on each input: the release timer (seed 12345) and `ROUTE_TL=32` (seed 777). On each input the true headroom lies between the 32-second gain and the bound. Three planted inputs (`fd_2`, `fb_0`, `fb_5`) are certified within about 1% of optimal. For the rest, an average headroom of 0.72% can't be ruled out on either family.

## The bound

`log F = log(100/U) + log(Q+G) - C/B - 0.002E`, bounded term by term:

1. **Gain.** Since log is concave, `log(Q+G) <= log tau + (Q+G)/tau - 1` for every `tau > 0`.
2. **Budget.** For any `nu >= 0` and any valid route, `-C/B <= -(1+nu)C/B + nu`.
3. **Cost.** `C = Base + sum of d over pairs in their more expensive orientation`, where `Base` takes the cheaper feasible orientation of every pair (same as V15). This is new: if agent `a` sits at position `k`, at least `k - #(preferred-before agents that can precede k)` non-preferred agents are before it. Agents forced by windows at `k` are counted exactly. Each inverted pair is counted once at its later agent and once at its earlier agent, so a 50/50 split of the two counts is a valid lower bound. This gives a cost bound for each (position, agent) pair.
4. **Order.** A valid order is a path through a graph whose layer `k` holds the agents whose propagated window contains `k`.
   - Arcs `a->b` are dropped when `b` must precede `a`.
   - Immediate 2-cycles `a->b->a` are excluded, using two labels per node.
   - "Each agent once" is relaxed with multipliers `lambda_a`. Each evaluation is a longest-path pass over N layers, about 40 ms at N=500.

Any choice of `(tau, nu, lambda)` gives a valid bound. Subgradient descent with Polyak steps searches for a small one, and the program reports the smallest seen. Windows go through the solver's precedence propagation, then Hall-interval tightening.

## Verification

- **Exhaustive comparison:** 600 random instances with N from 3 to 8, covering random windows, precedence, budgets, zero lengths and pins, and ties. The checker enumerates every order.
- **What it checks:** every legal order must survive the node and arc exclusions and satisfy the cost lower bound, and the final bound must be at least the true optimum.
- **Results:** zero failures over 1,032 + 1,047 + 1,396 feasible checks. The settings covered all cost mixes, with and without 2-cycle exclusion, Hall tightening, subtour cuts and the Volume mode. All ran under AddressSanitizer and UndefinedBehaviorSanitizer.
- **Tightness on tiny instances:** the bound equals the optimum in about 90% of cases.
- **Full-size runs:** every reference route passed the independent scorer, and the program also checks `ub >= reference`.

## Where the slack is

- **Old separate bound** (log units, as % of points): hard has 8.6% in links and 6.9% in cost; planted has 3.6% in links and 0.5% in cost.
- **New cost bound, measured on V17's own route:** 2.8% below its true cost on hard (median) and 0.3% on planted. On hard, about half of the remaining gap is the cost bound.
- **Path relaxation:** it still reuses agents. After convergence, 51–138 of 500 agents are missing. Repeats return a median of 15–20 positions later, and 64–77% return within 30.

## What did not tighten it

| Attempt | Effect |
|---|---|
| 2,500 instead of 600 iterations | `fd_2` 0.754% → 0.712%, `fa_0` 2.351% → 2.340% |
| Subtour cuts on the path's loops (`--sec`), from the start | worse within 1,500 iterations (0.71% → 1.6–3.1%) |
| Same cuts after convergence | 0.7118% → 0.7117% |
| Volume algorithm, cuts priced on smoothed flows (`--volume`) | `fd_2` 0.700%, `fa_0` 2.352% (vs 2.340%) |
| Other cost splits (theta 0.3/0.7) or the own-context bound (eta 0.3, 1) | within ±0.1%, or worse (eta 1: 16.8% vs 10.0% on `h00a`) |

The path relaxation looks close to its LP limit. The next step up would be an LP with ordering variables (`y_ab`, 3-cycle cuts, `x_ab <= y_ab`; windows become linear constraints `sum_b y_ba` in `[lo_a, hi_a]`) solved offline. That is a much bigger build.

## Side result: Hall intervals for the solver

Hall-interval tightening (bounds consistency of "positions are distinct") changed windows on 20 of 24 hard and 18 of 24 planted inputs. It removed only 0.023% (hard) and 0.003% (planted) of total window width beyond the solver's precedence propagation, which itself removes 5.4% on hard. Don't add it to the solver.

## Files and replay

- `lbound.cpp`: the bound. Flags: `--iters`, `--theta`, `--eta`, `--sec`, `--secstart`, `--volume`, `--beta`, `--stall`, `--amin`, `--nohall`, `--no2cyc`, `--brute`. `DUMPWALK=file` writes the relaxed path.
- `run_refs.py` / `refs.csv` / `out/`: V17 reference routes.
- `run_bounds.py` / `bounds_base.csv`: per-instance results (600 iterations, theta 0.5, eta 0).
- `gen_tiny.py`, `tiny/`, `tiny2/`: exhaustive-check instances.

```sh
cd routing/research_bound
clang++ -std=c++20 -O2 lbound.cpp -o lbound
echo "family,file,path,solver,tl,seed,points,route" > refs.csv
python3 run_refs.py refs.csv ../research_v19/release17 default 12345 5 ../research_v19/dev/hard/*.in ../research_v19/dev/fp/*.in
python3 run_refs.py refs.csv ../research_v19/release17 32 777 5 ../research_v19/dev/hard/*.in ../research_v19/dev/fp/*.in
python3 run_bounds.py bounds_base.csv 6 --iters 600      # about 5 minutes on 6 cores
python3 gen_tiny.py tiny 300 4242 && ./lbound tiny/t0000.in --brute
```

The reference runs are time-limited, so their routes and the gaps can shift slightly between machines. The bounds themselves are deterministic.
