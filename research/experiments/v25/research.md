# Routing v25 and the official v24 result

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
