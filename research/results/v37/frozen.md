# Holding the initial search fixed

Each test starts from the same 150 archived states, with six draws from each of 25 families. Six cases with no saved history keep their initial solution in every arm. The control is the [v36d](../../sources/solver_v36d.cpp) regional beam loaded by [dpost37.py](../../experiments/v36/dpost37.py). The histories predate that release. These are component diagnostics. They cannot predict the final judge score. Each component gets 325 ms, randomized within input. Each final order is checked with the original scorer.

Points are per 25 cases. The reported intervals resample whole families 8,000 times without adjustment for multiple settings. W/L/T counts differences larger than 1e-9 in absolute value. Relative speed is the geometric mean of the ratios of scans per second using a half-count on both arms and excluding instances with no run. Worst input is the largest individual regression. The initial score differs across cases and is identical across arms on each one. See the [full summary](frozen.csv).

## Beam diversity

The 11 active settings averaged +0.00789 against the v36d component, with a family interval of -0.00786 to +0.02493. Selecting one on five of the six draws and rotating the remaining draw through evaluation gives +0.00194. This uses the exact same set of initial states. The disabled variant is determinant37:REWARD=0.

| Setting | Gain from input | Change vs v36d | 95% family interval | vs disabled | W/L/T | Worst input | Relative scans/s |
|---|---:|---:|---:|---:|---:|---:|---:|
| determinant37:FEATURE=1 | 0.23379 | +0.02513 | -0.00305 to +0.05492 | +0.02725 | 26/21/103 | -0.05128 | 0.924 |
| determinant37:FEATURE=2 | 0.23195 | +0.02330 | -0.00026 to +0.04817 | +0.02541 | 27/20/103 | -0.05128 | 0.908 |
| determinant37:FEATURE=5 | 0.23178 | +0.02312 | -0.00325 to +0.05345 | +0.02524 | 32/20/98 | -0.02575 | 0.902 |
| determinant37:FEATURE=0 | 0.22953 | +0.02088 | -0.00131 to +0.04626 | +0.02299 | 29/16/105 | -0.03200 | 0.950 |
| determinant37:FEATURE=3:REWARD=.17 | 0.21529 | +0.00664 | -0.01708 to +0.03554 | +0.00875 | 27/23/100 | -0.05023 | 0.902 |
| determinant37:FEATURE=6:HISTORY=15 | 0.21350 | +0.00485 | -0.01676 to +0.02733 | +0.00696 | 23/22/105 | -0.03304 | 0.855 |
| determinant37:FEATURE=6 | 0.21021 | +0.00156 | -0.03185 to +0.02989 | +0.00367 | 27/23/100 | -0.03977 | 0.893 |
| determinant37:FEATURE=3:REWARD=.045:NOISE=.012 | 0.20881 | +0.00015 | -0.02175 to +0.02364 | +0.00227 | 24/21/105 | -0.05128 | 0.937 |
| dpost37 | 0.20865 | +0.00000 | +0.00000 to +0.00000 | +0.00211 | 0/0/150 | +0.00000 | 1.000 |
| determinant37:REWARD=0 | 0.20654 | -0.00211 | -0.00533 to +0.00023 | +0.00000 | 1/3/146 | -0.00760 | 0.992 |
| determinant37:FEATURE=2:REWARD=.18 | 0.20399 | -0.00466 | -0.03447 to +0.02552 | -0.00255 | 25/20/105 | -0.05128 | 0.867 |
| determinant37:FEATURE=4 | 0.20190 | -0.00675 | -0.03595 to +0.02476 | -0.00464 | 23/25/102 | -0.05023 | 0.896 |
| determinant37:FEATURE=3 | 0.20120 | -0.00745 | -0.03668 to +0.02226 | -0.00534 | 23/32/95 | -0.03462 | 0.924 |

[Paired measurements](../../experiments/v36/det37first.csv) with SHA-256 `6ddb50eb9a02c0f7d07fd3f9e18be68aef68b0c7c3bff6e401eb023f451c5fbc`.

## Deadline feasibility

The 9 active settings averaged +0.00451 against the v36d component, with a family interval of -0.00976 to +0.01790. Selecting one on five of the six draws and rotating the remaining draw through evaluation gives -0.00393. This uses the exact same set of initial states. The disabled variant is dforce37:DUECOUNT=0:TIGHTEN=0.

