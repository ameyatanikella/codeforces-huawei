## Original v26 comparison at two seconds

All 510 outputs from v20, v25 and v26 were valid. I used the same 170 inputs, one seed per solver and a shuffled order within each case. All solvers were compiled before timing with Apple clang 21 using C++20, optimization level 3 and native CPU tuning. The two-second run approximates the slower judge's search budget. Actual compiler and hardware effects remain unknown. All differences below are scaled to 25 tests. The 100 modeled inputs come from four new seeds for each of 25 synthetic profiles. The other 70 stress tests use different generators.

| Inputs | Cases | Δ vs v20 | Δ vs v25 | v26 wins / losses / ties vs v25 |
|---|---:|---:|---:|---:|
| Modeled profiles | 100 | +1.6610 | +0.0805 | 37 / 38 / 25 |
| No planted links | 40 | +3.5632 | +0.6845 | 29 / 11 / 0 |
| Controlled cost, gain, risk, roles and ties | 30 | +2.5051 | +0.4070 | 19 / 8 / 3 |
| All | 170 | +2.2576 | +0.2802 | 85 / 57 / 28 |

The pooled standard error for the v26 change over v25 is 0.1253. The estimated change was largest on unplanted instances. On the six controlled cases with many tied links, v26 lost 0.6828 per 25. Six cases do not support a robust family estimate. The gain on the closest modeled profiles was smaller than its standard error of 0.1778. No case-specific choices were made based on these held-out measurements.
