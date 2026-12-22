set -e
python3 research/experiments/v76/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v76.cpp -o bin/v76
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam ref76 bin/ctl56_v38_original
runfam ctrl76 bin/ctl56_v36d
runfam fork76 bin/v76
runfam deep76 bin/v76 "LV=7 BR=2"
runfam ref76b bin/ctl56_v38_original
