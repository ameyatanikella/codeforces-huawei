set -eu
d=research/experiments/tidepool
python3 $d/learn.py
echo "spinnaker:spinnakerfinal-cpu" >$d/learned.arms
bash $d/line.sh learned navy50 7321430503 comparecharge compassrose barometer drifter
python3 $d/paired_cpu.py adapt $(for n in compassrose barometer drifter;do echo "$n/spinnaker/learned:learned";done) spinnaker/eddy/learned:learned spinnaker/tempo/learned:learned
