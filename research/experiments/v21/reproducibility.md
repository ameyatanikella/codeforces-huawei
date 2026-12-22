## Reproducing the comparison

All paths in this note are relative to the project root or to the unzipped evidence directory. The submission is `versions/compact/v21.cpp`. The readable source is `research/sources/solver_v20.cpp`. They use standard C++20 and the same search logic. Compiling on the target toolchain remains advisable.

```sh
g++ -O3 -march=native -std=c++20 -Wall versions/compact/v21.cpp -o solver21
g++ -O2 -std=c++17 scorer/local_scorer.cpp -o score21
./solver21 < research/tests/ex/ex1.in > example21.out
./score21 research/tests/ex/ex1.in example21.out
cd research/experiments/v21
python3 calibrate.py
python3 report.py blind.csv stress.csv full.csv
python3 audit.py blind.csv blind
WORKERS=2 bash replay-final.sh
```

Use `bash replay-final.sh smoke` for just compilation, sample scoring, byte parity and exhaustive checks. The full script regenerates the blind inputs and interleaves the two solvers, preserving the original measurements. Set WORKERS to at most half the physical core count. The recorded run used eight workers on 18 physical cores. Python versions and timer jitter can change synthetic inputs or the last search iteration. The benchmark supplies ROUTE_TL=2 and ROUTE_RNG=12345. With those unset, the solver uses its normal contest clock and seed 12345. The default targets 4.75 s CPU with a 4.92 s elapsed-time guard. Clock checks occur at intervals, so this leaves limited margin.

The original calibration runs are in `replay.csv`. The per-version predictions are in `calibration.csv`. The predictor in `audit.py` reads a new paired result with v20 as the control, including two-digit scenario numbers in the filenames. It anchors each relative improvement to the recorded v20 score for that scenario. `blind_paired_v21.csv` has the input-by-input breakdown. The archive includes the generator, its scenario parameters, the scorer, both solver versions, the final build scripts, the oracle tests and the recorded comparisons. The development scripts are retained as experimental records. Some rely on additional project directories. Only the final comparison is designed to run from this archive alone. It does not include third-party PDFs or the large generated inputs.

Experiments 1–17 were screens on reusable development cases. In round 5 a precedence test was corrected. Only `fix5.csv` counts for that round. The `v21` arm in rounds 14–18 and `freeze1/` refers to the first candidate. The `rank` arm in round 18 is the readable final candidate. That round used a new solver seed on familiar instances. The final `blind.csv` is the test of the compact build on unseen inputs. The 25 default-clock cases and the stress tests measure behavior under different conditions. Do not add those gains to the blind result. All estimates concern a 25-case equivalent. The actual 100 final cases remain unseen.
