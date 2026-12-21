# How much can picking winners recover?

The [official log](../official_results.csv) contains 56 reports, 55 complete. The v3.1 G++23 report lacks case 25 and supplies no per-case record. Take the largest observed score for each case, allowing all reported versions and compilers. Their sum is 913.6991937871. The highest single total is 912.7236441376. The difference is 0.9755496495. To reach 915, a new approach must gain at least 1.3008062129 beyond this hindsight choice.

| Available results | Score | Gain over v36d G++20 | Short of 915 |
|---|---:|---:|---:|
| Best run | 912.7236441376 | +0.00000 | 2.27636 |
| Best pair chosen in hindsight | 913.1978131227 | +0.47417 | 1.80219 |
| Both v36d runs | 912.9470727026 | +0.22343 | 2.05293 |
| Both v37c runs | 912.7683467365 | +0.04470 | 2.23165 |
| All reported runs | 913.6991937871 | +0.97555 | 1.30081 |

The best pair consists of v36c_g20 and v36d_g20. For each case it gets the higher of the two observed scores. Taking the best of all 56 requires at least 10 runs. The unique winners alone require 10. The calculation handles exact ties by searching for the smallest set of additional runs that covers all remaining cases.

Adding the measured times for the 10 selected reports gives an average of 43.306 seconds per case, ranging from 38.855 to 45.652. These are separate launches. They include repeated setup and illustrate what separate launches cost under the five-second limit. A reported score does not supply its winning order. The judge also runs new inputs in the final phase. The historical choices are never used in the solver.

| Case | Best score | Difference from v36d G++20 | One run achieving it | Tied runs |
|---:|---:|---:|---|---:|
| 1 | 48.1724186562 | +0.08343 | v37_g20 | 1 |
| 2 | 43.9694180472 | +0.00000 | v36d_g20 | 1 |
| 3 | 35.2757735393 | +0.03314 | v37b_g23 | 1 |
| 4 | 33.1483813916 | +0.10984 | v27b | 1 |
| 5 | 30.0707275211 | +0.01414 | v37b_g20 | 1 |
| 6 | 38.7855930872 | +0.16248 | v26b | 1 |
| 7 | 32.1149524413 | +0.00000 | v36b_g23 | 9 |
| 8 | 39.8677275439 | +0.00609 | v37b_g20 | 1 |
| 9 | 29.4167703080 | +0.02620 | v36b_g23 | 1 |
| 10 | 37.7715145697 | +0.17393 | v27b | 1 |
| 11 | 47.0237944560 | +0.05248 | v37b_g20 | 1 |
| 12 | 27.5862116987 | +0.00000 | v36d_g20 | 2 |
| 13 | 25.4297771305 | +0.01875 | v36b_g23 | 1 |
| 14 | 46.9884713541 | +0.02039 | v36d_g23 | 1 |
| 15 | 44.6123074829 | +0.08900 | v36c_g20 | 1 |
| 16 | 36.1377321729 | +0.01819 | v36b_g23 | 1 |
| 17 | 33.4782863927 | +0.10142 | v36d_g23 | 1 |
| 18 | 30.2201639803 | +0.01852 | v36d_g23 | 1 |
| 19 | 40.4912422399 | +0.00929 | v17_densegate | 1 |
| 20 | 29.2808911263 | +0.00000 | v17_densegate | 35 |
| 21 | 41.2520258393 | +0.00000 | v36d_g20 | 1 |
| 22 | 29.9172740547 | +0.01756 | v36c_g20 | 1 |
| 23 | 36.9641600155 | +0.00000 | v36d_g20 | 1 |
| 24 | 47.8741017224 | +0.00000 | v26b | 9 |
| 25 | 27.8494770154 | +0.02068 | v37b_g20 | 1 |
