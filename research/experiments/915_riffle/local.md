## Structural checks

Shuttle on the 25 short instrumented reruns in whits.log attempted 8,135 interleavings. Of 907 changed paths, 199 changed at least four links and 91 changed at least six. Of 464 accepted paths, only 68 changed four or more links and 35 changed at least six. The probe counts the ending sentinel as a link. Only one accepted path from an already legal state immediately beat the incumbent on this diagnostic. Longer-term changes to the walk can still matter.

The pathcompare study isolated the final archived-prefix solve from the same starting route and archive in each run. Adding Halo to this final solve produced no extra improvement across 25 cases. Corridor improved one case for an incremental gain around 0.001. This experiment leaves intermediate solves unchanged.

Across 50 normal-budget cases Remap averaged +0.078 per 25 and Rethread −0.079. On a separate 25-case normal-budget comparison Halo gained 0.101 and Shuttle lost 0.090. One local run each of Crowd and Halo exceeded 5 s under load. Single-worker repeats took 4.774 and 4.798 s. These repeats are in repeated.csv and do not replace the original observations.

Scatter adds a proposal bonus for using new links. Among 8,359 proposals it found 2,251 alternatives changing at least four links, but accepted just 68 of those. Cast targets a promising interval before applying a milder bonus. Its 8,210 proposals yielded 802 large changes, of which 132 were accepted. The final acceptance check excludes these bonuses. The count probes reuse the same 25 inputs for comparison and are excluded from the independent sample totals.

The additional 25-case full-time panel followup.csv yielded −0.233 for Bids and −0.308 for Shuttle per 25 relative to Crowd. The additional generator seeds for riffle7915 and riffle8915 were 847093101 and 13956787.

## Combining groups and repairing routes

SortedCost partitions a stretch of 18 jobs into thirds by input price divided by output count. It preserves the original order inside each third, enumerates valid interleavings by dynamic programming and rescans the final route before acceptance. The 50 CPU-budget cases averaged +0.047 points per 25. The separate 25 nominal cases gained 0.133. The combined +0.076 fell to +0.002 when excluding the best profile. Stepover averaged −0.114 in the same comparison. Run blendstats.py for pooled descriptive results by method.

The completion replay uses the same partially optimized route in the two arms of each comparison. Complete added no value in 25 cases. Lasting added 0.016 in total over the standard beam and Trail lost 0.043. The scores in the replay are estimated from changes in the log objective.

Ports tracks which broken links have led to successful closures. Rareway avoids previously productive repair points when choosing the next weak edge. Transfer reuses previous successful repairs sharing only one endpoint. Progressive varies which normal trials are attempted on each visit. The generator seed for riffle9915 was 59579239. The scale study runs Crowd with identical initial seed at four CPU budgets. Longer runs are diagnostic only. All submissions retain the 4.75 second internal limit.

## Throughput results

Across 25 matched inputs, 4.1 CPU seconds beat 2.05 seconds on 19, tied on four and lost on two. The net gain was 0.637 points. At 8.2 CPU seconds the gain over 2.05 was 0.647. This is a timing sensitivity check on the local processor. It cannot predict the score on the Codeforces machines.

On 50 shorter cases RotateCuts averaged +0.065 per 25 and EarlyExit −0.187. On 25 packed releases they lost 0.338 and 0.513 respectively. Two of these wall times exceeded five seconds while other tests ran. The single-worker repeats in fastrepeat.csv took 4.80 seconds. TakeHalf has an unsafe condition when span is zero. Do not use that build. Even corrects the grouping. Even gained 15% in iterations on 50 cases, lost 0.029 points per 25 and lost 0.170 on 25 packed cases. Ports gained 0.216 per 25 on 50 cases and 0.065 on another 25 packed cases. Earlier tests with other strategies suggest selection bias remains large.

Seeds for riffle10915, riffle11915 and riffle12915 are 426865893, 895762037 and 379554551. The local arm named recall in this experiment corresponds to the release Relight. The earlier memo915recall is a separate program. Relight takes occasional proposals from a set of weak links that did not change across three checkpoints. The count of those links adjusts the temperature feedback. Credits adds the repair history of each endpoint to the estimate for a provisional link.

## Relight and combined variants

The first 25 short-budget Relight comparisons produced +0.491 points per 25. Its independent bright study gained 0.106 across two sets of 25 when scaled to one panel. Fusion then lost 0.345 on its last 25. Aggregate change across the 100 shorter cases was +0.090, with the profile bootstrap interval from −0.049 to +0.245. The final schedules did differ from the controls by an additional 1.49 percentage points of links. A separate packed panel gave +0.008. Across 50 comparisons each, Ray, Spark and Widen finished at −0.135, −0.138 and −0.012. None was submitted. Generator seeds for riffle13915 and riffle14915 were 88794197 and 99514517.

## Backward repair

For a high-value u followed by v, the baseline arch move can bring an earlier u and a later v together. Backarc handles v before u. Split into A B C D where A starts with v and D ends in u. The replacement B D A C has exactly three inverted block pairs. The bill is computed from those pairs. The predecessor check rejects an edge crossing an inverted pair. Window and benefit checks only cover the four changed runs and their boundaries. The diagnostic measured 309,905 attempts, 372 accepted transitions and 16 accepted transitions ending with zero window penalty. Exact recomputation checked all accepted changes. The same 25 inputs were reused for diagnostics. The extra spatial pricing experiment in equilibrium.py and the reverse move did not outperform Crowd in the short study.

## Backward repair results

The unrestricted implementation lost 0.204 in the short screen and 0.146 at the standard 4.75-second internal budget. LateArc only starts a reverse move when no time window is violated. It may enter temporary violations and still uses the same penalties and final feasibility checks as Crowd. ArchFix also requires the new route to satisfy all windows. EliteArc sometimes chooses pairs that were found in archived routes. The seed for riffle15915 was 188299483. No code branches on a case number or a generator seed.

Across 50 short cases ArchFix gained 0.107 per 25 with 28 wins, 8 ties and 14 losses against the mean of two controls. Dropping the most favorable profile gave +0.076. The estimated 95% range was −0.008 to +0.219. LateArc gave +0.093 with a range of −0.144 to +0.334 and EliteArc gave +0.048 with a range of −0.130 to +0.234. These exploratory intervals cannot account for the number of alternatives tried.
