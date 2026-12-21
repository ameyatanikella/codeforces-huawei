# V19 routing experiments

The follow-on algorithm is documented in [forced_join_notes.md](forced_join_notes.md).

Keep V17 as the submission. The strongest V19 candidate, which retries a rejected directed join with a one-agent block, improved the full-budget holdout by **0.0320%**. The paired interval includes zero. The best score in the official results file is V17's **907.4861095249** across 25 tests. Reaching 914 requires another **6.5139 points**, or **0.7178%**.

## Full-budget holdout

| Candidate | Local score sum | Change versus V17 | Paired 95% interval | Wins / losses / ties |
| --- | ---: | ---: | ---: | ---: |
| V17 submission | 1958.867835 | — | — | — |
| Experiment 2, ARM=8 | 1959.083196 | +0.0110% | −0.0465% to +0.0646% | 24 / 23 / 1 |
| Experiment 3, ARM=4 | 1959.081178 | +0.0109% | −0.0509% to +0.0761% | 28 / 20 / 0 |
| Experiment 4, ARM=2 | 1959.494726 | +0.0320% | −0.0217% to +0.0888% | 24 / 24 / 0 |

Each candidate and the compact V17 submission ran on the same 24 hard and 24 planted inputs, with seed 12345, the normal 4.55-second target and six concurrent workers on Apple Silicon. The retraction candidate gained +0.0407% on hard inputs and +0.0236% on planted inputs. The paired intervals resample instances within each family and reflect this synthetic holdout. They do not measure run-to-run or judge uncertainty. All 192 routes passed the independent scorer. No V19 candidate was submitted to the judge.

## Development screens

| Experiment | Strongest active setting | Matched inputs | Change versus V17 | Paired 95% interval |
| --- | --- | ---: | ---: | ---: |
| 1 | Combined ranking and proposal changes, ARM=3 | 24 | −0.0174% | −0.0969% to +0.0582% |
| 2 | Reheat with soft windows, then stronger late cooling, ARM=8 | 24 | +0.0510% | −0.0187% to +0.1293% |
| 3 | Choose a weak link as the cut for directed block moves, ARM=4 | 48 | +0.0339% | −0.0289% to +0.0996% |
| 4 | Retry a rejected directed move with a one-agent block, ARM=2 | 24 | +0.0244% | −0.0468% to +0.0940% |

All screens used two solver seeds per input. Experiment 4 ran at 0.75 process CPU seconds per run. Its three other settings widened and tightened the positional window cap while increasing the penalty for larger violations, chose weak links for cuts, or introduced soft windows in the reheat pass with stronger late cooling. Their aggregate changes were −0.1176%, +0.0029% and −0.0524%, respectively. Combining all four gave −0.0040%. The disabled experiment 4 build gave −0.0552%. In screens 1–3, the byte-identical V17 repeat ranged from −0.0112% to +0.0266%, illustrating the score variation from time-limited search.

## Verification

The scorer accepted every route in the 336-run experiment 4 screen. AddressSanitizer and UndefinedBehaviorSanitizer reported no errors in an additional 40 runs on eight holdout inputs across the five active settings. A focused check sampled 200,000 proposals on synthetic routes of size 5 through 500. All 108,930 successful retractions preserved the requested directed join and matched full cost, gain and risk recomputation. Clang warned about a constant logical operand after specializing experiment 2. The build completed.

## Replay

Use `sh routing/research_v19/replay.sh` from the extracted archive. It regenerates the 48 holdout inputs from the two manifests with seed offset 91949117, builds the three candidates with their settings fixed at compile time, then compares them with the compact V17 submission. It writes a new CSV, `replay.csv`, in this directory. Python 3.10+ and a C++20 compiler are required. Timing and scores can vary with machine load. The earlier development input files are in the workspace under `dev/`. The archived development CSVs preserve the paired measurements.

To repeat the focused check, run `clang++ -std=c++20 -O2 check_retract.cpp -o check_retract && ./check_retract` from this directory.
