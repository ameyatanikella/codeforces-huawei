# v92: from-scratch solver (2026-12-17), work in progress

Source: research/sources/unreleased/solver_v92.cpp (new code; only the v38 timer block is shared, for the cf_local harness).
Dev screen: research/experiments/v92/dev.sh TAG BIN "ENV=.." (25 s00 cases, ROUTE_TL=2.0, 6 jobs) -> bin/v92/TAG.csv;
compare: python3 research/experiments/v92/cmp.py v38 TAG... (v38 = original v38 run with the same script).

## Design
- arr[0..N+1] with virtual end node N; prefix sums of len and pin -> O(1) exact token-cost delta for
  segment moves (dC = PS*LX - PX*LS) and swaps. Log-score delta: x - x^2/2 - dC/B - 0.002 dE, x = dG/(Q+G).
- Moves: candidate-anchored segment move (70%), candidate swap (20%), short random relocation (10%).
  Candidates: top-10 out/in by linearised edge value, filtered to window-compatible pairs.
- Start: EDF over precedence-tightened windows, ties by Smith ratio len/pin; token-cost descent if over budget.
- Soft windows (V92_SOFT=1): penalty W*violation ramps W0 -> W1 over SOFTEND of the run; periodic
  windowRepair (insertions + swaps that strictly cut violation); incumbent recorded only when feasible.

## Results (per 25 vs original v38, 25 s00 cases, TL 2.0)
| arm | setting | per 25 |
|---|---|---|
| a0 | first version, T0 3e-4 | -47.5 |
| a1 | T0 1e-3, T1 3e-6 | -25.8 |
| b1-b5 | wider 3-opt cut scan / best-of-k | -24.7 .. -64.2 (best-of hurts) |
| c1 | window-compatible candidates, hard windows | -20.2 |
| d*/e* | soft windows, phase switch / continuous | -23.8 .. -58.6 (repair failures -> fallback to start) |
| f1 | continuous soft, SOFTEND 0.7, W1 5e-2, swap repair | **-18.7** |

## Diagnosis
- ~67M proposals per 2 s, but 80-98% of score-accepted moves are window-infeasible under hard windows.
- Gain per edge trails v38 by 1-4 on large wide-window cases (p10, p23, p03): routing neighbourhood too weak.
- Narrow-window cases (p07 N=87): hard-window search freezes (6k accepted moves), stuck at 31.34 vs 31.81.

## Next steps, in order
1. LK-style ejection-chain move (variable depth) for routing quality on p03/p10/p23.
2. Exact window DP for narrow windows (p07, p13, p20, p24, p15, p22).
3. Window repair as ejection chain (push-pull of agents at window edges) so soft phase can run to the end.
4. Retune T/W schedules per instance scale (T in log units depends on Q+G).

## Session 2 (2026-12-17, continued)

Defaults now: hard windows (V92_SOFT=0), P3=400 sequential 3-opt, depth-2 chain, PX=300 segment exchange.
Two seeds on the 25 s00 cases: **-17.8 and -16.1 per 25** vs original v38 (was -20.1 to -22.9 at the start of the session).

| Change | Effect |
|---|---|
| Depth-2 ejection chain (best repair around new junctions) | about +3 per 25 |
| Periodic repair of a copy during soft phase | removes most soft-run collapses; soft still worse than hard overall |
| Candidate-guided sequential 3-opt (two candidate links, unlimited segment lengths) | pure routing p10 (no cost, no windows): 46.4k -> 47.5k gain (v38 47.8k); real cases about +1 |
| Variable-depth chain (3-8), segment exchange, greedy/NN/window-aware starts, heat-bath relocation | no measurable gain |

Isolation on p10 (gain, 2 s): v38 vs v92
- no cost, no windows: 47.8k vs 47.5k (after 3-opt)
- cost, no windows: 47.4k vs 46.8k
- windows, no cost: 46.3k vs 43.7-44.6k  <- the gap
- v38 reaches 44.5k on windows-only p10 in 0.1 s.

Why: 10-30% of agents on p10/p03/p23 have window width 1-2. Every move that shifts them is infeasible, so v92
accepts ~0.015% of proposals (10-50k moves in 2 s) and even heat-bath relocation stays put 97% of the time.
v38 (anneal, WindowPenalty) instead: soft windows with per-agent adaptive weights 4..20 and a cap of 8 positions
per agent, a pressure controller that keeps the walk feasible only ~1% of the time, repair at 98.2%,
T range only ~7x (scale = 0.001 + 38*min(0.01, 1/(Q+G)); T0 = 0.38 scale, Tend = 0.055 scale) with an
adaptive offset driven by how many positions change, and many guided proposals (fan, braid, quick, heatBath, chainStep).

Open next step: a soft-window walk that is designed to live mostly infeasible (per-agent caps and adaptive weights,
targeted repair at the end) is the prerequisite for everything else; v92's current soft mode is not that.
