# v36 results and release notes

**The highest reported v36 score is 912.0213316607 using G++23.** Both runs improved on v27b. The remaining gap to 914 is 1.9786683393. Preserve the tested [submission](../../../versions/compact/v36.cpp) and [readable implementation](../../sources/solver_v43.cpp). Further experiments use a separate version.

## What the two official runs show

The 25 observations for each compiler came from the user. All were OK. Scores, times and memory appear in [the comparison](../scorecards/v36_official.csv) and [the result log](../official_results.csv). Differences in this table are relative to v27b.

| Run | Score | Change | Wins / losses | Paired SE | Maximum ms | Maximum MB |
|---|---:|---:|---:|---:|---:|---:|
| v27b | 911.727642 | — | — | — | — | — |
| v35b | 911.177027 | −0.550615 | 8 / 17 | 0.299 | 4,609 | 18 |
| v36 G++23 | 912.021332 | +0.293690 | 20 / 5 | 0.354 | 4,718 | 31 |
| v36 G++20 | 911.834417 | +0.106775 | 17 / 8 | 0.502 | 4,734 | 30 |

v36 improved on v35b by 0.844305 under G++23 and 0.657390 under G++20. The difference between the compilers is 0.186915 with paired SE 0.27930. G++23 led on 12, trailed on 11 and tied twice. Removing test 10 alone changes the difference to −0.015679. The data do not justify a compiler preference. They also do not separate solver quality on these tests from random variation caused by the time budget and judge machine. The judge is the only source of an official score. The user submits.

Tests 4, 10 and 23 cost the two runs an average of 0.51731 against v27b. The other 22 gained 0.71754. On the same three, v27b itself was 0.37513 above the sum of the 13 comparison medians per test from v25 through v35b excluding v27b. Test 10 was still 0.14662 below its historical median in the v36 average. The five cases 3, 4, 5, 10 and 23 had accounted for 0.47505 of v35b's 0.55061 shortfall. Case 3 recovered to within 0.003 in both v36 runs. Test 20 returned to the score recorded by v20. These groups were selected after inspecting historical outcomes. None of the search decisions use case IDs.

The [transfer check](../../experiments/v36/post36.log) compares the v36 mean change against v27b on each case with the corresponding standard local delta or the mean over four fresh siblings. Correlations were −0.238 and −0.252. Their mean absolute errors were 0.0530 and 0.0582 points per case. Predicting zero gave 0.0514. In particular, the three losses above actually showed gains on the local counterparts. Even taking the higher-scoring compiler separately for each case in hindsight gives only 912.37339. The priority is to find better orders across a wider variety of large instances.

## How the search works

The starting code is v27b. The source generator checks the hashes of both original files before making changes. Later submissions supplied failure evidence only. This implementation keeps one set of graph, scoring and input functions, and replaces the earlier late search with two dynamic programs.

1. A single changing order supplies the data. The search adjusts temperature by measuring how many agents have changed successors over 8,192 proposals. Accepted moves that quickly cancel contribute little to this measure. A cost-aware list estimates the loss of displacing each existing link. An extra charge reduces repeated requests for the link already in place. Move evaluation still charges the actual score and current window penalties.
2. The search stores up to 1,540 priority orders on that walk, including orders with temporary window violations. Every prefix contains the prerequisites of all its members. The first dynamic program retains just the sets in these prefixes, grouped by length. From set S it can place job j if S ∪ {j} was observed at the next length and j is within its hard window. It does not require that particular transition in the data. At each set and final job only the best partial path by the linearized objective survives. The prefix output is a function of S alone, so the exact variable token charge is the sum of its outputs times the input price of j. The DP can construct paths that were never visited.
3. The next search chooses groups of nearby and separated weak boundaries, retaining strong adjacent runs as single pieces. It builds new prefixes of as many as 126 variable-length pieces. Each state keeps the unplaced pieces, deadlines, current slot and endpoint. When a piece moves ahead of earlier pieces that remain unplaced, each reversed pair incurs exactly its token cost difference. Both directions are searched by transposing links and exchanging output with input price. The beam checks a possible completed order each time the remaining pieces match an unchanged suffix, including before discarding a partial state.
4. Every new best must pass the precedence, window, integer budget and full score checks. The search uses a tangent to log quality, bounded tables, signatures, sampling and pruning. These can discard improvements. It has no claim to global optimality or a universal feasibility guarantee under a finite time limit.

