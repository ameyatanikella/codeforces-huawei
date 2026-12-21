set -e
d=research/experiments/pelagic
for v in riverx creekx rapidx; do bash $d/learn.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in riverx creekx rapidx; do head -c 420 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
python3 $d/lock.py riverx 2 creekx rapidx streamx undertow >$d/learn.csv
