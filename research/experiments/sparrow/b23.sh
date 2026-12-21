set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ bash "$D"/compile.sh cinder kiln tether; } || exit 1
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r osprey_min shrike_min goshawk_min peregrine_min oriole_min siskin_min linnet_min aim:7 aimH:7 eagle_min harrier_min falcon_min ruff_min dunlin_min'
arms="$base cinder:0 cinder:1 cinder:2 cinder:4 cinder:8 cinder:16 cinder:32 cinder:64 cinder:128 cinder:256 cinder:512 cinder:1024 cinder:2048 cinder:4096 cinder:8192 cinder:16384 cinder:32768 cinder:65536 cinder:131072 cinder:262144 cinder:524288 cinder:1048576 cinder:2097152 cinder:4194304 cinder:8388608 cinder:33 cinder:34 cinder:40 cinder:264 cinder:288 cinder:8320 cinder:2560 cinder:8193 cinder:4097 cinder:4353 cinder:515 cinder:4099 cinder:514 cinder:516 cinder:258 cinder:4194561 cinder:2129920 cinder:131328 cinder:65537 cinder:32770 cinder:524290"
SEED=240010 python3 "$D"/bench.py cinderB @"$B"/broad 0 1.67 $arms
SEED=240010 python3 "$D"/bench.py cinderX @"$B"/mixed 3 1.67 $arms
arms="$base kiln:0 kiln:1 kiln:2 kiln:4 kiln:8 kiln:16 kiln:32 kiln:64 kiln:128 kiln:256 kiln:512 kiln:1024 kiln:2048 kiln:4096 kiln:8192 kiln:16384 kiln:32768 kiln:65536 kiln:131072 kiln:262144 kiln:524288 kiln:1048576 kiln:2097152 kiln:4194304 kiln:8388608 kiln:16777216 kiln:288 kiln:520 kiln:264 kiln:32770 kiln:32769 kiln:65537 kiln:131073 kiln:393216 kiln:524289 kiln:655360 kiln:1048577 kiln:1048578 kiln:1114112 kiln:8519680 kiln:8912896 kiln:16777217"
SEED=240010 python3 "$D"/bench.py kilnB @"$B"/broad 0 1.67 $arms
SEED=240010 python3 "$D"/bench.py kilnX @"$B"/mixed 3 1.67 $arms
arms="$base aim:31 tether:0 tether:1 tether:2 tether:4 tether:8 tether:16 tether:32 tether:64 tether:128 tether:256 tether:512 tether:1024 tether:2048 tether:4096 tether:8192 tether:16384 tether:32768 tether:65536 tether:131072 tether:262144 tether:524288 tether:1048576 tether:2097152 tether:4194304 tether:8388608 tether:16777216 tether:5 tether:6 tether:33 tether:65 tether:129 tether:257 tether:273 tether:8193 tether:8320 tether:8448 tether:8704 tether:8224 tether:8256 tether:32800 tether:65537 tether:98304 tether:131073 tether:262145 tether:262208 tether:262656 tether:2097153 tether:16777217 tether:16777248 tether:16785408 tether:20971520"
SEED=542634 python3 "$D"/bench.py tetherB @"$B"/broad 2 1.53 $arms
SEED=542634 python3 "$D"/bench.py tetherX @"$B"/mixed 0 1.53 $arms
