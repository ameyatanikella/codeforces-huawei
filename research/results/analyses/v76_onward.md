# Follow-up to the 17 December judge runs

The following Codeforces sources matched local files after removing whitespace and ignoring the leading C++17 label. The displayed total can differ slightly from the sum of full-precision points. The full judge rows are in official_results.csv.

| Run | Compiler | Displayed | Difference from displayed original v38 best |
|---|---|---:|---:|
| [v54](https://codeforces.com/contest/2291/submission/402652379) | G++23 | 912.013 | −0.861 |
| [v54](https://codeforces.com/contest/2291/submission/402652532) | G++20 | 911.864 | −1.010 |
| [v65](https://codeforces.com/contest/2291/submission/402654982) | G++23 | 912.512 | −0.362 |
| [v65](https://codeforces.com/contest/2291/submission/402655645) | G++23 | 912.648 | −0.226 |
| [v65](https://codeforces.com/contest/2291/submission/402656401) | G++17 | 911.566 | −1.308 |
| [v72](https://codeforces.com/contest/2291/submission/402656996) | G++23 | 912.309 | −0.565 |

v72 lost 0.231 on test 10, 0.099 on 14 and 0.094 on 23 versus the three original v38 G++23 runs averaged per test. The two v65 G++23 scores averaged 912.580 displayed. G++17 was slower in both fixed-work probes. The best displayed score remains [original v38](https://codeforces.com/contest/2291/submission/402522968) at 912.874.

## Local screens

The family screen covers three seeds for each of 12 inputs on p03, p10 and p23 at 2.0 seconds. Deltas are **per case** relative to the guide's three baseline runs. These numbers do not estimate the entire 25-test score. Reproduce with bash research/experiments/vNN/run.sh and python3 research/experiments/v52/cmp.py. The paired comparison with the new controls follows below.
| Probe | Per case vs paired v38 | SE | p03 | p10 | p23 |
|---|---:|---:|---:|---:|---:|
| ctrl76 | -0.0107 | +0.0088 | -0.0167 | -0.0095 | -0.0060 |
| fork76 | -0.0052 | +0.0085 | +0.0013 | -0.0206 | +0.0037 |
| deep76 | -0.0194 | +0.0113 | -0.0187 | -0.0365 | -0.0029 |
| graph77 | -0.0150 | +0.0103 | +0.0043 | -0.0359 | -0.0133 |
| zone77 | +0.0101 | +0.0108 | +0.0265 | +0.0053 | -0.0016 |
| focus77 | -0.0159 | +0.0114 | -0.0010 | -0.0288 | -0.0178 |
| fee78 | -0.0632 | +0.0139 | -0.0655 | -0.0358 | -0.0883 |
| far78 | -0.0912 | +0.0120 | -0.0759 | -0.0866 | -0.1111 |
| near78 | -0.0082 | +0.0094 | -0.0111 | -0.0091 | -0.0045 |
| recent79 | +0.0133 | +0.0104 | +0.0112 | +0.0058 | +0.0228 |
| tabu79 | -0.0064 | +0.0122 | -0.0097 | -0.0129 | +0.0034 |
| short79 | -0.0065 | +0.0075 | +0.0048 | -0.0131 | -0.0111 |

- v76 tried a second repair branch after a failed continuation. Both depths lost points.
- v77 concentrated proposals around a weak link. Only a contiguous section with modest reheating showed a positive estimate.
- v78 charged a fixed fee plus distance per displaced agent. Wider temporary bounds were consistently worse. One direction of the fan proposal retained the original eight-slot filter. All acceptance and accounting paths used the new bounds.
- v79 remembered six endpoints from a failed first rotation and skipped a repeat when the next acceptance draw provided no more latitude. The default history was the only setting with a positive estimate on all three families. On one p10 example with a twofold comparison margin, the filter skipped 124,034 of 696,550 attempts. More aggressive suppression skipped 220,568 of 762,548 and lost points on the family screen.

## Broader comparison

Both positive estimates were below the initial +0.014 family threshold. As an exploratory check, the strongest settings ran across all profiles with two matched originals and v36d. This comparison uses native C++23 with a 2.0 second budget. The component columns split point differences by the logarithmic mean of paired scores. Positive cost and risk contributions indicate reductions.
| Method | Cases | Gain | Cost | Risk | Total per 25 | SE | Worst profile mean |
|---|---:|---:|---:|---:|---:|---:|---|
| recent | 100 | +0.0914 | +0.3724 | -0.1637 | +0.3001 | 0.1706 | p18 -0.0177 |
| zone | 100 | +0.0891 | +0.3033 | -0.1528 | +0.2396 | 0.1272 | p07 -0.0147 |
| ctrl | 100 | -0.3425 | +0.1277 | +0.2740 | +0.0591 | 0.1087 | p14 -0.0534 |

The recent arm is v79 with defaults. The zone arm is v77 with GRAPH=0 and AMP=0.25. The ctrl arm is v36d. On p15_s02_N493 alone v79 gained 0.5781, contributing 0.1445 per 25 to the total. Excluding all of p15 reduces the normalized gain to +0.1732. This is a sensitivity check. The full result above includes every case.

Reproduce from the project root with the compiled binaries.

```sh
python3 research/experiments/v56/panel.py checkWide79 '?' recent:v79 zone:v77,GRAPH=0,AMP=0.25
python3 research/experiments/v79/components.py checkWide79
bash research/experiments/v79/check.sh
python3 research/tools/cf_local.py run v38_original v36d research/experiments/v54/repeat38.cpp v79 --inputs bin/cf_local/cases/s1217a --std 23 --tag screen79 --baseline v38_original -j 9 --no-control
python3 research/experiments/v65/report.py screen79
```

The packed source is 65,113 bytes including CRLF. Seven fixed-clock Clang runs matched the readable file byte for byte. Codeforces Custom Invocation on GNU G++23 14.2 used 2,203 ms and 41,740 KB on p07_s00_N87. The returned order is in research/experiments/v79/browser.out. The local scorer confirmed 31.8086605407 points and a valid route, identical in score to the two v38 runs. This test did not affect the leaderboard.

## Calibrated 100-case result

v79 scored 900.29566 per 25 against 900.27729 and 900.29933 for original v38, and 900.27878 for v36d. The difference from the two-run mean was +0.0074 with SE 0.0822. Profile p06 was −0.0517. All 400 outputs were valid. The v79 peak was 42.33 MiB. A separate /usr/bin/time -l check on p10_s00_N497 recorded 42,090,496 bytes RSS. Both GCC 13.2 and 14.2 built the packed source in C++23 mode.

The numerical gain from the first screen did not reproduce under calibrated timing. Keep original v38 on G++23. The latest positive run observed in the browser was v72. Under the guide's last-positive rule, the user would need to submit original v38 again for it to be used in system testing.
