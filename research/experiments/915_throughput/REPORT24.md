# GCC tests of weak-edge targeting and adaptive repair depth

Control is the readable hyb3b2 source hyb3b.cpp previously verified in [REPORT23](REPORT23.md). All builds use Homebrew GCC 16.2, -O2 -std=c++23 on Mac. The same clock22.py adapter uses process CPU time starting before input, including all setup. No time is credited back. Local two-second budgets approximate judge throughput and do not reproduce Windows timing. The reported end time is sampled before the final output write. A valid output can exceed the benchmark budget.

A single test executable switches changes by bit mask. Bit 1 weights starting edges using the guide's estimated connection probabilities. Its full version uses six guide updates with up to twelve optimization steps and accumulates probabilities at every position. Bit 2 starts at depth 7, grows to 12 after 3.5% of the annealing schedule without a new feasible best, then 16 after 9%. Bit 4 uses the existing assignment prices minus installed edge value as the weakness estimate. Both targeting methods refresh every 2,048 iterations. When both are enabled they average the two clipped weights. Existing active and bad-edge overrides remain. These are new implementations, not exact reconstructions of the old f16s settings.

## Screen

The 28 inputs are four each from p02, p04, p06, p08, p10, p17 and p23 in newsearch23. Jobs were shuffled within inputs, with five workers. Each screen uses seed 12345 and two timed control runs per input. Deltas are the sum of seven family means against the average of the two matched controls. They are not extrapolated to 25 tests. SE combines within-family sampling errors in quadrature.

| Mask | Search change | Delta | SE | Wins / 28 | Zero search iterations |
|---|---|---:|---:|---:|---:|
| 1 | Full guide | −50.4116 | 7.4381 | 5 | 9 |
| 2 | Adaptive depth | +0.0045 | 0.0669 | 13 | 0 |
| 3 | Full guide and depth | −49.1713 | 8.0886 | 6 | 8 |
| 4 | Assignment prices | −0.0057 | 0.0815 | 13 | 0 |
| 5 | Both targeting methods | −49.0731 | 8.1193 | 5 | 8 |
| 6 | Assignment prices and depth | +0.0668 | 0.0863 | 14 | 0 |
| 7 | All three | −49.3464 | 7.9967 | 3 | 8 |

Every full guide arm exceeded 2.001 seconds on 8 inputs. Treat these as failed timing tests. The full guide is disqualified. Its apparent losses measure a lack of search time. Mask 6 derived 0.05738 of its 0.0668 from a single p23 input.

## Reduced guide

The second screen on the same inputs replaced the guide's iterative optimization with one forward/backward evaluation and accumulated edge probabilities at every fourth position. It used fresh timed controls and retained all preprocessing costs.

| Mask | Search change | Delta | SE | Wins / 28 |
|---|---|---:|---:|---:|
| 1 | Reduced guide | −0.0093 | 0.1169 | 17 |
| 3 | Reduced guide and depth | +0.1068 | 0.0856 | 18 |
| 5 | Both targeting methods | −0.0074 | 0.0625 | 12 |
| 7 | All three | +0.0322 | 0.0750 | 13 |

All four arms averaged 0.056 seconds from launch of the process CPU timer to annealing, compared with 0.028 for controls. No arm lost its entire walk. The strongest screening result was mask 3. Selection among seven masks favors lucky outcomes.

## Prespecified confirmation

Use the winning binary unchanged on 35 fresh generated inputs (master seed 2489317, five per family). Pair each candidate with hyb3b2 using both seed 12345 and seed 13256. Average the two differences within each input and bootstrap inputs separately within each family for 20,000 resamples. Require positive deltas on both seeds and a positive 95% lower endpoint before testing a packed candidate on a broader panel.

Recompute from this directory with the following commands.

```sh
python3 stats24.py screen24
python3 stats24.py light24
python3 choose24.py
python3 gate24.py check24 3
```

The generators are target24.py and lean24.py, followed by clock22.py on hyb3b, target24 and lean24. The corresponding executables are base24, test24 and fast24. run24.py takes the output stem, panel name, comma-separated family numbers, budget, arm list and seed count. The first screen used `screen24 newsearch23 02,04,06,08,10,17,23 2 base,rep,1,2,3,4,5,6,7 1`. follow24.sh and confirm24.sh record the subsequent commands. Use unused output stems for reruns.

### Confirmation result

Mask 3 failed on both seeds, −0.06498 and −0.16531. The mean was −0.11514 with paired 95% bootstrap interval [−0.20968, −0.01999]. It won 12 inputs, lost 22 and tied one. The p06, p10 and p23 deltas were −0.02813, −0.04073 and −0.03941 respectively. The maximum logged end time was 2.000 seconds. The holdout manifest had 35 distinct input hashes and shared none with the development panel.

### Secondary check

The original full-guide screen winner, mask 6, uses only the existing assignment prices and adaptive depth. It ran separately against newly timed controls on the same 35 holdout inputs, with identical budgets and seeds. This is a follow-up chosen after observing the mask 3 result. A positive result here would require a separate new confirmation.

```sh
python3 run24.py check6_24 target24hold 02,04,06,08,10,17,23 2 base,6 2
python3 gate24.py check6_24 6
```

Mask 6 scored −0.05978 and +0.14738 on the two seeds. Mean +0.04380 with 95% interval [−0.02914, +0.11532], 17 wins and 18 losses. The p23 contribution was +0.04995, leaving −0.00615 across the other six families. Maximum logged end time was 2.000 seconds. This fails both the repeat and interval criteria.

**Decision** — Keep hyb3b2. All 700 outputs passed the scorer, including the over-budget full guide runs. No candidate passed the improvement criteria. No new submission file was released.
