set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/band_medium.sh > "$B"/band_medium.log 2>&1 || { tail -12 "$B"/band_medium.log; echo "check medium"; }
python3 "$D"/band_profile.py
bash "$D"/compile.sh band_low band_high
arms='band_low:244 band_high:244 band_low:320 band_high:320 band_low:360 band_high:360 band_high:380'
BASE=band_low:244 SEED=7741905 BAND_FROM=foundryA python3 "$D"/bench.py bandA @"$B"/alpine 1 .38 $arms
BASE=band_low:244 SEED=7938827 BAND_FROM=foundryW python3 "$D"/bench.py bandW @"$B"/willow 1 .38 $arms
python3 "$D"/band_results.py bandA bandW|tee "$D"/band50.txt
