set -e
d=research/experiments/pelagic
for v in swirlx frontx eddyx; do bash $d/region.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in swirlx frontx eddyx; do head -c 420 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
python3 $d/recheck.py swirlx 2 frontx eddyx deltax undertow >$d/region.csv
