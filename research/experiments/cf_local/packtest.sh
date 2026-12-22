#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source ../v36/low_power_check.sh
mkdir -p ../../../bin/cf_local/packcheck
temp=$(mktemp -d "$PWD/../../../bin/cf_local/packcheck/demo.XXXXXXXX")
echo "$temp"
python3 bundle.py "$temp/check.zip" --solver --tags shh36c onset01 --dual submit36c=public
python3 -m zipfile -e "$temp/check.zip" "$temp/tree"
(
cd "$temp/tree"
python3 research/experiments/cf_local/reproduce.py inventory.json --all -j "${WORKERS:-4}"
cd research/experiments/v36
export D="$PWD/../../../bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
python3 candidatec.py --verify
python3 reference_noise.py
python3 readout36c.py
)
