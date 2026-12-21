set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
PANEL=1,2,3,4,5,6,7,8,9,10,11,12,13,14,16,17,18,19,20,23,24 python3 "$D"/bench.py motionB @"$B"/broad 0 2.6 motion
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py floatB floats .42 2 11 12 13 15 28 44 76 140 268 524
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min martin_min glide:1 glide:3 glide:5 glide:7 glide:13 glide:37 glide:39 glide:47 purse:1 purse:3 purse:37 purse:129 purse:256 purse:258 purse:1282 coil:1 coil:3 coil:5 coil:11 coil:21 coil:69 coil:129 coil:133 tide:1 tide:5 tide:9 tide:513'
python3 "$D"/bench.py marketB @"$B"/broad 01 1.35 $arms
python3 "$D"/bench.py marketX @"$B"/mixed 23 1.35 $arms
python3 "$D"/atlas.py 28427942 4 atlas
