# Reproducing the v39 experiments

Run from the project root. The build script checks both SHA-256 values for original v38 before editing a private copy in memory. It never edits the original. The experiment called `paired` is v39. The other generated executables are research builds.

```bash
D=research/experiments/v39
R=research/results/v39
B=bin/v39_study
mkdir -p "$B" "$R"
python3 "$D/build.py" paired:bridge:tail:release
cmp "$B/paired.cpp" versions/compact/v39.cpp
cmp "$B/paired_readable.cpp" research/sources/solver_v51.cpp
bash "$D/compile.sh" v38_original v36d scorer paired paired_readable
python3 research/tools/cf_local.py generate "$B/dev" --seed 391471 --siblings 4 -j 5
python3 research/tools/cf_local.py generate "$B/test1" --seed 39172893 --siblings 4 -j 5
python3 research/tools/cf_local.py generate "$B/confirm" --seed 39016543 --siblings 4 -j 6
```

## Full runs

The runner resumes an existing CSV by case. Use a new tag to rerun a completed experiment. Eight workers were used on 18 physical cores. The script pauses for competing CPU use and repeats any interrupted blocks. Solver order is shuffled within each case. Only the first two commands below time the release.

```bash
python3 "$D/panel.py" confirm "$B/confirm" 2.0 8 4 v38_original v36d paired v38_original:ROUTE_TL=2.0
python3 "$D/panel.py" shadow research/experiments/research_v20/bench_shadow_holdout default 8 0 v38_original v36d paired v38_original:ROUTE_RNG=12345
python3 "$D/paired_finish.py" build
bash "$D/compile.sh" paired_finish
python3 "$D/panel.py" isolate "$B/dev" 2.0 8 4 v38_original v36d paired_finish
python3 "$D/paired_finish.py" isolate > "$R/finish.log"
```

The last build is a diagnostic. It saves the incumbent, random state and time remaining immediately before the final beam. It gives the same duration to each finish in turn. The one-way and two-way methods are each scored before and after any residual-time search, using the independent scorer. This executable deliberately runs longer than the release and returns the second method's result regardless of the first method's score. Its elapsed time is excluded from the timing comparisons. For N below 50 both methods keep the same original answer.

## Development builds

```bash
python3 "$D/build.py" ctl:EXP pop:pop:EXP:first crowd:pop:EXP trio:pop:size=3:epoch=4096:start=.69:finish=.925:width=1.5:release explore:guide:fromorder:EXP meet:guide:bridge:EXP:fromorder
bash "$D/compile.sh" ctl pop crowd trio explore meet
python3 "$D/panel.py" particles1 "$B/dev" 2.0 8 1 v38_original v36d ctl pop pop:P_START=.025,P_FINISH=.42,P_EPOCH=16384,P_WIDTH=2 pop:P_SIZE=6,P_START=.31,P_FINISH=.87,P_WIDTH=1.2 pop:P_START=.52,P_FINISH=.9,P_EPOCH=8192,P_WIDTH=.95 pop:P_SIZE=3,P_START=.21,P_FINISH=.76,P_EPOCH=65536,P_WIDTH=6
python3 "$D/panel.py" particles2 "$B/dev" 2.0 8 -2 v38_original v36d ctl crowd:P_NICHE=1,P_START=.34,P_FINISH=.7,P_EPOCH=16384 crowd:P_START=.54,P_FINISH=.91,P_EPOCH=8192,P_WIDTH=18 crowd:P_SIZE=3,P_START=.69,P_FINISH=.925,P_EPOCH=4096,P_WIDTH=1.5 crowd:P_SIZE=6,P_NICHE=1,P_START=.64,P_FINISH=.91,P_EPOCH=8192 crowd:P_SIZE=3,P_START=.48,P_FINISH=.89,P_EPOCH=2048,P_WIDTH=.7
python3 "$D/measure.py" particles1 particles2
python3 "$D/panel.py" trial "$B/test1" 2.0 8 4 v38_original v36d trio v38_original:ROUTE_TL=2.0
python3 research/experiments/v39/suffix.py probe .24 0 band=band=1 untaxed=tax=0 base= mild=tax=155,count=4,hot=.025 hard=tax=600,count=16,hot=.055 small=period=12288,span=32,count=4,bar=.09,hot=.021 big=period=98304,span=124,count=12,bar=.018,hot=.044 broad=period=24576,span=505,count=25,bar=.025,hot=.025,focus=0
python3 research/experiments/v39/suffix.py cold .24 2 band=band=1 steady=period=4194304,tax=0,hot=.014,bar=.25,focus=0 cold=period=131072,tax=0,hot=.012,cold=.001,bar=.25,focus=1 cycle=period=16384,tax=0,hot=.016,cold=.001,bar=.06,focus=1 pulse=period=16384,tax=60,hot=.011,cold=.002,bar=.09,focus=3 spark=period=24576,tax=150,count=2,hot=.011,cold=.003,focus=6,bar=.06 flash=period=4096,tax=210,count=2,hot=.013,cold=.001,focus=6,shake=.10,bar=.08 push=period=32768,tax=85,count=16,hot=.011,cold=.003,focus=2,bar=.01
EXE=meet python3 research/experiments/v39/suffix.py joins .30 0 old=both=0 pair=both=1 short=width=122,span=80 tight=width=63,span=119 wide=width=440,span=80 shortold=width=122,span=80,both=0
EXE=meet python3 research/experiments/v39/suffix.py joins2 .30 2 old=both=0 pair=both=1 short=width=122,span=80 shortold=width=122,span=80,both=0
```

