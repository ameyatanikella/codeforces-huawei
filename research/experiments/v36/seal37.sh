#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
python3 candidate37.py match37 --publish v37 --tags start37
python3 candidate37.py match37 --publish v37 --tags start37 --verify
if [[ ! -e ../../../bin/v37 ]];then cp "$D/v37trial" ../../../bin/v37;fi
cmp "$D/v37trial" ../../../bin/v37
if [[ ! -s cfstat/confirmations/confirm37.json ]];then python3 matched37.py confirm37 --freeze v37;fi
python3 matched37.py confirm37
python3 post37.py
wc -lc ../../../versions/compact/v37.cpp
