set -eu
d=research/experiments/tidepool
python3 $d/obligation.py
echo "spinnaker:spinnakerfinal-cpu" >$d/invoice.arms
bash $d/line.sh invoice quay50 711703501 steering wharf pontoon bollard
python3 $d/paired_cpu.py comparecharge $(for n in wharf pontoon bollard;do echo "$n/spinnaker/invoice:invoice";done) spinnaker/eddy/invoice:invoice spinnaker/tempo/invoice:invoice
