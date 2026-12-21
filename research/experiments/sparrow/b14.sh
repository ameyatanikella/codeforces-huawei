set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh nightjar nightjar_min raven raven_min teacher partition heron arcade survey
python3 "$D"/check.py nightjar && python3 "$D"/check.py raven
python3 "$D"/survey.py run
g++-16 -O3 -std=c++23 -march=native "$D"/choose.cpp -o "$B"/choose
"$B"/choose "$B"/surveybroad1/*.data -- "$B"/surveymix1/*.data > "$D"/choose.dat
bash "$D"/teach.sh
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py splitB partition .32 32768 1 2 4 8 16 32 64 128 256 512 1024 2048 4096 8192 16384 65536 131072
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min lark_min swift_min talon_min raven_min nightjar_min heron aggressive sweep:1024 sweep:262144'
SEED=917229 python3 "$D"/bench.py atlasA @"$B"/atlas 01 2.5 $arms
SEED=702433 python3 "$D"/bench.py fixedB @"$B"/broad 12 2.5 $arms
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min lark_min swift_min talon_min raven_min nightjar_min heron arcade:1 arcade:2 arcade:3 arcade:4 arcade:8 arcade:16 arcade:32 arcade:40 arcade:56 arcade:67 arcade:130 arcade:136 arcade:264 arcade:516 arcade:1032 arcade:2051 arcade:4099 arcade:4152 arcade:8259 arcade:8248 arcade:16444'
SEED=448127 python3 "$D"/bench.py arcadeB @"$B"/broad 1 1.45 $arms
SEED=448127 python3 "$D"/bench.py arcadeX @"$B"/mixed 2 1.45 $arms
