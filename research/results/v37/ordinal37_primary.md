# ordinal37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| o2 | 50 | +0.2552 | -0.1204 to +0.7436 | 23/18/9 | 2/2 | +0.0819 | +0.1239 | +0.0495 | 0 | 0.8234 |
| o7 | 50 | +0.2300 | +0.0288 to +0.4742 | 22/15/13 | 2/2 | +0.1485 | -0.0315 | +0.1130 | 0 | 0.2821 |
| oa | 50 | +0.2157 | -0.1438 to +0.6234 | 24/16/10 | 2/2 | -0.0110 | +0.1538 | +0.0728 | 0 | 0.8491 |
| o5 | 50 | +0.1802 | -0.0500 to +0.4315 | 25/13/12 | 2/2 | +0.2145 | -0.1263 | +0.0920 | 0 | 0.6220 |
| o3 | 50 | +0.1706 | -0.1759 to +0.5431 | 22/17/11 | 2/2 | +0.6114 | -0.1435 | -0.2973 | 0 | 0.9317 |
| ob | 50 | +0.1584 | -0.2391 to +0.5704 | 24/15/11 | 2/2 | -0.1690 | +0.0833 | +0.2441 | 0 | 0.9761 |
| o8 | 50 | +0.1505 | -0.1232 to +0.4720 | 18/21/11 | 2/2 | -0.0079 | -0.2375 | +0.3959 | 0 | 0.9036 |
| o9 | 50 | +0.1104 | -0.2728 to +0.5027 | 20/19/11 | 2/2 | +0.0523 | +0.2274 | -0.1693 | 0 | 0.9976 |
| o0 | 50 | +0.0836 | -0.1505 to +0.3239 | 20/19/11 | 2/2 | -0.2229 | +0.1925 | +0.1141 | 0 | 0.9845 |
| o1 | 50 | +0.0811 | -0.0834 to +0.2705 | 22/18/10 | 2/2 | -0.5279 | +0.2298 | +0.3791 | 0 | 0.9359 |
| o4 | 50 | +0.0060 | -0.3141 to +0.3097 | 18/21/11 | 1/2 | -0.0093 | -0.0014 | +0.0167 | 0 | 1.0000 |
| o6 | 50 | -0.1949 | -0.5356 to +0.1070 | 16/24/10 | 0/2 | +0.3113 | +0.1798 | -0.6861 | 0 | 0.7934 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | +0.1648 | -0.1346 to +0.5076 |
| watchearlier | +0.0233 | -0.2337 to +0.2676 |
| v27b | -0.8504 | -1.4124 to -0.4257 |
| v20 | -2.4054 | -3.3685 to -1.5354 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
