set -e
d=research/experiments/pelagic
for v in streamx jetx foilx; do bash $d/prune.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in streamx jetx foilx; do head -c 420 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
python3 $d/helix.py streamx 3 jetx foilx crosswind undertow >$d/prune.csv
