# reflection37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| f2 | 50 | +0.1020 | -0.0724 to +0.3069 | 18/19/13 | 2/2 | +0.3865 | -0.0495 | -0.2351 | 0 | 0.9749 |
| fa | 50 | +0.0936 | -0.0933 to +0.3113 | 16/21/13 | 1/2 | +0.4077 | -0.0204 | -0.2937 | 0 | 0.9961 |
| f0 | 50 | +0.0708 | -0.1122 to +0.2657 | 18/18/14 | 2/2 | +0.2051 | -0.2082 | +0.0740 | 0 | 0.9998 |
| f6 | 50 | +0.0634 | -0.1047 to +0.2495 | 22/14/14 | 1/2 | +0.2475 | -0.1194 | -0.0648 | 0 | 0.9999 |
| f8 | 50 | +0.0093 | -0.1626 to +0.1753 | 16/18/16 | 1/2 | -0.0860 | +0.0740 | +0.0213 | 0 | 1.0000 |
| f4 | 50 | -0.0007 | -0.2121 to +0.1913 | 16/20/14 | 1/2 | -0.0163 | +0.2045 | -0.1889 | 0 | 1.0000 |
| f9 | 50 | -0.0031 | -0.1923 to +0.1751 | 19/18/13 | 1/2 | -0.1444 | -0.1862 | +0.3275 | 0 | 1.0000 |
| f3 | 50 | -0.0262 | -0.2204 to +0.1788 | 15/22/13 | 1/2 | +0.2045 | +0.1218 | -0.3525 | 0 | 1.0000 |
| f7 | 50 | -0.0693 | -0.4116 to +0.1927 | 20/16/14 | 0/2 | +0.0577 | +0.1656 | -0.2926 | 0 | 1.0000 |
| fb | 50 | -0.1397 | -0.3652 to +0.0354 | 15/23/12 | 1/2 | +0.0342 | -0.2946 | +0.1207 | 0 | 0.8440 |
| f5 | 50 | -0.1521 | -0.4516 to +0.1610 | 15/24/11 | 0/2 | -0.1465 | -0.0021 | -0.0034 | 0 | 0.9904 |
| f1 | 50 | -0.2610 | -0.6944 to +0.0453 | 16/22/12 | 0/2 | -0.6271 | +0.3246 | +0.0415 | 0 | 0.8492 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | +0.1910 | +0.0024 to +0.4151 |
| watchearlier | -0.1168 | -0.3115 to +0.0740 |
| v27b | -1.1849 | -1.6415 to -0.7848 |
| v20 | -2.5887 | -3.3363 to -1.8643 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
