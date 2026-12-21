# V9 experiments (2026-12-12, local only, no official result)

Baseline: V8 (`solver_v8_submit.cpp`, official 900.1400). Target 914 = +1.54%.
**Outcome: none of the three proposed experiments beat V8. No V9 release was made; V8 remains the final.**

## What was built

`solver_v9.cpp` = V8 plus an `ARM` bitmask (research only):

| Bit | Change |
|---:|---|
| 1 | Variable-depth ejection chains (`ejectionChain`): relocate a 1-3 agent block next to one of its 8 best predecessors/successors, eject the agent that lost its predecessor, continue up to depth 12 with tabu, keep the best prefix (steps may lose score). Run in the final operator phase. |
| 2 | Adaptive LNS (`adaptiveLNS`): roulette over 6 operators (the 4 V8 DPs + segment destroy/beam repair, random or worst-regret segment of 10-40 agents) with weights = smoothed gain per second. Replaces V8's fixed rotation in the final phase. |
| 4 | Cost-aware beam search seeds (`beamSeed`): width 16-24; partial routes scored by realized arcs, regret against each remaining agent's best incoming arc, exact token cost so far, plus a lower bound of the remaining cost (context × remaining input prices + Smith-order cost of the remaining set); Hall-capacity cut for windows. |
| 8 | Control: anneal to 0.90 TL, exchange to 0.95, no reheat. |
| 16 / 128 | Ejection chains inside the cold strict part of the main anneal, Metropolis-accepted (every 4096 / 1024 iterations). |
| 32 | Main-anneal start temperature halved (to keep a better seed). |
| 64 / 256 | Segment beam rebuild inside the main anneal, Metropolis-accepted (every 16384 / 2048 iterations). |

Instances: `gen_sets.py dev 5550001` (24 hard, 24 planted-path, 25 mixed, 24 varied; seeds not used before).
Runner: `bench.py` (5 workers, TL 1.2 s judge-equivalent, 2 solver seeds, paired per instance).

## Results (all vs V8, same run, 97 instances × 2 seeds unless noted)

| Screen | Arm | Change | t |
|---|---|---:|---:|
| s2 | control (V8 behaviour) | -0.016% | -0.51 |
| s2 | ejection chains in anneal (16) | +0.027% | +0.91 |
| s2 | segment rebuild in anneal (64) | +0.026% | +0.82 |
| s2 | cool start (32) | -0.031% | -0.94 |
| s2 | beam seeds + cool start (36) | -0.061% | -2.20 |
| s3 | control | -0.064% | -2.17 |
| s3 | chains ×4 rate (144) | -0.033% | -1.25 |
| s3 | rebuild ×8 rate (320) | -0.035% | -1.25 |
| s3 | both, high rate (464) | -0.038% | -1.04 |
| s3 | both, base rate (80) | +0.020% | +0.63 |
| s4 | longer anneal (8) | +0.017% | +0.59 |
| s1 (49 inst, contaminated by concurrent runs) | final-phase chains / ALNS / beam seeds (1/2/4) | -0.08 / -0.06 / -0.09% | within noise |

## Findings that matter for the next version

