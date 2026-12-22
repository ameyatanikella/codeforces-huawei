# v36b release notes

The latest G++20 and G++23 runs reported immediately after the [v36b release](../../../versions/compact/v36b.cpp) are attributed to v36b. [Readable C++](../../sources/solver_v44.cpp) and [individual results](../scorecards/v36b_official.csv) are preserved. The strongest official score is still **912.0213316607** for v36 G++23, 1.9786683393 short of 914. Only the user submits.

| Run | Official score | Change vs v27b | Change vs v36 on same compiler | W/L/T vs v36 | Max ms | Max MB |
|---|---:|---:|---:|---:|---:|---:|
| v36b G++20 | 911.6772644467 | −.0503773394 | −.1571524146 | 12/12/1 | 4,671 | 33 |
| v36b G++23 | 911.9309944724 | +.2033526863 | −.0903371883 | 11/12/2 | 4,640 | 33 |

V36b averaged 911.80412945955 vs 911.92787426100 for v36. The average change was −.12374480145 (paired SE .15367 across the 25 cases, averaging both compilers within a case). Both runs lost on 2, 8, 15, 17 and 21 against the corresponding v36. These five changes totaled −.20851 on average. Both runs gained on 4, 6, 7, 13 and 19, for +.14632. The remaining observations had mixed signs or ties. Against v27b, cases 4, 10 and 23 still lost .51026 combined while all other cases gained .58675. The G++23 vs G++20 difference of +.25373 has a paired SE of .23138. All 50 tests were OK.

Picking the best known version separately for every case in hindsight gives 913.1248327084. Even this selection falls short of the target. The local 200-case average predicted +.18633 over v36, while the 25-case full comparison predicted +.43430. Both changes had the wrong sign in the aggregate on Codeforces. Their profile-level correlations with the official change were +.306 and −.038. See [the calculation](../../experiments/v36/post36b.log), [v36 official comparison](../scorecards/v36_official.csv) and [the benchmark redesign](../../experiments/cf_local/protocol.md).

## Change to the search

In v35b, 17 of the 25 cases lost to v27b. The total fell by 0.5506. The submitted v36 recovered 20 of 25 wins over v27b under G++23 but a few losses absorbed much of their value. Tests 4, 10 and 23 together lost .5173 vs v27b when averaged across the two v36 compiler runs. The identity of the weakest synthetic profiles had little predictive power for those official changes. Do not condition future search on any test number.

The build starts from the hash-checked readable v27b. It retains v36's dynamic program over witnessed prefix sets and its beam over movable pieces. Both score the complete order with the original objective before accepting it. The added mechanism changes which links the primary search can actually request.

1. Every 8,192 steps, count how often each directed pair appears together and how many separate visits produce those observations. The entire inference uses one search on the current input. The graph requires only the original input and observations from this trajectory.
2. Beginning at 16% of the trajectory, rebuild the outgoing and incoming graph at intervals of 13.5% of the search. Consider the original candidates in either direction and observed links. For n samples, d observations of a link and a separate count a of distinct arrivals, the score is `0.68 log(1+200d/n) + 0.32 log(1+260a/n)`. Mix 43% of this quantity with the priced priority, with a deduction for an already-present join. Keep up to 24 successors and 12 predecessors. A separate contribution to local reranking gives proven alternatives a chance to be requested in another context.
3. Keep the original count of attempts in the repair kernel. Fuse permutation, prefix bill, position and window updates. Reuse arithmetic common to the two rotations checked for a pair of cuts. This avoids the throughput loss seen in earlier experiments that expanded repair. No temporary window violation is allowed in the output.

Across 144 older trajectories, the first half had already touched 99.1% of the other seed's eventual links. That observation led to testing a predictive model and a much simpler alternative based on residence and arrivals. The detailed model won the first development screen but lost .061 to v36 on a 200-case repeat. The counts approach gained .111 over v36 there and .185 in a second 200-case test. Across the 16 panels combined it gained .971 per 25 over v27b, with contributions of +.267 quality, +.282 token cost and +.423 risk. All 16 panel means were positive against v27b. It improved on v36 in 13 of the 16. The first set informed selection. The validation below uses the frozen compact file separately.

## Validation

All scores are local. The generated input sets have different difficulty. Read changes against the matched controls on the same instances. Each comparison runs the same cases with launches randomized within instance. Every program uses the same clock allowance and seed in reduced-time comparisons. The standard default panel uses neither override.

