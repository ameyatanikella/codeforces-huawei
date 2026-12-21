# work37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| watchmeet37 | 50 | +0.2763 | +0.0610 to +0.5177 | 23/13/14 | 2/2 | -0.2828 | +0.1075 | +0.4517 | 0 | 0.1142 |
| watchmatch37a | 50 | +0.2477 | +0.0401 to +0.4671 | 19/16/15 | 2/2 | +0.4542 | -0.1371 | -0.0693 | 0 | 0.1392 |
| watchshared37 | 50 | +0.1355 | -0.0344 to +0.3218 | 18/17/15 | 2/2 | -0.0359 | +0.4875 | -0.3161 | 0 | 0.4887 |
| watchmatch37b | 50 | +0.0984 | -0.0869 to +0.2962 | 18/22/10 | 2/2 | -0.6644 | +0.8393 | -0.0765 | 0 | 0.8157 |
| watchshared37a | 50 | +0.0740 | -0.1442 to +0.2857 | 22/15/13 | 1/2 | -0.8856 | +0.4320 | +0.5276 | 0 | 0.9572 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | +0.3711 | +0.1822 to +0.5756 |
| watchearlier | +0.3172 | +0.1156 to +0.5270 |
| watchmatch37 | +0.2612 | +0.0205 to +0.4876 |
| v36c | +0.4099 | +0.1728 to +0.6724 |
| v27b | -0.6725 | -1.0592 to -0.2985 |
| v20 | -2.5395 | -3.3406 to -1.8246 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
