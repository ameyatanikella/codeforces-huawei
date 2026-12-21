# Reproducing the v33 experiments

The folders reproduce the project layout. Work on a copy of the extracted archive. The original measurements used Python 3, Apple Clang with C++20 and native optimization, and up to eight workers. Commands below assume Bash and a compiler available as g++. The production harness uses POSIX process and resource accounting. Validation scripts for assembly and Windows syntax use Apple Clang and macOS sed conventions.

## Verify the saved evidence

Run the following from the archive root. The scorer checks every saved default-time permutation, and replay regenerates the 50 additional modeled inputs from their seeds. A scratch directory under /tmp holds the temporary binary and regenerated inputs.

```bash
shasum -a 256 -c SHA256SUMS > /dev/null
cd research/experiments/v33
unset BINDIR
bash replay.sh
```

The replay checks the readable v27b baseline and rebuilds each variant from that file. It byte-compares both the submission and readable versions. It verifies each order hash and checks the scorer's validity, points, gain, risk and integer cost against the original record. It also checks the affine insertion identity and the cost accounting identity, and recalculates the statistical summaries. Short runs stored measurements only. Their individual orders cannot be replayed from those CSVs.

## Repeat the timed comparison

Use a separate extracted copy because this overwrites regenerated logs and results. The optional run mode first verifies saved results and then uses /tmp/ic33 for full validation and timings. Make sure no other job is using that path. Runs are time dependent, even on identical inputs with the same seed. Use the paired control from the same run.

```bash
bash replay.sh run
```

The three standard runs each compare v20, v27b and one candidate. The extra full-time run directly compares v27b, v33b and v33c on two new sets of 25 profiles. It omits v20 to spend the time on the two candidates and their common baseline. The 18-second watchdog lets the harness record an overrun. The separate under_5s field measures compliance with the contest limit locally.

## Repeat development only

The following commands start in research/experiments/v33. This stage samples partly overlapping development profiles. The parameter screens are exploratory and must stay out of the independent test set.

```bash
cd ../v27
export BINDIR=/tmp/ic27
python3 fresh.py
python3 freshfast.py
python3 shift.py 27 8
cd ../v33
export BINDIR=/tmp/ic33
bash setup.sh
bash diag.sh
python3 view.py
python3 sample.py
python3 probes.py
for n in {1..12}; do bash "s$n.sh"; done
```

Each numbered shell script states the test arms and time budget. The files b1.py through b12.py generate the lab builds from base.cpp. The files log1 through log12 show the arm, number of cases, changes against v20 and v27b per 25 cases, standard error against v27b, change on modeled profiles, wins and losses, and contributions from quality, cost and risk. Screen 9 adds separate summaries. Parameters live only in the lab builds. The submission builds use fixed choices.

## Evidence map

- The three diff files isolate every change relative to v27b. The `versions` directory contains the size-limited submissions. Read the corresponding files in `research/sources` for review.
- The standard CSVs hold the three standard default-time runs. The external CSV holds all 150 fresh default-time results. Files under orders, ordersB, ordersC and external are saved permutations. The CSV timestamps are durations in seconds.
- The two confirm CSVs store the independent reduced-time comparisons. The evaluation script separates the generator groups. The summary CSV reports paired differences grouped by generator profile. The standard, external and full rows overlap. Never sum those rows.
- The diag CSV records annealing statistics. The projection CSV records an offline experiment on temporary orders. Its scores cannot be added to the production scores.
- Validation logs record move checks, sanitizer smoke tests and small exact cases. The affine and cost audits independently check integer arithmetic.
- The standard inputs are synthetic. The files in research_shadow are generator parameters and target sizes. No hidden judge inputs or outputs were used.

The ceiling script builds a separate executable for numerical analysis. It uses a minimum-cost assignment and a directed pairwise lower bound. The ceiling CSV compares both relaxations against the saved v27b orders in ordersC. The separate test_ceiling script compares the resulting bounds to exhaustive search on small instances. Neither executable is part of the submission.
