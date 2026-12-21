set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
if [ ! -e "$D"/midBand.csv ];then bash "$D"/band_medium.sh > "$B"/band_medium2.log 2>&1 || { tail -6 "$B"/band_medium2.log;echo "check medium retry"; };fi
python3 "$D"/ripple.py
bash "$D"/compile.sh ripple
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min spoonbill_min'
SEED=9830613 python3 "$D"/bench.py rippleW @"$B"/willow 0 1.53 $base ripple
python3 "$D"/ripple_check.py rippleW
SEED=7999747 python3 "$D"/bench.py rippleM @"$B"/mesa 0 1.53 $base ripple
python3 "$D"/ripple_check.py rippleM
python3 "$D"/ripple_fit.py
g++-16 -O3 -std=c++23 -march=native "$B"/ripple_fit.cpp -o "$B"/ripple_fit
python3 "$D"/ripple_fit.py fit | tee "$D"/rippleRewards.txt
