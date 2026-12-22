# Search diversity from memo1024

The best Codeforces result in this series is [Crowd at 914.181](https://codeforces.com/contest/2291/submission/403114843). [Nearest scored 913.872](https://codeforces.com/contest/2291/submission/403115269). Both used G++23 and peaked at 4734 ms. The official ledger holds the 25 per-test scores for each. Display totals differ slightly from the sum of raw scores.

## How to read the experiments

Run commands from the workspace root. The source for each experiment is named after its CSV arm. The instrumented build ends in _cpu.cpp. Use run.py with PANEL set to the generated input directory name, then the output stem, CPU seconds, sibling digits and arm names. Use analyze.py or spread.py with output stems. The local scorer checks every emitted order. The two controls use memo1024 with seeds 12345 and 8675309. The order of runs is randomized on each case. All arms share a process CPU budget locally. The contest build retains the original timing logic. Process speed, compiler, and scheduling can all change the outcome.

Analyze reports paired differences multiplied by 25, with a standard error across the 25 profile means. The remaining columns give median ratios to the two-control average for iterations, link coverage across feasible samples, link coverage among near-best samples, then the absolute difference in pairwise disagreement and the sample count ratio. The near-best cutoff is within 0.005 of the best retained log score at the end of annealing. Samples come from the anneal before final refinement. Spread compares actual output links against both controls. A single winning screen is weak evidence given the number of variants tried.

| Directory | Generator seed | Study in sibling order |
|---|---|---|
| diversity3915 | 83662441 | screen, scout, niche, bands |
| diversity4915 | 872791831 | vary, check twice, elite |
| diversity5915 | 697454321 | donor, group, validate twice |
| diversity6915 | 91623471 | rare, split, weave, river |
| diversity7915 | 445697771 | confirm, flowing, joins, nominal |
| diversity8915 | 748343123 | duplex, feedback, reconnect, five |
| diversity9915 | 290857331 | tie, distance, finals twice |
| diversity10915 | 773862137 | combo, repeatcombo, paircheck twice |

## Findings

Crowd keeps 16 routes. A candidate sharing at least 90% of the route length in directed links with its closest neighbor must beat that neighbor. Otherwise it competes with the weakest route. Nearest instead displaces the closest weaker route. On 50 fresh validation inputs Nearest added 3.35% near-best link coverage at a median 0.95% iteration cost. Its score difference was +0.056 with standard error 0.134. Crowd lost 0.217 with standard error 0.135 in the same study despite three earlier positive screens. Its official record alone does not establish a repeatable gain.

Penalizing popular links broadly increased turnover and hurt score. Explicitly rewarding rare links in the archive also failed. The split experiment discounts links of the best route during selected prefix recombinations. The unmodified objective still selects the final answer. In a separate probe at 1.6 CPU seconds, branchdp took a different, slightly weaker route 13 times in 24 eligible runs, changing a median of 41 links when it did. See branchdp.probe. The weave study mixes two historical orders by first or last occurrence or agreement on rank. The river study recombines against the ongoing walk to reduce repeated returns to the incumbent.

## Follow-up panels

After 50 cases each, Braid and BranchDP scored −0.013 and −0.020 per 25 relative to both controls. In a separate set of 25 cases at full local budget, the packed releases scored −0.041 and −0.0004 against the original release. Two runs exceeded five seconds of wall time during concurrent experiments. They finished in 4.785 and 4.771 seconds on rerun with fewer simultaneous jobs. These checks are recorded in nominal.csv and quiet.csv. The full-budget release studies use one control and omit instrumentation.

Splice extends Nearest. When the first two cuts fail in fan, it uses an archived successor to select a third cut that can reconnect a second historical link. The original gain, cost, interval and precedence checks remain in force. On the 25-case joins screen it gained 0.155 per 25. Combined with the separate reconnect panel, the difference fell to +0.076 with standard error 0.130. Median near-best link coverage rose 3.22% at a 3.72% iteration cost. The final solutions disagreed with the control routes on 20.37% of links, versus 19.81% disagreement between the controls. Pulse shows why link count alone is misleading. It added 13.38% more distinct links overall and lost 0.592 points.

Some local panels ran concurrently. The two-probe comparisons use CPU time and the release builds use the solver's normal timing. Timing variation, shared CPU load and repeated selection make small score differences uncertain.

[Splice scored 913.806](https://codeforces.com/contest/2291/submission/403116366) in 4765 ms. The separate five study on 25 full-budget cases was +0.038 with standard error 0.143. Its maximum local wall time was 4.860 seconds. No official gain was evident.

## Archive feedback

Elastic computes the fraction of incumbent links absent from the walk every 8192 iterations. When the two orders are close, it reduces the probability of reusing an archived link. When they diverge sharply it increases that probability. Loop instead counts how many of the differing links are absent from every member of the archive and adjusts that probability to keep both recalled and novel links in play. Both retain the unchanged best legal path independently of exploratory decisions. Unite pairs links from the same Crowd route when the fan starts with a history proposal. Both in the CSV is a variant name for a similar strategy on Nearest with a fallback to a different archived link.

Run summary.py with the instrumented study stems to obtain percentile intervals from 5000 resamples of the 25 profile means. These are exploratory intervals with no multiple testing correction. Exclude nominal and five because they compare packed builds against one control. Run full.py and fivestats.py separately for those two studies.

[Loop scored 913.844](https://codeforces.com/contest/2291/submission/403116790) with a peak of 4750 ms. Its first 50 cases gave +0.089 per 25. Its separate 50-case finals panel gave +0.108. On the combined 100 cases the median near-best link count rose 2.16%, although the mean disagreement of final answers fell by 0.61 percentage points. The run was selected before seeing the later results in repeatcombo or paircheck. All these local sets are generated inputs. The study named finals is an internal holdout, unrelated to the hidden contest finals.

Toggle adds the archived third cut from Splice to Loop. Policy uses Loop with Crowd admission instead of Nearest admission. Harmony combines the rule with Unite. On the combo and repeatcombo panels Toggle gained 0.136 per 25, with standard error 0.142. Its mean final link disagreement was 21.56%, versus 19.26% between the two controls.

## Aggregate results

All 800 generated inputs have distinct SHA-256 digests. The 4,650 scored runs include two full-build studies. The 68 variant labels in panels.txt exclude controls. Use audit.py and then report.sh to reproduce the aggregate tables. Input hashes and generator seeds are in audit.csv.

| Strategy | Local cases | Difference per 25 | 95% profile interval | Final link disagreement change in percentage points |
|---|---:|---:|---:|---:|
| Crowd | 250 | −0.080 | −0.216 to +0.059 | +0.03 |
| Nearest | 275 | +0.022 | −0.076 to +0.116 | +0.63 |
| Loop | 175 | +0.071 | −0.183 to +0.282 | −0.48 |
| Toggle | 100 | +0.109 | −0.024 to +0.261 | +1.03 |

Toggle scored +0.081 on the separate 50-case paircheck study. Across 100 cases it won 50, tied 19 and lost 31 against the two-control mean. The median overall link count increased 4.63% while the near-best link count increased only 0.36%. The median near-best route pair differed on an additional 0.83 percentage points of links. This distinction matters because improving overall link coverage has not reliably lifted the final score. The original memo1024 source remains intact.

## Official outcome

**Best single Codeforces score was 914.181 from Crowd.** The most recent submission was [Toggle at 913.809](https://codeforces.com/contest/2291/submission/403117000) with 4734 ms peak time. The retrospective calculation in ceiling.py gives 914.977 by picking the best historical score on each of 25 tests across 367 complete ledger entries. No submission achieved that sum. It is not a score that can be selected on Codeforces. The analogous hindsight total for these five new entries alone is 914.4384. The official results ledger contains the per-test scores. sha256.txt identifies the five submission files. The additional local defect and choice probes are outside the 800-case audit and were not submitted.
