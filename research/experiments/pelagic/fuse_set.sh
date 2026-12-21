set -e
d=research/experiments/pelagic
for v in "$@"; do bash $d/fuse.sh $v >bin/$v/build.log 2>&1 & done
wait
for v in "$@"; do head -c 280 bin/$v/build.log; test -x bin/$v/$v || exit 1; done
arm=$1; shift
python3 $d/lock.py "$arm" 1 "$@" atlasx streamx undertow >$d/fuse.csv
