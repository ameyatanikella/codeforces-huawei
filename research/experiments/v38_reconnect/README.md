# v38 reproducibility

Run from the project root. These commands use the native Mac compiler, and the GNU check uses the existing GCC 13.2 Linux image with networking disabled. The benchmark runner reads the process list to avoid overlapping heavy jobs. It writes raw orders below `bin/v38_reconnect/` and paired scores in `research/results/v38_reconnect/`. Use new run tags to avoid resuming a completed comparison.

```bash
D=research/experiments/v38_reconnect
B=bin/v38_reconnect
python3 "$D/review.py"
python3 "$D/build.py" early:early:guard:release guided:early:merge:conditional:guard:release later:early:merge:conditional:mature:guard:release
bash "$D/compile.sh" v36d scorer early guided later
g++ -O3 -march=native -std=c++20 -Wall research/experiments/v38/solver_v38_inj.cpp -o "$B/draft"
python3 research/tools/cf_local.py generate "$B/checkset" --seed 385121 --siblings 4 -j 4
python3 "$D/test.py" confirm_repeat "$B/checkset" 2.0 6 4 v36d draft early guided later
python3 "$D/test.py" shadow_repeat research/experiments/research_v20/bench_shadow_holdout default 6 0 v36d draft guided later
python3 "$D/compare.py" confirm_repeat shadow_repeat
```

The confirmation set has 25 profiles with four generated inputs per profile. The shadow set has one archived input per profile. The latter is a regression set used repeatedly in past development. `compare.py` resamples the 25 paired profile means 10,000 times. `test.py show` uses 5,000 draws with a different seed, so its interval endpoints can differ slightly.

## Checks on the candidate

```bash
python3 "$D/build.py" release38:early:merge:conditional:mature:guard:direct:release
cmp "$B/release38.cpp" versions/compact/v38.cpp
cmp "$B/release38_readable.cpp" research/sources/unreleased/solver_v38.cpp
wc -lc versions/compact/v38.cpp
cp versions/compact/v38.cpp "$B/v38.cpp"
cp research/sources/unreleased/solver_v38.cpp "$B/v38_readable.cpp"
bash "$D/compile.sh" v38 v38_readable
python3 "$D/check.py" "$B/v38_readable.cpp"
python3 "$D/verify.py" "$B/v38_readable.cpp" "$B/v38.cpp" "$B/later.cpp"
bash "$D/gnu.sh" "$B/v38.cpp"
python3 research/tools/cf_local.py generate "$B/fresh" --seed 3816992 --siblings 4 -j 4
bash "$D/smoke.sh" v38
```

`check.py` adapts the existing solver oracle for bounded history, including discarded prefix records. `verify.py` compares tokens after expanding macros and exercises the compact, readable and previous repair implementations with a repeatable clock. It uses the two public inputs and the 25 archived `s01` inputs under `bin/cf_local/cases/v38dev`. `smoke.sh` uses real default clocks, measures resident memory with `/usr/bin/time -l`, and reuses the independent exact solver on 120 small instances. The timing policy in the candidate keeps the 4.75 s CPU target and tightens the wall guard to 4.82 s.

## Final comparison

Use the v36d, scorer and draft binaries from the first block. Run one comparison at a time with no competing compute jobs. The two original run tags are `frozen` and `default_final`.

```bash
python3 research/tools/cf_local.py generate "$B/finalset" --seed 3899179 --siblings 4 -j 4
python3 "$D/test.py" frozen_repeat "$B/finalset" 2.0 6 4 v36d draft v38
python3 "$D/test.py" default_repeat research/experiments/research_v20/bench_shadow_holdout default 6 0 v36d draft v38
python3 "$D/compare.py" frozen_repeat default_repeat
python3 "$D/headroom.py" frozen_repeat default_repeat
```

`headroom.py` sums the best recorded score per official test across all builds. It separately measures how much selecting the best answer from v36d, the draft and v38 on every local input would gain over v36d. Both figures are retrospective.
