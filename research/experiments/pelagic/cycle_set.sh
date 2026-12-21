set -e
d=research/experiments/pelagic
for v in clipperx skiffx cutterx; do bash $d/cycle.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in clipperx skiffx cutterx; do head -c 420 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
python3 $d/coast.py clipperx 3 skiffx cutterx crosswind undertow >$d/cycle.csv
