# v46 · Recovering prefixes from failed repairs

[Compact source](../../versions/v46.cpp) · [Readable source](../../sources/unreleased/solver_v46.cpp) · [Diff from original v38](../../experiments/v46/release.diff) · [Reproduction](../../experiments/v46/README.md)

## Official trial

[Submission 402637069](https://codeforces.com/contest/2291/submission/402637069) scored **912.745** on GNU G++23, 0.129 behind [original v38](https://codeforces.com/contest/2291/submission/402522968), 0.555 short of 913.3 and 2.255 short of 915. Keep original v38 as the reference. The user will handle the final submission.

All [25 tests](../v46/v46_g23.txt) passed. Times averaged 4,649.4 ms and peaked at 4,718 ms, with at most 46 MB. The unrounded points summed to 912.7503385236. The displayed total uses per-test rounding. The source posted to Codeforces matched the 65,068 non-trailing characters of the tested compact source. The ledger importer verified the source hash, scores and displayed total before appending the 25 rows.

| Reference | v46 change | Wins / losses / ties |
|---|---:|---:|
| Original v38 G++23 | −0.129 | 8 / 14 / 3 |
| v36d G++23 | +0.675 | 12 / 11 / 2 |
| v36d G++20 | +0.019 | 12 / 11 / 2 |

The [largest gain](../v46/by_case.csv) was +0.0801 on test 23. The largest loss was −0.0727 on test 14. Tests 9 and 21 reached new recorded highs. A hypothetical selection of the best result on each test from [74 runs](../v46/ledger_after.log) would total 913.8385. This is an upper bound only for selecting among those recorded results. The [paired interval](../v46/judge_summary.log) for the unrounded change vs v38 includes zero.

## How the search changed

A failed chain of rotations may still visit useful intermediate orders. Original v38 rolls back the rotations and the intermediate orders disappear. v46 remembers the sets of jobs that precede the changed boundaries, including those visited on failed branches. It can combine a prefix that ended on one branch with a compatible next job from a different branch. No move is accepted on partial evidence.

For a rotation of positions a through c, only the prefix sets ending at a through c−1 can change. The solver records those sets before undoing a deeper rotation. A new route snapshot grants six captures. Each position has a circular buffer of 256 sets. Six times during annealing, starting at 54% of the walk, the solver combines the buffer with up to 720 recent orders, then clears the buffer. The final pass sees the most recent 97% of the ordinary archive as well as any remaining captures. Within this search graph the solver tests actual placement windows, retains the best value per arrival under a linear approximation to log quality, and verifies precedence, budget, and exact score on the reconstructed order. A signature collision or capacity limit can miss routes.

The second change evaluates eight shifted window positions at once using 16-bit vector arithmetic, masking any lanes past the changed segment. Each call recomputes displacement from the current job positions. The original acceptance rule and weight updates remain. In the [work screen](../v46/work.log) the vector change alone allowed 10.7% more repair calls and 7.5% more proposal steps on the 22 larger development cases. The smaller history buffer avoided the initial prototype's throughput loss.

## Local comparison

Results use Apple Clang 21 in C++23 mode. All comparisons include v36d and two original v38 runs. Intervals resample profiles, grouping siblings. Each score is normalized to 25 cases. The two input sets have different difficulty distributions.

| Set | v38 mean | v36d | v46 | Change vs v38 and 95% interval | vs v36d | W/L/T vs v38 |
|---|---:|---:|---:|---:|---:|---:|
| [100 fresh, 2 s](../v46/confirm.log) | 902.881 | 902.959 | 903.005 | +0.124 [−0.058, +0.335] | +0.045 | 45/34/21 |
| [25 archived, full time](../v46/shadow.log) | 913.259 | 913.416 | 913.461 | +0.202 [−0.053, +0.495] | +0.045 | 10/7/8 |

The compact build passed all 125 cases. The full-time candidate used at most 4.770 s and 44 MiB on the shared Mac. On fresh cases the link, cost and risk contributions vs v38 were +0.129, −0.258 and +0.252. On the archived cases they were +0.168, +0.415 and −0.381. Both score intervals contain zero. The difference between the two original v38 runs on fresh inputs was 0.205. With the largest improving profile removed, the candidate's average advantage over v38 dropped to +0.049 on fresh cases and +0.115 on archived cases.

## Development evidence

[Temporary penalties, moving regions and reactivating earlier requests](../../experiments/v46/notes.md) all showed weak results. On their respective development sets the best variants gained +0.002, +0.057 and +0.013 per 25. The most aggressive capture prototype lost about 11% of repair throughput. On [24 identical nontrivial histories](../v46/growth.log) the extra sets improved nine final graph solutions, adding about 0.039 points in total before subsequent search. This diagnostic approximates points by multiplying log score differences by the output score. It uses a larger buffer and does not isolate the contribution in the compact build. The [rolling version](../v46/development.log) gained +0.171 and +0.241 on two 25-case development sets. The capture-free control gained +0.135 on the first set.

All [1,700 development and confirmation outputs](../v46/integrity.log) passed. The development screens reused some inputs. The confirmation input hashes were distinct from the development and archived cases.

## Checks

The source occupies 65,175 bytes with CRLF. The [GNU 14.2.0 smoke check](../v46/gnu.log) passed both examples in GNU C++23. Compiler warnings concern minified indentation and the [original v38 backward copy](v38_followup.md) in lift. The [sanitizer and reference checks](../v46/verify.log) include 175 exhaustive comparisons of the augmented prefix graph, 7,687 repair checks and agreement with the independently computed optimum on all 120 small inputs. [Compact and readable orders](../v46/parity.log) agreed on 27 deterministic-clock cases. The two shell wrappers attempted to set zsh's read-only status variable after the scripts finished. The completion logs and expected output counts were checked separately.
