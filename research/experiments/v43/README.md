# Reproducing v43

Use the repository root. All variants share the graph, score and feasibility logic of [original v38](../../sources/solver_v50.cpp). A hash check in pack.py locks that source. The designated v36d control and the exact original submission are compiled from versions. Use at most half the physical cores. The original machine had 18. The runner checks for other CPU-intensive jobs, waits and repeats affected blocks. Keep compilation and other timing runs separate.

## Judge data

The two v42b scorecards in [reported.txt](reported.txt) came from [G++23](https://codeforces.com/contest/2291/submission/402536336) and [G++20](https://codeforces.com/contest/2291/submission/402536343). The displayed sources each matched the 64,233 characters of the local form without its final newline, with a 32-bit rolling checksum of 1,611,910,843 and multiplier 31. The importer checks the records and prints comparisons. The ledger already contains both runs.

```bash
D=research/experiments/v43
B=bin/v43_study
R=research/results/v43
mkdir -p "$B" "$R"
python3 "$D"/official.py
bash "$D"/compile.sh v38_original v36d scorer
python3 research/tools/cf_local.py generate "$B"/dev --seed 434677637 --siblings 4 -j 7
python3 research/tools/cf_local.py generate "$B"/test --seed 431093839 --siblings 4 -j 7
```

## Screens and checks

The parameter after the worker count selects sibling draws. Here 1 selects the first draw, −2 the last two draws, 101 the draw with index 1, and 0 the entire set. The first two screens deliberately reuse draw 0. They have independent timing and control runs. The final panel uses a new seed. The CSV label controls resume behavior. Use new labels and output folders to repeat a measurement from scratch. The comparison logs and per-profile breakdowns can also be regenerated from existing CSVs with report.py.

```bash
python3 "$D"/pop.py
python3 "$D"/price.py
bash "$D"/compile.sh price pop
python3 "$D"/panel.py diversify "$B"/dev 2.0 8 1 v38_original v36d pop pop:POP_COUNT=2,POP_HEAT=.20,POP_BEGIN=.48,POP_CROSS=64,POP_REPLACE=.6 pop:POP_COUNT=4,POP_BEGIN=.1,POP_HEAT=.05,POP_REPLACE=.85,POP_CROSS=0,POP_END=.76 price price:P_LIVE=.26,P_ANCHOR=0,P_STEP=.24 price:P_LIVE=.85,P_ANCHOR=1.3,P_STEP=.19
bash "$D"/screen2.sh
bash "$D"/screen3.sh
bash "$D"/screen4.sh
python3 "$D"/screens.py >"$R"/screens.log
bash "$D"/precheck.sh
bash "$D"/freeze.sh
bash "$D"/gnu_check.sh
bash "$D"/lift.sh >"$R"/lift.log
bash "$D"/exact.sh release >"$R"/small.log
bash "$D"/final.sh
python3 "$D"/report.py fresh shadow slope
python3 "$D"/diagnose.py fresh shadow slope >"$R"/diagnostic.log
python3 "$D"/render.py
python3 "$D"/audit.py >"$R"/audit.log
```

The setup uses native g++ (Apple Clang 21) in C++23 mode. The GNU check uses the locally cached Linux x86-64 GCC 13.2 image offline. A syntax check forces the Windows timing branch. All timed outputs pass through a separate copy of the unchanged local scorer. The runner assigns zero to failures and timeouts. There is no submission code.

## Identifying the builds

* The development labels are defined in [screens.py](screens.py). The selected assignment variant is bids. Its link placement factor is 0.22, displacement weight 0.2, refresh interval 0.25, temperature multiplier 0.045, damping offset 0.05 and endpoint update weight 0.8. Current links receive a 0.08-unit discount during repricing. The primary and release files are identical. Freeze checks them byte for byte against versions/compact/v43.cpp and research/sources/unreleased/solver_v43.cpp. The bridge file is an experimental ejection variant used in oracle tests.
* The three optional CSV counters for the population variant record switches, clones and accepted interval crossovers. The ejection variant uses them for calls into the existing chain routine, walk iterations and accepted moves. Its second diagnostic line records ejection trials, commits, commits with at least one displacement and total committed displacements. The frozen binary contains none of these diagnostics.
* For the final comparisons, release means compact v43. Both original v38 repeats use its default seed of 12345. The repeat sets the common time limit or default seed explicitly. Siblings are kept together in each of 20,000 paired bootstrap resamples. Every total is scaled to 25 cases. The 25 archived cases are reused at default time. The separate 60-case unplanted test set used seed 363653383 with six sizes per family, as described in [the generator notes](../v36/slope.meta).
