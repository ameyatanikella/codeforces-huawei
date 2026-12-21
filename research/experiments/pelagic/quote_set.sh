set -e
d=research/experiments/pelagic
bash "$d/meter.sh" >"$d/meter.log" 2>&1 || tail -4 "$d/meter.log"
for v in atlasx chartx mapx; do bash $d/quote.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in atlasx chartx mapx; do head -c 420 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
python3 $d/helix.py atlasx 1 chartx mapx crosswind undertow >$d/quote.csv
