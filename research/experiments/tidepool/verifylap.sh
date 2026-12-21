set -eu
d=research/experiments/tidepool
while [ ! -s $d/lapscores.csv ];do sleep 1;done
python3 $d/four.py lapproof atoll50 0.76 proof:lapcheck2-cpu
python3 $d/activity.py lapproof
python3 $d/audit.py lap2 lapproof
