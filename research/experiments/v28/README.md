# Reproducing the v28 routing experiments

Start in the extracted archive root. The shortlist is in versions. Readable sources, deltas, generators and validation programs are included. The experiment assumes macOS, Python 3.10 or newer and a compiler that supports C++20. The local g++ command used Apple Clang 21. The scripts use /tmp/ic28 for executables and scratch data. Use an isolated run and preserve the original archive before regenerating data.

## Check the saved results

```bash
shasum -a 256 -c SHA256SUMS
cd research/experiments/v28
bash replay.sh
```

This reconstructs all four candidate submissions from the readable v27b, checks the source bytes, compares the early holes arm with v28b, recompiles the scorer and rescores the saved outputs. The script checks 225 scaling and 225 repeated-trial permutations, then regenerates the final fresh set and scores all 100 orders in orders_final and 50 follow-up orders in held_d. A log containing long runs is a measurement of the algorithm outside competition limits. The contest files contain no enlarged default timer.

## Run new trials

From the same directory, use `bash replay.sh run` for a new timed pass. The command reruns the diagnostic with the longer time limit and the repeated trials. Regeneration takes several minutes. Close competing CPU work first. Timed results will change. The replay of archived orders checks exact results separately. Raw diagnostic orders and official outputs are distinct. The private contest inputs are unavailable.

- posted.txt contains the supplied test time, memory and points in test order. audit.py checks the official rows by decimal arithmetic and writes the case comparison. transfer.py compares v27b minus v26b with the earlier modeled differences.
- final.sh builds v28 and the holes variant. final_b.sh builds the same holes variant under the name v28b. The compact C++ files match byte for byte. run_b.sh runs final_b.sh and validates the experimental parent recombination. final_c.sh checks the two-trajectory build. test_d.sh checks the reduced version. All four production builds omit the parent inheritance experiment.
- standard.csv, standard_b.csv, standard_c.csv and standard_d.csv are the four sets of local default-time measurements. Every row includes solver output hashes and resource usage. orders, orders_b, orders_c and orders_d contain the exact permutations.
- confirm.csv and confirm_b.csv are generated with distinct random seeds. pool.py prefixes the second set of unplanted filenames with the generator seed because the filenames repeat. compare.py groups all six modeled siblings by profile when computing uncertainty. The mixed set weights cases equally. Each measure is scaled to 25 tests.
- scale.py runs one long trajectory, four shorter ones and four quarter-length ones on each local holdout. counts.py reports the typical single run as the arithmetic mean and best-of-four by scoring the four candidate routes. repeats.py uses the production timer, in three seed groups with v27b, v28, v28b within each group.
- holdout.sh runs the full unmodified time budget on one more fresh set of 25 generated inputs. The final input generator uses one independent random seed per profile. Its version and settings are in fresh_final.py. The v28d follow-up reuses these same inputs with an independently timed v27b baseline. combination.py and combined_d.py first average repetitions on each input, then weigh the two datasets equally. The bootstrap draws profile indices, keeping both inputs at an index together.
- To rerun the direct counts after the tests, use `export BINDIR=/tmp/ic28` followed by `python3 mechanism.py`. The diagnostic inserts counters in a separate build. A record increase measures a step within one trajectory. No counter in this experiment can assign a causal score gain to an operator.

## Development screens

To regenerate development sets before running e.g. `bash s7.sh`, use the following commands from this directory. Groups 1 through 14 are alternative settings tested during development. Their inputs overlap.

```bash
export BINDIR=/tmp/ic28
bash setup.sh
python3 pack.py
g++ -O3 -std=c++20 -march=native compact.cpp -o "$BINDIR/v28"
for v in 26 27; do
 (
  cd "../v$v"
  export BINDIR="/tmp/ic$v"
  mkdir -p "$BINDIR"
  python3 fresh.py
  python3 shift.py "$v" 8
  if [ "$v" = 26 ]; then python3 axes.py 26266 6; else python3 axes.py 27277 6; fi
 )
done
```

The development log lists group, settings, number of cases, delta vs v20, delta vs v27b, standard error, delta on the modeled subset, wins and losses. Groups 13 and 14 have their own log13 and log14. crossbench.py compares exact successor inheritance with the older interval splice on the archived parent pairs. Running it anew requires initial default orders under /tmp/ic28/orders.

The competition files are standalone. Compile them one at a time. Only run a diagnostic timer override locally.
