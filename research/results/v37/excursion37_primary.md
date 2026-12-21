# excursion37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| h8 | 50 | +0.1703 | -0.1505 to +0.5571 | 23/19/8 | 1/2 | -0.4329 | -0.2024 | +0.8056 | 0 | 0.9764 |
| h3 | 50 | +0.1351 | -0.1485 to +0.3985 | 20/19/11 | 2/2 | -0.0529 | -0.2724 | +0.4604 | 0 | 0.9666 |
| h0 | 50 | +0.0498 | -0.2209 to +0.3706 | 21/19/10 | 1/2 | -0.1400 | -0.2438 | +0.4336 | 0 | 1.0000 |
| h5 | 50 | +0.0015 | -0.3166 to +0.3138 | 20/20/10 | 1/2 | +0.1958 | -0.8656 | +0.6713 | 0 | 1.0000 |
| h4 | 50 | -0.0226 | -0.3990 to +0.3015 | 23/19/8 | 1/2 | +0.0533 | -0.4881 | +0.4122 | 0 | 1.0000 |
| hb | 50 | -0.0256 | -0.2873 to +0.2195 | 20/19/11 | 1/2 | -0.1228 | -0.1176 | +0.2148 | 0 | 1.0000 |
| ha | 50 | -0.0309 | -0.2973 to +0.2050 | 21/18/11 | 1/2 | -0.4682 | -0.1896 | +0.6270 | 0 | 1.0000 |
| h1 | 50 | -0.0362 | -0.3839 to +0.2868 | 23/19/8 | 1/2 | -0.1389 | -0.3551 | +0.4577 | 0 | 1.0000 |
| h2 | 50 | -0.0514 | -0.3127 to +0.2065 | 20/20/10 | 1/2 | +0.0908 | -0.3364 | +0.1941 | 0 | 1.0000 |
| h9 | 50 | -0.0798 | -0.3303 to +0.1475 | 19/21/10 | 1/2 | +0.2327 | -0.4554 | +0.1429 | 0 | 0.9975 |
| h7 | 50 | -0.1826 | -0.4430 to +0.0721 | 17/23/10 | 0/2 | -0.0366 | -0.3236 | +0.1776 | 0 | 0.7496 |
| h6 | 50 | -0.4376 | -1.0487 to +0.0408 | 13/26/11 | 0/2 | -0.1649 | -0.5911 | +0.3184 | 0 | 0.6027 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | +0.0893 | -0.2353 to +0.4572 |
| watchearlier | +0.3359 | +0.0784 to +0.6502 |
| v27b | -0.6529 | -0.9762 to -0.3346 |
| v20 | -2.5199 | -3.2433 to -1.8169 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