| Suite | N | v36b | v27b | v36 | Change vs v27b and 95% interval | Wins / losses / ties vs v27b | Change vs v36 | Max seconds | Peak MiB |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Default panel | 25 | 913.536 | 912.816 | 913.102 | +0.720 [+0.355, +1.128] | 17/2/6 | +0.434 | 4.922 | 34.53 |
| Fresh modeled | 200 | 907.043 | 906.259 | 906.857 | +0.784 [+0.567, +1.006] | 127/26/47 | +0.186 | 1.957 | 35.88 |
| Altered families | 70 | 956.262 | 955.506 | 956.464 | +0.756 [+0.400, +1.131] | 46/22/2 | -0.202 | 1.952 | 35.00 |

In the fresh modeled test, v36b beat v27b on all eight 25-case panels by .414 to 1.103 points. It beat v36 on seven of eight. The gain over v36 was .186 [95% interval .044, .347]. By profile, 21 mean differences were positive and four tied against v27b. The matched improvements are repeatable locally, but 914 has not been established.

| Contributions vs v27b | Quality | Token cost | Risk | Total |
|---|---:|---:|---:|---:|
| Default panel | -0.4163 | +1.0182 | +0.1180 | +0.7199 |
| Fresh modeled | -0.0571 | +0.1907 | +0.6508 | +0.7844 |
| Altered families | -0.4067 | +0.3578 | +0.8048 | +0.7560 |

For positive scores the quality, token and risk contributions are exact additive differences in points, with the log changes weighted by the logarithmic mean of the two scores. Timed-out runs count zero and have no such decomposition. Paired intervals use 20,000 resamples of the 25 profile means, treating generated siblings as a single cluster. The 70 altered cases are resampled individually and reported separately. The interval quantifies variation across the local suite only. Official transfer is uncertain.

The first default screen had one first-use wall miss each for the frequency policy and one of its alternatives, both with successful scorer outcomes. The original frequency policy scored 868.1607 with that zero included. In the separate launch experiment, v20, v27b, v36 and countgraph all missed five seconds on first use, despite spending 4.59–4.76 seconds inside main. The extra time outside main was .305–1.011 seconds on first use and .0035–.0051 thereafter. The exact OS cause is unknown. For v36b the normal CPU target is 4.69 s with a 4.77 s wall guard. These internal clocks cannot prevent an external launch stall. The repeat used three workers. Its 125 comparisons all completed within five seconds. Full records appear in [the timing study](../../experiments/v36/clockqa.md), including failed runs, and [the default table](../scorecards/v36b_default_time.csv).

## Build and verification

The archived build is 64,785 bytes with 72 line feeds, or 64,857 bytes after CRLF conversion. The working copy now has one additional space after the namespace directive, for 64,858 bytes with CRLF. The original archive is preserved. Local builds used Apple Clang through the g++ driver at `-O3 -march=native -std=c++20 -Wall`. The compact file also passed Clang C++17 and C++23 syntax checks and the simulated Windows timer compilation. Actual judge GNU builds have not been run for this version. The readable and compact builds produced identical normalized assembly for both tested timer configurations.

The operator audit compared 175 prefix graphs and 252 beam cases to exact enumeration and checked 80,169 move deltas plus 7,915 repair chains. Both optimized and sanitizer builds passed. All 720 small end-to-end runs on 120 instances matched independent enumeration over 4,582,246 legal permutations. All eight malformed or infeasible controls were rejected. Seventy end-to-end sanitizer runs passed on the two clock branches. The compact graph matched all 19,549,764 checked request, ranking and sampling values across 528 updates on 88 histories.

A separate default-time run of the exact compact binary on the 497-agent third standard case used 35,602,432 bytes peak RSS in 4.64 seconds by `/usr/bin/time -l`. Its output passed the scorer. The SHA-256 of the frozen build is `b51aa052dd080419786df999c4dad194f2b1a382abbf26d52cf29421ffe9b75a`.

The [evidence bundle](../../evidence/v36b_evidence.zip) includes build scripts, source diffs, score tables, original saved answers for key comparisons, generators, command logs and hashes. The [validation CSV](../scorecards/v36b_validation.csv) calls the exact guardpacked executable v36b. In a clean extraction run the following in Bash.

```bash
shasum -a 256 -c SHA256SUMS > hashcheck.log
WORKERS=6 bash research/experiments/v36/replay36b.sh scores
```

The optional `time` mode additionally compiles the audits, runs the sanitizer and tiny checks and reruns the default-time comparison. Reconstructed inputs and saved orders should match their original hashes. A new time-driven search may produce different permutations.
