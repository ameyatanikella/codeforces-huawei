set -eu
D=research/experiments/quarry
tag=$1
screen=$2
shift 2
python3 $D/bench.py "$tag" "$screen" "$@" >$D/$tag.progress 2>&1 || { tail $D/$tag.progress;exit 1; }
case $screen in wide*) units=wide;; *) units=all;; esac
python3 $D/report.py "$tag" "$units" >$D/$tag.log
cat $D/$tag.log
