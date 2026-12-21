# separator37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| x0 | 50 | +0.0210 | -0.1893 to +0.2176 | 17/18/15 | 1/2 | -0.7397 | +0.2637 | +0.4970 | 0 | 1.0000 |
| x9 | 50 | +0.0130 | -0.1702 to +0.1940 | 20/17/13 | 1/2 | +0.7012 | -0.3174 | -0.3709 | 0 | 1.0000 |
| x4 | 50 | -0.0012 | -0.2949 to +0.2516 | 21/17/12 | 1/2 | +0.3423 | -0.3557 | +0.0122 | 0 | 1.0000 |
| x8 | 50 | -0.0042 | -0.1897 to +0.1874 | 19/18/13 | 1/2 | -0.5469 | +0.0327 | +0.5100 | 0 | 1.0000 |
| x5 | 50 | -0.0380 | -0.2153 to +0.1435 | 16/19/15 | 1/2 | -0.2043 | -0.0857 | +0.2520 | 0 | 1.0000 |
| x7 | 50 | -0.0397 | -0.3306 to +0.1879 | 17/19/14 | 1/2 | -0.2489 | -0.2685 | +0.4777 | 0 | 1.0000 |
| x3 | 50 | -0.0698 | -0.3576 to +0.1823 | 18/21/11 | 0/2 | +0.0228 | +0.0286 | -0.1212 | 0 | 1.0000 |
| x6 | 50 | -0.0999 | -0.2460 to +0.0335 | 17/18/15 | 1/2 | -0.0522 | -0.0169 | -0.0308 | 0 | 0.8383 |
| x1 | 50 | -0.1237 | -0.4116 to +0.1178 | 15/21/14 | 1/2 | +0.0843 | +0.0198 | -0.2278 | 0 | 0.9919 |
| x2 | 50 | -0.1667 | -0.4011 to +0.0238 | 11/26/13 | 1/2 | +0.0256 | -0.1086 | -0.0836 | 0 | 0.7229 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | +0.1010 | -0.0349 to +0.2860 |
| watchearlier | +0.0022 | -0.1136 to +0.1218 |
| v27b | -0.8631 | -1.2407 to -0.5153 |
| v20 | -2.5793 | -3.5521 to -1.7751 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
