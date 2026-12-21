set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/petrel.py sora petrel plume && bash "$D"/compile.sh gradient sora sora_min petrel petrel_min plume plume_min; } || exit 1
{ python3 "$D"/check.py sora && python3 "$D"/check.py petrel && python3 "$D"/check.py plume && python3 "$D"/lexcmp.py sora petrel plume; } || exit 1
base='ruff_min ruff_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ibis_min kite_min harrier_min eagle_min aimH:511 crane_min vireo_min auk_min falcon_min sora_min petrel_min plume_min'
python3 "$D"/frost.py
python3 "$D"/pipit.py
python3 "$D"/tile.py
bash "$D"/compile.sh frost pipit tile tileTest
bash "$D"/trial3.sh > "$B"/trial3.log 2>&1 || echo "check trial3.log before profiling"
python3 "$D"/spray_fit.py && g++-16 -std=c++23 -O3 -march=native "$B"/spray_fit.cpp -o "$B"/spray_fit
python3 "$D"/spray_fit.py collect
SEED=3125451 PANEL=1,3,7,9,12,13,18,20,23,25 python3 "$D"/bench.py frostTest @"$B"/lagoon 1 .37 $base frost:24 frost:16 frost:17 frost:18 frost:19 frost:20 frost:21 frost:22 frost:23
REF=studyCanyon GROUP="$B"/canyon ARM=ruff_min python3 "$D"/probe.py tileAuditC tileTest .13 0 4 8 16 32 65536
REF=studyLagoon GROUP="$B"/lagoon ARM=ruff_min python3 "$D"/probe.py tileAuditL tileTest .13 0 4 8 16 32 65536
SEED=667755 PANEL=1,2,4,6,10,14,15,18,21,23 python3 "$D"/bench.py tileSmoke @"$B"/mixed 0 .47 $base tile:33554432 tile:33554433 tile:33554440 tile:33619968 tile:37748736
python3 "$D"/tundra.py
arms="$base pipit basin:0 basin:1 fringe:1 fringe:2 falcon_min:r vireo_min:r auk_min:r"
SEED=9518533 python3 "$D"/bench.py trialT @"$B"/tundra 0 2.09 $arms
SEED=7340512 python3 "$D"/bench.py trialP @"$B"/prairie 0 2.09 $arms
arms="$base frost:8 pipit basin:1 gradient:0 gradient:1 gradient:2 gradient:3 gradient:4 gradient:5 gradient:6 gradient:7 gradient:8 gradient:9 gradient:10 gradient:11 gradient:12 gradient:13 gradient:14 gradient:15 gradient:16 gradient:17 gradient:18 gradient:19 gradient:20 gradient:21 gradient:22 gradient:23 gradient:24 gradient:25 gradient:26 gradient:27 gradient:28 gradient:29 gradient:30 gradient:31"
SEED=745465 python3 "$D"/bench.py gradientC @"$B"/canyon 1 1.81 $arms
SEED=747176 python3 "$D"/bench.py gradientL @"$B"/lagoon 1 1.81 $arms
SEED=748887 python3 "$D"/bench.py gradientB @"$B"/broad 2 1.81 $arms
SEED=750598 python3 "$D"/bench.py gradientX @"$B"/mixed 3 1.81 $arms
SEED=752309 python3 "$D"/bench.py gradientI @"$B"/indigo 2 1.81 $arms
SEED=754020 python3 "$D"/bench.py gradientH @"$B"/heath 2 1.81 $arms
