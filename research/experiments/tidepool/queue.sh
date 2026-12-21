set -eu
d=research/experiments/tidepool
while [ ! -s $d/steering.csv ];do sleep 2;done
python3 $d/shortlist.py
if [ -s $d/anchorstats.csv ];then python3 $d/qualify.py anchorstats anchorcheckscores;fi
