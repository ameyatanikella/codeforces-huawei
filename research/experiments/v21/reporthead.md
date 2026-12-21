# Multi-Agent Collaboration Routing · v21

**@FORECAST@ projected on 25 tests** from 100 new synthetic cases, a gain of **@GAIN@** from v20's official 909.649. The projection is @GAP@ short of 915. There is no official v21 result. I left both copies of v20 and the official CSV unchanged. No submission was made.

## Evidence for the choice

| Comparison | Cases | v20 per 25 | v21 per 25 | Raw change | Wins / losses / ties |
|---|---:|---:|---:|---:|---:|
@ROWS@

Every row compares both solvers on the same inputs with the same solver seed. The first row is the primary estimate. The other rows check different input distributions and clocks. The combined stress result includes a 0.062% drop on tests3 and gains of 0.084% on tests_fp and 0.111% on tests_hard. Totals from different family mixes are not directly comparable.

The fresh cases comprise four disjoint seeds for each of 25 modeled scenarios. The v21 solver never sees those scenario numbers. The four 25-case totals were as follows.

| Synthetic suite | v20 | v21 | Change |
|---|---:|---:|---:|
@SUITES@

For each input I multiplied the corresponding official v20 points by the relative change in its paired local run. I averaged the four changes for each scenario and added their sum to 909.648971. The middle 95% of 10,000 resamples of the four inputs within each scenario gave a change of **@LO@ to @HI@**. This measures local sampling variation only. Family estimates, unknown generator parameters, judge time and the historical run-to-run noise of roughly ±2 points can dominate it. A gain of this size could disappear on the judge.

A first-order breakdown of the anchored change gives @Q@ points from collaboration, @C@ from token cost and @R@ from risk. These are the v20-weighted changes in log quality, −Cost/B and −0.002E, so they need not sum exactly to the score difference. @OBSERVATION@

### Checking the evaluator first

I rebuilt the supplied scorer and compared its constraints and arithmetic with the statement. It scored the two sample orders 14.0714859355 and 0.1836316438. I retained its formula. The official CSV records points, time and memory. It contains neither private instances nor submitted orders. I therefore tested the model of the judge's inputs separately.

I compiled the five available versioned files from v15 through v20, plus the separate densegate variant of v17. Six binaries × three synthetic suites × 25 tests produced 450 valid results at the 2-second local budget. There is no v19 submission source. The v19 experiment directory contains research variants. The CSV has no official v18 or v19 entry. The quarter-duration v17 probe is not a full-duration version.

| Version | Mean local total | Official | Calibrated total | Error vs official | Raw → calibrated per-case MAE |
|---|---:|---:|---:|---:|---:|
| v15 | 906.700 | 907.141 | 906.498 | −0.643 | 1.922 → 0.108 |
| v16 | 907.141 | 906.805 | 907.118 | +0.313 | 1.939 → 0.055 |
| v17 | 908.010 | 907.486 | 908.054 | +0.567 | 1.919 → 0.052 |
| v17 densegate | 908.855 | 908.550 | 908.868 | +0.319 | 1.935 → 0.081 |
| v18 | 907.505 | — | — | — | — |
| v20 | 909.251 | 909.649 | 909.103 | −0.546 | 1.938 → 0.068 |

Each calibrated prediction uses the mean ratio of official to simulated scores of the other measured versions at that scenario. The v20 row uses only earlier versions. The earlier rows are leave-one-version-out diagnostics and can use later scores. The existing scenario profiles already use historical observations through v17 densegate. Holding out v20 therefore checks the change of solver on known scenario profiles. It cannot establish accuracy on new families. The large reduction in per-case error comes largely from calibrating the level of each scenario. For v20, positive and negative errors happened to cancel better in the raw total.

### Selection and checks

- The first candidate projected 910.227 on a different set of 100 new cases. Its better collaboration and lower risk came with a substantial token-cost increase. That result motivated the pair-price experiment.
- A comparison on 147 development instances with seed 34289 favored the new price by 0.193 ± 0.114 points per 25 over that first candidate (one paired standard error). The directional improvement was present in both the 75 modeled cases and the other 72. The advantage of this component alone remains uncertain. I froze it before scoring the four primary suites.
- The compact submission is 64,897 bytes over 112 lines, or 65,009 bytes with CRLF. The readable and compact builds produced identical Apple Clang assembly after normalizing the filename and comment spacing. The Windows timing branch received a syntax check only.
- A dedicated run on N=500 took 4.734 s and peaked at 28.812 MiB. The longest of 25 default-clock runs took 4.907 s. macOS blocked clock-rate access for `/usr/bin/time -l`, so isolated child resource usage supplied the peak memory measurement. Neither limit is guaranteed on other machines.
- The sanitized test program compared 84,727 rotations and 102,922 exchanges against full recomputation. It also checked 1,200 dynamic-program outcomes against exhaustive enumeration in restricted neighborhoods with constant gains. All passed. A stale sentinel found in the repeated-instance harness was explicitly reset before the final checks. The sanitizer smoke suite returned 40 valid control and candidate outputs.
- @ORACLE@
- Budget repair for large instances is heuristic. A guarantee that a feasible solution exists does not prove the solver will find one before the deadline. No benchmark result establishes global optimality.

