set -e
dir=research/experiments/pelagic
for v in sounder keelson gulf; do bash "$dir/feedback.sh" "$v" >bin/$v/build.log 2>&1 & done
wait
for v in sounder keelson gulf; do head -c 240 bin/$v/build.log; test -x bin/$v/$v; done
python3 "$dir/coast.py" sounder 0 keelson gulf undertow > "$dir/feedback.csv"
