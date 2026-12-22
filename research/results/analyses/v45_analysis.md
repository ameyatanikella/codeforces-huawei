# v45 · Ranking a link by the best route that uses it

[Compact source](../../versions/v45.cpp) · [Readable source](../../sources/unreleased/solver_v45.cpp) · [Diff from original v38](../../experiments/v45/relative_to_original.diff) · [Reproduction](../../experiments/v45/README.md)

**Keep [original v38](../../../versions/compact/v38_original.cpp) on GNU G++23 as the reference.** [v45](https://codeforces.com/contest/2291/submission/402635588) scored **912.668**, 0.206 below [original v38](https://codeforces.com/contest/2291/submission/402522968) and 2.332 below 915. The [contest rules](https://codeforces.com/contest/2291/problem/A) use the last positive submission for system testing. This was a trial. The user is handling the final submission.

## Judge measurements

All 25 tests passed. The [record](../v45/v45_g23.txt) sums to 912.6683474783 before per-test rounding. Mean time was 4,534.6 ms, peak time 4,703 ms and peak memory 53 MB. The text on Codeforces matched all 65,058 characters of the compact build after removing the final newline. The [score import](../../experiments/v45/official.py) verified the source digest, 25 rows and displayed score before appending them to the [ledger](../official_results.csv).

| Reference | Displayed score | Change | Wins / losses / ties |
|---|---:|---:|---:|
| Original v38, G++23 | 912.874 | −0.206 | 10 / 13 / 2 |
| v36d, G++23 | 912.070 | +0.598 | 15 / 8 / 2 |
| v36d, G++20 | 912.726 | −0.058 | 12 / 11 / 2 |

[Paired case scores](../v45/by_case.csv) show the largest losses on tests 23 and 15, together −0.1961 of the raw −0.2033. The largest gains were +0.0491 on test 4 and +0.0449 on test 9. Test 13 beat the previous ledger high by 0.0055. [Resampling the 25 paired raw differences](../v45/judge_summary.log) gives a 95% interval of −0.595 to +0.151 against v38. This estimates variation by case and omits judge timing noise.

Picking the best individual score on every test from all [73 recorded runs](../v45/ledger_after.log) gives 913.8325829291. This is an unattainable selection rule without hindsight. It says nothing about an upper bound on a new algorithm. The gap indicates how much better the routes themselves still need to get.

## What changed

Original v38 already reconstructs schedules from previously visited sets of agents. During annealing, v45 also uses those sets to choose the next move. It takes the current order and up to 127 older orders from the same search. Every state represents the set of agents already scheduled at a particular position. A transition appends a job. When the same set occurs in two histories, the solver can take the beginning of one and the continuation of the other.

A forward pass records the best prefix ending on each transition. A backward pass records the best remaining value starting there. For a possible link u → v, combine the prefix ending in u, the link reward and the suffix starting in v. Maximize over compatible cuts. The values use the current slope of log quality, risk, token price and window charges. They guide the incoming and outgoing candidate lists and can suggest links outside the original shortlist. The original acceptance, repair and final checks remain intact. A 64-bit set signature can affect proposals if it collides. It cannot certify a legal result.

The [independent enumeration](../v45/oracle_release.log) matched 8,550 conditional link values across 480 small history graphs and 21,394 paths, including 162 links absent from the sampled orders. On the [48 saved v38 histories](../v45/predict.log), the top suggestion predicted 65.5% of the remaining successor changes at the three-quarter mark, compared with 59.5% for the most frequent alternative. At the first quarter the result was worse, 50.8% versus 54.3%. Only 8 of 19,829 previously unseen late suggestions appeared in the final v38 orders. This measures agreement with v38. It does not establish which suggestions improve the objective.

## Local evidence

Scores below are normalized to 25 cases. Each baseline value averages two original v38 runs. Both the 100 fresh cases and the 60 unplanted stress cases used a 2 s limit. The archived cases used the default. The validation used Apple Clang 21 in C++23 mode on a shared Mac, with at most four workers and CPU and memory checks. The time limit and compiler differ from the judge.

| Set | Original v38 | v36d | v45 | Change vs v38 and paired 95% interval | Change vs v36d |
|---|---:|---:|---:|---:|---:|
| [100 fresh](../v45/fresh.csv) | 906.0602 | 906.1199 | 905.9700 | −0.0901 [−0.3360, +0.1131] | −0.1498 |
| [25 archived](../v45/shadow.csv) | 913.4353 | 913.4994 | 913.5754 | +0.1401 [−0.1361, +0.5477] | +0.0759 |
| [60 stress](../v45/stress.csv) | 953.2415 | 953.3434 | 953.2765 | +0.0350 [−0.2284, +0.3051] | −0.0668 |

[Component changes and paired intervals](../v45/results.log) use 10,000 resamples of profile means. On fresh cases token savings contributed +0.2063, risk −0.2894 and quality −0.0070. The default-time gain becomes −0.0291 when its best profile is omitted. The [development run](../v45/screens.log) looked better, with +0.1103 and +0.3660 on consecutive panels. The [instrumented screen](../v45/work.log) retained 95.8% of v38 repair calls. The [repeated baseline](../v45/absolute.log) also varied. The new ranking has no established score advantage.

The [output comparison](../v45/overlap.csv) found 5,731 directed links in the 100 fresh v45 routes absent from both corresponding v38 outputs. Of the 28,102 links the two v38 runs agreed on, v45 replaced 2,911. The search reaches different routes. Timing also changes the route, so these counts do not isolate the effect of the algorithm.

## Other experiments

- [Whole-route sampling](../../experiments/v45/draw.inc) allows several changes to share one loss allowance. The [eight-agent example](../v45/witness/options.csv) scored 80.7039 against the best sampled 78.1778. This is a subproblem example. The [enumeration test](../v45/draw_test.log) validated 3,600 draws. In end-to-end validation the sampler lost 0.2458, 0.3482 and 0.4943 per 25 against v38 on fresh, archived and stress cases respectively.
- [Unions and intersections](../v45/laws.log) supplied missing prefix sets. On 48 histories the best extension still lost 0.00154 per 25 to the original 3,840 samples.
- [Stable partition](../v45/partReplay.log) moved nonadjacent groups together. It improved 2 of 48 pre-finish orders and none of the completed ones. The [small exhaustive check](../v45/partCheck.log) matched all 5,536 starting positions.
- [Bridges](../v45/bridges128.log) allow a jump between sampled sets separated by up to five jobs. The [independent oracle](../v45/bridgeCheck.log) matched 1,200 optimizations. With 128 samples and jumps up to five, the pass gained 0.02765 per 25 before reconstruction, compared with 0.09018 for the full v38 reconstruction. After finishing it gained 0.00244 in about 235 ms per case. The time cost rules out this implementation.

## Follow-up on moving whole runs

A [separate change to original v38](../../experiments/v45/span8.diff) sets the proposed rotation length from the intact run adjacent to a historical link. It uses up to eight consecutive agents when at least two still agree. It passed the [25-case screen](../v45/runs_report.log) at +0.1314 against the v38 mean and +0.3343 against v36d, while retaining [100.0% of repair calls](../v45/runs_work.log) to the precision reported.

The [75 unseen cases](../v45/spanConfirm.csv) reversed that result, with −0.1049 per 25 against v38 and −0.1477 against v36d. The [default-time archive](../v45/spanShadow.csv) gave +0.0113 against the v38 mean while the original v38 runs differed by 0.1658. [Both paired intervals](../v45/span_report.log) include zero. The [sanitized check](../v45/spanCheck.log) verified 648,768 run lengths and 79,020 move deltas. Keep the change experimental. It was never submitted.

## Correctness and limits

[Checksums](../v45/hashes.log) preserve both original sources, v36d and the scorer. v45 uses 65,059 LF bytes and 106 lines, or **65,165 bytes with CRLF**. [Fixed-clock parity](../v45/parity.log) matched the compact and readable solver on 27 cases. [Independent enumeration](../v45/exact.log) confirmed all 120 small optima. The [sanitizer](../v45/release.sanitizer), [move and beam audit](../v45/audit.log) and [GNU G++23 14.2 examples](../v45/gnu.log) passed. A [497-agent local run](../v45/release.memory) peaked at 49,790,976 bytes. GCC warns about indentation in the compact form and the [inherited backward copy](v38_followup.md) in the unchanged precedence repair. No sanitizer failure was observed.

The [output audit](../v45/checked.log) and [file checks](../v45/integrity.log) cover 2,325 timed solver outputs across 385 distinct inputs, including development variants and controls. All had valid results. The two default-time experiments reuse the same 25 inputs. Across all timed panels the minimum reported free memory was 37%. The scripts used at most four workers.
