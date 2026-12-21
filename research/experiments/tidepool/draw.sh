set -eu
d=research/experiments/tidepool
python3 $d/pair.py
echo 'spinnaker:spinnakerfinal-cpu' >$d/draws.arms
bash $d/line.sh draws straits50 45113808723 shorestats ketch sloop dinghy
python3 $d/paired_cpu.py drawsref $(for n in ketch sloop dinghy;do echo "$n/spinnaker/draws:draws";done) spinnaker/eddy/draws:draws spinnaker/tempo/draws:draws