| Setting | Gain from input | Change vs v36d | 95% family interval | vs disabled | W/L/T | Worst input | Relative scans/s |
|---|---:|---:|---:|---:|---:|---:|---:|
| dforce37:DUECOUNT=5 | 0.23385 | +0.02192 | -0.01076 to +0.05566 | +0.02312 | 26/21/103 | -0.05023 | 0.942 |
| dforce37:DUECOUNT=7:DUEADD=1 | 0.22728 | +0.01535 | -0.00842 to +0.03815 | +0.01655 | 26/22/102 | -0.03798 | 0.905 |
| dforce37:DUECOUNT=7:TIGHTEN=0 | 0.22566 | +0.01373 | -0.01838 to +0.04599 | +0.01492 | 29/19/102 | -0.05128 | 0.908 |
| dforce37:DUECOUNT=0 | 0.21810 | +0.00617 | -0.01222 to +0.02886 | +0.00737 | 15/14/121 | -0.01727 | 0.997 |
| dforce37:DUECOUNT=16 | 0.21714 | +0.00521 | -0.01625 to +0.03085 | +0.00641 | 22/21/107 | -0.04420 | 0.847 |
| dforce37:DUECOUNT=15:DUEADD=8 | 0.21597 | +0.00404 | -0.02093 to +0.02987 | +0.00524 | 33/25/92 | -0.05128 | 0.629 |
| dforce37:DUECOUNT=2 | 0.21386 | +0.00193 | -0.01941 to +0.02505 | +0.00313 | 30/20/100 | -0.05128 | 0.966 |
| dpost37 | 0.21193 | +0.00000 | +0.00000 to +0.00000 | +0.00120 | 0/0/150 | +0.00000 | 1.000 |
| dforce37:DUECOUNT=0:TIGHTEN=0 | 0.21073 | -0.00120 | -0.00287 to -0.00012 | +0.00000 | 0/4/146 | -0.00431 | 0.990 |
| dforce37:DUECOUNT=7:DUEADD=4 | 0.20585 | -0.00608 | -0.03560 to +0.02040 | -0.00489 | 32/21/97 | -0.04641 | 0.804 |
| dforce37:DUECOUNT=128 | 0.19026 | -0.02166 | -0.04680 to -0.00044 | -0.02047 | 18/31/101 | -0.05128 | 0.625 |

[Paired measurements](../../experiments/v36/demand37first.csv) with SHA-256 `ac90f746148f842dc922457febea447f04be733c50a0dda04ea4c5986f82f4d6`.

## Optimistic suffix

The 11 active settings averaged +0.00844 against the v36d component, with a family interval of -0.00860 to +0.02759. Selecting one on five of the six draws and rotating the remaining draw through evaluation gives +0.02175. This uses the exact same set of initial states. The disabled variant is dguide37:GUIDE=0.

| Setting | Gain from input | Change vs v36d | 95% family interval | vs disabled | W/L/T | Worst input | Relative scans/s |
|---|---:|---:|---:|---:|---:|---:|---:|
| dguide37:GUIDE=.65:PRICEPASS=5 | 0.25130 | +0.04332 | +0.01797 to +0.07116 | +0.04309 | 39/15/96 | -0.05574 | 0.818 |
| dguide37:GUIDE=.66 | 0.24243 | +0.03445 | +0.00712 to +0.06683 | +0.03421 | 37/20/93 | -0.02612 | 0.843 |
| dguide37:GUIDE=.4:CUTMAX=.22 | 0.23393 | +0.02595 | -0.00077 to +0.05822 | +0.02571 | 27/20/103 | -0.04599 | 0.844 |
| dguide37:GUIDE=.28 | 0.23274 | +0.02476 | -0.00432 to +0.06529 | +0.02452 | 33/18/99 | -0.03426 | 0.844 |
| dguide37:GUIDE=.71:TOP=13 | 0.23267 | +0.02469 | -0.00352 to +0.05882 | +0.02446 | 26/26/98 | -0.02294 | 0.839 |
| dguide37:GUIDE=.68:TOP=0 | 0.23120 | +0.02322 | -0.00724 to +0.05678 | +0.02298 | 25/27/98 | -0.05128 | 0.871 |
| dguide37:GUIDE=.5:FEE=.08 | 0.22859 | +0.02061 | -0.00715 to +0.05294 | +0.02038 | 27/30/93 | -0.05179 | 0.841 |
| dguide37:GUIDE=.5:WIDTH=150 | 0.22642 | +0.01844 | -0.00701 to +0.04939 | +0.01821 | 31/24/95 | -0.03241 | 1.151 |
| dguide37:GUIDE=0 | 0.20821 | +0.00023 | +0.00000 to +0.00070 | +0.00000 | 1/0/149 | +0.00000 | 0.999 |
| dpost37 | 0.20798 | +0.00000 | +0.00000 to +0.00000 | -0.00023 | 0/0/150 | +0.00000 | 1.000 |
| dguide37:GUIDE=1 | 0.19600 | -0.01198 | -0.04903 to +0.02626 | -0.01222 | 25/34/91 | -0.05210 | 0.861 |
| dguide37:GUIDE=-.55 | 0.15481 | -0.05317 | -0.09083 to -0.01956 | -0.05341 | 14/32/104 | -0.05128 | 0.868 |
| dguide37:GUIDE=.65:PRICEPASS=0 | 0.15052 | -0.05746 | -0.11913 to -0.00733 | -0.05769 | 15/35/100 | -0.09568 | 0.942 |

[Paired measurements](../../experiments/v36/suffix37first.csv) with SHA-256 `0670c53d6e876968a9f8c99166e8dd98b28ea7775af0cd4ae740cced20945b2d`.

