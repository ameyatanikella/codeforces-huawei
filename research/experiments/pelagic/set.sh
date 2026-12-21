set -e
cd research/experiments/pelagic
dir=$PWD
cd ../../..
for v in crosswind gyre marlin; do bash "$dir/combine.sh" "$v" >bin/$v/build.log 2>&1 & done
wait
for v in crosswind gyre marlin; do head -c 240 bin/$v/build.log; test -x bin/$v/$v; done
python3 "$dir/run.py" crosswind 3 gyre marlin undertow sargasso > "$dir/mix.csv"
