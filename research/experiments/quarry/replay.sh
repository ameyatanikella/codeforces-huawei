set -eu
D=research/experiments/quarry
bash $D/build.sh replay replay.py
python3 $D/bench.py identical s00 same:replay
python3 $D/compare.py identical >$D/identical.log
cat $D/identical.log
