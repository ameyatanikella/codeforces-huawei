# prices37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| g9 | 50 | +0.2318 | +0.0472 to +0.4349 | 23/13/14 | 2/2 | +0.4336 | -0.3216 | +0.1197 | 0 | 0.2453 |
| g1 | 50 | +0.2279 | +0.0722 to +0.4217 | 21/15/14 | 2/2 | +0.3476 | +0.0465 | -0.1663 | 0 | 0.1765 |
| ga | 50 | +0.1919 | -0.0257 to +0.4263 | 21/14/15 | 1/2 | +0.1532 | -0.5285 | +0.5672 | 0 | 0.6744 |
| g4 | 50 | +0.1711 | +0.0239 to +0.3203 | 20/17/13 | 2/2 | +0.3304 | -0.0855 | -0.0738 | 0 | 0.2933 |
| g8 | 50 | +0.1611 | -0.0232 to +0.3749 | 24/15/11 | 2/2 | +0.1372 | -0.2955 | +0.3194 | 0 | 0.7362 |
| g5 | 50 | +0.1593 | +0.0041 to +0.3157 | 21/14/15 | 2/2 | +0.2933 | -0.1525 | +0.0185 | 0 | 0.4331 |
| gb | 50 | +0.1101 | -0.0875 to +0.3331 | 22/15/13 | 2/2 | -0.0256 | -0.1769 | +0.3125 | 0 | 0.9782 |
| g7 | 50 | +0.0918 | -0.0769 to +0.2848 | 20/12/18 | 2/2 | +0.0129 | -0.3008 | +0.3798 | 0 | 0.9843 |
| g3 | 50 | +0.0212 | -0.1810 to +0.2173 | 18/21/11 | 2/2 | -0.0722 | +0.1812 | -0.0879 | 0 | 1.0000 |
| g0 | 50 | +0.0040 | -0.1145 to +0.1296 | 19/17/14 | 1/2 | +0.1648 | +0.0293 | -0.1901 | 0 | 1.0000 |
| g6 | 50 | -0.0369 | -0.2622 to +0.1719 | 20/17/13 | 1/2 | -0.2013 | +0.0434 | +0.1209 | 0 | 1.0000 |
| g2 | 50 | -0.0502 | -0.3253 to +0.2254 | 21/15/14 | 0/2 | -0.2552 | +0.1118 | +0.0932 | 0 | 1.0000 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | +0.1366 | -0.0848 to +0.3570 |
| watchearlier | +0.1741 | -0.1384 to +0.4820 |
| v27b | -0.6418 | -0.9112 to -0.3637 |
| v20 | -2.2411 | -2.9627 to -1.5890 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
