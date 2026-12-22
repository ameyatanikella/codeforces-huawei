# Routing experiments starting at Crowd

Crowd [403114843](https://codeforces.com/contest/2291/submission/403114843) scored 914.181. The goal is 914.977 on one submission. The target originally came from summing historical best scores for separate tests. Credits improved the record on test 11 and ArchFix raised the retrospective sum again to 914.9813. This sum is neither a single submission nor a performance bound.

The best of the 11 new runs was Halo at 914.081. Crowd remains ahead by 0.100. The most recent submission was ArchFix. Run checkbook.py to check the source hashes, readable counterparts and 275 protocol rows.

## Reproduction

Generate four siblings for each profile using research/tools/cf_local.py generate bin/cf_local/cases/riffle1915 --siblings 4 --seed 291457631 -j 2. The next five panels replace the leading 1 with 2, 3, 4, 5 and 6 respectively. Their seeds are 937131605, 221905879, 114159209, 77530339 and 527890105. See audit.csv for the individual inputs. Run all scripts from the repository root. Set D=research/experiments/915_riffle for these examples.

```sh
python3 $D/links.py junctions rethread remap gathered
PANEL=riffle2915 python3 $D/run.py replication 2.05 1 memo repeat junctions rethread remap gathered
python3 $D/analyze.py links recheck validation
python3 $D/summary.py links recheck validation
python3 $D/combined.py
```

The instrumented trials use 2.05 CPU seconds on the Mac with two differently seeded Crowd controls. The paired difference is the candidate score minus the mean control score. Average within profile, then sum over the 25 profiles. The reported standard error measures variation across profiles. The bootstrap in summary.py resamples profiles. Candidate selection and concurrent CPU load add uncertainty. The replay, beam and zip studies compare the last stage from the same annealed state. Their estimated incremental scores are in band and new. The nominal and longrun studies use the packed releases at their normal time limits and one Crowd control. Each generated output is checked with bin/scorer. Never infer an official result from a local improvement.

## Approaches

* Pocket takes pieces out of a contiguous stretch and reinserts them with subset dynamic programming. Match uses a simultaneous assignment of separated pieces.
* Rootmix keeps reference prefixes alive in a beam. Twinbeam and Duplexbeam match forward and reverse partial routes. Disregard the earlier Zipper and Seams results because reverse reconstruction was indexed incorrectly.
* Links grows connected cuts using outgoing and incoming proposals, stored links and short offsets. Each subset of fragments fixes the token count and next position. Keeping the last fragment identifies the incoming edge. Feasible transitions check predecessor masks and offset windows. The chosen route is rescored before acceptance. Junctions uses six fragments, Rethread eight, and Remap five across a wider span.
* Walk ranks successive cuts using the gain from displacing the installed edge. Cascade repeats a successful move in an overlapping region. Lift tests alternative fragment choices and soft windows.
* Ideals adds legal exchanges near the boundary of an archived prefix. Halo limits the number added per layer. Weave solves the interleaving of three or four ordered subsequences by tracking their consumed lengths and the last list used. Hinge considers alternative placements when ranking links.

## Official submissions

| Source in versions | Submission | Displayed points | Peak ms |
|---|---|---:|---:|
| memo915junctions.cpp | [403118726](https://codeforces.com/contest/2291/submission/403118726) | 914.021 | 4750 |
| memo915rethread.cpp | [403118906](https://codeforces.com/contest/2291/submission/403118906) | 913.935 | 4750 |
| memo915remap.cpp | [403119192](https://codeforces.com/contest/2291/submission/403119192) | 913.795 | 4718 |
| memo915bids.cpp | [403119562](https://codeforces.com/contest/2291/submission/403119562) | 913.945 | 4765 |
| memo915halo.cpp | [403119842](https://codeforces.com/contest/2291/submission/403119842) | 914.081 | 4734 |
| memo915sortedcost.cpp | [403120032](https://codeforces.com/contest/2291/submission/403120032) | 913.914 | 4734 |
| memo915ports.cpp | [403120324](https://codeforces.com/contest/2291/submission/403120324) | 914.003 | 4718 |
| memo915relight.cpp | [403120533](https://codeforces.com/contest/2291/submission/403120533) | 914.062 | 4734 |
| memo915credits.cpp | [403120811](https://codeforces.com/contest/2291/submission/403120811) | 914.018 | 4750 |
| memo915latearc.cpp | [403121175](https://codeforces.com/contest/2291/submission/403121175) | 913.988 | 4734 |
| memo915archfix.cpp | [403121280](https://codeforces.com/contest/2291/submission/403121280) | 913.884 | 4750 |

## Reproducibility and limitations

See [local.md](local.md) for the late variants, timing and diagnostic details, [audit.csv](audit.csv) for input hashes and seeds, and [sha256.txt](sha256.txt) for submitted source hashes. The 1,350 inputs across 15 panels are distinct and share no hashes with 1,775 earlier inputs. The audit checks 6,225 positive scored outputs, including diagnostic comparisons. Failed experiments are documented and should be excluded from any candidate selection. Each official entry has 25 rows in [the ledger](../../results/official_results.csv). The sum of high-precision scores in the protocol can differ from the displayed result by a few thousandths. Use the display values in the table above when comparing official results.
