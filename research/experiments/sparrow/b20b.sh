set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ true; } || exit 1
{ true; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r merlin_min osprey_min shrike_min harrier_min falcon_min ruff_min dunlin_min'
arms="$base flare:0 flare:1 flare:4 flare:8 flare:16 flare:64 flare:128 flare:256 flare:512 flare:1024 flare:2048 flare:4096 flare:8192 flare:16384 flare:32768 flare:65536 flare:262144 flare:524288 flare:4097 flare:4104 flare:532480 flash:0 flash:4096"
SEED=764211 python3 "$D"/bench.py flareB @"$B"/broad 1 1.34 $arms
SEED=764211 python3 "$D"/bench.py flareX @"$B"/mixed 3 1.34 $arms
arms="$base bend:0 bend:1 bend:2 bend:4 bend:8 bend:16 bend:32 bend:64 bend:128 bend:256 bend:512 bend:1024 bend:2048 bend:4096 bend:8192 bend:16384 bend:32768 bend:16400 bend:16416 bend:16896 bend:17408 bend:24576 bend:32784 bend:33792 archer:0 archer:16 archer:32 archer:1024 archer:16384"
SEED=603471 python3 "$D"/bench.py bendB @"$B"/broad 2 1.4 $arms
SEED=603471 python3 "$D"/bench.py bendX @"$B"/mixed 0 1.4 $arms
arms="$base sieve:0 bridge:0 bridge:1 bridge:2 bridge:4 bridge:8 bridge:16 bridge:32 bridge:64 bridge:128 bridge:256 bridge:512 bridge:1024 bridge:2048 bridge:4096 bridge:8192 bridge:16384 bridge:4097 bridge:4160 bridge:4352 bridge:257 bridge:9 bridge:24 bridge:65 bridge:80 bridge:272 bridge:1026"
SEED=369844 python3 "$D"/bench.py bridgeB @"$B"/broad 1 1.43 $arms
SEED=369844 python3 "$D"/bench.py bridgeX @"$B"/mixed 2 1.43 $arms
