# Conditional targeting and new search strategies

The reference is the verified readable hyb3b2 source (hyb3b.cpp). The control is base24, built with g++-16 -O2 -std=c++23. All builds use Homebrew GCC 16.2 with clock22.py measuring process CPU time starting before reading input. The budget is two seconds per solve including preprocessing. Local results on generated profiles are not judge predictions. The scorer checks every output. See [REPORT24](REPORT24.md) for the prior tests.

## Wide windows with precedence constraints

The rule selects N ≥ 50, 0 < M < 2N precedence arcs, and sum of original window widths (hi minus lo) greater than 0.68 N². The original widths matter. When I tried the same threshold after propagation, it failed to activate on any p23 case. I excluded that diagnostic run (wide25r.csv) and used raw25r.csv. The revised rule selected only p23 on both multi-family panels holdout2212 and newsearch23. The rule does not inspect case IDs.

The test in raw25.cpp applies assignment-price targeting and adaptive depth together. All 48 candidate logs confirm activation on the 24 new wide25fresh inputs from master seed 882451. Two matched seeds, 12345 and 13256, gave +0.005161 and −0.004494. Average +0.000333, 11 wins and 13 losses, paired bootstrap 95% interval [−0.02692, +0.02782]. The earlier +0.04995 on five inputs did not replicate. Drop this combination.

## Other families

The paths25.cpp experiments target non-warm starts. The initial screen uses four instances each of p02, p04, p06, p08, p10, p11 and p17 from newsearch23. On each input the reference is the average of two hyb3b2 runs with the same seed. The total is the sum of family means.

- 1 chooses between two block lengths on each side of an arch move using the value of the edge that fills the vacated gap.
- 2 tries an extra cut from an archived successor if the regular fan proposals do not pass their first filter.
- 4 tries the opposite side of a rotation if the chosen side would violate a window by more than eight positions.
- 8 temporarily widens candidate lists when fewer than N/50 installed links are new to the recorded route history.
- 3 combines 1 and 2. 12 combines 4 and 8.

The highest screen total determines the sole candidate for confirmation on 42 new inputs (six per family, master seed 948712). The acceptance rule requires both seed totals positive and a positive lower bound on the paired 95% interval. paired25.py averages seeds within each input then resamples inputs within each family 10,000 times.

| Search mask | Screen delta | SE | Wins / 28 |
|---|---:|---:|---:|
| 1 | −0.0518 | 0.0503 | 13 |
| 2 | −0.0431 | 0.0484 | 10 |
| 3 | +0.0205 | 0.0453 | 16 |
| 4 | −0.0410 | 0.0452 | 11 |
| 8 | −0.0540 | 0.0438 | 11 |
| 12 | −0.0317 | 0.0521 | 11 |

Mask 3 lost −0.0285 and −0.0177 on the two seeds when summed over families. The paired mean was −0.02313 [−0.09448, +0.04414], 22 wins, 19 losses and one tie. On p06 and p10 the changes were −0.01243 and −0.01881. Do not promote it. The new panels had no input hash matches with each other or with newsearch23 and target24hold.

## Reconnecting two weak transitions

The joint25.cpp screen reuses the 24 wide25fresh inputs as development data. It records the second-weakest distinct unresolved connection and tests rotations cutting both weak links, with a third cut sourced from the top three incoming and outgoing alternatives. The same score, precedence and feasibility checks remain. Mask 1 tests at every depth, mask 2 only below the first level, mask 3 additionally requires that the second weak connection lose more than 0.25 times the edge scale against assignment prices.

| Search mask | Screen delta | SE | Wins / 24 |
|---|---:|---:|---:|
| 1 | +0.0095 | 0.0233 | 14 |
| 2 | −0.0195 | 0.0210 | 8 |
| 3 | −0.0044 | 0.0181 | 11 |

Mask 1 was frozen for confirmation on joint25fresh (24 inputs, seed 882467).

## Reproduction

From research/experiments/915_throughput, the following commands summarize the stored results. For multiple families the first two lines from paired25.py give per-input seed means, so multiply by the number of equally represented families to get the sum. The final line already reports the sum of family means.

```sh
python3 paired25.py raw25r 6
python3 stats24.py paths25r
python3 paired25.py paths25check 3
python3 stats24.py joint25r
python3 paired25.py joint25check 1
```

Use gen25.py TAG SEED COUNT FAMILIES to recreate a panel, with a comma-separated list of two-digit family numbers. The source generators are wide25.py (raw25.cpp), paths25.py and joint25.py. The shell scripts raw25.sh, paths25.sh, confirm25.sh and joint25.sh document compilation and timing. They wait on preceding CSV files. Use unused output stems for repeat runs. The last confirmation command was `python3 runjoint25.py joint25check joint25fresh 23 2 base,1 2`.

## Decision

Joint repair won 15 and lost 9 on fresh inputs. Seed means were +0.011887 and −0.006420. The average was +0.002734 [−0.03396, +0.03686]. The second seed was negative and the interval includes zero. None of the three confirmation tests supports replacing hyb3b2. All 704 scored outputs across the five reported panels passed validation. This excludes 96 diagnostic outputs before the window gate correction. No new submission file was released.
