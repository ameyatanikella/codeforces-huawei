# patchroute37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| pb | 50 | +0.0926 | -0.1519 to +0.3233 | 17/21/12 | 1/2 | +0.0590 | +0.1636 | -0.1299 | 0 | 0.9987 |
| p8 | 50 | +0.0745 | -0.1354 to +0.2848 | 20/17/13 | 1/2 | -0.0867 | +0.3650 | -0.2038 | 0 | 0.9997 |
| p9 | 50 | +0.0104 | -0.1627 to +0.1650 | 17/20/13 | 1/2 | -0.4956 | +0.7252 | -0.2191 | 0 | 1.0000 |
| p2 | 50 | -0.0078 | -0.2865 to +0.2367 | 16/20/14 | 1/2 | +0.6489 | +0.1314 | -0.7881 | 0 | 1.0000 |
| p1 | 50 | -0.0232 | -0.3238 to +0.2549 | 20/18/12 | 1/2 | -0.0942 | +0.1808 | -0.1098 | 0 | 1.0000 |
| p5 | 50 | -0.0800 | -0.3670 to +0.1943 | 16/21/13 | 1/2 | -0.2749 | +0.1088 | +0.0862 | 0 | 1.0000 |
| p6 | 50 | -0.0946 | -0.4462 to +0.2052 | 16/22/12 | 1/2 | +0.0101 | +0.4994 | -0.6041 | 0 | 1.0000 |
| p7 | 50 | -0.0985 | -0.2768 to +0.0819 | 14/24/12 | 0/2 | +0.0481 | +0.2171 | -0.3638 | 0 | 0.9593 |
| p4 | 50 | -0.1153 | -0.3228 to +0.0841 | 12/25/13 | 1/2 | +0.2158 | -0.0391 | -0.2920 | 0 | 0.9473 |
| p3 | 50 | -0.1552 | -0.5324 to +0.1213 | 14/25/11 | 0/2 | -0.0836 | +0.2956 | -0.3672 | 0 | 0.9909 |
| p0 | 50 | -0.1555 | -0.5261 to +0.1329 | 15/23/12 | 0/2 | +0.5305 | +0.2918 | -0.9778 | 0 | 0.9919 |
| pa | 50 | -0.2707 | -0.5958 to -0.0041 | 16/22/12 | 1/2 | -0.0116 | +0.1031 | -0.3622 | 0 | 0.5064 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | +0.1355 | -0.1550 to +0.4394 |
| watchearlier | +0.0584 | -0.1189 to +0.2498 |
| v27b | -1.0235 | -1.3610 to -0.6970 |
| v20 | -2.3993 | -3.0452 to -1.7773 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
