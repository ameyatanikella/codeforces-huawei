# racebudget37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| r1 | 50 | +0.1649 | -0.1714 to +0.4986 | 28/12/10 | 2/2 | +0.7160 | -0.3714 | -0.1797 | 0 | 0.9145 |
| r3 | 50 | +0.0472 | -0.2557 to +0.3315 | 23/17/10 | 1/2 | -0.0086 | -0.1036 | +0.1594 | 0 | 1.0000 |
| r2 | 50 | -0.0158 | -0.4222 to +0.3661 | 22/17/11 | 1/2 | +0.1854 | +0.0394 | -0.2406 | 0 | 1.0000 |
| r7 | 50 | -0.0476 | -0.4436 to +0.2944 | 19/21/10 | 1/2 | -0.4714 | -0.0729 | +0.4967 | 0 | 1.0000 |
| rc | 50 | -0.0755 | -0.4407 to +0.2301 | 21/20/9 | 1/2 | -0.0180 | +0.0668 | -0.1242 | 0 | 1.0000 |
| r6 | 50 | -0.1182 | -0.5986 to +0.2498 | 21/19/10 | 0/2 | -0.2345 | +0.4807 | -0.3644 | 0 | 0.9995 |
| r9 | 50 | -0.1199 | -0.5539 to +0.2514 | 22/19/9 | 0/2 | -0.0734 | +0.0574 | -0.1039 | 0 | 0.9985 |
| r8 | 50 | -0.4341 | -1.0863 to +0.0398 | 18/22/10 | 0/2 | +0.0882 | -0.3958 | -0.1265 | 0 | 0.5601 |
| r4 | 50 | -0.6379 | -1.6534 to +0.0223 | 16/23/11 | 0/2 | -0.6078 | -0.0551 | +0.0249 | 0 | 0.6145 |
| r5 | 50 | -1.5720 | -3.0059 to -0.5803 | 8/34/8 | 0/2 | -0.8254 | +0.0099 | -0.7566 | 0 | 0.0469 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | -0.0008 | -0.3392 to +0.3320 |
| watchearlier | +0.0772 | -0.3021 to +0.4592 |
| v27b | -0.7483 | -1.0779 to -0.4653 |
| v20 | -2.7067 | -3.6353 to -1.8964 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
