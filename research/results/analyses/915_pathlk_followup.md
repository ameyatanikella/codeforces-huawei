# Independent PathLK follow-up, December 21

The official baseline is PathLK65, 914.157 best and 913.694 on a repeat. The maximum over each separate test among 354 complete ledger groups summed to 914.95546. That number requires choosing historical results after observing them and is not a deployable score.

## Measurements

The solver experiments use GNU G++16, native O3, 2.4 seconds of process CPU time, paired generated inputs, and independent scoring. Each group has 25 instances from distinct families. CPU timing reduces scheduling effects from concurrent background work, but CPU frequency and the judge compiler may differ. Local points below are expressed per 25, with paired standard errors.

| Experiment | Panel | Change | SE |
|---|---|---:|---:|
| P47 slower cooling .100 | balance68 sibling 1 | +0.083 | 0.226 |
| P65 slower cooling .100 | balance68 sibling 1 | −0.056 | 0.193 |
| P47 slow and extra token price .62 | balance68 sibling 1 | −0.318 | 0.264 |
| P65 slow and extra token price .62 | balance68 sibling 1 | −0.374 | 0.163 |
| P65 guided weak-link penalty | balance67 sibling 1 | −0.095 | 0.140 |
| P65 guided strong penalty | balance67 sibling 1 | −0.151 | 0.152 |
| P65 guided broader penalty | balance67 sibling 1 | −0.572 | 0.191 |
| P65 memo TTL 1024 | balance66 sibling 1 | +0.164 | 0.129 |
| P65 memo TTL 1024 | balance64 sibling 1 | +0.224 | 0.211 |
| P65 memo TTL 1024 combined | 50 instances | +0.194 | 0.122 |
| P47 memo TTL 1024 | balance64 sibling 1 | −0.129 | 0.166 |
| P65 circuit fresh target | balance63 sibling 1 | +0.140 | 0.166 |
| P65 circuit stable target | balance63 sibling 1 | +0.302 | 0.135 |

The P65 memo result uses the average of two baseline runs per input. The 50-case comparison was 26 wins, 23 losses and 1 tie. Excluding its largest positive case gives +0.123. There is a reproducible direction across panels, but the 95% normal interval still crosses zero.

Failure-cache instrumentation on six instances recorded 467,138 blocked attempts out of 2,234,745 total calls. A deterministic one-in-64 retry audit gave 226 successes on 1,893 sampled attempts whose entries were between 1,024 and 4,800 accepted moves old. The selected TTL reduces those skips. Context hash variants were weaker.

Two exact window-penalty performance changes produced byte-identical orders on all eight fixed-clock tests per variant, but median CPU speedups were 0.973 and 0.954. Neither was selected.

A 150-case cross-validation of simple feature-based switching among P65, P47, P64, Dunlin, Spoonbill and the grouped Spoonbill found no stable improvement over always choosing P47. The latter averaged +0.079 ± 0.054 vs P65 locally.

## Packed candidates

- [pathlk47_slow100.cpp](../../../versions/compact/pathlk47_slow100.cpp), 64,642 bytes including CRLF. Three fixed-clock outputs matched readable code and scored valid. Local advantage remains uncertain.
- [pathlk65_memo1024.cpp](../../../versions/compact/pathlk65_memo1024.cpp), 63,729 bytes including CRLF. Three fixed-clock outputs matched readable code and scored valid. All 200 P65 runs from the two comparison panels were valid.

A browser file upload attempt returned an empty file selection. The user was given both source paths for judge testing. Judge scores are pending.

Raw outputs and scripts are in `research/experiments/915_window_speed`, `915_guided`, `915_cooling`, `915_memo`, `915_circuit` and `915_portfolio`.

## Additional holdout and judge result

[Submission 403105997](https://codeforces.com/contest/2291/submission/403105997) matched the P47 slower-cooling source and scored 913.924 displayed, 913.9237495195 in the full protocol. All 25 outputs were valid. The per-test rows are appended to the official ledger.

The joint screen on balance60 sibling 1 gave P65 memo-only +0.268 ± 0.132, stable-circuit only +0.122 ± 0.146, and both +0.179 ± 0.164 against the average baseline. Combining the three independent memo-only panels gives **+0.219 ± 0.092 per 25 (75 cases, 42 wins/31 losses/2 ties)**. The estimate remains positive (+0.172) after removing the largest gain. This favors judging memo1024 over the circuit additions.

[Submission 403106681](https://codeforces.com/contest/2291/submission/403106681) confirmed the memo1024 source and scored 914.139 displayed. All 25 tests valid, max 4,750 ms. The complete per-test protocol is in the official ledger. This is near the previous peak and about +0.213 against the mean of the two original P65 runs, consistent with the local estimate. It does not establish a new best.

The adjacent TTL and context-aware experiments did not establish a stronger cache policy. On a separate panel, TTL512 lost −0.423 ± 0.114 against TTL1024, TTL2048 −0.043 ± 0.131, phase-dependent TTL −0.138 ± 0.138, size-dependent TTL −0.004 ± 0.109. The retained algorithm uses TTL1024.

The temporary circuit edge penalties and archive repricing tested atop memo1024 on balance59 sibling 1 were negative (−0.055 to −0.203 per 25). The stagnation-triggered restart on balance57 was inconclusive (−0.026, −0.033, +0.132 for early, late and two-restart arms). The best-of-archive pair feasibility probe found no top-shortlist arc eliminated merely by union cardinality.

Allowing window deviations up to 12 positions inside a provisional chain, with the usual cap of eight at every accepted chain closure, yielded +0.220 ± 0.144 on balance56 sibling 1, and −0.146 ± 0.245 on balance54 sibling 1. It is not a replicated gain. Cap16 was worse on the initial panel. Full-state checks including precedence, exact score components and window debt passed the 16 smoke trials, with valid final orders. The packed probe is in `bin/sparrow/pathlk65_memo_window12_min.cpp`; do not promote it on these results.

The clean-window rotation optimization matched all six fixed-clock orders, with median CPU speedup 1.016 and geometric mean 1.011. This is too small to demonstrate an advantage in the current performance regime.

Submission [403108122](https://codeforces.com/contest/2291/submission/403108122) is an independent RNG confirmation of memo1024. It was queued after submitting the packed `versions/compact/pathlk65_memo1024_r2.cpp` with GNU G++23 14.2. Its score is pending.
