# v37b Codeforces test build

[Frozen compact file](../../experiments/v37/release/v37b.cpp) · [Readable C++](../../sources/solver_v48.cpp) · [Change from v36d](../../experiments/v37/v37b_vs_v36d.diff) · [Hashes](../../experiments/v37/v37b.lock.json)

The [working copy](../../../versions/compact/v37b.cpp) has one additional space between double and elapsed in the non-Windows timer declaration. Its SHA-256 is `0f18a670c19f4bd5f05fb161a81170b8068f2141789a1ba726576831ec242b94`. The source tokens are unchanged. All local scores use the archived file. The judge reports identify the version by submission order and do not contain a source hash.

The solver computes the least loss in a one-to-one assignment when a directed link is required. It scores the remaining network by alternating shortest paths. These estimates change the initial choices and their order during the search. It retains v36d’s feasibility checks, one main walk, history optimization and final legal-route comparison. It uses the v37 wall guard of 4.80 seconds and 4.75 seconds of process CPU.

The frozen candidate was equator37. The primary baseline is the submitted v36d. The [selection plan](../../experiments/v37/maptest.md) gives each of 50 modeled inputs and 25 fixed cases the same weight. These local results are exploratory. The target of 915 is 2.27636 above v36d’s best reported run. Only the user submits.

## Official results reported by the user

| Compiler | v37b | v36d | Difference | Gap to 915 | W/L/T | Peak time | Peak MB |
|---|---:|---:|---:|---:|---:|---:|---:|
| G++23 | 912.6040875561 | 912.0719447229 | +0.53214 | 2.39591 | 13/9/3 | 4703 ms | 46 |
| G++20 | 912.4171698194 | 912.7236441376 | -0.30647 | 2.58283 | 12/11/2 | 4718 ms | 46 |
| Mean | 912.5106286878 | 912.3977944302 | +0.11283 | 2.48937 | 11/13/1 | — | — |

All 50 cases passed. The mean change per 25 was +0.11283 with a 95% paired interval of −0.24861 to +0.53089. Average both compiler differences inside each case and then resample the 25 cases. The spread allows both a loss and a gain. The best single run remains v36d on G++20.

Case 23 gained 0.41785 with G++23 and lost 0.13154 with G++20. It accounts for 0.54940 of the 0.83862 difference between the two compiler comparisons. Case 10 lost on both compilers. Omitting cases 10 and 23 leaves +0.05000 across the other 23 cases. Cases 1, 4, 5, 6, 8, 11 and 13 improved on both compilers. Cases 10, 14, 22 and 24 declined on both. These comparisons are descriptive.

Compared with v37 the average change was +0.03060. Against v27b it was +0.78299. The two new runs did not establish an improvement over v36d.

[G++20 input](../../experiments/v37/posted37bg20.raw) · [G++23 input](../../experiments/v37/posted37bg23.raw) · [Paired summaries](../v37b/judge_summary.csv) · [Case details](../v37b/judge_by_case.csv)

## Selection

| Frozen build | Modeled vs v36d | Full time vs v36d | Weighted difference | Invalid outputs |
|---|---:|---:|---:|---:|
| **equator37** | -0.0055 | +0.1694 | +0.0528 | 0 |
| stride37 | +0.1043 | -0.1406 | +0.0227 | 0 |
| together37 | -0.0143 | -0.0159 | -0.0148 | 0 |

All differences are per 25 cases. Scores are matched on identical inputs. Non-OK outputs count as zero. Quality, token cost, risk and failures divide the score difference using the logarithmic mean. Positive components favor v37b. The intervals resample the 25 families and are unadjusted for choosing a build.

| Test | Reference | Points | Difference | 95% interval | W/L/T | Quality | Tokens | Risk | Failures |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Modeled 50 | v36d | 907.0815 | -0.0055 | -0.1998 to +0.1892 | 18/19/13 | -0.7355 | +0.2970 | +0.4330 | +0.0000 |
| Full time 25 | v36d | 913.7051 | +0.1694 | +0.0167 to +0.3361 | 10/8/7 | -0.4136 | +0.2323 | +0.3508 | +0.0000 |
| Fresh 100 | v36d | 905.1283 | -0.1145 | -0.3146 to +0.0790 | 39/40/21 | -0.0225 | -0.1422 | +0.0502 | +0.0000 |
| Modeled 50 | v27b | 907.0815 | +0.7899 | +0.4831 to +1.1007 | 36/6/8 | -0.0511 | -0.3138 | +1.1547 | +0.0000 |
| Full time 25 | v27b | 913.7051 | +0.7650 | +0.4484 to +1.1016 | 18/1/6 | +0.4946 | +0.1687 | +0.1017 | +0.0000 |
| Fresh 100 | v27b | 905.1283 | +0.9728 | +0.6982 to +1.2533 | 74/9/17 | +1.0631 | -0.7149 | +0.6246 | +0.0000 |

## Submission checks

- LF size 64,318 bytes, 110 line feeds. CRLF size 64,428 bytes against a 65,536-byte limit.
- The full-time run peaked at 4.725 seconds and 41.94 MiB according to the local benchmark. [All three candidates and controls](../v37/shortlist.csv).
- On 497 agents, the standalone time -l check used 4.69 seconds and 41.06 MiB. [Measurements](../../experiments/v37/equator37_peak.log).
- Native C++20 and C++23 compact builds and the readable C++20 build matched on the two public examples and 120 small exact tests. [Build and route checks](../../experiments/v37/equator37_proof.log).
- Both public examples passed on Linux x86-64 GCC 13.2 in C++20 mode and GCC 14.2 in C++23 mode. [Compiler log](../../experiments/v37/maps37dual.log).

SHA-256 `2109e6c672577e5b7d1ac11c62bf1f0ba96a7e1ed569fbddeb392f4ef87f0d8b`.

[Published methods and adaptation tests](../../experiments/v37/literature.md) · [Goal and data](../v37/headroom.md) · [Other search experiments](../v37/exploration.md)
