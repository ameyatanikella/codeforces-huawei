# Reproducing the 930 research experiments

These are private research probes, not submission candidates. The subset-repair sources exceed the contest source-size limit. No production solver was changed.

Run from this directory on a system with Python 3 and a C++17 compiler:

```sh
sh build.sh
python3 -I scripts/pilot.py
python3 -I scripts/subset_pilot.py
python3 -I scripts/targeted_pilot.py
```

Run the budget pilot first: it generates the 20 shared instances. The two subset scripts reuse those inputs. Each script runs solver processes sequentially and randomizes arm order. Each solver uses RNG seed 12345 and a 1.1-second internal wall budget. All source and generator parameters are included. Results written under `run` are newly generated; the observed results of this investigation are preserved under `results`.

The build script validates the uncapped Pareto repair against brute force with ASan/UBSan. Expected result: 60 cases, 172800 enumerated permutations, PASS. Timed subset probes cap each state's nondominated labels at six; this sacrifices neighborhood optimality. A winning reconstruction is independently checked for exact full cost, gain/risk and structural validity before acceptance.

`SUBSET=0` uses the existing DP-neighborhood phase; `SUBSET=1` substitutes the experiment. The random version selects up to ten equal-length fragments of length 1–3. The guided version selects up to ten single agents using directed insertion preferences. Thus the group-selection comparison is confounded with fragment length and different timed incumbents. It is evidence for further investigation, not a controlled attribution or confirmed improvement.

`DIAG_MU=-1` restores the original hard-budget delta rule in the budget probe. Values 1 and 10 use the soft excess-cost penalties described in the report. Feasible incumbent tracking remains active in all modes. The reported budget-rejection fraction covers instrumented phase-1 delta calls, including temperature estimation and polish, rather than only legal moves.

Timing trajectories will vary by machine/load. Compilation and sanitizer verification overlapped the earliest random-subset screen in the recorded run; use sequential completion of build.sh before running fresh benchmarks. The supplied CSV totals are not official scores. The targeted screen's small gain was not confirmed on a holdout or repeat.

`reference/solver_v3_1.cpp` is the unchanged baseline, SHA-256 ba40a8e9270ca02fc467da65551ee33659e3e5d6b3218b867cd4d4e55ff5752d. Raw official results are copied for provenance. The G++23 run has only 24 tests.

`results/summary.json` describes the screens. Its cross-instance standard errors are descriptive; they do not estimate same-instance timing noise. All 140 timed outputs were scorer-valid. Validation text and source hashes are in `results/validation.json`.
