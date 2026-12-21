set -eu
export WORKERS=${WORKERS:-4}
bash build.sh era
arms=()
for m in {0..16};do arms+=("era:ERA=$m");done
for m in 10 11 12 13 14 15 16;do arms+=("era:ERA=$m:CHUNK=35");done
python3 testProjection.py eratrial ledger 1.5 "${arms[@]}"
python3 evidence_dp.py eratrial era:ERA=0
python3 erainteract.py
