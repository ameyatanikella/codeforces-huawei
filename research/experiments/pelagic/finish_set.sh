set -e
d=research/experiments/pelagic
bash "$d/prune_set.sh" || echo "check prune build logs"
for v in harborx tidex inletx; do bash $d/finish.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in harborx tidex inletx; do head -c 420 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
python3 $d/helix.py harborx 0 tidex inletx crosswind undertow >$d/finish.csv
