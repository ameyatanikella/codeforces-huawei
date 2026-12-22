# ICPC 2026 Challenge 2: Multi-Agent Collaboration Routing (C++)

## Current state as of 2026-12-17

**Start from original v38 on GNU G++23.** [Submission 402522968](https://codeforces.com/contest/2291/submission/402522968) leads at **912.874**, 2.126 points short of 915. Use [versions/compact/v38_original.cpp](versions/compact/v38_original.cpp) for the exact baseline and [research/sources/solver_v50.cpp](research/sources/solver_v50.cpp) for development. Preserve both files. The ledger labels are `v38_original_g23` and `v38_original_g20`.

**Disregard everything after original v38.** See the [current handoff](research/docs/HANDOFF.md). The revised `versions/compact/v38.cpp` and all later code, experiments, results and recommendations are historical only. Start fresh from a copy of the readable original in a new, unused file. Aim for structural improvements toward 913.3 and then 915.

**New search strategy:** before designing one, read [research/docs/NEW_SOLVER_GUIDE.md](research/docs/NEW_SOLVER_GUIDE.md). It is the one exception to the rule above. Its 2026-12-17 probes (v50–v53) show the gap is global rather than local, and it lists ranked hypotheses, falsification tests and the submission checks.

- **Secondary control** is `versions/compact/v36d.cpp`, the strongest recorded G++20 run at 912.726 displayed. Earlier guidance naming v36d, v27b or root `v20.cpp` as the starting point is historical. Follow the method exclusions in [instructions.md](instructions.md).
- **Only the user submits.** Never submit on their behalf.

## Layout
- `versions/v1.cpp` to `versions/v561.cpp` are readable copies, numbered by creation time. They exceed the source limit, so do not submit them.
- `versions/compact/` holds the byte-exact submission files under their former names (`v38_original.cpp`, `kagu.cpp`). Submit and benchmark these.
- `versions/VERSIONS.csv` maps each number to its former name, date, official score and closest earlier version.
- **Version names in this file, the docs, the ledger, `research/experiments/` and `bin/` are former names.** Former `v38_original` is now `versions/v50.cpp`, and former `v36d` is `versions/v46.cpp`. The new `versions/v38.cpp` is former `v33b`.
- `bin/`: built binaries. `scorer/local_scorer.cpp`: scorer source.
- `research/sources/`: working sources. `solver_v50.cpp` is the source of `versions/v50.cpp`. `unreleased/` holds solvers that never became a version, under their old names. `former_names/` holds links from every old name, which the experiment scripts use.
- `research/tests/`: instances (`tests`, `tests2`, `tests3`, `tests_hard`, `tests_fp`, `ex`).
- `research/results/`: `official_results.csv` (append each new official run), `analyses/`, `scorecards/` and per-version run folders.
- `research/experiments/`, `research/evidence/`: past runs and archives. Experiments are listed in `research/experiments/INDEX.md`.
- `research/docs/`: `HANDOFF.md` (current handoff, then an archived guide through v5), `NEW_SOLVER_GUIDE.md`, `ideas/`, `literature/` and `solver_notes/`.
- `research/tools/`: `gen.py`, `bench.py`.
- `research/MOVES.tsv`: old path to new path. Old scripts and notes still use old paths.
- There is no `problem.txt` or `analyze.py`.

## Hard limits
- **Source limit** is 65,536 bytes including CRLF. Check with `wc -lc versions/compact/v38_original.cpp` (105 lines + 64,165 bytes = 64,270).
- **Time / memory:** 5.0 s, 256 MB.

## Commands
```bash
g++ -O3 -march=native -std=c++23 -Wall versions/compact/v38_original.cpp -o bin/v38_original
```
```bash
bin/v38_original < research/tests/tests/cost_060.in > out.txt
```
```bash
bin/scorer research/tests/tests/cost_060.in out.txt
```
- `bench.py` expects `solver` and `local_scorer` beside it in `research/tools/`; neither is there. With `--versions` it compares against v36d; its default `--tl` is 4.3 s, not the 2.0 s screening budget, so pass `--tl 2.0`.

## Benchmarking
- Compile before timing. Workers <= physical cores / 2, and no other CPU-heavy jobs during a run.
- Run both original v38 and v36d alongside every candidate. Compare on matched inputs and compiler modes. Repeat original v38 to measure timing variation.
- The judge is slower than this Mac, and `clock()` there is wall time. Screen at a reduced, judge-equivalent time limit (about 2.0 s for recent versions).
- Check peak memory with `/usr/bin/time -l`.
- One official run has noise of about +/-2 points on the 25-test total; do not treat smaller gaps as real.
- The final set is 100 new instances from the same families, so do not tune to individual tests.

## Size and portfolio
- A strategy ensemble must share one core for graph, IO and scoring code.
- Near the size limit, strip comments, shorten long local names and collapse blank lines with a Python script, preserving `#include` and `#pragma`. Recheck that the output compiles and scores the same.

## Token saving
- Never read all versions in full. Read the scorer and use `diff -u` between the baseline and the top candidates.
- Do statistics in local scripts and print only compact markdown tables.
- Be terse: tables, bulleted findings and C++ diffs.
