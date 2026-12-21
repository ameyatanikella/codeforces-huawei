set -eu
d=research/experiments/tidepool
bash $d/line.sh creektest creek50 2722519187 circuitproof_activity spinnaker topsail gannet
python3 $d/paired_cpu.py repeat $(for n in spinnaker topsail;do for r in eddy tempo;do echo "$n/$r/distinct:distinct,creektest:creektest";done;done)
