# Ruin-and-recreate prototype (2026-12-10, local Mac, not official)

`rr.cpp` is a standalone SISR-style optimiser. Each move removes strings of agents around a random seed
agent and its strongest gain partners, then greedily reinserts them at their best exact positions.
Moves are accepted by annealing on F = log(Q+G) − Cost/B − 0.002E. Window feasibility stays exact
through partial routes: with r agents left, index i must satisfy lo ≤ i + r and hi ≥ i, which is exact
at r = 0. Precedence is checked against present agents; the budget prunes. `RR_CHECK=1` re-scores every
accepted route; it passed under ASan+UBSan, and final routes match `local_scorer`.

## Tuning (6 hard instances × 2 seeds, 0.72 s from v5's 1× route)

| Setting | Gain | Moves/run | Failed moves |
|---|---:|---:|---:|
| ruin 3–25, T0 3e-5 / 1e-4 / 3e-4 | +0.10 / +0.09 / +0.14% | 9–18k | 72–73% |
| ruin 3–25, original-position order | +0.10% | 20k | 63% |
| ruin 3–10 | +0.32% | 21k | 35% |
| **ruin 2–6, strings ≤ 6, T0 3e-4** | **+0.43%** | 57k | 14% |
| ruin 2–4 / 2–5 / 2–8 | +0.24 / +0.19 / +0.32% | 27–73k | 6–23% |

Large ruins mostly fail under the position windows: the agents cannot all fit back. The best ruins are
small, so in practice this becomes another small-move search rather than a basin escape.

## Fair test (`fair_test.csv`; all 24 hard instances × 2 seeds, interleaved)

| Arm | Gain over v5 1× |
|---|---:|
| v5 1× route + 0.72 s ruin-and-recreate (ruin 2–6) | +0.281% |
| v5 at 2× time (1.44 s) | +0.322% |
| Difference | **−0.041%** (SE 0.134%, t=−0.31, 13W/11L) |

**Verdict: tie; not promoted.** The prototype is unoptimised: it rebuilds prefix arrays for each
insertion and calls `log` for each candidate position. A 3–5× faster version might edge ahead, but the
best ruins are small and it only matches v5's own search, so it does not open a path to +2.4%.
