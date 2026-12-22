# v36c test release

Use [the compact submission](../../../versions/compact/v36c.cpp) for the judge. The [readable source](../../sources/solver_v45.cpp) exceeds the size limit. The compact file is frozen as blue2 in [the release record](../../experiments/v36/v36c.lock.json). The proposed first compiler is GNU G++23, since it gave the higher of both v36 and v36b scores. Those earlier observations do not establish that either compiler will win here.

The [launch copy](../../experiments/v36/release/v36c.cpp) is 64,447 bytes with 86 line breaks, or 64,533 bytes with CRLF. Its SHA-256 is `d817b6ac9791157587898d8854534887ab9be4682b179af8777f0ac8825cd565`.

When the two compiler reports arrived the working file contained one additional space after the type alias at byte offset 316. It uses 64,534 bytes with CRLF. Its SHA-256 is `125c23d081c25962506ca9bd7424baf5bdaa197d158dbb167218662234becd3d`. [The identity check](../../experiments/v36/identity36c.py) verifies the exact one-byte edit. The user reports do not include a submitted hash. Both files are preserved.

## What changed

The builder starts from the hash-checked v27b. This version collects up to 3,840 orders from one search. Each cut stores sets of already scheduled jobs. A dynamic program explores the ways to get from one such set to a set larger by exactly one job and keeps track of the last job, allowing new combinations. Four indexes omit one group of jobs each. For any single added job, one of these indexes must agree on both sets. Full signatures check each proposed transition. Final output is checked for actual precedence, windows, budget and objective improvement. Full-signature hash collisions are possible. Each resulting complete permutation is checked again before use.

The main search tracks new connections among the ones changing every 16,384 proposals. When novelty falls below 7% of the smoothed denominator after 18% of the walk, it enables deeper repair. Otherwise depth is available by 49%. The temperature controller also uses distance moved per changed link. These decisions use the current input and current order alone. The larger history and earlier transition are the two intended structural changes from v36. The contact-list changes associated with the v36b regression are absent.

## Evidence available when the user requested the file

The readable source SHA-256 matches the actual development build of blue2 in onset01. That trial had two fresh 25-case panels using the previous modeled distribution with the new clock simulation. All 50 results for this solver were valid. The intervals resample the 25 profile groups.

| Control | Mean paired points per 25 | 95% profile interval | Wins / losses / ties | Positive panels |
|---|---:|---:|---:|---:|
| v27b | +1.0041 | +0.6422 to +1.4312 | 34 / 4 / 12 | 2 of 2 |
| v36 | +0.1917 | −0.0171 to +0.4167 | 20 / 14 / 16 | 1 of 2 |
| v36b | +0.0706 | −0.1435 to +0.2660 | 20 / 14 / 16 | 2 of 2 |

These are development estimates, with selection among multiple alternatives and some changes in machine speed. Removing the last five inputs reduced the estimate over v27b to +0.851. Against v27b the full comparison gained +0.6622 on quality and +0.3646 on risk, losing 0.0227 on token cost. The small difference from v36 needs more data. The [study notes](../../experiments/v36/onset.md) describe the comparison and measurement caveats.

The actual v27b score was 911.7276417861. An improvement of 2.2723582139 is required to reach 914 on the same cases. A synthetic score cannot establish the official result. The user makes all submissions.

## Compact release validation

The optimized local C++20 and C++23 builds and the readable source produced identical output bytes on 120 small inputs. All 360 outputs matched the exact optimum computed across 4,582,246 topologically and positionally feasible permutations. On randomized data the internal audit also checked 175 history optimizations, 252 small beams and 7,915 repairs. Both public examples passed in the Linux x86-64 GCC 13.2 C++20 and GCC 14.2 C++23 builds. The portable builds emulate the Windows process timer. The actual Codeforces machine remains unobserved.

A separate native execution of the default release on shh_03_N497 used 4.67 s of wall time, 38,731,776 bytes maximum resident memory and was scored valid. See [the full measurement](../../experiments/v36/peak_v36c.log) and [build log](../../experiments/v36/release36c.log).

All rows below compare matched inputs. The first number is the score earned by this build. The intervals resample profile groups and do not include error in the generator, differences between processors, or the search over candidates. The older shh panel is a repeated benchmark. It ran with unmodified release clocks and defaults. Other panels are generated and timed in the simulator. Totals from different case sets have different difficulty.

| Set | Cases | Per 25 | Control | Difference | 95% interval | W/L/T | Quality | Token | Risk | Failed candidate / control |
|---|---:|---:|---|---:|---:|---:|---:|---:|---:|---:|
| shh | 25 | 913.5618 | v27b | +0.8161 | +0.4417 to +1.2495 | 18/1/6 | +0.0466 | +0.3125 | +0.4570 | 0 / 0 |
| shh | 25 | 913.5618 | v36 | +55.9300 | +0.2045 to +166.8692 | 14/5/6 | -1.1129 | +1.1385 | +0.4931 | 0 / 1 |
| shh | 25 | 913.5618 | v36b | +0.0640 | -0.1372 to +0.2671 | 10/8/7 | +0.6012 | -0.2568 | -0.2804 | 0 / 0 |
| shh | 25 | 913.5618 | v20 | +57.2320 | +1.1947 to +168.2965 | 20/0/5 | +1.4724 | -0.8394 | +1.1879 | 0 / 1 |
| core01 | 100 | 907.6792 | v27b | +0.7377 | +0.4280 to +1.0704 | 69/15/16 | +0.6778 | -0.4129 | +0.4728 | 0 / 0 |
| core01 | 100 | 907.6792 | v36 | +0.2007 | +0.0326 to +0.4055 | 46/33/21 | +0.0651 | -0.1745 | +0.3100 | 0 / 0 |
| core01 | 100 | 907.6792 | v36b | +0.0700 | -0.0445 to +0.1863 | 42/37/21 | +0.3735 | -0.2280 | -0.0755 | 0 / 0 |
| core01 | 100 | 907.6792 | v20 | +2.5995 | +1.8638 to +3.3703 | 85/1/14 | +2.3313 | -1.5626 | +1.8308 | 0 / 0 |

