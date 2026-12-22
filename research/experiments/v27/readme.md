# Reproducing the v27 comparison

Start in an extracted copy. Keep the original evidence archive unchanged. The submission candidates are versions/compact/v27.cpp and versions/compact/v27b.cpp. The readable versions are research/sources/solver_v27.cpp and research/sources/solver_v28.cpp. The v26b control is the submitted solver associated with the 911.5375963054 result. The results directory contains the official log and the report.

## Check the saved evidence

The commands below assume macOS, Python 3.10 or newer and a C++ compiler supporting C++20. Apple Clang 21 was used for the experiments. The replay script assumes the scratch directory /tmp/ic27 is available. Running the timing scripts again replaces local copies of the CSV files. Use a separate extracted copy for reruns.

```bash
shasum -a 256 -c SHA256SUMS
cd research/experiments/v27
bash replay.sh
```

The script rebuilds the compact file from the v26b source, compares the saved C++ sources, checks both batches of 75 saved orders with the scorer and prints joint statistics. Add the argument `run` to regenerate the confirmation and default-time runs. The scripts compile before timing. Run one timing experiment at a time. Time-based annealing produces different permutations across runs even at the same random seed. Full timing uses a POSIX host. The assembly-normalization step and Windows syntax check use Apple Clang flags.

## Development inputs

From the v27 experiment directory, regenerate the earlier development pools once if needed.

```bash
export BINDIR=/tmp/ic27
bash setup.sh
for v in 25 26; do
 (
  cd "../v$v"
  export BINDIR="/tmp/ic$v"
  python3 fresh.py
  python3 shift.py "$v" 8
  if [ "$v" = 25 ]; then python3 axes.py 25255 6; else python3 axes.py 26266 6; fi
 )
done
```

Use 25255 for the v25 axes seed and 26266 for v26. Run individual groups with `bash s7.sh`, for example. Groups 14 through 16 require the v27 executable. Group 2 contains the discarded sign error and is retained solely to make the correction traceable. Group 13 supersedes it. Group 12 and group 14 use 55 cases from the second pool. Other groups use 35 cases. Workloads are development screens and overlap.

## Additional checks

- audit.py records the 25 GNU G++20 lines from posted.txt. It verifies an existing v26b entry if present. transfer.py measures how well the previous estimated changes carried over to the judge.
- compiler.sh builds the control and local assembly versions. Running standards.py afterward produces the paired iteration counts. This compares local language modes only.
- check_regret.py tests the exact free-order formula. joint_check.py tests the shared-prefix inequality. bounds.sh computes assignment upper estimates for the 25 default inputs. It reads the orders from /tmp/ic27/orders after a full replay. To use only the saved orders, copy the included orders folder into a fresh /tmp/ic27 directory.
- mechanism.sh rebuilds a diagnostic copy of the v27 solver and counts admissions, failed repairs and improvements on development instances. The submitted binary does not print these.
- Columns in development.log are file abbreviation, settings, number of cases, difference vs v20, difference vs v26b, standard error vs v26b, modeled difference vs v26b, wins and losses. Differences in that log are scaled to 25. The QG, C and R columns of confirm.log are mean changes in log units times 100. The paired logs convert the factors into additive point contributions.

## Faster follow-up

The second candidate is versions/compact/v27b.cpp. It uses the v27 search with optimized state updates. The packfast.py script generates the compact version and its readable counterpart from release.cpp. The full replay also runs fast.sh for the second confirmation. Use the ordersfast folder and standardfast.csv for its 75 saved orders. statsfast.log reports differences relative to v27b as the last arm. The followup.log file stores groups 14 through 16, after the first candidate was fixed.

To rerun the speed diagnostics, prepare the two development pools, run compiler.sh and standards.py to create the reference throughput binary, and then run the following commands.

```bash
export BINDIR=/tmp/ic27
LOG=1 python3 speed.py
python3 speedcheck.py
python3 equalwork.py
```

The speed labels st20 and bfast compare the v26b main loop and an experimental faster version that also strips the unused precedence repair. The labels newt and newfast compare v27 and v27b, both with an iteration counter. The deterministic clock in equalwork.py is a diagnostic substitute only. The submissions use real elapsed time.
