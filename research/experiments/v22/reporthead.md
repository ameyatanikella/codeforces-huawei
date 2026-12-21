# Multi-Agent Collaboration Routing • v22

**The 915 target remains open.** Across 325 fresh synthetic instances v22 gained 0.921 points per 25 over v20 and 0.098 over v21. Against v20 it won 205, lost 55 and tied 65. Against v21 it won 129, lost 127 and tied 69. The evidence supports a modest local gain over v20. It does not establish a win over v21 or a score on the private tests.

## Why the earlier projection failed

The 25 posted results sum to 908.9615919770. v20 scored 909.6489713626. v21 won 9 tests, lost 15 and tied one. All 25 were valid. The largest drops came on tests 10, 2 and 5. The previous forecast of 910.365 overestimated the total by 1.403 points. I put too much confidence in matching the score levels of old versions. The decisive question is whether the model can predict the change between versions.

The scorer uses the statement's integer cost and correct exponential factors. The posted data contain scores, times and memory. They do not contain the private matrices or routes. The official measurements have been added to the results CSV. The scorer is unchanged.

| Version | Earlier mean synthetic total | Official total |
|---|---:|---:|
| v15 | 906.700 | 907.141 |
| v16 | 907.141 | 906.805 |
| v17 | 908.010 | 907.486 |
| v17 densegate | 908.855 | 908.550 |
| v18 | 907.505 | unavailable |
| v20 | 909.251 | 909.649 |

The preceding calibration ran 450 outputs across three synthetic suites. There was no v19 submission source or official score. The previous v21 forecast used a different set of four fresh proxy suites. Its 25 predicted changes had a correlation of −0.249 with the 25 actual changes. The mean absolute error per change was 0.0860. Predicting no change gave 0.0600. I retired that forecasting rule. The archive includes the measured rows and a script to reproduce the error analysis.

Average official runtime dropped from 4,532 ms to 4,231 ms. The per-test correlation between v21 runtime and its improvement was only 0.096. Giving v20 3.5 times the usual local time on a 36-case diagnostic gained only 0.113% in mean log score. That result is specific to the diagnostic. Speed alone has weak support as an explanation of the gap.

## Frozen comparison

Every row uses matched inputs and the same solver seed, with randomized arm order. Totals are the average score on that set multiplied by 25. The first three rows use fresh input seeds, two seconds per process and up to eight workers. The final row uses a separate, previously used 25-case set with the default timer. Its absolute total has a different baseline.

| Cases | n | v20 | v21 | v22 | v22 − v20 | v22 − v21 |
|---|---:|---:|---:|---:|---:|---:|
| Four siblings per modeled scenario | 100 | 908.599 | 909.226 | 909.401 | +0.802 | +0.175 |
| Two alternate profiles per scenario | 50 | 934.970 | 935.536 | 935.570 | +0.601 | +0.034 |
| Wider parameter shifts, N from 300 to 500 | 50 | 826.232 | 827.157 | 827.046 | +0.814 | −0.111 |
| First fresh set | 200 | 894.600 | 895.286 | 895.354 | +0.755 | +0.068 |
| Default timer | 25 | 911.004 | 911.582 | 911.884 | +0.880 | +0.302 |

On the 100 primary proxies, v22 recorded 58 wins, 17 losses and 25 ties against v20. Relative to v21 there were 37 wins, 37 losses and 26 ties. Grouping the four siblings at each scenario into one observation gives a descriptive interval of +0.360 to +1.244 against v20 and −0.189 to +0.539 against v21, using 2.064 standard errors. The interval describes variation across the 25 modeled scenarios. It excludes the unknown mismatch with the real generator and any judge noise. No official points can be inferred by adding these gains to the old result.

| Mean log-score change × 100 on 200 fresh cases | Quality | Token cost | Risk | Total |
|---|---:|---:|---:|---:|
| v21 vs v20 | +0.111 | −0.209 | +0.174 | +0.076 |
| v22 vs v20 | +0.027 | −0.043 | +0.100 | +0.084 |
| v22 vs v21 | −0.084 | +0.167 | −0.074 | +0.008 |

The token penalty shrank by about four fifths compared with v21. The price was lower gain and more risk than v21. In the wider parameter shifts, those losses outweighed the savings. All 675 timed orders passed the supplied scorer. Seeds for the 200 new inputs were fixed before scoring. The profile generator itself was fitted historically, and its sizes are estimates. Neither the scenario index nor the historical scores are available to the executable.
