# Routing solver v3.2 (built 2026-12-09)

`solver_v3_2.cpp` is v3.1 plus the two leads from `research_930/routing_930_research.md`, each
switched on only when the budget is tight. On loose-budget instances v3.2 runs v3.1's search exactly.

**Decision (user, 2026-12-09): not promoted; v3.1 stays the solver.** Kept for reference only.

**Status: an official A/B candidate, not an improvement shown locally.** No local screen found a gain
outside timing noise (details below). It is offered because local results have never reproduced the
official per-test pattern (see `calib/README.md`), and the large official tests are estimated to
have tight budgets. Not yet submitted.

SHA-256 `771ec8766a60b1fbfe0c520abf3fd34cfd131954e72faffe4283ffb628d9a4d6`, 60,553 bytes (4,983
under the 65,536 limit).

## Changes from v3.1

1. **Indentation is tabs instead of 4 spaces.** That frees about 10.9 KB. The tab-indented v3.1
   compiles to identical assembly (only the file-name symbol differs).
2. **Soft budget (gated).** At the start of the main anneal, if `cur.cost / B >= 0.88`, `deltaF`
   penalises budget excess instead of rejecting it: excess cost over B counts twice (mu = 1). Only
   feasible routes can become `BEST`, as before. Below the gate the rule is v3.1's exactly.
3. **Subset repair (gated).** At the 85% mark, if the incumbent has `cost / B >= 0.88`, the 85-90%
   DP-neighbourhood phase (frontier / merge / assign rotation) is replaced by `subsetRepair`. That
   picks up to 10 separated single agents by directed insertion value, then permutes them among
   their slots with an exact-cost DP over subset masks. Each mask keeps at most 6 nondominated
   (cost, gain, risk) labels, always including the cheapest. Each winner goes through
   `considerRoute`, which rescores it exactly and checks validity.

The 0.88 gate came from cost/B at those two points on the first screen's instances. There it
separates the tight families (minc100, minc105, sparse, constrained: 0.88-0.94) from the loose ones
(0.42-0.85). It was not tuned on per-family score changes.

## Local evidence (Mac, ROUTE_TL=1.1, N=500; not official)

| Screen | Instances | Arm | Change vs v3.1 | Wins / losses |
|---|---|---|---:|---:|
| 1: ungated, gen seeds 930200-1 | 10 families x 2 x 2 RNG seeds | subset repair | -0.159% | 13 / 27 |
| | | soft budget | +0.034% | 22 / 18 |
| | | both | -0.115% | 16 / 24 |
| 2: gated, gen seeds 930300-3 | 6 tight families x 4 x 2 RNG seeds | **both (= v3.2)** | **-0.038%** | 22 / 26 |
| | | soft budget only | -0.106% | 22 / 26 |
| | | subset only | -0.201% | 24 / 24 |
| 2: gated, loose families | 3 families x 2 x 2 (gate off) | all arms | -0.22% to -0.50% | — |

The last row is effectively an A/A test: the gate is off, so every arm runs v3.1's logic, yet the
totals still moved by up to 0.5%. **Timing variation alone is as large as any effect measured
here**, including the research's original +0.136% and +0.174%. Raw CSVs:
`research_930/v32_holdout_screen.csv`, `v32_gated_tight_screen.csv`, `v32_gated_loose_screen.csv`.

## Checks

- Exact kernel: the research brute-force harness, compiled against `solver_v3_2.cpp` with
  ASan/UBSan, gave PASS: 60 cases, 172,800 permutations.
- ASan/UBSan full runs, all valid with no reports: 4 screen instances (gate on and off), both
  published examples (14.0714859355 and 0.1836316438, identical to v3.1), and N = 1, 2, 12, 200 and
  dense-precedence / narrow-window N = 500 cases at slack 1.0-1.04.
- About 400 timed screen outputs, all valid under the supplied scorer.
- No warnings as C++17, C++20 and C++23 with `-pedantic -Wall -Wextra` (Apple Clang). GCC and MinGW
  are untested locally, as for v3.1.
- Default budget, gate-on N=500: 4.48-4.54 s wall, the same as v3.1 on the same instance. The repair
  checks its deadline every 64 masks, and the existing 4.80 s wall cap still bounds the run.

## How to use it

Submit on G++20 and compare test by test against v3.1 G++20 (888.1460). Treat per-test differences
under about 3 points as ties until repeated. If v3.2 is not clearly better, **resubmit v3.1 last**
(one-line change, e.g. `solver_v3_1_rerun.cpp`) and confirm that it scores above zero, since the last
positive submission is the final.

To rebuild from v3.1 (byte-identical, checked), in an empty folder: run
`python3 -I handoff/tools/v32/reindent.py solver_v3_1.cpp v31_tabs.cpp`, copy
`handoff/tools/v32/subset_tabs.inc` there, then `python3 -I handoff/tools/v32/build32.py 1 1 out.cpp`.
The first two arguments switch the subset repair and the soft budget on (1) or off (0).
`patch.py`, `screen.py`, `screen2.py` and `analyze.py` are the env-toggled dev build and the screens.