The continuation experiments read the saved outputs of the first two controls in `trial`. They require the matching outputs under `bin/v39_study/trial`. Each method receives the same starting order. Replaying the controls generates different routes because the solver checks elapsed time.

## Verification and analysis

The official comparison reads the 50 [reported scores](reported.txt). The source and scorecard hashes were computed from the visible Codeforces submission listings. Running `python3 research/experiments/v39/official.py` checks the digests and recomputes the case comparisons. Pass `--append` to add missing records to the ledger. An identical run is skipped and conflicting rows fail the check.

```bash
bash "$D/validate.sh"
bash "$D/smoke.sh" paired v39 > "$R/smoke.log"
bash "$D/gnu.sh" versions/compact/v39.cpp c++23 > "$R/gnu23.log" 2> "$B/gnu.err"
python3 "$D/panel.py" show particles1 particles2 trial confirm shadow
python3 "$D/report.py" trial suffix confirm shadow
```

The summary uses 10,000 paired bootstrap samples of the 25 profile means. The runner's immediate preview uses 5,000 samples. The Windows check exercises timer syntax with host headers. The GNU check uses the existing offline Linux x86-64 image. Neither reproduces the Windows judge's runtime.

## Main search after the official results

The acceptance experiment starts again from original v38. The five alternatives change the distribution of random loss thresholds. The table mean and the temperature controller are preserved. The unmodified reference, v36d, and the zero-shape build with counters run alongside them. The first two siblings per profile are the screen. Only siblings 2 and 3 are in the held-out run.

```bash
python3 "$D/acceptance.py" law
bash "$D/compile.sh" law
python3 research/tools/cf_local.py generate "$B/law_dev" --seed 3941763 --siblings 4 -j 6
python3 "$D/panel.py" law_screen bin/v39_study/law_dev 2.0 8 2 v38_original v36d law law:POWER=.15,LATE=.15 law:POWER=-.25,LATE=-.25 law:POWER=-1,LATE=-1 law:POWER=.17,LATE=-.42 law:POWER=-.42,LATE=.12
python3 "$D/acceptance_stats.py" law_screen > "$R/law_work.log"
python3 "$D/acceptance.py" limit39 -.25 -.25
bash "$D/compile.sh" limit39
python3 research/experiments/v39/panel.py law_holdout bin/v39_study/law_dev 2.0 8 -2 v38_original v36d limit39 v38_original:ROUTE_TL=2.0
python3 research/experiments/v39/panel.py law_shadow research/experiments/research_v20/bench_shadow_holdout default 8 0 v38_original v36d limit39 v38_original:ROUTE_RNG=12345
python3 "$D/report.py" law_holdout law_shadow > "$R/law_comparisons.log"
```

The experimental compact file has SHA-256 `5f93b4fc1b1c76cf6471ea10efb851d3569a26289c2efd2a5b512f750fd8f203`. The first and second shapes refer to the periods before and after 65% of the main walk. The fixed treatment uses the same shape twice to preserve the timing of the development code.

The fixed treatment is preserved separately as [v40](../../../versions/compact/v40.cpp). To verify the saved version, use the build above, then run these checks without concurrent timing jobs.

```bash
cmp "$B/limit39.cpp" versions/compact/v40.cpp
cmp "$B/limit39_readable.cpp" research/sources/solver_v57.cpp
bash "$D/compile.sh" limit39_readable
D="$B" bash research/experiments/v36/checkwin.sh limit39
python3 "$D/verify.py" research/sources/solver_v57.cpp versions/compact/v40.cpp > "$R/law_fixed.log"
mkdir -p research/results/v40
bash "$D/smoke.sh" limit39 v40 > research/results/v40/smoke.log
bash "$D/gnu.sh" versions/compact/v40.cpp c++23 gnu40 > research/results/v40/gnu23.log 2> "$B/gnu40.err"
```
