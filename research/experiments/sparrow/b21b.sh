set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ bash "$D"/compile.sh tollgate facet zone; } || exit 1
true
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r hawk_min kestrel_min kestrel_min:r osprey_min shrike_min goshawk_min peregrine_min oriole_min siskin_min linnet_min aim:7 aimH:7 harrier_min falcon_min ruff_min dunlin_min'
arms="$base tollgate:0 tollgate:1 tollgate:2 tollgate:4 tollgate:8 tollgate:16 tollgate:32 tollgate:64 tollgate:128 tollgate:256 tollgate:512 tollgate:1024 tollgate:2048 tollgate:4096 tollgate:8192 tollgate:16384 tollgate:32768 tollgate:65536 tollgate:131072 tollgate:262144 tollgate:524288 tollgate:1048576 tollgate:2097152 tollgate:4194304 tollgate:132 tollgate:136 tollgate:384 tollgate:392 tollgate:520 tollgate:1032 tollgate:2052 tollgate:8328 tollgate:32776 tollgate:73730"
SEED=883015 python3 "$D"/bench.py tollgateB @"$B"/broad 0 1.77 $arms
SEED=883015 python3 "$D"/bench.py tollgateX @"$B"/mixed 3 1.77 $arms
arms="$base facet:0 facet:1 facet:2 facet:4 facet:8 facet:16 facet:32 facet:64 facet:128 facet:256 facet:512 facet:1024 facet:2048 facet:4096 facet:8192 facet:16384 facet:32768 facet:65536 facet:131072 facet:262144 facet:524288 facet:1048576 facet:2097152 facet:6 facet:34 facet:66 facet:130 facet:516 facet:520 facet:2056 facet:2097160 facet:1048584 facet:1048578 facet:1048580"
SEED=615080 python3 "$D"/bench.py facetB @"$B"/broad 2 1.65 $arms
SEED=615080 python3 "$D"/bench.py facetX @"$B"/mixed 0 1.65 $arms
arms="$base zone:0 zone:1 zone:2 zone:4 zone:8 zone:16 zone:32 zone:64 zone:128 zone:256 zone:512 zone:1024 zone:2048 zone:4096 zone:8192 zone:16384 zone:32768 zone:65536 zone:131072 zone:262144 zone:524288 zone:1048576 zone:2097152 zone:4194304 zone:65 zone:72 zone:80 zone:144 zone:160 zone:8352 zone:8256 zone:8208 zone:3072 zone:5120 zone:16448 zone:24576 zone:65664 zone:131136 zone:262272 zone:2113536 zone:4202496"
SEED=218837 python3 "$D"/bench.py zoneB @"$B"/broad 0 1.59 $arms
SEED=218837 python3 "$D"/bench.py zoneX @"$B"/mixed 2 1.59 $arms
