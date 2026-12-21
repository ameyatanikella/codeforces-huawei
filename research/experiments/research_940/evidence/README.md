# Reproduction and evidence

All results are synthetic local screens, not official submissions. Keep v3.1.

The exact executed scripts retain absolute paths to /tmp/routing_direction_940 and /Users/ameya/Downloads/files/routing. To replay elsewhere, change the w/root path assignments and the baseline path in the builders. The source snapshots are also supplied, so the binaries can be rebuilt directly without patching the builders.

1. Compile baseline_snapshot.cpp as baseline, experiment.cpp as experiment, dual_experiment.cpp as dual_experiment, cost_experiment.cpp as cost_experiment. Use c++ -std=c++17 -O2 SOURCE -o BINARY.
2. Compile local_scorer.cpp as local_scorer.
3. Generate each development input with python3 -I gen_param.py FAMILY_REP.in 500 SEED [family arguments from configs.json], with SEED=940100+REP. For validation use seeds 940200+REP and prefix the input name with holdout_. The generator is deterministic; input files are omitted to keep this archive compact.
4. Set the paths in screen.py, dual_screen.py, cost_screen.py or holdout.py, then run the desired screen. holdout.py generates its own fresh inputs first. All runners include disabled-feature controls and validate each output with the supplied scorer. They do not run solver processes concurrently.
5. analyze.py calculates paired totals; holdout_uncertainty.json records a bootstrap over input clusters, not independent individual solver runs.
6. Verification programs: verify.cpp, cost_verify.cpp, dual_verify.cpp, bound_verify.cpp. Compile with -O1 -g -fsanitize=address,undefined. Their includes refer to supplied source snapshots. dual_verify_source.cpp and bound_probe.cpp are included directly; their build scripts document instrumentation.
7. probe_run.py runs bound_probe on the first-RNG baseline validation routes and writes bounds.csv. It does not change the solver or prune its search.

Modes: ROUTE_NEW_BLOCK=0.20 enables separated blocks in experiment; ROUTE_RESTARTS=3 enables its three cooling periods. ROUTE_CANDIDATES selects 0=disabled, 1=closure-only, 2=dual, 3=raw/dual mixture, 4=cost eta1, 5=raw/cost mixture, 6=cost eta0.25. Modes 4-6 require cost_experiment. These programs default to disabled experimental features.

Wall-clock stopping is nondeterministic. Reproducing a score exactly is not expected. Development runs are exploratory; minor verifier compilation overlapped some development cases. The independent validation did not have research-launched concurrent compilation or benchmark tasks.

The archive contains saved output permutations, all per-run score/time CSVs, metadata, generator/scorer and solver source snapshots. SHA256SUMS.json covers its members except itself.
