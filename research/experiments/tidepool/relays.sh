set -eu
d=research/experiments/tidepool
while [ ! -s $d/pace.csv ];do sleep 2;done
python3 $d/relay.py
bash $d/line.sh relaytest shoals50 2539493912 pace catamaran undertow
