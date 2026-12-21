set -e
d=research/experiments/pelagic
for v in ropesx dockx anchorx; do bash $d/bonds.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in ropesx dockx anchorx; do head -c 420 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
python3 $d/lock.py ropesx 3 dockx anchorx streamx undertow >$d/bonds.csv
