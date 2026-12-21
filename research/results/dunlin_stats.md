# Statistical analysis of the dunlin family (2026-12-20)

Scripts: `research/experiments/stats_dunlin/` (run from the repo root with a Python that has numpy and scipy).
`analyze.py` reads the ledger. `regret.py`, `bound.py` and `elite.py` read routes. `best_known.tsv` is the best of 12,800 saved routes on `s1217a`, taken from 128 runs.

## Ledger: 81 G++23 runs from dunlin onward

| Quantity | Value |
|---|---|
| Mean total / SD | 913.644 / 0.196 |
| Pure noise SD of a total (identical-code resubmits, dof 6) | 0.234 |
| Implied SD of true version effects | 0.000 (median per-test F = 0.56) |
| Empirical-Bayes estimate of each top run's true mean | 913.64 for kagu, seriema, spoonbill and dunlin alike |
| Expected maximum of 81 pure-noise draws | 914.22 (observed maximum 914.10) |
| var(total) / Σ var(test) | 2.01, so half the noise is a shared per-submission factor |
| Trend before dunlin / after | +0.15 per 10 versions / −0.007 per 10 versions |
| Correlation of reported ms with points within a test | +0.026 (time shortfall is not a lever) |
| Frozen tests (1–16 distinct values across the 81 runs) | 7, 12, 16, 20, 24, and 13 with SD 0.0035 |

## Local routes (`s1217a`)

- The best of 128 runs per case beats v38 by only **+0.99 per 25**. The dunlin family is already at about +0.9. Leaders are about +2.4 on the judge, so they reach routes outside our search's support.
- The decoupled bound, assignment for links plus Smith ordering for cost, is loose everywhere. Window-infeasible links explain most of the link gap on p22 (0.64 → 0.07), and p08, p10 and p24 are within 0.05 in ln P.
- Elite links are those with G≥90 and R≤0.02, which matches the planted chain and path generator. Strict feasibility means windows tightened by transitive precedence, with no forced intermediate node:

| Case | Elite links used | Strict matching upper bound | Unused with both endpoints free |
|---|---|---|---|
| p23 s00 / s01 | 212 / 223 | 394 / 391 | 217 / 184 |
| p12 s00 / s01 | 183 / 183 | 229 / 231 | 48 / 53 |
| p03 s00 | 287 | 354 | 59 |
| p13 s00 | 371 | 415 | 45 |

  On p12 the unused free elite links are closer in Smith rank (77–87) than the used ones (146–151). On p23 they are farther (159–183 vs 117–128), so cost is the barrier. The best-known routes use no more elite links than v38 (Δ about 0 on p03 and p23).
