set -eu
D=research/experiments/quarry
bash $D/build.sh depth depth.py
python3 $D/bench.py depth25 s03 test:depth
python3 $D/depth_compare.py depth25 >$D/depth25.log
cat $D/depth25.log
