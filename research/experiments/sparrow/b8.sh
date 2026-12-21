set -e
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh cf_bench carrier2 wings tide
for kind in 1 0 2; do echo $kind | ROUTE_TL=2 "$B"/cf_bench; done | tee "$D"/mac-throughput.txt
GROUP=bin/sparrow/broad REF=broad1 python3 "$D"/probe.py carr2B carrier2 .50 768 772 792 804 2824 4868 8964 17160 1320
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min wings:1 wings:3 wings:5 wings:7 wings:39 wings:65 wings:71 wings:103'
python3 "$D"/bench.py wingB @"$B"/broad 01 2 $arms
python3 "$D"/bench.py wingX @"$B"/mixed 02 2 $arms
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min tide:1 tide:5 tide:513 tide:521 tide:2 tide:34 tide:258 tide:3 tide:1091 tide:1155'
python3 "$D"/bench.py tideB @"$B"/broad 01 1.22 $arms
