set -eu
d=research/experiments/tidepool
python3 $d/helm.py
echo "spinnaker:spinnakerfinal-cpu" >$d/helmsman.arms
bash $d/line.sh helmsman haven50 94361035375 timing telltale rigging bosun
python3 $d/paired_cpu.py steering $(for n in telltale rigging bosun;do echo "$n/spinnaker/helmsman:helmsman";done) spinnaker/eddy/helmsman:helmsman spinnaker/tempo/helmsman:helmsman
