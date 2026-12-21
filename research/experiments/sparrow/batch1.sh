set -e
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh trace fuse
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py gapB worm .3 1 35 50
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py spotB spot .3 9 25 30
python3 "$D"/bench.py cross1 @"$B"/broad 0 1.75 trace spinnaker v38_original v38_original:r v36d fuse:1 fuse:3 fuse:5 fuse:9 fuse:0
