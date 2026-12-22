# Local Codeforces benchmark for 2291A

Run these commands from the project root. Python 3.10 or newer, a C++ compiler and a POSIX host with wait4 are needed. No third-party Python packages, contest account or network connection are required by the native benchmark. Keep other CPU-intensive work stopped while timing.

## Compare releases on fresh cases

```sh
python3 research/tools/cf_local.py probe --std 20 --reps 3
python3 research/tools/cf_local.py run v37 --tag trial01 --std 20 --siblings 1
python3 research/tools/cf_local.py verify trial01
python3 research/tools/cf_local.py compare trial01 --baseline v36d --arms v37 --output bin/cf_local/trial01
```

The first sim run will calibrate automatically if needed. New runs compare against **v36d** by default and retain v20 and v27b as secondary controls. A saved panel without v36d uses v27b when present. Pass `--baseline` to request a different reference. The solver seed stays at the default unless explicitly requested. Omit the input seed to get a fresh one, printed at generation and saved in the manifest. Choose a new tag for each run. Use a bare version name or a path ending in .cpp as a candidate. Use `--siblings 4` to generate 100 cases. Each of 25 scenarios draws four new instances of the same size from its distribution, matching the [contest format](https://codeforces.com/contest/2291/problems). A 100-case total is displayed alongside one quarter of that total. All scores come directly from the unmodified contest scorer.

There are two v20 builds in this workspace. The automatic `v20` control always uses [versions/compact/v20.cpp](../../../versions/compact/v20.cpp). Request `v20cf` as another arm when reproducing the historical v20 result. That label points to [the earlier submitted version](../../sources/unreleased/solver_v20_submit.cpp), with a different time allowance. [Source identification](../../experiments/cf_local/identities.md) explains how the training columns were reconciled. A positive difference versus `v36d` is the primary measure of an improvement. Use the selected family mix for confirmatory work, and `--suite legacy` for a second distribution.

For a controlled comparison on exactly the same inputs, use one directory, one shuffle seed and the same compiler mode.

```sh
python3 research/tools/cf_local.py generate bin/cf_local/cases/demo --siblings 4 --seed 670123
python3 research/tools/cf_local.py check bin/cf_local/cases/demo --deep
python3 research/tools/cf_local.py run v37 --inputs bin/cf_local/cases/demo --std 20 --tag demo20
python3 research/tools/cf_local.py run v37 --inputs bin/cf_local/cases/demo --std 23 --tag demo23
python3 research/tools/cf_local.py summary demo23 --baseline v36d
python3 research/tools/cf_local.py verify demo23 --std 23
```

Compare pools only across disjoint input sets. `compare` checks hashes and rejects duplicate cases. Its 95% bootstrap interval resamples whole profiles after averaging over their siblings. This is a measure of sensitivity to the mix of profiles. It does not account for error in the synthetic scenarios or predict a range for a future official run. The gain, cost and risk contributions use a logarithmic mean so that they add to the change in points. If either solution fails, the entire difference for that pair goes to the failure column. All failures remain in the totals.

## Compare individual rows with Codeforces

```sh
python3 research/tools/cf_local.py report trial01 v36d --history v36d_g20
python3 research/tools/cf_local.py report trial01 v37 --history v37_g20
```

The results view prints each case in the familiar Codeforces format. Time uses whole milliseconds from simulated CPU in sim mode or actual CPU in release mode. Memory is the local peak RSS in whole MiB. For 100 inputs, each of the four panels lists its own 25 cases. Use `--panel 2` to isolate the second one. The historical comparison averages the selected siblings for each profile, then prints the signed errors, MAE and RMSE. Use the matched generated suite for this view. The file order of an arbitrary 25-file directory has no natural correspondence to the judge cases.

The optional `--history` accepts a name from [official_results.csv](../../results/official_results.csv) or a text file with 25 pasted OK rows. This comparison is read-only. It does not change the generator or add a result to the official history. Invalid, missing, duplicate or inconsistent reference rows are rejected.

## Run actual GNU compilers on the Mac

When Docker Desktop is running, use the two locally cached x86-64 images together. They contain Linux GCC 13.2.0 for C++20 and 14.2.0 for C++23. This is the closest compiler check here. The judge OS and load can still differ. The compiler names, flags and probe rates are recorded for each attempt. The pinned Linux images are only needed for this command.

```sh
python3 research/tools/cf_gnu.py v37 --tag dual01 --siblings 1
python3 research/tools/cf_gnu.py --tag dual01 --report
```

An optional `--std 20` or `--std 23` runs one compiler. Use `--mode release` for actual default limits and `--workers 1` for the most conservative local timing. Add a new candidate name or a project-relative .cpp path to compare it with the same controls. Use `--inputs <file-or-directory>` in place of generating new cases. `--report` works from saved evidence without Docker. Output goes to `bin/cf_local/gnu20/runs/<tag>`, `bin/cf_local/gnu23/runs/<tag>` and `bin/cf_local/reports/<tag>/`. The reports directory includes a separate text file for each compiler and solver, such as `gcc23-v36.txt`. To add a historical comparison use `CF_LOCAL_DIR=bin/cf_local/gnu23 python3 research/tools/cf_local.py report dual01 v36 --history v36_g23`.

On a different machine with Docker Desktop, `python3 research/tools/cf_gnu.py --pull` fetches the two pinned official GCC images. The compiler runs use networking disabled, a read-only staged source directory and separate build and results directories. Source code and inputs are never sent to Codeforces or to an external runner. Cross-compilation times on Apple silicon include translation overhead. The simulator measures the translated workloads independently.

## What each mode measures

| Mode | Time source and stop rule | Intended use |
| --- | --- | --- |
| `sim` (default) | Scale measured CPU work by a host-specific ratio. Emulate the old Windows clock or newer process timer and wall guard. Score zero at 5 simulated CPU seconds. | Matched judge-speed comparisons |
| `screen --seconds 1.95` | Set ROUTE_TL on the unmodified program. Enforce 5 s of CPU or wall time. | Reproduce a short historical screen |
| `release` | Keep the original source, RNG and time settings. Check the 65,536-byte CRLF limit. Enforce 5 s of CPU or wall time. | Local time, memory and validity gate |

Every mode gives zero for a crash, invalid output, timeout or peak RSS over 256 MiB. Sim mode has an extra real-time watchdog for a stuck process. It can legitimately take more than five real seconds on a slow emulator. The release wall guard is conservative under host contention. Use a quiet machine and `--workers 1` to investigate a borderline result. The scheduler rejects requests for more than half of the physical cores and caps concurrency at nine.

```sh
python3 research/tools/cf_local.py run v37 --inputs research/tests/ex --tag defaults --mode release --engine project --workers 1
python3 research/tools/cf_local.py run v37 --inputs research/tests/ex --tag old_screen --mode screen --seconds 1.95 --engine project
python3 research/tools/cf_local.py score research/tests/ex/ex1.in research/tests/ex/ex1.out
```

The legacy command `python3 research/tools/bench.py research/tests/ex --versions v37 --tag example` also uses the new paired runner. The original environment-variable variant interface remains available for old experiments.

## Compilers and clocks

* `--engine native` uses the host C++ compiler with -O2 and ONLINE_JUDGE. On this Mac, g++ invokes Apple Clang. `--std 20` and `--std 23` choose language standards. They do not by themselves install GNU GCC.
* `--engine x64` targets x86-64, using Rosetta on Apple silicon. `--engine gnu` checks the compiler identity and links statically on Linux. Override a compiler with CF_CXX20 or CF_CXX23. See the [experiment notes](../../experiments/cf_local/protocol.md) for the compiler assumptions.
* `--engine project` uses the original -O3 -march=native flags. For the newer timed solvers, other engines enable their existing MOCK_WIN process timer. Sim builds change timer reads only, using a local header. Original version files are never rewritten.
* The initial speed estimate is the median local throughput of the v11 base run divided by throughput recorded in the earlier Codeforces G++20 probe. O3 and memory-latency ratios are sensitivity checks. C++23 uses the same historical reference in the absence of a direct measurement. `probe` saves every measurement. `--rate` overrides that ratio for a sensitivity test.
* Before each block of complete cases the runner remeasures v11 throughput with one independent copy per active worker. It uses the median across workers to account for power mode and scheduling changes. No solver results enter the speed calculation. `--block-cases K` specifies how often, with 0 for a fixed calibration. A fixed `--rate` disables these checks. If the host is heavily contended the scheduler can reduce active workers between blocks. The real-time emergency stop in sim mode returns HOST_TIMEOUT when the process has yet to spend the simulated budget. These attempts retain zero points and need investigation.
* The default `--share sample` randomly balances loads from historical timings across inputs. Every solver gets the same simulated CPU share on its case. Shares are independent of case numbers and scores. For sensitivity use `idle`, `typical`, `heavy` or a number from 0.1 to 1. `--shuffle` controls the launch order and assignment of shares.
* An optional [fixed-work program](cf36_timing.cpp) exercises a recent walk and beam kernel with empty stdin. It is for timing only and cannot produce a contest answer. If matching Codeforces Custom Invocation timing lines are available, save them as plain text and use `probe --std 20 --reference timing.txt` for that engine and standard. The reference is rejected if it stops early or uses a different generated workload. A new plain probe restores the historical calibration.

## Evidence and replay

The default output root is `bin/cf_local`. Override it with CF_LOCAL_DIR. The build cache stores compiler, options, source and binary hashes. Inputs live in `cases/<name>` alongside the family configuration, seeds, hashes and feasible witness orders. Solver processes read only the .in stream. `--suite legacy` uses the previous generator for comparison. Stored witness checks are available on the new generator.

The directory `runs/<tag>/` contains the launch plan, actual timings, simulated timings, RSS, legality, score components, solver output, stderr, scorer output and SHA-256 checks. A complete run with solver failures returns a nonzero status and keeps the evidence. `verify` checks the plan and all inputs, replays the limits and rescores every saved order. After relocating inputs, supply `--inputs <new-dir>` to verify. Cross-platform rescoring allows a difference of one last printed decimal.

The distribution is a fitted model of historical response to solver changes. Neither the original test data nor the exact Codeforces machine is available. Do not use a simulated total as an official score. Prefer matched score changes on multiple new sets, compare both compiler modes and validate real release time separately.
