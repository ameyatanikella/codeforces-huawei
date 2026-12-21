set -eu
d=research/experiments/tidepool
while [ ! -s $d/adapt.csv ];do sleep 2;done
python3 $d/shortlist2.py
if [ -s $d/shorestats.csv ];then python3 $d/qualify.py shorestats shorecheckscores;fi
