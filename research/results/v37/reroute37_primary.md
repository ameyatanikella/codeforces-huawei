# reroute37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| k3 | 50 | +0.2897 | +0.0463 to +0.5603 | 26/14/10 | 2/2 | -0.0926 | +0.3228 | +0.0595 | 0 | 0.2596 |
| k7 | 50 | +0.1819 | -0.1068 to +0.5243 | 20/19/11 | 2/2 | -0.6468 | +0.0862 | +0.7425 | 0 | 0.9493 |
| k4 | 50 | +0.1607 | -0.0532 to +0.3613 | 22/16/12 | 2/2 | -0.3370 | -0.0025 | +0.5001 | 0 | 0.7081 |
| k2 | 50 | +0.1143 | -0.0798 to +0.3397 | 21/17/12 | 1/2 | -0.6041 | +0.3759 | +0.3425 | 0 | 0.9647 |
| ka | 50 | +0.0746 | -0.1867 to +0.4156 | 17/23/10 | 2/2 | -0.0879 | +0.3345 | -0.1719 | 0 | 1.0000 |
| k8 | 50 | +0.0710 | -0.0860 to +0.2580 | 21/18/11 | 1/2 | -0.5822 | +0.2867 | +0.3666 | 0 | 0.9978 |
| k0 | 50 | +0.0240 | -0.2257 to +0.3003 | 21/17/12 | 1/2 | -0.4622 | +0.3104 | +0.1757 | 0 | 1.0000 |
| k5 | 50 | +0.0142 | -0.2508 to +0.2864 | 16/22/12 | 1/2 | -0.2834 | +0.3895 | -0.0919 | 0 | 1.0000 |
| kb | 50 | +0.0035 | -0.2113 to +0.2497 | 14/25/11 | 1/2 | +0.0659 | +0.1717 | -0.2341 | 0 | 1.0000 |
| k6 | 50 | -0.0800 | -0.2464 to +0.0777 | 17/22/11 | 0/2 | -0.7553 | +0.3741 | +0.3012 | 0 | 0.9829 |
| k9 | 50 | -0.1095 | -0.3921 to +0.1444 | 17/22/11 | 1/2 | -1.0423 | +0.5710 | +0.3618 | 0 | 0.9971 |
| k1 | 50 | -0.1544 | -0.4416 to +0.1089 | 19/21/10 | 0/2 | -0.7069 | +0.4296 | +0.1228 | 0 | 0.9569 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | +0.1120 | -0.1224 to +0.3500 |
| watchearlier | -0.0224 | -0.3254 to +0.3210 |
| v27b | -0.9290 | -1.2780 to -0.5924 |
| v20 | -2.3768 | -2.9399 to -1.7929 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