In the [eight-agent witness](../../experiments/v36/specimen.py), a solution with 665 gain resists every single or paired rotation yet the new search reaches 700. On [72 improving paths](../../experiments/v36/slidegate.log) found after strong development orders, the median span was about 48 jobs and the largest displacement per change had median 30. A fixed short repair is unlikely to contain such a change.

## Paired local results

| Sample | Search build | Candidate | v27b | Difference per 25 | SE | Wins / losses / ties |
|---|---|---:|---:|---:|---:|---:|
| Four fresh modeled panels, 100 cases at 1.945 s | vcurr | 910.38341 | 909.68096 | +0.70246 | 0.13800 | 61 / 14 / 25 |
| Standard panel, 25 cases at default time | vcurr | 913.10506 | 912.66381 | +0.44125 | 0.12509 | 16 / 3 / 6 |
| Standard panel, 25 cases at default time | compact v36 | 913.23730 | 912.88830 | +0.34899 | 0.12497 | 14 / 4 / 7 |

vcurr was the pre-cleanup implementation with the same choices. The [default-time release comparison](../scorecards/v36_default_time.csv) calls the compact v36 binary v0assembly. v20 scored 911.33353 in that run. The four fresh panel changes were +0.8695, +0.7666, +0.4743 and +0.6995. There were 19 positive, one negative and five tied profile means. The worst profile mean was −0.00134, the best +0.10801. Grouping by profile retains all four related siblings in each resampling unit. Each standard-panel case is its own unit. The standard inputs have been used during development. The fresh test was a comparison among preselected variants, so the estimates still have selection uncertainty.

Multiplying the three changes in log score by the logarithmic mean of both point scores gives additive components. On the fresh data, quality contributed +0.3511 per 25, token cost −0.2402 and risk +0.5915. On the compact default test these were −0.6694, −0.0998 and +1.1182. The largest individual loss was −0.04318 and largest gain +0.08198. A gain in one component cannot certify the total. The official reports contain no cost, gain or risk components.

A stage-removal test of an earlier prototype on 75 development cases found +0.243 per 25 with both new stages removed and their time returned to exploration, +0.568 with the first stage, +0.334 with the second alone and +0.617 together. [The stage record](../../experiments/v36/partial.md) distinguishes improvements inside a stage from the effects of giving up earlier search time. Many simpler changes failed, including a search limited to bounded displacements, short tabu walks and independent optimization over disjoint blocks. [The experiment plan](../../experiments/v36/plan.md) links those tests to implementation decisions.

## Verification and replay

Apple Clang through g++ with -O3 -march=native -std=c++20 -Wall produced matching normalized assembly for readable and compact builds, including the mock Windows timer. The [audit](../../experiments/v36/stage2.log) includes 175 comparisons with an exhaustive search of the archived sets, 252 comparisons involving the beam, 80,169 move deltas, 7,915 chain checks, 2,697 piece order checks and 70 successful address and undefined-behavior sanitizer runs. The 75 saved orders from the release test all passed an independent run of the supplied scorer, with peak RSS 31.55 MiB for compact v36. Its slowest local launch took 4.931 seconds including process start and exit. This leaves a small timing margin under heavy system load.

The compact file has 64,869 bytes and 123 line feeds. CRLF expansion gives 64,992 bytes within the 65,536 limit. SHA-256 of the submission is `c4ed8be3b8d86717b502329fa56870e41cf066bc25d950e0a1e96dcb043f6afe`. SHA-256 of the readable source is `44418b458938e2f185a1eb7a2971deb4a0a0e3d069d4a1d7e3bafacf7d38b333`. The [generator](../../experiments/v36/v0release.py) starts from v27b. The [packer](../../experiments/v36/pack.py) also checks the effect of alias expansion. Use [the replay script](../../experiments/v36/replay.sh) in a clean extraction of [the evidence archive](../../evidence/v36_evidence.zip). Timing-dependent runs may choose different orders.

On 120 additional small instances the submission, readable build and mock timer build all attained the independently enumerated optimum, as did both controls. Enumeration covered 4,582,246 window-feasible topological orders. All eight invalid-output controls were rejected. The actual solver passed local C++17, C++20 and C++23 syntax checks. On this Mac, declaring all system headers to be Windows headers caused a platform-specific locale error in the first simulated Windows syntax check. The separate mock timer and both reported judge runs worked. See [the check record](../../experiments/v36/checks.md).