A time limit loss makes the raw score difference much larger than a normal routing improvement. The following sensitivity analysis includes only cases where both builds returned on time. The values are sums across the remaining cases, with no rescaling.

- shh against v36 gained +0.5188 over 24 of 25 valid pairs.
- shh against v20 gained +1.8209 over 24 of 25 valid pairs.

### How much did the baseline move?

Eight default-time v27b runs on the same shh cases averaged 912.7610. Their standard deviation was 0.1657, with totals from 912.4098 to 912.9492. The single v36c total was +0.8008 against this mean and +0.6126 against the highest of the eight. The simultaneous control remains the main comparison. These historical runs share all inputs, so they do not provide eight independent tests of generalization. The [raw timing comparison](../../experiments/v36/cfstat/repeat_shh.csv) also shows where the output changed most.

[Panel summary](../v36c/summary.csv) and [input-level effects](../v36c/comparisons.csv). Failure rows, if any, stay at zero. The contribution from a failure is recorded separately.

## Official results for v36c

All 25 cases passed in each recorded run. The comparisons use the 25 matched case IDs. The standard error measures sensitivity to variation across cases. It cannot measure run-to-run timing noise on these fixed inputs.

| Compiler | Score | Reference | Change | Paired SE | W / L / T | Cases 4, 10, 23 | Other 22 |
|---|---:|---|---:|---:|---:|---:|---:|
| G++20 | 912.3249723912 | v27b | +0.59733 | 0.3726 | 19 / 6 / 0 | -0.24742 | +0.84475 |
| G++20 | 912.3249723912 | v36 G++20 | +0.49056 | 0.4284 | 13 / 10 / 2 | +0.31766 | +0.17289 |
| G++20 | 912.3249723912 | v36b G++20 | +0.64771 | 0.3744 | 15 / 7 / 3 | +0.25749 | +0.39022 |
| G++23 | 912.5341691074 | v27b | +0.80653 | 0.2497 | 20 / 5 / 0 | -0.20663 | +1.01316 |
| G++23 | 912.5341691074 | v36 G++23 | +0.51284 | 0.1919 | 17 / 6 / 2 | +0.26291 | +0.24993 |
| G++23 | 912.5341691074 | v36b G++23 | +0.60317 | 0.3747 | 13 / 10 / 2 | +0.30899 | +0.29419 |
| G++23 | 912.5341691074 | v36c G++20 | +0.20920 | 0.2361 | 15 / 7 / 3 | +0.04079 | +0.16841 |

Cases 4, 10 and 23 were selected from the previous v36b comparison before this release.

[Per-case totals and differences](../v36c/judge_by_case.csv) and [full comparisons](../v36c/judge_summary.csv).

v36c G++20 peaked at 4703 ms and 44 MB. The three smallest changes from v27b were #23 (-0.14843), #3 (-0.06611), #4 (-0.05837).

v36c G++23 peaked at 4718 ms and 44 MB. The three smallest changes from v27b were #4 (-0.09544), #10 (-0.05825), #23 (-0.05295).

### Agreement between compiler runs

The two scores averaged 912.4295707493. Every difference below averages the two compiler results on each test before calculating variation across the 25 tests. The v36 and v36b builds are matched by compiler. Only one reported v27b control exists. Its noise is shared between both comparisons.

| Reference | Mean change | Profile interval, 95% | Improved twice | Lost twice | Case 10 | Other 24 |
|---|---:|---:|---:|---:|---:|---:|
| v27b | +0.70193 | +0.14167 to +1.25809 | 18 | 4 | -0.04943 | +0.75136 |
| v36 | +0.50170 | +0.06317 to +1.13060 | 10 | 2 | +0.26104 | +0.24066 |
| v36b | +0.62544 | +0.03279 to +1.38387 | 12 | 6 | +0.29101 | +0.33443 |

Case 10 contributed 52.0% of the observed improvement over v36. The recurring losses relative to v27b were on 3, 4, 10 and 23. Even perfect selection between v27b and v36c G++23 on every case could add only 0.23816 points, for 912.77232. At least 1.22768 would still have to come from better routes.

The +0.20920 difference in favor of G++23 is smaller than its paired standard error of 0.2361. The strongest single compiler result and a repeatable compiler advantage are different questions. The [average effects](../v36c/judge_averages.csv) include paired sign changes, a common sign-flip analysis and sensitivity to omitting each case. Intervals are descriptive for this fixed set and omit the effect of selection across many versions.
