set -eu
D=research/experiments/meridian
python3 $D/diagnose.py build
python3 $D/gatestat.py >$D/gateStats.txt
