# Search for a top-100 improvement

At the 17 December standings check, the [100th position](https://codeforces.com/contest/2291/standings/page/5) was at 913.878, the best displayed score was 912.874 (#257), and the difference was 1.004. The [user's v79 G++23 submission](https://codeforces.com/contest/2291/submission/402658852) scored 912.442 displayed, 912.44239 from the individual scores. All 25 tests passed within 4,640 ms and 45 MB as reported in the protocol. The ledger contains all 25 measurements. The biggest losses vs the three-run mean of v38 were 0.1436 on test 23, 0.0963 on 15, 0.0689 on 10, 0.0673 on 3 and 0.0670 on 1.

## Offline tests on finished orders

Used the 25 s00 routes for each of the two original v38 runs and v36d from screen79. Gains here use extra time and do not count toward promotion. See research/experiments/vNN for plans, logs and reconstruction scripts. Files are derived from the readable original. The v80, v81 and v87 probes read a saved route with FILE.

| Search | Outcome |
|---|---|
| v80 | Interleave two sequences of pieces from a single route using DP over prefix lengths and last queue. No gains in more than two million trials. |
| v81 | Directed variable-depth k-opt with reduced arc scores. No wins from the wide or focused searches. The stored probe uses the focused 90-slot range. Run with SLACK=1 LIMIT=.65 W=20 FEE=.9 DEPTH=7 TAG=_focused. |
| v87 | Short regional searches with unrestricted repairs. Four settings using 0.4s extra produced at most +0.024 on any set of 25. See grid.sh and the four tagged logs. |

## Equal-time tests

Experiments use 2 s, Clang C++23, native optimization. Family screens use the guide's three original reference runs. The new v38 samples ref82 and ref82b and secondary control ctrl82 run on the same 36 wide cases. Each uses 12 distinct instances and three seeds. Numbers in that table are points per case, not per 25. SE describes variation over those 36 differences.

- v82 permits temporary window violations and uses the interleaving move in the main search. The best family variant was localized to 96 positions. On s03 across all 25 profiles it gave −0.0495 per 25 (SE 0.1676).
- v83 creates a temporary reservoir of acceptance energy. The reservoir fills on improvements and drains when accepting worse routes. On s03 the default gained 0.0931 and a shorter period lost 0.2105.
- v84 selects a damaged link by its shortfall relative to the moving average for both endpoints. Across the full screen the default had 60,255,693 repair calls against the controls' mean of 60,523,772.5, down about 0.44%.
- v85 uses whole-state replica exchange. No splicing. The warm replica rarely improved the main state and three schedules trailed v38.
- v86 moves two blocks toward a common interior position. The two independent prices are combined with a correction for the central link. Scoring and precedence checks passed in four diagnostic runs. No gain in the family screen.
- v88 samples distinct displaced successors instead of repeated links. All four policies lost points. This does not isolate the value of repetition because sampling and link ages also changed.
- v89 keeps four timescales of history with optional window and token repricing. All four settings trailed v38.
- v90 requires adjacency turnover before a historical route is stored, subject to an upper limit on time between records.

## Native 100-case results

Reproduce with python3 research/experiments/v84/chain.py panel84 '?' live:v84 bank:v83 and the components script in the same directory. The table compares both candidates and v36d against the mean of the two v38 controls. Each component attributes the corresponding change in log score using the logarithmic mean of points. Higher is better.

| Method | Cases | Gain | Cost | Risk | Total per 25 | SE | Worst profile mean |
|---|---:|---:|---:|---:|---:|---:|---|
| live | 100 | -0.0267 | +0.3582 | -0.4413 | -0.1098 | 0.0821 | p06 -0.0643 |
| bank | 100 | -0.0062 | +0.2107 | -0.2612 | -0.0567 | 0.0840 | p03 -0.0457 |
| ctrl | 100 | +0.0944 | +0.0413 | -0.0444 | +0.0913 | 0.0844 | p03 -0.0624 |

The bank and live labels denote v83 and v84. The ctrl label is v36d.

## Calibrated 100-case screen

The selected v90 setting (decay90) reduces the required proportion of changed links from 50% at the start to 1% at the end. It checks every 65,536 iterations after warmup and forces a sample after 262,144. The score is relative to the mean of both v38 runs. The single stronger control scored 900.23941, the second scored 900.01317 and v90 scored 900.26753.

| Method | Cases | Gain | Cost | Risk | Total per 25 | SE | Worst profile mean |
|---|---:|---:|---:|---:|---:|---:|---|
| repeat38 | 100 | +0.0717 | -0.0498 | -0.1350 | -0.1131 | 0.0573 | p23 -0.0459 |
| v36d | 100 | -0.2954 | -0.1643 | +0.4836 | +0.0240 | 0.0781 | p03 -0.0223 |
| v38_original | 100 | -0.0717 | +0.0498 | +0.1350 | +0.1131 | 0.0573 | p17 -0.0152 |
| v90 | 100 | -0.2371 | -0.1144 | +0.4927 | +0.1412 | 0.0886 | p17 -0.0280 |

The gain of +0.1412 has an approximate 95% interval from −0.032 to +0.315. There were no invalid outputs. The guide calls for +0.300 at a standard error of 0.10 or less, with no profile below −0.050. This run passes the error and profile criteria but falls short on mean change. Other solver work was active on this machine around the same time, so CPU availability may have varied. The calibration rate changed from 1.9574 to 1.4018. Treat the result as provisional.

v90 packs to 65,096 CRLF bytes and seven fixed-clock comparisons matched. GCC 13.2 and 14.2 compiled in C++20 and C++23. The calibrated peak was 41.8 MiB and the separate p23 measurement with time -l was 41,353,216 bytes. The next experiment, v91, adjusted the price of risk in response to context cost pressure. All four schedules missed the family target. Its executable is bin/solver_v91.

Reproduction commands for the calibrated run and separate default-time set follow. Choose an unused run tag if screen90 already exists.

```sh
python3 research/experiments/v90/build.py
bash research/experiments/v90/check.sh
python3 research/tools/cf_local.py run v38_original v36d research/experiments/v54/repeat38.cpp v90 --inputs bin/cf_local/cases/s1217a --std 23 --tag screen90 --baseline v38_original -j 9 --no-control
python3 research/experiments/v90/summary.py screen90
bash research/experiments/v90/holdout.sh
```

## Wide-family screening results

Values are per case. The three rightmost columns use the guide reference.
 Results here include exploratory settings that never ran on all profiles.
| Arm | vs guide | SE | vs new v38 mean | p03 | p10 | p23 |
|---|---:|---:|---:|---:|---:|---:|
| ref82 | +0.0018 | +0.0086 | +0.0038 | +0.0017 | +0.0160 | -0.0122 |
| ref82b | -0.0058 | +0.0092 | -0.0038 | -0.0117 | +0.0036 | -0.0092 |
| ctrl82 | -0.0087 | +0.0125 | -0.0068 | +0.0090 | +0.0017 | -0.0368 |
| local82 | +0.0127 | +0.0121 | +0.0146 | +0.0348 | +0.0208 | -0.0176 |
| far82 | -0.0122 | +0.0102 | -0.0102 | +0.0049 | -0.0074 | -0.0340 |
| fast82 | -0.0003 | +0.0109 | +0.0017 | +0.0153 | +0.0120 | -0.0282 |
| bank83 | +0.0028 | +0.0108 | +0.0048 | -0.0112 | -0.0072 | +0.0269 |
| long83 | +0.0046 | +0.0116 | +0.0065 | +0.0159 | +0.0221 | -0.0243 |
| short83 | +0.0066 | +0.0086 | +0.0086 | -0.0047 | +0.0069 | +0.0177 |
| live84 | +0.0131 | +0.0088 | +0.0150 | +0.0160 | +0.0053 | +0.0179 |
| dual84 | +0.0109 | +0.0116 | +0.0128 | -0.0146 | +0.0049 | +0.0423 |
| slow84 | -0.0109 | +0.0116 | -0.0089 | +0.0240 | -0.0174 | -0.0392 |
| mix84 | +0.0095 | +0.0114 | +0.0115 | +0.0251 | -0.0031 | +0.0066 |
| temp85 | -0.0304 | +0.0096 | -0.0284 | -0.0381 | +0.0109 | -0.0640 |
| slow85 | -0.0360 | +0.0134 | -0.0341 | +0.0008 | -0.0518 | -0.0571 |
| hot85 | -0.0181 | +0.0118 | -0.0161 | -0.0190 | -0.0099 | -0.0254 |
| meet86 | -0.0413 | +0.0138 | -0.0393 | -0.0013 | -0.0421 | -0.0805 |
| wide86 | -0.0307 | +0.0113 | -0.0287 | -0.0003 | -0.0513 | -0.0405 |
| fast86 | -0.0428 | +0.0105 | -0.0409 | -0.0338 | -0.0499 | -0.0448 |
| archive88 | -0.1128 | +0.0160 | -0.1109 | -0.0536 | -0.1339 | -0.1511 |
| dense88 | -0.1333 | +0.0182 | -0.1313 | -0.0464 | -0.1621 | -0.1914 |
| slow88 | -0.1651 | +0.0173 | -0.1632 | -0.0668 | -0.2067 | -0.2218 |
| skip88 | -0.1076 | +0.0136 | -0.1056 | -0.0662 | -0.0809 | -0.1757 |
| multi89 | -0.0793 | +0.0185 | -0.0773 | -0.0453 | -0.0319 | -0.1606 |
| fast89 | -0.0523 | +0.0124 | -0.0503 | -0.0249 | -0.0176 | -0.1144 |
| slow89 | -0.0507 | +0.0109 | -0.0487 | -0.0535 | -0.0167 | -0.0818 |
| long89 | -0.0918 | +0.0197 | -0.0899 | -0.0804 | -0.0653 | -0.1297 |
| dynamic90 | -0.0078 | +0.0143 | -0.0059 | -0.0095 | +0.0259 | -0.0399 |
| fresh90 | -0.0358 | +0.0095 | -0.0339 | -0.0290 | -0.0261 | -0.0524 |
| stable90 | -0.0068 | +0.0107 | -0.0049 | +0.0123 | -0.0246 | -0.0082 |
| decay90 | +0.0156 | +0.0104 | +0.0175 | -0.0108 | +0.0169 | +0.0406 |
| ratio91 | -0.0139 | +0.0107 | -0.0119 | +0.0104 | -0.0303 | -0.0216 |
| flex91 | -0.0089 | +0.0109 | -0.0070 | +0.0045 | +0.0116 | -0.0429 |
| link91 | -0.0302 | +0.0098 | -0.0283 | -0.0114 | -0.0264 | -0.0529 |
| counter91 | -0.0304 | +0.0133 | -0.0285 | +0.0125 | -0.0487 | -0.0552 |

## Independent default-time comparison

On the 25 shh cases, v90 scored −0.026 per 25 (SE 0.142) relative to the two original v38 runs. The original controls differed by about 0.208. All 100 runs scored valid routes. See bin/holdout90/scores.csv. Since the calibrated gain did not hold up, v90 remains experimental. No official submission or browser test of a new version was made during this round. The best candidate did not reach the +0.300 calibrated threshold. The restoration file versions/compact/v38_original_final.cpp is byte-for-byte original v38 followed by a blank line and an identifying comment. The original file has not changed.
