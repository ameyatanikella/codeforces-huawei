# shuttle37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| sb | 50 | +0.1838 | -0.2463 to +0.6219 | 23/15/12 | 2/2 | -0.2339 | -0.0345 | +0.4523 | 0 | 0.9790 |
| s0 | 50 | +0.1335 | -0.1287 to +0.4208 | 16/23/11 | 2/2 | -0.8004 | -0.0993 | +1.0331 | 0 | 0.9418 |
| sa | 50 | +0.0934 | -0.0948 to +0.2993 | 20/21/9 | 2/2 | -0.9246 | +0.1931 | +0.8248 | 0 | 0.9551 |
| s5 | 50 | +0.0830 | -0.1889 to +0.4017 | 15/24/11 | 1/2 | -0.3575 | +0.1847 | +0.2559 | 0 | 0.9998 |
| s7 | 50 | +0.0676 | -0.1302 to +0.2752 | 17/22/11 | 1/2 | -0.0229 | -0.0400 | +0.1305 | 0 | 0.9976 |
| s8 | 50 | +0.0500 | -0.1976 to +0.3362 | 17/23/10 | 1/2 | -0.7250 | +0.1387 | +0.6363 | 0 | 1.0000 |
| s2 | 50 | -0.0087 | -0.2512 to +0.2522 | 17/22/11 | 1/2 | -0.3322 | +0.5362 | -0.2127 | 0 | 1.0000 |
| s9 | 50 | -0.0270 | -0.4574 to +0.4193 | 16/24/10 | 1/2 | -0.3775 | -0.0819 | +0.4324 | 0 | 1.0000 |
| s1 | 50 | -0.0387 | -0.4172 to +0.3484 | 18/21/11 | 0/2 | -0.9128 | -0.2390 | +1.1130 | 0 | 1.0000 |
| s4 | 50 | -0.0705 | -0.3498 to +0.1892 | 18/21/11 | 1/2 | -0.4347 | -0.1467 | +0.5109 | 0 | 1.0000 |
| s3 | 50 | -0.0764 | -0.2962 to +0.1344 | 16/22/12 | 0/2 | -0.9001 | +0.2074 | +0.6163 | 0 | 0.9952 |
| s6 | 50 | -0.1949 | -0.6422 to +0.1369 | 15/21/14 | 0/2 | -0.9175 | +0.3610 | +0.3615 | 0 | 0.9462 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | -0.0396 | -0.3558 to +0.2818 |
| watchearlier | +0.0332 | -0.2438 to +0.3473 |
| v27b | -0.8168 | -1.2631 to -0.3898 |
| v20 | -2.6130 | -3.6792 to -1.7435 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
