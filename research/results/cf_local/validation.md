# Local timing and score validation

Run the [paired benchmark](../../tools/cfbench/README.md) from the project root. The scorer evaluates real permutations. Scores receive no offsets, handicap terms or post-processing corrections. The user supplies Codeforces results. Only a returned judge result can establish 914.

The default is **Physical model A**. Its family file has SHA-256 `97200d839dd0786ddc1a83f139e97c73acbae79fb341e14f975542db2471eb64`. The clock scales measured local work and draws shared CPU availability for all solvers on a given input. The scorer records a failed attempt as zero.

## Choosing the family generator

Each model was evaluated on 100 additional cases with a common shuffle. Validation used five releases held outside fitting and six changes between releases. Each change was divided by the mean absolute error of predicting zero for it. Averaging the six resulting ratios gives 1 for a constant zero-change predictor. Smaller values are better. These changes share both cases and releases.

| Generator | Mean score error per case | Relative change error | Failures in selection arms |
|---|---:|---:|---:|
| Old generator | 1.7314 | 0.9748 | 0 |
| Model A | 0.8255 | 1.0734 | 0 |
| Model B | 0.5000 | 1.1066 | 0 |

The [decision rule](../../experiments/cf_local/alternative.md) required B to reduce relative error by at least 3%, increase mean absolute level error by no more than .09 points and incur no additional failures. A minus B in relative error was -0.0332, with a 95% profile bootstrap interval of -0.1369 to +0.0584. The selection and its replay excluded the v27b, v36, v36b and v36c score columns.

## Accuracy outside selection

Two seeds produced 200 cases per method in eight panels of 25. The old generator uses the same input bytes for both timers. The two physical models use matching seeds and different parameters. This is a retrospective check against the reported 25 tests, whose input files are unavailable. For v36 and v36b, average both compilers within each test. The unlabeled pair is provisionally attributed to v36b. The v20 column uses the [original v20 submission](../../experiments/cf_local/identities.md).

| v27b method | Simulated total | Signed bias | Mean abs. error | RMS error | Correlation | Time MAE (s) |
|---|---:|---:|---:|---:|---:|---:|
| Old generator, 1.95 s | 906.133 | -5.595 | 1.682 | 2.186 | 0.950 | 2.657 |
| Old generator, new clock | 906.079 | -5.648 | 1.681 | 2.186 | 0.950 | 0.253 |
| Physical model A | 900.245 | -11.483 | 0.713 | 1.719 | 0.971 | 0.254 |
| Physical model B | 912.042 | +0.314 | 0.471 | 0.968 | 0.991 | 0.253 |

Compared with the old screen, the selected method reduced mean absolute v27b case error by 0.969 points. The 95% paired profile interval is 0.278 to 1.653. Absolute errors fell in 19 profiles and rose in 6. Opposite signed errors can cancel in the total.

The largest v27b level misses were profile 15 (-7.736), profile 20 (-3.278), profile 21 (-0.977). These labels are for diagnosis only. The solver has no access to profile IDs.

| Difference | Reported | Old screen | Old + clock | A | B | Default MAE | Predict zero MAE |
|---|---:|---:|---:|---:|---:|---:|---:|
| v27b-v20 | +2.079 | +1.768 | +1.581 | +1.552 | +2.057 | 0.0588 | 0.0924 |
| v36-v27b | +0.200 | +0.687 | +0.680 | +0.813 | +0.760 | 0.0583 | 0.0514 |
| v36b-v27b | +0.076 | +0.714 | +0.694 | +0.966 | +0.824 | 0.0629 | 0.0510 |
| v36b-v36 | -0.124 | +0.027 | +0.015 | +0.153 | +0.064 | 0.0276 | 0.0234 |

The default and the judge disagree on the sign of v36b-v36.

A timer can reproduce average work and a generator can reproduce baseline difficulty while failing to predict response to a specific change. Compare the unadjusted paired differences, keep the v27b, v36c and v36d controls, and confirm the final candidate with new seeds and the default-time shadow set.

## v36c cross-check

| v36c vs v27b | Cases | Local | Reported | MAE | Predict zero MAE | Correlation | Failed attempts |
|---|---:|---:|---:|---:|---:|---:|---:|
| core01 | 100 | +0.738 | +0.702 | 0.0525 | 0.0514 | -0.225 | 0 |

The core01 row used model A before the generator comparison. Keep the earlier 25-case default run separate. [The solver report](../analyses/v36c_analysis.md) gives its compiler results and release checks.

## v36d cross-check

| Suite | Change | Cases | Local | Reported | MAE | Predict zero MAE | Correlation | Failed attempts |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| coherent01 | v36d-v27b | 100 | +1.001 | +0.670 | 0.0579 | 0.0615 | -0.235 | 0 |
| coherent01 | v36d-v36c | 100 | -0.041 | -0.032 | 0.0287 | 0.0274 | 0.148 | 0 |
| shh36d | v36d-v27b | 25 | -32.651 | +0.670 | 1.3838 | 0.0615 | 0.361 | 1 |
| shh36d | v36d-v36c | 25 | -33.329 | -0.032 | 1.3564 | 0.0274 | 0.114 | 1 |

The two compiler runs are paired observations on each official case. Neither v36d run entered the selection. All submitted runs and their uncertainty are in [the v36d report](../analyses/v36d_analysis.md).

## Reproduction

See the [first protocol](../../experiments/cf_local/protocol.md), [second protocol](../../experiments/cf_local/alternative.md) and [GNU comparison](../../experiments/cf_local/gnu_readme.md). The raw evidence retains every scored permutation and hashed input recipe. To regenerate this report from the recorded tables, run `python3 validate_report.py` in `research/experiments/cf_local`.
