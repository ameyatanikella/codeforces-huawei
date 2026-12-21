set -eu
d=research/experiments/tidepool
python3 $d/contrast.py
echo "spinnaker:spinnakerfinal-cpu" >$d/fixcourse.arms
bash $d/line.sh fixcourse cabin50 710631353 relaytestscores galleon regatta windlass
python3 $d/paired_cpu.py inheritance $(for n in galleon regatta windlass;do echo "$n/spinnaker/fixcourse:fixcourse";done) spinnaker/eddy/fixcourse:fixcourse spinnaker/tempo/fixcourse:fixcourse
