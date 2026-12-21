# queues37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| q8 | 50 | -0.0227 | -0.1680 to +0.1307 | 19/21/10 | 1/2 | -0.3294 | +0.5667 | -0.2600 | 0 | 1.0000 |
| qb | 50 | -0.0603 | -0.2204 to +0.0867 | 21/19/10 | 1/2 | -0.2080 | +0.2243 | -0.0766 | 0 | 0.9999 |
| q3 | 50 | -0.0664 | -0.2491 to +0.1212 | 18/24/8 | 1/2 | -0.4652 | +0.5525 | -0.1537 | 0 | 0.9999 |
| q9 | 50 | -0.0750 | -0.2413 to +0.0797 | 19/21/10 | 0/2 | -0.5303 | +0.3515 | +0.1038 | 0 | 0.9975 |
| qa | 50 | -0.0881 | -0.2715 to +0.0630 | 17/21/12 | 0/2 | -0.2780 | +0.5831 | -0.3932 | 0 | 0.9922 |
| q0 | 50 | -0.1026 | -0.2692 to +0.0579 | 17/22/11 | 1/2 | -0.4870 | +0.4878 | -0.1034 | 0 | 0.9498 |
| q5 | 50 | -0.1214 | -0.2802 to +0.0253 | 17/22/11 | 1/2 | -0.3442 | +0.3621 | -0.1392 | 0 | 0.7766 |
| q6 | 50 | -0.1510 | -0.3799 to +0.0805 | 17/22/11 | 1/2 | -0.9111 | +0.4618 | +0.2983 | 0 | 0.9337 |
| q2 | 50 | -0.1695 | -0.5613 to +0.1018 | 19/22/9 | 1/2 | -0.6185 | +0.4633 | -0.0143 | 0 | 0.9955 |
| q7 | 50 | -0.1811 | -0.3189 to -0.0530 | 14/24/12 | 0/2 | -0.6560 | +0.6351 | -0.1603 | 0 | 0.1114 |
| q4 | 50 | -0.3356 | -0.5441 to -0.1490 | 14/25/11 | 1/2 | -0.5176 | +0.4334 | -0.2514 | 0 | 0.0220 |
| q1 | 50 | -0.3457 | -0.5614 to -0.1609 | 16/25/9 | 0/2 | -0.9476 | +0.7826 | -0.1808 | 0 | 0.0208 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| v37 | -0.0058 | -0.1418 to +0.1220 |
| watchrotary | -0.0665 | -0.2141 to +0.0676 |
| watchearlier | -0.1237 | -0.2912 to +0.0367 |
| watchmatch37 | -0.0449 | -0.2645 to +0.1561 |
| v36c | +0.0289 | -0.1627 to +0.2431 |
| v27b | -1.1122 | -1.5394 to -0.7326 |
| v20 | -2.7093 | -3.4425 to -1.9966 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
