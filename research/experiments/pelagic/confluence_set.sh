set -e
d=research/experiments/pelagic
for v in deltax drifterx shoalx; do bash $d/confluence.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in deltax drifterx shoalx; do head -c 420 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
python3 $d/retest.py deltax 2 drifterx shoalx riverx triadx loomx undertow >$d/confluence.csv
