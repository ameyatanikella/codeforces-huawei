set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh bridge outlook peregrine peregrine_min goshawk goshawk_min account grit grit2
python3 "$D"/check.py peregrine && python3 "$D"/check.py goshawk
python3 "$D"/indigo.py 56087921 4 indigo
base='spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r merlin_min osprey_min shrike_min peregrine_min goshawk_min'
SEED=764211 PANEL=1,3,5,8,10,12,16,21,25 python3 "$D"/bench.py bridgeCheck @"$B"/broad 2 .52 $base bridge:65538 bridge:65554 bridge:65602
SEED=892410 python3 "$D"/bench.py accounts @"$B"/broad 2 1.74 spinnaker spinnaker:r v36d v38_original v38_original:r goshawk_min account grit grit2
arms="$base lark_min swift_min talon_min shrike_min:r"
SEED=705814 python3 "$D"/bench.py indigo1 @"$B"/indigo 01 2.48 $arms
arms="$base outlook:0 outlook:1 outlook:2 outlook:3 outlook:4 outlook:5 outlook:6 outlook:7 outlook:8 outlook:9 outlook:10 outlook:11 outlook:12 outlook:13 outlook:14 outlook:15"
SEED=527164 python3 "$D"/bench.py outlookB @"$B"/broad 01 1.42 $arms
SEED=527164 python3 "$D"/bench.py outlookX @"$B"/mixed 23 1.42 $arms
python3 "$D"/outlook_fit.py outlookB outlookX >"$B"/outlook.fit
arms="$base grit:0 grit2:0 grit:1 grit:256 grit:512 grit:1024 grit:2048 grit:4096 grit:16384 grit:1049088 grit:1065473 grit2:1 grit2:1049088 grit2:1065473"
SEED=722613 python3 "$D"/bench.py gritB @"$B"/broad 1 1.81 $arms
SEED=722613 python3 "$D"/bench.py gritX @"$B"/mixed 0 1.81 $arms
arms="$base sieve:0 cirrus:0 cirrus:1 cirrus:2 cirrus:4 cirrus:8 cirrus:16 cirrus:32 cirrus:64 cirrus:128 cirrus:256 cirrus:512 cirrus:1024 cirrus:2048 cirrus:4096 cirrus:8192 cirrus:16384 cirrus:257 cirrus:4097 cirrus:1025 cirrus:2049 cirrus:8193 cirrus:16385 cirrus:258 cirrus:260 cirrus:272 cirrus:320"
SEED=342517 python3 "$D"/bench.py cirrusB @"$B"/broad 1 1.4 $arms
SEED=342517 python3 "$D"/bench.py cirrusX @"$B"/mixed 1 1.4 $arms
arms="$base dart:0 dart:1 dart:2 dart:4 dart:8 dart:16 dart:32 dart:64 dart:128 dart:256 dart:512 dart:1024 dart:2048 dart:4096 dart:8192 dart:16384 dart:32768 dart:262 dart:132 dart:144 dart:168 dart:264 dart:520 dart:648 dart:8228"
SEED=988253 python3 "$D"/bench.py dartB @"$B"/broad 0 1.41 $arms
SEED=988253 python3 "$D"/bench.py dartX @"$B"/mixed 2 1.41 $arms
