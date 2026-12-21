# v36b release notes

The [single-file submission](../../versions/v36b.cpp) and [readable C++](../sources/solver_v36b.cpp) preserve the v27b starting point and the exact user-tested v36 separately. The best official result reported so far is **912.0213316607** for v36 G++23. Its gap to 914 is 1.9786683393. The same source scored 911.8344168613 under G++20. The difference between compiler runs was smaller than the estimated paired standard error. See the [official comparison](v36_official.csv) and [v36 analysis](v36_analysis.md). There has been no official result for v36b. Only the user submits.

## Change to the search

In v35b, 17 of the 25 cases lost to v27b. The total fell by 0.5506. The submitted v36 recovered 20 of 25 wins over v27b under G++23 but a few losses absorbed much of their value. Tests 4, 10 and 23 together lost .5173 vs v27b when averaged across the two v36 compiler runs. The identity of the weakest synthetic profiles had little predictive power for those official changes. Do not condition future search on any test number.

The build starts from the hash-checked readable v27b. It retains v36's dynamic program over witnessed prefix sets and its beam over movable pieces. Both score the complete order with the original objective before accepting it. The added mechanism changes which links the primary search can actually request.

1. Every 8,192 steps, count how often each directed pair appears together and how many separate visits produce those observations. The entire inference uses one search on the current input. The graph requires only the original input and observations from this trajectory.
2. Beginning at 16% of the trajectory, rebuild the outgoing and incoming graph at intervals of 13.5% of the search. Consider the original candidates in either direction and observed links. For n samples, d observations of a link and a separate count a of distinct arrivals, the score is `0.68 log(1+200d/n) + 0.32 log(1+260a/n)`. Mix 43% of this quantity with the priced priority, with a deduction for an already-present join. Keep up to 24 successors and 12 predecessors. A separate contribution to local reranking gives proven alternatives a chance to be requested in another context.
3. Keep the original count of attempts in the repair kernel. Fuse permutation, prefix bill, position and window updates. Reuse arithmetic common to the two rotations checked for a pair of cuts. This avoids the throughput loss seen in earlier experiments that expanded repair. No temporary window violation is allowed in the output.

Across 144 older trajectories, the first half had already touched 99.1% of the other seed's eventual links. That observation led to testing a predictive model and a much simpler alternative based on residence and arrivals. The detailed model won the first development screen but lost .061 to v36 on a 200-case repeat. The counts approach gained .111 over v36 there and .185 in a second 200-case test. Across the 16 panels combined it gained .971 per 25 over v27b, with contributions of +.267 quality, +.282 token cost and +.423 risk. All 16 panel means were positive against v27b. It improved on v36 in 13 of the 16. The first set informed selection. The validation below uses the frozen compact file separately.

## Validation

All scores are local. The generated input sets have different difficulty. Read changes against the matched controls on the same instances. Each comparison runs the same cases with launches randomized within instance. Every program uses the same clock allowance and seed in reduced-time comparisons. The standard default panel uses neither override.

TABLE

For positive scores the quality, token and risk contributions are exact additive differences in points, with the log changes weighted by the logarithmic mean of the two scores. Timed-out runs count zero and have no such decomposition. Paired intervals use 20,000 resamples of the 25 profile means, treating generated siblings as a single cluster. The 70 altered cases are resampled individually and reported separately. The interval quantifies variation across the local suite only. Official transfer is uncertain.

The first default screen had one first-use wall miss each for the frequency policy and one of its alternatives, both with successful scorer outcomes. The original frequency policy scored 868.1607 with that zero included. In the separate launch experiment, v20, v27b, v36 and countgraph all missed five seconds on first use, despite spending 4.59–4.76 seconds inside main. The extra time outside main was .305–1.011 seconds on first use and .0035–.0051 thereafter. The exact OS cause is unknown. For v36b the normal CPU target is 4.69 s with a 4.77 s wall guard. These internal clocks cannot prevent an external launch stall. The repeat used three workers. Its 125 comparisons all completed within five seconds. Full records appear in [the timing study](../experiments/v36/clockqa.md), including failed runs, and [the default table](v36b_default_time.csv).

## Build and verification

The submission is 64,785 bytes with 72 line feeds, or 64,857 bytes after CRLF conversion. Local builds used Apple Clang through the g++ driver at `-O3 -march=native -std=c++20 -Wall`. The compact file also passed Clang C++17 and C++23 syntax checks and the simulated Windows timer compilation. Actual judge GNU builds have not been run for this version. The readable and compact builds produced identical normalized assembly for both tested timer configurations.

The operator audit compared 175 prefix graphs and 252 beam cases to exact enumeration and checked 80,169 move deltas plus 7,915 repair chains. Both optimized and sanitizer builds passed. All 720 small end-to-end runs on 120 instances matched independent enumeration over 4,582,246 legal permutations. All eight malformed or infeasible controls were rejected. Seventy larger sanitizer runs passed on the two clock branches. The compact graph matched all 19,549,764 checked request, ranking and sampling values across 528 updates on 88 histories.

PEAK

The [evidence bundle](../evidence/v36b_evidence.zip) includes build scripts, source diffs, score tables, original saved answers for key comparisons, generators, command logs and hashes. The [validation CSV](v36b_validation.csv) calls the exact guardpacked executable v36b. In a clean extraction run the following in Bash.

```bash
shasum -a 256 -c SHA256SUMS > hashcheck.log
WORKERS=6 bash research/experiments/v36/replay36b.sh scores
```

The optional `time` mode additionally compiles the audits, runs the sanitizer and tiny checks and reruns the default-time comparison. Reconstructed inputs and saved orders should match their original hashes. A new time-driven search may produce different permutations.
