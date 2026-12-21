set -euo pipefail
D=research/experiments/v45
R=research/results/v45
B=bin/v45_study
python3 "$D/freeze.py" release >"$R/packed.log"
for a in release release_readable;do
 bash "$D/compile.sh" "$a" 2>"$B/$a.err" &
 if [ "$a" = release ];then first=$!;else second=$!;fi
done
python3 "$D/witness.py" >"$R/witness.log"
wait "$first"
wait "$second"
python3 research/tools/cf_local.py generate "$B/freshset" --seed 459317899 --siblings 4 -j 4
wc -lc "$B"/release.cpp
cat "$R"/{packed,witness}.log
