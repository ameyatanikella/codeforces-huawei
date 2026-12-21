# creditpath37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| d8 | 50 | +0.1464 | -0.0087 to +0.3263 | 23/16/11 | 2/2 | +0.5336 | -0.4193 | +0.0321 | 0 | 0.6592 |
| da | 50 | +0.0236 | -0.1384 to +0.2031 | 24/17/9 | 1/2 | +0.0315 | -0.2038 | +0.1960 | 0 | 1.0000 |
| d6 | 50 | +0.0229 | -0.1963 to +0.2667 | 17/21/12 | 1/2 | -0.0431 | +0.0960 | -0.0301 | 0 | 1.0000 |
| d2 | 50 | +0.0147 | -0.2304 to +0.2765 | 19/19/12 | 1/2 | -0.5691 | -0.0188 | +0.6026 | 0 | 1.0000 |
| d3 | 50 | +0.0089 | -0.1937 to +0.2444 | 22/18/10 | 1/2 | +0.6222 | +0.0712 | -0.6845 | 0 | 1.0000 |
| d9 | 50 | +0.0021 | -0.1847 to +0.2210 | 22/19/9 | 1/2 | +0.1908 | +0.1222 | -0.3109 | 0 | 1.0000 |
| d0 | 50 | -0.0532 | -0.2597 to +0.1381 | 17/21/12 | 0/2 | -0.0732 | -0.1132 | +0.1332 | 0 | 1.0000 |
| db | 50 | -0.0697 | -0.2790 to +0.1420 | 19/21/10 | 0/2 | +0.2500 | +0.0233 | -0.3430 | 0 | 0.9998 |
| d5 | 50 | -0.0764 | -0.2882 to +0.1395 | 17/22/11 | 1/2 | +0.0734 | +0.1737 | -0.3236 | 0 | 0.9994 |
| d4 | 50 | -0.0882 | -0.2383 to +0.0559 | 18/20/12 | 1/2 | -0.5327 | -0.0816 | +0.5261 | 0 | 0.9548 |
| d1 | 50 | -0.1674 | -0.3776 to +0.0251 | 15/24/11 | 0/2 | -0.5980 | +0.0099 | +0.4207 | 0 | 0.7033 |
| d7 | 50 | -0.1694 | -0.3879 to +0.0082 | 20/20/10 | 0/2 | -0.6274 | +0.1266 | +0.3314 | 0 | 0.6950 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | -0.0470 | -0.2244 to +0.1229 |
| watchearlier | +0.1032 | -0.0776 to +0.3182 |
| v27b | -1.0077 | -1.2911 to -0.7251 |
| v20 | -2.5930 | -3.4259 to -1.8226 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
