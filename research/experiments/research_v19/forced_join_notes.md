# Forced-join dynamic programming

The annealing version gained **0.0384%** over V17 on the 48-input full-budget holdout. The paired 95% interval was **−0.0266% to +0.0991%**. V17 remains the submission candidate.

The search picks a directed link between two agents and turns the pair into an ordered, indivisible unit. It extracts up to four other agents, favouring agents whose windows or precedence constraints conflict with the initial relocation. The remaining route stays in relative order. Dynamic programming finds the best interleaving of the pair, the other extracted agents and the remaining route.

For a state defined by the length of the backbone prefix, the subset of units already placed and the last unit, the set of scheduled agents is fixed. Their combined output tokens determine the cost of appending the next unit. The last agent determines the next edge's gain and risk. A cross-unit precedence edge is encoded as a prerequisite bit. A precedence edge between a unit and a backbone agent bounds the backbone prefix at which that unit may be inserted. The transition for the pair checks both windows together.

The search is exact within this neighborhood for the linearized objective. Its time complexity is \(O(n2^k k^2)\) with \(k \le 5\) units, and its backtracking uses \(O(n2^k k)\) space. The budget can invalidate the linearized optimum, so the solver checks the original integral cost, nonlinear score and route constraints before using a repair. It keeps one label per state, which can discard another route with a lower cost.

Three schedules were tested. The first replaces one of the late chain-reconnection passes. The second also replaces a pass in the final operator loop. Both select links whose proposed single-agent rotation is infeasible and keep only strict improvements. The third runs inside the strict portion of annealing, where it can accept a temporary score loss. It includes the incumbent successor and predecessor at the two opened boundaries among the agents available for reinsertion.

## Short-budget results

| Schedule | Inputs | Target time | Change against V17 | Paired 95% interval |
| --- | ---: | ---: | ---: | ---: |
| Late reconnection | 48 development inputs | 1.15 process CPU seconds | −0.0449% | −0.0970% to +0.0054% |
| Late reconnection and final operator loop | 48 development inputs | 1.15 process CPU seconds | −0.0536% | −0.1159% to +0.0151% |
| Annealing | 48 separate inputs | 1.40 process CPU seconds | +0.0588% | +0.0059% to +0.1135% |

Both screens used two seeds per input. The late schedules tried 2,459 repairs and found zero immediate improvements. During annealing, 5,648 of 6,998 attempted repairs produced an order. The solver accepted 216 orders, 100 of which immediately improved the current route. The annealing run gained +0.0919% on hard inputs and +0.0268% on planted inputs. Immediate improvements to the current route can still fall below the best saved route.

## Full-budget holdout

On 24 new hard inputs and 24 new planted inputs, V17 scored **1961.267449** and forced-join annealing scored **1962.019822**. The candidate won 28, lost 19 and tied one. It gained +0.0252% on hard inputs and +0.0512% on planted inputs. The candidate tried 11,372 repairs and accepted 270. Of the accepted repairs, 113 improved the current route immediately.

Both builds used the release timer at its default 4.55-second target, seed 12345 and six workers on Apple Silicon. The confidence intervals resample paired inputs within each family and do not measure judge or run-to-run variation. All 576 completed runs across the three comparisons passed the independent scorer. No judge run was made. The standard source compactor yielded 68,374 bytes with LF, so further source compaction is needed to fit the 65,536-byte upload limit.

## Correctness checks

The AddressSanitizer and UndefinedBehaviorSanitizer build matched exhaustive enumeration on 128 random neighborhoods of 5–8 agents. The DP found the linearized optimum in all 85 feasible neighborhoods and returned no order for the other 43. A targeted test fixes an agent at position 2 so that neither single-agent relocation can create the desired adjacency. The joint repair keeps that fixed position, creates the adjacency and improves the original score.

## Replay

From `routing/research_v19`, use these commands to rebuild and run the annealing comparison on the 48-input suite. Local routes and scores can vary with hardware and timing. The development-run sources and CSV are included for comparison. The development inputs are in the original workspace under `dev/`.

```sh
python3 generate_fresh.py
clang++ -std=c++20 -O3 ../../local_scorer.cpp -o score
python3 build_forced_join.py --anneal
J=5 python3 bench.py forced_replay fresh 1.40 24 12345,67890 forced_control forced_anneal
clang++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all \
    check_forced_join.cpp -o check_forced_join
./check_forced_join
```

For the full-budget comparison, generate the second input suite and run the release-timed builds. The seed offset is distinct from the short-budget suite. The Windows timer branch passed a Clang syntax check. The judge compiler and hardware were unavailable.

```sh
python3 generate_fresh.py --output forced_holdout_inputs --seed-offset 19291237
python3 build_forced_join.py --full
J=6 python3 bench.py forced_full_replay forced_holdout_inputs full 24 12345 release17 forced_full
```
