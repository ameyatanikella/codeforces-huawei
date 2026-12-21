# atlas37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| ab | 50 | +0.1545 | -0.2286 to +0.6013 | 18/22/10 | 1/2 | -0.4886 | -0.0739 | +0.7170 | 0 | 0.9912 |
| a5 | 50 | +0.1245 | -0.1523 to +0.4497 | 19/21/10 | 2/2 | -0.2414 | +0.4505 | -0.0846 | 0 | 0.9798 |
| a7 | 50 | +0.1070 | -0.2074 to +0.4457 | 20/19/11 | 1/2 | -0.0121 | -0.0513 | +0.1704 | 0 | 0.9970 |
| aa | 50 | +0.1065 | -0.1699 to +0.4383 | 21/18/11 | 1/2 | -0.1556 | +0.2623 | -0.0002 | 0 | 0.9950 |
| a1 | 50 | +0.0728 | -0.1651 to +0.3869 | 21/20/9 | 1/2 | +0.1069 | +0.1604 | -0.1946 | 0 | 0.9998 |
| a0 | 50 | +0.0563 | -0.1860 to +0.3233 | 16/24/10 | 1/2 | +0.0864 | -0.1887 | +0.1585 | 0 | 1.0000 |
| a2 | 50 | +0.0503 | -0.2609 to +0.3556 | 21/20/9 | 1/2 | -0.5071 | +0.2240 | +0.3334 | 0 | 1.0000 |
| a6 | 50 | +0.0181 | -0.1843 to +0.2448 | 20/20/10 | 1/2 | -0.5412 | +0.3238 | +0.2355 | 0 | 1.0000 |
| a8 | 50 | +0.0012 | -0.2692 to +0.3135 | 20/21/9 | 1/2 | +0.2097 | -0.2265 | +0.0180 | 0 | 1.0000 |
| a3 | 50 | -0.0390 | -0.3186 to +0.2510 | 17/24/9 | 1/2 | -0.4700 | +0.2904 | +0.1406 | 0 | 1.0000 |
| a9 | 50 | -0.0608 | -0.3741 to +0.2515 | 20/20/10 | 1/2 | -0.2942 | +0.1115 | +0.1219 | 0 | 1.0000 |
| a4 | 50 | -0.1264 | -0.3712 to +0.1337 | 15/27/8 | 0/2 | -0.3615 | +0.2045 | +0.0306 | 0 | 0.9196 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | +0.0810 | -0.1627 to +0.3382 |
| watchearlier | +0.1771 | -0.0762 to +0.4755 |
| v27b | -0.9004 | -1.4119 to -0.4561 |
| v20 | -2.8492 | -3.6521 to -2.0623 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
