# Controlled group-selection comparison for subset repair (2026-12-09)

**Guided selection beats random selection decisively when start route, fragment length and budget
are held equal. But even guided repair gains less than v3.1's existing 85-90% phase in the same time
from the same routes.** The selector was a real weakness of the random repair, but fixing it does
not make repair worth more runtime as it stands. v3.1 stays the solver.

All numbers are local (Mac), synthetic and not official. dF is the change in the log objective, so
dF = 1e-3 is about +0.1% points.

## Design

- 20 fresh N=500 instances: generator seeds 930400 and 930401 across the research's 10 families
  (not used in any earlier screen).
- Two fixed start routes per instance, both from unmodified v3.1 at ROUTE_TL=1.1. **Early** is
  `ROUTE_MODE=none` (seeds, budget repair and polish, no anneal). **Late** is v3.1's final output.
- Every arm starts from the same route and uses the same repair kernel (`subsetSlots`: k <= 10
  fragments, 6 labels per mask, exact rescoring). Arms differ only in how the group is chosen:
  - `random`: up to 10 separated fragments uniformly over the route
  - `window`: the same, inside one random window of max(35, N/3) positions
  - `guided`: directed insertion value at an already selected slot (the research's selector,
    generalised to fragments)
- Fragment length 1, 2 or 3, the same for all arms in a cell. Two budgets: 0.2 s wall, or 300 calls.
  3 RNG seeds, averaged per instance, then paired by instance (n = 20).
- Control: v3.1's own 85-90% rotation (frontier / merge / assign) for the same 0.2 s from the same
  routes.
- Every final route was checked for validity, exact cost and budget. None failed. The harness passed
  an ASan/UBSan smoke run.

## Results: equal time (0.2 s), single agents (length 1)

| Start | v3.1 phase (control) | guided | window | random | guided - random | guided - v3.1 phase |
|---|---:|---:|---:|---:|---:|---:|
| early | **39.6e-3** | 25.8e-3 | 9.9e-3 | 9.6e-3 | +16.2e-3 (se 2.0), 18/0 | **-13.8e-3 (se 4.0), 4/16** |
| late | **1.11e-3** | 0.73e-3 | 0.09e-3 | 0.11e-3 | +0.62e-3 (se 0.17), 16/0 | **-0.39e-3 (se 0.18), 6/13** |

(W/L counts instances; the rest are exact ties, usually both zero.)

## Results: selector by fragment length

Mean guided - random, in units of 1e-3, with instance W/L:

| Start | Budget | len 1 | len 2 | len 3 |
|---|---|---:|---:|---:|
| early | time | +16.2, 18/0 | +2.8, 14/1 | +0.35, 7/0 |
| early | calls | +19.0, 20/0 | +2.7, 18/0 | +0.74, 15/0 |
| late | time | +0.62, 16/0 | +0.03, 4/0 | +0.02, 1/0 |
| late | calls | +0.52, 16/0 | +0.07, 6/0 | +0.03, 2/0 |

`window` versus `random` is indistinguishable at equal time. At equal calls it is slightly better
from early routes.

## What this shows

1. **Selection matters.** At equal calls, guided groups yield about 25x more accepted gain than
   random ones from early routes (19.8e-3 vs 0.74e-3) and about 50x from late routes (0.52e-3 vs
   0.009e-3). Guided calls cost 8-17x more time each, and selection takes 9-14% of that time, but it
   still wins at equal time.
2. **Single agents beat longer fragments for every selector.** Gain falls by about 6x at length 2
   and about 30x at length 3 (guided, early routes, equal time). The equal-length fragment neighbourhood is not where the gain is.
3. **The confound in the research's screens is resolved.** Its random arm (lengths 1-3) against its
   guided arm (length 1) mixed both effects. Both are real, and both favour guided single agents.
4. **But the existing phase is better per unit time.** From early routes, v3.1's rotation gains
   about 1.5x as much as guided repair in 0.2 s (16 of 20 instances). From late routes it gains
   about 1.5x as much (13 of 19 non-tied instances). That matches the screens, where replacing the
   phase was slightly negative.
5. **Late routes have very little left for any of these operators.** The best arm adds about 1e-3
   (0.1%) in 0.2 s. The 930 target needs 46e-3 on every test.

## Implications

- Do not spend more runtime on subset repair as it stands. It loses to the existing phase at equal
  time, even with the best selector.
- Any future repair work should keep guided single-agent selection and change the kernel. The
  promising directions are larger k (12-14), since guided groups make each call productive, and
  non-separated (adjacent) slots with the last-fragment state. A run must beat the `v31phase`
  control in this harness before it reaches a full-solver screen.
- The harness is reusable for any operator: same instance, same start route, same wall budget,
  exact dF.

## Files (`selector_comparison/`)

`selcmp.cpp` is the harness. It includes `dev.cpp`, the env-toggled v3.1 copy with the repair
kernel. `ana.py` is the analysis. `selcmp.csv` holds 2,160 selector runs and `control.csv` 120
control runs. To reproduce:
`c++ -std=c++17 -O2 selcmp.cpp -o selcmp`, then
`./selcmp INST ROUTE LABEL 0.2 300 3` (add a 7th argument for the control arm), then
`python3 -I ana.py selcmp.csv`.
