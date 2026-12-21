set -e
d=research/experiments/pelagic
for v in triadx spokex loopx; do bash $d/triad.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in triadx spokex loopx; do head -c 420 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
python3 $d/lock.py triadx 0 spokex loopx crosswind undertow >$d/triad.csv
