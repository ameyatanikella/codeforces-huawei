# v47 · Updating the repair graph as the route changes

[Compact source](../../versions/v47.cpp) · [Readable source](../../sources/unreleased/solver_v47.cpp) · [Changes from original v38](../../experiments/v47/revprice.diff) · [Reproduction instructions](../../experiments/v47/README.md)

## Official trial

[Submission 402637952](https://codeforces.com/contest/2291/submission/402637952) scored **912.492** on GNU G++23, 0.382 below [original v38](https://codeforces.com/contest/2291/submission/402522968), 0.808 short of 913.3 and 2.508 short of 915. All [25 tests](../v47/v47_g23.txt) passed. The unrounded total was 912.4909709536. The judge used 4,446 ms on average, at most 4,734 ms and up to 44 MB. The posted source matched the SHA-256 of the compact file with the trailing newline removed.

[Compared with original v38](../v47/by_case.csv), v47 won 10 cases, lost 12 and tied 3. The losses on tests 10 and 14 totaled 0.3627. The strongest gain was +0.0786 on test 3. Test 13 reached a new high. The [75-run record](../v47/ledger_after.log) gives 913.8421 for the best score on each test summed with hindsight. This quantity only measures what was achieved in recorded submissions. The [paired 95% interval](../v47/judge_summary.log) against v38 spans −0.990 to +0.153.

## Search

Original v38 repeatedly updates its outgoing alternatives. Its incoming alternatives come from the initial link scores. A pair that was attractive at the start may be expensive to bring together after the order changes. Also, a poor new link can be difficult to replace if either endpoint has few substitutes.

v47 keeps two incoming alternatives from the static ranking. Every 65,536 proposals it fills the remaining three places from the original list and the reverse of the live outgoing lists. For each join it estimates the bill for moving either job next to the other, adds window charges, and uses the cheaper estimate. The sum of output lengths and the sum of input prices over the crossed interval suffice for each computation. Every 131,072 proposals the solver also passes three rounds of messages on the sparse directed matching graph. Each message gives the value of the best alternative when its recipient is excluded. That value determines which exposed link to repair and how much provisional credit to allow. The final acceptance rule still charges the actual bill and window changes.

The changes share the v38 search, with the eight-position window calculation developed in v46. The v46 prefix buffer is absent. The number of repair trials and maximum recursion depth stay unchanged. Alternatives outside both candidate lists can still be missed.

## Local measurements

The same v38 source ran twice with each comparison and v36d ran once. The reported baseline is the mean of the original v38 runs. Cases in each family are grouped for bootstrap resampling. All scores and changes use 25 cases as the unit.

| Build and set | v38 | v36d | Candidate | Difference vs v38 with 95% interval | vs v36d | W/L/T vs v38 |
|---|---:|---:|---:|---:|---:|---:|
| [Instrumented, 25 archived at default time](../v47/long.log) | 913.438 | 913.516 | 913.581 | +0.144 [−0.058, +0.368] | +0.066 | 14/3/8 |
| [Compact, 50 new at 2 s](../v47/validIndex.log) | 902.561 | 902.397 | 902.725 | +0.164 [−0.030, +0.370] | +0.328 | 24/15/11 |

On the new cases, quality contributed −0.100, token cost +0.117 and risk +0.147 compared with v38. Removing the largest winning profile still leaves +0.100. The archived comparison gave −0.033, +0.426 and −0.249. The [instrumented build](../v47/long_work.log) retained 97.7% of v38's repair calls and processed 11.9% more proposals. Its result was used to select the candidate. The two original v38 controls differed by 0.151 on the archive. Neither interval against v38 excludes zero.

The moving list alone gained +0.091 on the archive and +0.023 on the new cases. The endpoint model alone gained +0.049 on the [first archive run](../v47/shadow.log), with a token-cost contribution of −1.381. A different approach adjusted the price using the observed covariance of normalized spending and score. It gained +0.117 on [50 cases](../v47/ind2.log) and +0.015 on the archive. A learned repair estimate that lost 16% of repair throughput was also set aside. See the [development screens](../v47/second.log) and [call counts](../v47/second_work.log).

## Correctness

The [independent list check](../v47/indexcheck.log) removed and reinserted agents, recomputed the cost of the entire route 211,790 times and matched all 13,298 predecessor lists. The [matching check](../v47/revprice_oracle.log) matched 191,750 explicit exclusion messages across 360 instances. All [2,200 solver runs](../v47/integrity.log) in nine comparisons produced valid answers. These include controls and development configurations on overlapping sets. The compact candidate occupies 65,184 bytes with CRLF endings.

The [repeatable clock checks](../v47/revprice_parity.log) verified all compiler tokens after 22 identifier substitutions, with identical orders and scores on 27 cases. Both source forms and both controls reached the [exact optimum on 120 small cases](../v47/revprice_exact.log). The [sanitizer runs](../v47/revprice.sanitizer) and [move, repair and DP audit](../v47/revprice_audit.log) passed. The local [memory check](../v47/revprice.memory) peaked at 34,045,952 bytes. Timings are from a shared Mac using Apple Clang 21 in C++23 mode, with six workers and load checks. The [offline GNU 14.2 build](../v47/revprice_gnu.log) ran the two examples. The inherited GCC warning about the backward copy in lift remains documented in the [v38 follow-up](v38_followup.md).
