# v23 default-time verification

**All 25 local v23 orders were valid and finished under 5 seconds.** The largest elapsed time was 4.878118 s, leaving 121.882 ms on this machine. Peak resident memory across the 25 runs was 26.7344 MiB. A separate 500-agent test used 27.891 MiB. The 256 MiB memory limit had ample margin.

| Build | Valid within 5 s | Mean wall (s) | Max wall (s) | Max CPU (s) | Peak MiB | Local total |
|---|---:|---:|---:|---:|---:|---:|
| v20 | 25/25 | 4.8264 | 4.9171 | 4.7454 | 15.53 | 911.3327462578 |
| v22 | 25/25 | 4.8262 | 4.9179 | 4.7447 | 24.61 | 912.0229539450 |
| v23 | 25/25 | 4.7797 | 4.8781 | 4.7035 | 26.73 | 911.9063777762 |

v23 gained 0.5736315184 over v20 with 13 wins, 6 losses and 6 ties. It trailed v22 by 0.1165761688 with 9 wins, 9 losses and 7 ties. Neither difference establishes a reliable score advantage. These are local results on a previously used synthetic holdout. No submission was made. The best official run recorded in this project remains v20 at 909.6489713626. The latest recorded v22 total is 909.3234615371.

## Procedure

The interrupted benchmark had finished only eight complete cases before an 18-second harness timeout was reported for a v23 process. The workspace also disconnected. The cause could not be determined from the surviving log. The entire test was repeated from scratch. The earlier partial data are retained as `standard_interrupted.csv` and excluded from the totals.

All three C++20 builds were recompiled using Apple Clang 21 with `-O3 -march=native -Wall`. Each ran the sample once before timing. Six workers ran separate single-threaded processes, shuffling build order within each instance. No solver timer or random seed override was set. v23 targets 4.75 s of process time with an elapsed-time guard near 4.92 s. Timings include process launch and exit, excluding the external scorer. A per-process `wait4` call measured CPU time and peak resident memory. The first previously incomplete input, `shh_09_N387.in`, completed in 4.815571 s for v23. Its slowest input was `shh_23_N497.in`.

All 75 order hashes and all 75 sets of scores, gains, risks, costs and budgets were checked again against the supplied scorer. Each exit status was zero and each solver's standard error was empty. On `cost_500.in`, the separate v23 measurement took 4.822 s wall and 4.707 s CPU. Its cost was 1,279,658,679,424 against a budget of 1,297,106,054,108. The independent `/usr/bin/time -l` run reported 4.73 s and a valid order. macOS blocked its kernel clock-rate query, so the standalone memory measurement came from the child resource report. No Windows judge timing is inferred.

The submission has 64,820 bytes and 171 line feeds, or 64,991 bytes after CRLF conversion. The source was unchanged during verification. SHA-256 is `359df8d0322ad47253b3bf23ccde1c5d8726984462fc1d0618478fae7b6a0d4a`.

## Earlier two-second comparisons

| Fresh inputs | Count | Change vs v20 per 25 | Change vs v22 per 25 |
|---|---:|---:|---:|
| Four seeds per modeled scenario | 100 | +1.680 | +0.953 |
| No planted links | 40 | +1.020 | +0.427 |
| Controlled score components | 30 | +1.200 | +0.962 |
| Combined | 170 | +1.440 | +0.831 |

All 680 outputs across four builds passed. The combination of higher collaboration and lower risk outweighed an increased token penalty versus v20. Comparisons at the default timer and two seconds use different inputs, so their differences cannot be attributed to runtime alone.

The supplied scorer matched the independent small-case formula. The synthetic generator remains an unreliable predictor of judge changes. It predicted +0.960 for v22 relative to v20, whereas the official difference was −0.326. Across 150 historical per-case changes the raw model's mean absolute error was 0.08380. The wider generator gave 0.09538 and always predicting zero change gave 0.07780. Rolling component regressions returned 0.07793 and 0.07784. None justified a projection to 915. The archive contains the component analysis and the paired diagnostics.

