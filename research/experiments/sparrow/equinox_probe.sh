set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/equinox.py
bash "$D"/compile.sh equinox
refs="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min"
SEED=6154129 PANEL=2,3,4,5,6,8,10,12,13,14,18,21,22,23,24 python3 "$D"/bench.py equinoxCheck @"$B"/broad 2 .73 $refs equinox:0 equinox:1048577 equinox:1048578 equinox:1048584 equinox:1048832 equinox:1049088 equinox:1052672 equinox:1053184 equinox:1060864
python3 "$D"/equinox_results.py equinoxCheck
