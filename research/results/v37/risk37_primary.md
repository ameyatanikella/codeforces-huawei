# risk37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| ra | 50 | +0.1311 | -0.1275 to +0.4225 | 19/19/12 | 2/2 | +0.2200 | +0.0313 | -0.1201 | 0 | 0.9830 |
| re | 50 | -0.0220 | -0.2457 to +0.1829 | 19/19/12 | 1/2 | -0.0948 | +0.3979 | -0.3251 | 0 | 1.0000 |
| rh | 50 | -0.0436 | -0.2571 to +0.1815 | 17/21/12 | 1/2 | +0.1738 | +0.4456 | -0.6630 | 0 | 1.0000 |
| rg | 50 | -0.0813 | -0.3334 to +0.1583 | 18/20/12 | 0/2 | -0.6370 | +0.5729 | -0.0172 | 0 | 0.9992 |
| rc | 50 | -0.0920 | -0.3581 to +0.1706 | 18/21/11 | 0/2 | +0.1583 | +0.0515 | -0.3017 | 0 | 0.9986 |
| rd | 50 | -0.1454 | -0.3835 to +0.0764 | 17/21/12 | 0/2 | -0.8496 | +0.7586 | -0.0543 | 0 | 0.8545 |
| rl | 50 | -0.1495 | -0.4648 to +0.1374 | 14/25/11 | 0/2 | -0.1425 | -0.0080 | +0.0010 | 0 | 0.9734 |
| rk | 50 | -0.1775 | -0.7429 to +0.2574 | 19/19/12 | 1/2 | +0.0936 | -0.0804 | -0.1906 | 0 | 0.9987 |
| rj | 50 | -0.1903 | -0.6905 to +0.1801 | 16/21/13 | 1/2 | -0.2357 | +0.4063 | -0.3609 | 0 | 0.9896 |
| rb | 50 | -0.1973 | -0.4818 to +0.0754 | 15/24/11 | 1/2 | -0.5112 | +0.3549 | -0.0410 | 0 | 0.7695 |
| ri | 50 | -0.2210 | -0.5165 to +0.0454 | 17/21/12 | 0/2 | -0.0178 | +0.1272 | -0.3304 | 0 | 0.6419 |
| rf | 50 | -0.2841 | -0.8446 to +0.1320 | 15/25/10 | 0/2 | -0.6808 | +0.5099 | -0.1131 | 0 | 0.9279 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| v37 | -0.1590 | -0.4884 to +0.1437 |
| watchrotary | +0.0137 | -0.2423 to +0.2727 |
| watchearlier | -0.0886 | -0.3256 to +0.1348 |
| watchmatch37 | -0.2235 | -0.6366 to +0.0881 |
| v36c | -0.0439 | -0.3786 to +0.2645 |
| v27b | -1.0766 | -1.4526 to -0.7217 |
| v20 | -2.9600 | -4.2045 to -1.9348 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
