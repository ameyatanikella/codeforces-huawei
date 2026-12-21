# priority37 compared with v36d

All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.

| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| l2 | 50 | -0.0325 | -0.2437 to +0.1703 | 25/16/9 | 1/2 | -0.0335 | +0.2179 | -0.2170 | 0 | 1.0000 |
| la | 50 | -0.0867 | -0.3558 to +0.1617 | 19/20/11 | 0/2 | -0.0557 | -0.2064 | +0.1753 | 0 | 0.9995 |
| l4 | 50 | -0.1330 | -0.4794 to +0.1484 | 18/20/12 | 0/2 | -0.6734 | +0.3720 | +0.1683 | 0 | 0.9939 |
| l0 | 50 | -0.1446 | -0.3335 to +0.0430 | 13/25/12 | 0/2 | -0.5447 | +0.3141 | +0.0860 | 0 | 0.6479 |
| l1 | 50 | -0.1892 | -0.5075 to +0.0656 | 16/24/10 | 0/2 | +0.7028 | -0.3559 | -0.5361 | 0 | 0.8194 |
| l6 | 50 | -0.1937 | -0.3654 to -0.0329 | 19/21/10 | 0/2 | -0.2222 | -0.0402 | +0.0688 | 0 | 0.1636 |
| l9 | 50 | -0.2155 | -0.4886 to +0.0099 | 17/22/11 | 0/2 | +0.0010 | -0.0403 | -0.1762 | 0 | 0.5032 |
| l7 | 50 | -0.2204 | -0.6621 to +0.1309 | 18/23/9 | 0/2 | -0.2167 | +0.1371 | -0.1408 | 0 | 0.9280 |
| l5 | 50 | -0.2237 | -0.5288 to +0.0448 | 15/25/10 | 0/2 | -0.2362 | +0.6006 | -0.5880 | 0 | 0.6379 |
| l3 | 50 | -0.2540 | -0.4423 to -0.0810 | 14/25/11 | 0/2 | -0.0653 | +0.0794 | -0.2682 | 0 | 0.0540 |
| l8 | 50 | -0.2598 | -0.6068 to +0.0211 | 17/22/11 | 0/2 | -0.0103 | +0.2154 | -0.4648 | 0 | 0.5402 |
| lb | 50 | -0.4103 | -0.7900 to -0.1181 | 10/28/12 | 0/2 | -0.2323 | +0.0529 | -0.2308 | 0 | 0.1301 |

## Other runs against v36d

| Run | Difference | 95% interval |
|---|---:|---:|
| watchrotary | -0.0732 | -0.3916 to +0.1693 |
| watchearlier | -0.2543 | -0.4917 to -0.0599 |
| v27b | -0.9602 | -1.3347 to -0.6244 |
| v20 | -2.7923 | -3.7175 to -1.9352 |

watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.
