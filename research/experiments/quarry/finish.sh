set -eu
D=research/experiments/quarry
python3 $D/equivalence.py contrast36 >$D/contrast-parity.log 2>&1 || { tail $D/contrast-parity.log; exit 1; }
cat $D/contrast-parity.log
bash $D/follow.sh
python3 $D/check.py >$D/check.log
