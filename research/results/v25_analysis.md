# Routing v25 and the official v24 result

**Recommendation. Keep v24 as the current submission.** v25 is a tested research candidate. Its measured differences from v24 are too small to support a change based on these results. There is no official score for v25.

## What the judge measured

I recorded the latest 25 OK lines as v24. They total **911.0809406616**, leaving 2.9190593384 to 914, or 0.11676237 per test on average. The maximum time was 4,734 ms and the maximum reported memory was 17 MB. I recorded the user's C++23 clarification for the five recent submissions and left the original historical scores intact.

| Official build | Points | v24 gain |
|---|---:|---:|
| v20 | 909.6489713626 | +1.4319692990 |
| v21 | 908.9615919770 | +2.1193486846 |
| v22 | 909.3234615371 | +1.7574791245 |
| v23 | 909.9866355449 | +1.0943051167 |
| v24 | **911.0809406616** | |

v24 beat v23 in 19 cases, tied once and lost five. The largest improvements came on tests 14 (+0.1872), 4 (+0.1678), 3 (+0.1276) and 1 (+0.1123). The largest loss was 0.0507 on test 19. Replacing v24's weaker cases with the best recorded result on each test would only bring the total to 911.4946485352. This hindsight calculation shows why choosing among the observed old results cannot cover the gap.

## C++23 comparison on new cases

Each of 170 fresh inputs was run once on each C++23 solver at a two-second limit, with eight workers and the order shuffled within each case. All 510 outputs passed. Deltas are scaled to a set of 25. The 95% bootstrap intervals group the four seeds of a modeled scenario together. They measure variability in the synthetic set and exclude errors in the generator and machine-to-machine differences.

| Inputs | Count | Δ vs v20 | Δ vs v24 | 95% interval vs v24 | Wins / losses / ties vs v24 |
|---|---:|---:|---:|---:|---:|
| Four new seeds per modeled scenario | 100 | +1.633 | +0.105 | −0.077 to +0.299 | 37 / 35 / 28 |
| No planted links | 40 | +2.818 | +0.067 | −0.376 to +0.557 | 15 / 25 / 0 |
| Cost, gain, risk, ties and roles | 30 | +1.989 | −0.055 | −0.627 to +0.513 | 15 / 12 / 3 |
| Combined | 170 | +1.974 | +0.068 | | 67 / 72 / 31 |

In the 100 modeled cases, the additive contributions were +0.1402 points from collaboration, +0.0393 from cost, and −0.0747 from risk. They are the changes in the three log-score terms scaled by the logarithmic mean of the scores, expressed per 25. The overall difference of +0.0676 is smaller than the estimated standard error of 0.0952. These results do not establish a reliable improvement over v24.

## Default time and compiler control

I ran four single-threaded executables on each of the 25 previously used local holdout inputs, with six workers, no seed or time override and order shuffled within each case. Wall time includes process launch and exit. CPU time and resident memory come from each process. Scores are raw scorer totals. Wall time is reported separately from score.

| Solver | Standard | Valid | Under 5 s | Mean wall s | Max wall s | Peak MiB | Local points |
|---|---|---:|---:|---:|---:|---:|---:|
| v20 | C++23 | 25 | 25 | 4.7854 | 4.8426 | 18.20 | 911.5838345943 |
| v24 | C++23 | 25 | 25 | 4.7462 | 4.8024 | 25.16 | 912.6095832298 |
| v25 | C++23 | 25 | 25 | 4.7421 | 4.7933 | 25.94 | 912.7084368107 |
| v24 | C++20 | 25 | 23 | 4.7623 | 5.0098 | 25.84 | 912.5538435088 |

v25 changed the local 25-case score by **+0.098854** against C++23 v24, with 11 / 7 / 7 wins / losses / ties. All 100 archived orders were rescored. The local C++23 change for identical v24 source relative to C++20 was +0.055740 raw points with 11 / 7 / 7 wins / losses / ties. A single time-driven comparison mixes code generation, startup and run-to-run variation. All five recent official scores use C++23. The compiler experiment cannot explain their differences.

The two C++20 launches that exceeded five seconds took 5.005942 and 5.009805 seconds of elapsed time, with process CPU usage under 4.7 seconds in both. Only this auxiliary binary had not run the sample before the comparison. When I repeated those two inputs with all binaries warmed, C++20 v24 took 4.702428 and 4.712590 seconds. All eight repeated outputs were valid and under five seconds. The launch and worker conditions changed, so the cause of the earlier overrun remains uncertain. I kept the original measurements and scores in the table. All 75 primary C++23 outputs finished within five seconds in the original comparison.

