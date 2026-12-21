set -eu
D=research/experiments/relay
python3 $D/bench.py woven s01 plain:weave,CADENCE=0 short:weave,SPANMAX=56,CADENCE=512 fast:weave,SPANMAX=44,CADENCE=256 priced:weave,SPANMAX=56,CADENCE=512,BRAKE=.85,PERTURB=.25
python3 $D/report.py woven >$D/woven.log
cat $D/woven.log
