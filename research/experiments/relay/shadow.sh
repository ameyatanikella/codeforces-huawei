set -eu
D=research/experiments/relay
python3 $D/bench.py shadow shh relay:release
python3 $D/report.py shadow > $D/shadow.log
cat $D/shadow.log
