# v5 profile on tests_hard (2026-12-10, Apple Silicon Mac, clang -O2 -g; not the judge)

Method: macOS `sample` at 1 ms over a 3 s run (`ROUTE_TL=3`, so the phase fractions match a normal run) on
`h00a_q2_027` (N=500), `h03a_q2_009` (N=500) and `h06b_q2_004` (N=400).

- `*.sample.txt` (3 files): the normal v5 build. Inlined helpers are attributed to their caller.
- `h00a_q2_027.p.sample.txt`, `.p.err`: `v5prof.cpp` build (helpers `noinline`, `buildLimit` split out,
  proposal-outcome counters). Two other `noinline` runs were disturbed (machine sleep / starved phase)
  and were discarded.

## Where the time goes (top-of-stack share of samples)

| Phase | Share of run | Notes |
|---|---:|---|
| Annealing loop | ~71% | matches its 0.64 + 0.08 TL schedule share |
| exchange search (`exchangePass` + `buildLimit`) | ~21% | `buildLimit` (the (N+1)² `limit` table, rebuilt every pass) is **31%** of it |
| DP rotation, polish, seeds, startup | ~8% | |

Inside the annealing loop (`noinline` build): **`propose` itself 58%**, loop body (accept test, RNG,
time check) 24%, `deltaBlock`/`deltaSwap` 12%, feasibility 4%, apply <1%.

Proposal outcomes (h00a, 50.5 M proposals): discarded before evaluation 9.2%, Metropolis-rejected
84.0%, infeasible 4.5%, accepted 2.3%. Rate ≈ 24 M iterations/s (~42 ns each) at N=500.

## Interpretation

- `propose` does almost no arithmetic: a serial chain of 3–4 xorshift draws, a dependent pointer chase
  `s.p[x]` → `preferred[...]` (vector of vectors) → `cand[k]` → `s.pos[...]`, and 4–6 coin-flip branches
  (0.47 split, 0.16 split, direction, side). It is branch-misprediction and dependency bound, not memory
  bandwidth bound; all of its arrays fit in L1/L2 at N=500.
- The per-iteration path has **no `exp`, `log` or 64-bit division** (`fastAccept` bit trick,
  `dlogqFast` series, time check every 256 iterations). So the judge's slow math should not distort these
  shares, though only a judge probe can confirm that.
- There are no compiler pragmas. The handoff's "fast-math `it1`" column means v3.1's hand-written math, not
  `-ffast-math`.

## Ranked speed candidates (estimates use the tests_hard time curve and the combined screen)

1. **`propose` restructure:** flatten `preferred` into one `N×24` array plus sizes; take all fields from
   1–2 RNG draws; select the move type and side branchlessly. Plausibly 15–30% faster annealing
   iterations, so ~+10–20% total search ≈ +0.06–0.1% official (~+0.5–1 point). Keep the move
   distribution identical so the gain is speed only.
2. **`buildLimit` removal:** compute "first successor position ≥ b among jobs in [a,b)" incrementally in
   the b-loop (marked positions + a forward pointer), O(N + M) per `a` row instead of rebuilding a 1 MB
   table every pass. Exact, same moves; about 1/3 more exchange rounds (~+0.2–0.3 point).
3. **Cache current-route arc values** (`SR` of arcs k→k+1, updated on apply) so `deltaBlock`/`deltaSwap`
   read old arcs sequentially; halves their random `SR` loads. Small, since deltas are 12% of the loop.
4. **Judge-only compiler options** (`#pragma GCC optimize`/`target`): unknown effect and some risk.
   Only with a judge probe.

Combined, 1–3 might give ~+1 official point. This is below the ±2-point single-submission detection
bar, but real for the 100-test final. Whether the judge rewards time like tests_hard does is still
unmeasured: the half-time `TL=2.3` submission or a v5 judge probe would show it.

## Outcome (implemented in `solver_v5.cpp`, 2026-12-10)

Candidates 1 and 2 were implemented without changing any move choice; `v5check.cpp` proves equivalence
(0 mismatches over 102 M proposals and 34 M limit entries on 101 instances, ASan+UBSan). Speed: main
annealing ×1.13, exchange rounds ×1.38–1.54. Score: tests_hard +0.285% (t=+2.77), fresh hard instances
+0.369% (t=+2.70), tests3 +0.001%. The `propose` gain was below the hoped-for 15–30%; candidate 3
(cached route arcs) is still open. Data: `speed.csv`, `confirmB.csv`.
