# Reproducing the v38 follow-up

Run from the project root. The four Codeforces submission IDs and all 100 rows are in [reported.txt](reported.txt). The SHA-256 values in [report.py](report.py) were computed from the visible Codeforces source listings with LF and a final newline. The older submission corresponds to the local `later` build, which already used earlier repairs and bounded merges. The revised one is `v38`. The prior `draft` experiment is a different source.

```bash
F=research/experiments/v38_followup
D=research/experiments/v38_reconnect
B=bin/v38_reconnect
python3 "$F/report.py"
python3 "$D/build.py" later:early:merge:conditional:mature:guard:release o38obs:early:merge:conditional:mature:guard:stats n38obs:early:merge:conditional:mature:guard:direct:stats
cmp "$B/later.cpp" versions/compact/v38_original.cpp
cp versions/compact/v38.cpp "$B/v38.cpp"
python3 "$F/build.py" q38:quick:stats m38:miss:stats f38:fast:stats i38:income:stats v38b:fast:checked:release fx38:fast:checked:quick:income:release
cmp versions/compact/v38b.cpp "$B/v38b.cpp"
cmp research/sources/unreleased/solver_v38b.cpp "$B/v38b_readable.cpp"
bash "$D/compile.sh" scorer v36d later v38 o38obs n38obs q38 m38 f38 i38 v38b v38b_readable fx38
```

The first 50 generated cases measure the two submitted builds and their counter variants. The next 50 screen four changes using the same counters. The independent comparison uses four new draws per profile at a 2.0-second screen and the archived 25-case regression at default time. The runner randomizes arm order within each input and waits for competing tasks. Cases interrupted by competing work are repeated. Only complete blocks are logged. Use new tags to start a fresh run.

```bash
python3 research/tools/cf_local.py generate "$B/followset" --seed 38170111 --siblings 4 -j 5
python3 research/tools/cf_local.py generate "$B/hold38" --seed 38178473 --siblings 4 -j 5
python3 "$D/test.py" repair_diag2 "$B/followset" 2.0 8 2 v36d later v38 o38obs n38obs
python3 "$D/test.py" repair_dev2 "$B/followset" 2.0 8 -2 v36d later o38obs q38 m38 f38 i38
python3 "$D/test.py" repair_hold2 "$B/hold38" 2.0 8 4 v36d later v38 v38b fx38
python3 "$D/test.py" repair_default2 research/experiments/research_v20/bench_shadow_holdout default 8 0 v36d later v38 v38b fx38
python3 "$F/compare.py" repair_diag2 repair_dev2 repair_hold2 repair_default2
python3 "$D/test.py" repair_clock2 "$B/followset" 2.0 8 2 v36d later later:ROUTE_TL=2.0 later:ROUTE_TL=1.8
python3 "$F/clock.py" repair_clock2
```

The timing check reuses the 50 diagnostic inputs. The three `later` arms all use the same binary. The second 2.0-second run measures variation between repeats. The last arm receives a 10% shorter deadline uniformly across profiles. A time override on an arm takes precedence over the shared budget.

Run these checks separately from timed benchmarks. The memory test also needs the `fresh` set from the previous [reproduction notes](../v38_reconnect/README.md). The repeatable timer compares both submitted builds against readable and compact v38b. The independent partition test exercises the precise code changed between submissions. The offline container uses the cached GCC 13.2 Linux image in C++23 mode. Codeforces used GCC 14 on Windows for its G++23 submissions.

```bash
bash "$F/validate.sh"
bash "$F/lift.sh"
bash "$D/gnu.sh" "$B/v38b.cpp" c++23
bash "$D/smoke.sh" v38b v38_followup
```
