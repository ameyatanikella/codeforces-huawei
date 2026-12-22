# v44b · Five-cut changes

[Compact solver](../../versions/v44b.cpp) · [Readable solver](../../sources/unreleased/solver_v44b.cpp) · [Changes from original v38](../../experiments/v44/v44b_relative_to_original.diff) · [Algorithm and other experiments](../../experiments/v44/next_methods.md)

v44b starts again from original v38. It occasionally selects five separate breaks and tries to reconnect the resulting blocks as a single path. It checks window and precedence constraints and calculates the token cost of all moved blocks together. It uses the same scoring and ordinary repair routine as original v38.

## Official result

[Submission 402616351](https://codeforces.com/contest/2291/submission/402616351) on GNU G++23 scored **912.158** on December 17. The 25 [individual results](../v44/v44b_g23.txt) sum to 912.1578637733 before rounding. All passed. Time averaged 4,171 ms with a peak of 4,703 ms. Peak memory was 44 MB. The submitted source matched the local file after trimming the trailing newline.

| Reference | Displayed | Difference | Wins / losses / ties |
|---|---:|---:|---:|
| Original v38 on G++23 | 912.874 | −0.716 | 6 / 16 / 3 |
| v36d on G++20 | 912.726 | −0.568 | 9 / 12 / 4 |
| v36d on G++23 | 912.070 | +0.088 | 12 / 10 / 3 |

The four largest raw losses against original v38 came on tests 14, 10, 3 and 15, totaling 0.5914. v44b finished 0.038 below v44 and 2.842 below 915. Keep original v38 as the development baseline. [Validated totals](../v44/judge_summary_b.log) · [Full ledger](../official_results.csv)

## Local comparison

In the raw data v44b is called `quint`. The original v38 column averages two runs. The v36d control uses the saved source compiled with the same local flags. Scores are normalized to 25 inputs. Using the same generator does not reproduce the hidden tests.

| Panel | Cases | Original v38 | v36d | v44b | Δ v38 and 95% interval | Δ v36d |
|---|---:|---:|---:|---:|---:|---:|
| [Fresh, 2 s each](../v44/fresh2study.csv) | 100 | 904.7722 | 904.7817 | 904.8635 | +0.0913 [−0.0659, +0.2782] | +0.0818 |
| [Archived, default budget](../v44/idle_second.csv) | 25 | 913.3495 | 913.5870 | 913.6677 | +0.3183 [+0.0622, +0.6557] | +0.0807 |

Against v38 on the 100 fresh cases, v44b won 45, lost 35 and tied 20. Its contributions were −0.281 from link quality, +0.021 from token cost and +0.351 from risk. On the 25 archived cases, it won 12, lost six and tied seven. The contributions changed to +0.589 from quality, −0.406 from cost and +0.135 from risk. The 95% intervals resample whole profiles and do not correct for selecting the strongest result among six candidates. The archived cases have been used repeatedly.

The [instrumented development screen](../v44/penta1.csv) was weaker at −0.1016 relative to v38. Its repair count was 95.6% of the matched instrumented control on the 44 larger cases. The [fixed-work experiment](../v44/pentaFixed.csv) changed the score by +0.2301. Neither establishes a gain. All 125 production outputs were valid.

## Reproduction and limits

Build with `python3 research/experiments/v44/produce.py quint`. The result in `bin/v44_study/quint.cpp` must match [the saved checksum](../v44/v44b.sha256). The source contains 64,807 bytes and 106 lines. CRLF would take 64,913 bytes.

* The [compact and readable versions](../v44/parity2.parity) produced identical route hashes and scores on 25 cases at fixed search budgets.
* All [240,000 move comparisons](../v44/penta.transitions) agreed with directly recomputed gain, risk and token cost. Each test also checked positions, precedence and window charges after accepted moves.
* The [full-budget memory check](../v44/quint.memory) took 4.67 seconds on the Mac and peaked at 40,697,856 bytes resident. The [six sanitizer runs](../v44/quint.sanitizer) returned valid routes.
* [GCC 14.2 on Linux x86-64](../v44/gnuQuint.log) passed both examples for v44b and both reference programs. Codeforces uses the MSYS2 build.
