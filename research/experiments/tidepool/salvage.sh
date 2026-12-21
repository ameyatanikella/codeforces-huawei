set -eu
d=research/experiments/tidepool
while [ ! -s $d/repeat.csv ];do sleep 1;done
python3 $d/qualify.py repeat creektestscores
python3 $d/salvage.py
bash $d/line.sh discover port50 8748349197 repeat schooner skiff ferry
