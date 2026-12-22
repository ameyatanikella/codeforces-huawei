# Structural tests against the v36d submission

Each experiment uses a different set of 50 inputs, two draws from each of 25 scenarios. The v36d submission is compiled with the same simulated clock and compiler as the other programs on that input. All changes are per 25. Negative values favor v36d. Every status other than OK contributes zero.

| Change | Variants ahead of v36d | Mean change | 95% interval | Best observed | Other draw | Failures |
|---|---:|---:|---:|---:|---:|---:|
| [Link meetings and joint costs](work37_primary.md) | 6/6 | +0.1822 | +0.0311 to +0.3473 | watchmeet37 +0.2763 | +0.2437 | 0/700 |
| [Queue interleaving](queues37_primary.md) | 0/11 | -0.1470 | -0.2551 to -0.0463 | q8 -0.0227 | -0.2159 | 0/1100 |
| [Predicted link breaks](risk37_primary.md) | 0/11 | -0.1458 | -0.4054 to +0.0899 | re -0.0220 | -0.1231 | 0/1100 |
| [Rotations and a long move](shuttle37_primary.md) | 5/11 | +0.0056 | -0.2422 to +0.2695 | sb +0.1838 | +0.0310 | 0/850 |
| [Link prices](prices37_primary.md) | 9/11 | +0.1163 | +0.0007 to +0.2519 | g9 +0.2318 | +0.0467 | 0/850 |
| [Crossing four runs](separator37_primary.md) | 1/9 | -0.0589 | -0.2162 to +0.0851 | x9 +0.0130 | -0.1284 | 0/750 |
| [Thermal excursions](excursion37_primary.md) | 3/11 | -0.0509 | -0.3006 to +0.1640 | h8 +0.1703 | +0.0582 | 0/850 |
| [Rotated loop insertion](patchroute37_primary.md) | 3/11 | -0.0607 | -0.2430 to +0.0985 | pb +0.0926 | -0.1337 | 0/850 |
| [Rank and precedence prices](ordinal37_primary.md) | 10/11 | +0.1239 | -0.1469 to +0.4154 | o2 +0.2552 | +0.0842 | 0/850 |
| [Long alternating exchanges](reroute37_primary.md) | 8/11 | +0.0515 | -0.1155 to +0.2397 | k3 +0.2897 | +0.0738 | 0/850 |

The mean averages the active variants on each input, then averages by scenario. The interval resamples scenarios together with all their variants and draws. The best observed result is selected on the same data used to report it. In the other-draw column we pick a single setting using the first draw, measure it on the second, then exchange their roles and average. This is an exploratory check. A release needs new cases after settings are fixed.

Diagnostic controls that disable an intervention are excluded from these averages and the count of active variants. Failures include all controls. The [raw summary](exploration.csv) includes the selected setting in each direction and mean differences to a build with counters and a smaller wall guard. [Fresh v37 confirmation](../analyses/v37_analysis.md) and [actual judge comparisons](judge_against_v36d.csv) use separate data.
