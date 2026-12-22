#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
python3 summary37.py |grep 'v36d'
python3 progress37.py
python3 frozen37.py
if [[ -e ../v37/v37b.lock.json ]];then python3 brief37b.py;fi
if [[ -e ../v37/v37c.lock.json ]];then python3 brief37c.py;fi
python3 dashboard37.py
python3 gap915.py
python3 hindsight37.py
fresh=()
for tag in confirm371 confirm372 confirm373 confirm374;do
 if [[ -s "$D/../cf_local/runs/$tag/checksums.json" ]];then fresh+=("$tag");fi
done
python3 ../../tools/cf_local.py compare "${fresh[@]}" --arms v37 --output ../../results/v37/against_v36d
