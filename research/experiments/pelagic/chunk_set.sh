set -e
d=research/experiments/pelagic
for v in ketchx sloopx brigx; do bash $d/chunks.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in ketchx sloopx brigx; do head -c 420 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
python3 $d/coast.py ketchx 2 sloopx brigx crosswind undertow >$d/chunks.csv
