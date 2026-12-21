# Judge analysis through v34

Use Python 3.10 or later with the standard library. In this directory run

```sh
python3 report.py
python3 verify.py
```

The first command imports analyze.py, regenerates the CSV tables from inputs and writes stats.md in this directory. The second verifies the input manifest and independently checks the results, including the rankings without pruning and the flip probabilities by subset counting. Do not use Python optimization flags, which disable assertions.

This is a frozen analysis of one ledger. The narrative and checks describe this snapshot. Adding runs requires reviewing the cohorts, tables and prose. No solver or network access is needed. The calculations use no hidden judge input files.

## Included files

- inputs contains copies from research/results, plus trial_fair.csv, normal_fair.csv and their test and full manifests from research/experiments/v34. The two local runs pair arms by profile and group. Distinct case hashes are checked using the input manifests.
- runs.csv, paired.csv and other_pairs.csv cover the leaderboard, 13 comparisons with v27b and matched controls. All p-values are two-sided. Holm corrections are calculated separately for each family of 13 tests.
- post_by_test.csv averages version changes within each test before comparison. by_test.csv uses all observed records for historical maxima.
- sizes.csv and concentration.csv separate estimated size groups and groups selected by their scores. sensitivity.csv lists winners under exhaustive test omissions.
- profiles.csv and benchmark.csv compare saved synthetic results with judge changes. local_check.csv checks v34 against the compact holdout export. The MAE benchmark uses zero change per test. Control seed changes are sensitivity checks.
- SHA256SUMS covers all input snapshots. Python versions may differ in the last floating-point digits.