1. **The post-anneal phases add almost nothing.** Per-phase logs (`ROUTE_VERBOSE=1`, `stage` lines) on hard, planted,
   varied instances: anneal ends at F≈10.104; exchange + reheat + crossover + exchange add ≤0.0006 in F; in the
   final phase no operator (V8's four or the new ones) won once in ~150 calls. Improve-only post-optimizers cannot help.
2. **Beam seeds are much better starts (F 10.05-10.15 vs 9.99-10.00 for V8's best seed) but the anneal ends at the same
   level.** The start is forgotten; a cooler start to keep it was slightly worse.
3. **V8's time scaling (s5 vs s4, v8 only): 4× time (1.2 → 4.8 s) = +0.332% overall** (hard +0.54%, fp +0.36%,
   varied +0.35%, mixed +0.09%; 74W/10L, t=+7.85). Any change that only makes the same search more efficient is
   bounded near this, about a fifth of the +1.54% needed.
4. Noise: with 97 instances × 2 seeds the SE of the total is ≈0.03%; identical-behaviour controls ranged -0.016% to
   -0.064%. Do not run other CPU jobs during a screen: in s1 that produced single runs 7-50% below median.

# V10 experiments: annealing moves and acceptance (2026-12-12, local only)

`solver_v10.cpp` = V8 plus `ARM` switches; `-DDIAG` builds rejection diagnostics. **No arm beat V8; no V10 release.**

## Diagnosis (`-DDIAG`, 1.2 s, strict phase)
- Directed rotations (V8's main move) look improving on 1.5-3.5% of proposals (32% on `prec_500`) but only ~0.02%
  are feasible. Windows reject ~85% of rotations, precedence 30-65% on DAG instances.
- In improving rotations the moved block (3-4 agents) jumps 85-150 positions and leaves its window 80-95% of the
  time; the 60-150 shifted agents fail 79-98% (some windows are 1-2 slots wide). "Only the shifted side fails": 3-22%.
- Seed spread per instance: sd 0.25-0.31% (hard/fp/varied), 0.09% mixed; best of 6 seeds = +0.42% hard.

## Arms (97 instances × 2 seeds vs V8; control = identical behaviour)
| Screen | Arm | All | t |
|---|---|---:|---:|
| t1 | control | +0.032% | +1.10 |
| t1 | 1: wall-hop rotation (shifted agents that would leave their window stay fixed) | +0.044% | +1.36 |
| t1 | 2: soft windows for all N>=20 | +0.050% | +1.65 |
| t1 | 4: redraw ranked targets whose join cannot land in a window | +0.042% | +1.35 |
| t1 | 16: directed swap (ranked successor swapped next to its agent) | -0.005% | -0.15 |
| t2 | control | +0.016% | +0.48 |
| t2 | 32 / 128: window-violation cap 8 -> 16 / 32 | -0.034% / +0.017% | -1.07 / +0.47 |
| t2 | 64: relaxed phase closes at 0.95 instead of 0.85 | +0.015% | +0.41 |
| t2 | 96 / 66: cap 16 + 0.95 / soft-all + 0.95 | +0.019% / +0.030% | +0.51 / +1.00 |

Wall-hop builds a repair in 13-34% of attempts but only 2-5 are accepted per hard run: each wall breaks two arcs.

## Headroom (V8 only, `t3.csv`, one seed at 19.2 s)
| Set | best of 2 seeds | 4× time | 16× time |
|---|---:|---:|---:|
| hard | +0.21% | +0.55% | +0.97% |
| fp | +0.17% | +0.42% | +0.69% |
| varied | +0.16% | +0.29% | +0.48% |

About +0.25% per doubling of time on hard, not yet saturated. Even 16× time stays below +1.54%.

# V9 release: faster annealing loop, identical moves (2026-12-12)

`../solver_v9.cpp` (dev) → `../solver_v9_submit.cpp` (submit this, G++20): 61,376 B LF / 63,152 B CRLF, 2,384 B headroom.
V8 with two changes, both giving the same value as before for every input:
1. `fastAccept` without data-dependent branches (`z > -20` and `z >= 0` became selects).
2. The budget veto in `deltaF` as a select (near the budget the sign of `dC` is a coin flip).

**Why it is faster** (`prof/micro.cpp`, fixed route, ns per proposal on h00a): proposal 22, + scoring 23, + V8's
acceptance test 42. Branch-free `fastAccept`: 32. The branches on `z` depend on the slowest value in the loop, and
each misprediction discards the speculative work on later proposals. Tried and dropped: always drawing the coin
(no gain in the real loop), splitmix64 RNG (slower: multiplies sit before the loads), branch-free random-target
select (identical moves, no gain).

**Proof of identical moves:** `fast/` builds with `-DFAKECLOCK` (time advances a fixed tick per `elapsed()` call):
V8 and V9 give byte-identical routes and verbose logs on all 124 instances (dev, tests3, ex), ~11 M annealing steps each.

**Speed** (`prof/iters.sh`, main-anneal iterations in 0.91 s, median of 3): +8% to +24% (cost_300 24.2 M → 30.1 M,
rand_300 23.2 M → 27.9 M, h00a 21.3 M → 24.1 M).

**Score at equal time** (`u1.csv`, 122 instances × 3 seeds, TL 1.2): **+0.041%** (56W/40L, t=+2.19); hard +0.104%,
fp +0.034%, varied +0.033%, tests3 +0.034%, mixed +0.002%. Expected official effect: a few tenths of a point.

**Checks:** no warnings (C++17/20/23, `-Wall -Wextra -pedantic`); submit/dev assembly identical ignoring whitespace;
ASan+UBSan clean on ex1, ex2 and 5 instances; default-timer N=500 runs 4.56-4.59 s wall (V8: 4.60-4.83 s, same machine).

**Judge probe:** `../calib/probe_v8_speed.cpp` and `../calib/probe_v9_speed.cpp` (Custom Invocation, G++20, empty input,
built-in N=500 instance, 2.0 s). Each prints one line with `main_iters`. Local: v8 30.3-32.1 M, v9 36.2-36.3 M.