The paired bootstrap interval for v25 minus C++23 v24 on the default-time set spans −0.269 to +0.474 points. Collaboration contributed +1.5070 points, token cost −0.5758 and risk −0.8323. These differences are scaled by the logarithmic mean of each pair of scores. The median fraction of changed directed links was 18.06%. The two builds produced identical orders on seven inputs. The results suggest that protecting risk and cost when accepting new links deserves attention, though the direction of those effects varied across the fresh families.

The slowest C++23 v25 run was 4.793299 seconds, leaving 206.701 ms locally. A separate 500-agent test used 24.062 MiB and took 4.701 s, with cost 1,278,840,905,328 and budget 1,297,106,054,108. The system time utility reported 4.69 s on a second valid run. The system blocked its kernel clock query, so peak memory came from process resource reports. The judge uses a different environment, and the local timings are not guarantees.

## How I selected the new search

A rotation exchanges neighboring blocks without reversing the order inside either one. All internal links survive. The token-cost change for exchanging X then Y is O(Y) times the total input price of X minus O(X) times the total input price of Y. Prefix sums give the exact integer result. The fixed input and output charges cancel. The score also needs the two or three directed links that changed at the boundaries.

v24 tried a second rotation around the weakest newly created link. The v25 candidate extends this process into a bounded [ejection chain](https://www.sciencedirect.com/science/article/pii/0166218X9400037E). The time gate and score accounting are specific to this solver. If a two-move repair still falls short, it keeps the best continuation within a temperature-dependent loss limit. It applies that continuation provisionally and searches the next set of boundary links. It stops at the first combination that meets the original acceptance threshold. Only one continuation is explored per level. There is no additional random draw at any depth.

Deeper chains start 70% of the way through the main annealing phase. They can reach seven rotations, including the initial one, with at most 48 trials per level. The bound on the outstanding loss is 2.2 times the current temperature. I also changed how far below the acceptance threshold the first proposal can be before it is discarded. These are global settings, independent of the test index, score history and generator. All partial steps enforce precedence and budget. The search penalizes temporary position deviations and caps them at eight positions. It only saves feasible answers. A failed chain undoes its rotations in reverse order, including the penalty changes. Feasibility for all possible adversarial inputs remains unproved.

I compared thirteen groups of variants. Blocking recently repeated scores, spending extra trials on a second weak link, biasing proposals toward recently changed links and moving multiple distant blocks all had inconsistent results or used too much time. The chosen rule gained 0.545 and 0.330 per 25 on two development screens, then lost 0.305 on another screen with the same settings in a modified implementation. These screens overlap and are excluded from confirmation. Keeping development and confirmation separate matters because many variants were tried.

## Score reliability

The supplied scorer agreed with the independent formula on 240 outputs across 80 instances of size one through eight. Every solver reached the enumerated optimum on those cases. The sanitizer smoke comparison passed on 60 outputs, including the two samples. The first random internal test missed the deepest branch and stopped at a coverage assertion. I increased the temporary deficits in the test to force the search to continue. The solver code was unchanged. The expanded address and undefined behavior sanitizer run passed with 77,203 accepted chains and 108,156 rejections. It reached the final recursion level 17,407 times and completed 1,971 chains there. Each attempt was checked by independently rebuilding the route, integer gain, risk, cost, positions, prefix sums and window data. The verification also covered 1,200 small dynamic program comparisons and 879 nested rearrangements.

The scorer can check a known order accurately. Forecasting from different inputs is much less reliable. On the older synthetic profiles, v24's improvement over v20 was estimated at +1.3627 against +1.4320 observed. The modeled difference over v23 was +0.4302 against +1.0943 observed. Across eight historical changes and 200 paired test scores, mean absolute error was 0.07871 using raw simulated changes, 0.07263 predicting zero change and 0.07164 using a rolling fit to the three components. The improvement in prediction accuracy is too small to justify a 914 forecast.

## Reproducing the measurements

The compact contest file has 64,791 bytes and 136 line feeds, or 64,927 bytes after CRLF conversion. Its SHA-256 is e4df0246a2c089e694fb83f0426889e44ace495dc7964f968d868cd399aa470e. The readable build and contest build produced identical Apple Clang 21 assembly after normalizing source file names and assembler comments. The C++23 local command used g++ with -O3 -march=native -std=c++23 -Wall. On this Mac g++ invokes Apple Clang. The contest scorer was compiled separately as C++17 following the statement.

Run **bash research/experiments/v25/replay.sh** from a fresh extraction. It rebuilds the source, checks it byte for byte, runs the sample and small tests, and rescores the archived orders. Add **all** to run new timing comparisons. The default replay uses two workers. Time-driven searches can vary between runs. The source, readable diff, historical scores, individual timings, permutation hashes, input generators, saved default-time inputs and the 100 default-time outputs are included. The archive also retains the research notes on the supplied papers and PARCO.

Only the user submits. The last submission with a positive score is used for system tests. No submission was made here.
