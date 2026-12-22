# v34 benchmark and experiment source

The project root contains the compact submissions in versions and the supplied local scorer in scorer. The readable baseline and candidate are in research/sources. Start in a separate extracted copy. A replay will rewrite the derived CSVs in that copy.

## Verify the frozen study

From the extracted archive root run

```bash
shasum -a 256 -c SHA256SUMS > /dev/null
cd research/experiments/v34
export BINDIR=$(mktemp -d /tmp/v34-review.XXXXXXXX)
shasum -a 256 -c freeze.sha256
python3 pack.py
cmp compact.cpp ../../../versions/compact/v34.cpp
cmp release.cpp ../../sources/solver_v40.cpp
python3 audit.py
python3 stats.py trial_fair normal_fair
cmp comparison.csv ../../results/scorecards/v34_comparison.csv
cmp holdout.csv ../../results/scorecards/v34_holdout.csv
python3 bench_test.py
g++ -O2 -std=c++17 ../../../scorer/local_scorer.cpp -o "$BINDIR/score"
python3 panels.py 1 2
ORDERS=orders python3 verify.py
```

This rebuilds the candidate and the input cases from source. verify.py checks every input and permutation against the recorded SHA-256 values, rechecks every solution with independent integer arithmetic, then calls the supplied scorer again for v34. The captured run used Python 3.14.7 on macOS ARM64. If Python changes random sampling behavior, a hash mismatch will prevent accidental rescoring on different inputs.

## Evaluate a future solver

Use a fresh stream number for each independent evaluation. Reusing a number reproduces the input generation parameters and seeds. The following example assumes a new solver called v35.cpp, provided by the experimenter. The destination must be a new directory.

```bash
python3 bench_candidate.py ../../../versions/compact/v35.cpp 1 /tmp/routing-evaluation-35
```

The runner compiles the candidate, v20, v27b and the supplied scorer. It runs 100 inputs at two seconds and 50 using solver defaults. Every input is also solved by a second v27b run using a different RNG seed. It records hashes, outputs, per-case results, profile bootstrap estimates and independent validity checks. The historical v33 controls were specific to the v34 investigation. The new runner omits them. The runner expects one standalone .cpp file with support for ROUTE_TL in seconds. The full-time pass clears ROUTE_TL and ROUTE_RNG for the candidate. Avoid other CPU-intensive jobs. Set WORKERS to at most half the physical cores and no more than eight. POSIX process accounting is required. Use --prepare-only to stage files without compiling and timing them. See gate.md for the interpretation of results. Future candidates must use new seeds.

## Reproduce the v34 research runs

Use another extracted copy. The timing scripts overwrite their CSVs. Run from research/experiments/v34. The build check uses macOS sed and Apple Clang assembly conventions. Windows syntax tests require Clang's Microsoft extensions.

```bash
export BINDIR=$(mktemp -d /tmp/v34-run.XXXXXXXX)
mkdir -p ../../../bin
bash setup.sh
python3 run.py baseline dev 2 v20,v27b,repeat
python3 audit.py
python3 probe.py loop
python3 measure.py p1 loop .2 5,6,6,3,.23 3,8,8,1,.32 9,5,5,1,.55 4,10,7,0,.16
bash runG.sh
bash runL.sh
bash runN.sh
bash build.sh
bash challenge.sh
bash validate.sh
python3 verify.py
python3 factorial.py
```

Do not mix retry records from earlier runs into new timings. Use an empty directory for generated outputs and move any preexisting *_retry.csv files out of the research copy before running the timed scripts. The original v34 evaluation had one interrupted development block and no retries in either holdout panel. Replaying the original study only needs the first set of commands above.

## Data guide

- history.csv shows seven historical comparisons plus two extended v33 comparisons. Each row pairs a candidate with its own control, with the GNU G++20 judge score used for v25.
- The three manifest files describe all 200 inputs. Profiles are historical size estimates. The generator labels are legacy, alt, free and chain. The test and full panels have independent seeds and share no input bytes with development.
- p1.csv contains cyclic transfer probes. gs.csv, ls1.csv and ns.csv contain the exploratory penalty, delayed acceptance and combined screens. The fair suffix denotes matched runs after the interruption check. Columns in screen.py output are arm, count, delta, quality, cost, risk, standard error, wins/losses/ties and per-group estimates.
- trial and normal are the frozen reduced-time and default-time panels. comparison.csv shows estimates on a 25-test scale. delta_two_controls compares with the mean of the two v27b runs. min_leave_one_out is the worst result after dropping one profile and rescaling. holdout.csv contains the individual results. Positive quality, cost and risk entries are improvements.
- factor.csv holds a separate development experiment with a deterministic iteration clock. Mask 0 uses neither mechanism, 1 uses temporary link penalties, 2 uses delayed acceptance and 3 uses both. Each quartet must match the recorded fork hash and iteration count. These experiments stop at annealing exit.
- sanitize.csv contains smoke tests and instrumented checks. Mode 0 checks the compact candidate. Mode 1 checks the normal update period with extra assertions. Mode 2 shortens the mark period. Mode 3 also forces an early exit during active penalties. oracle.csv records the small exhaustive comparisons.
