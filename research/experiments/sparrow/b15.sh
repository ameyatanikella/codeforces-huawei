set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh hawk hawk_min radar kestrel kestrel_min orbit dive swiftlet meter
python3 "$D"/check.py hawk && python3 "$D"/check.py kestrel
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py orbitB orbit .36 32768 1 2 4 8 16 32 64 128 256 512 1024 2048 4096 8192 16384 65536 131072 262144 524288 1048576 2097152
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min lark_min talon_min raven_min nightjar_min hawk_min kestrel_min swiftlet meter dive:1 dive:2 dive:4 dive:8 dive:16 dive:32 dive:64 dive:128 dive:256 dive:512 dive:1024 dive:2048 dive:4096 dive:8192'
SEED=275718 python3 "$D"/bench.py diveB @"$B"/broad 2 1.45 $arms
SEED=275718 python3 "$D"/bench.py diveX @"$B"/mixed 1 1.45 $arms
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min lark_min talon_min raven_min nightjar_min hawk_min kestrel_min radar:0 radar:1 radar:2 radar:4 radar:8 radar:16 radar:32 radar:64 radar:256 radar:257 radar:512 radar:1024 radar:1025 radar:1028 radar:1032 radar:1152 radar:1153 radar:1280 radar:1281 radar:1536 radar:2048'
SEED=141257 python3 "$D"/bench.py radarB @"$B"/broad 0 1.36 $arms
SEED=141257 python3 "$D"/bench.py radarX @"$B"/mixed 3 1.36 $arms
