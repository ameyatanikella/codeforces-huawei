#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export WORKERS=${WORKERS:-4}
source low_power_check.sh
python3 identity36c.py
python3 send36d.py --verify
python3 release_diffs.py
python3 fixedpanel.py rotary coherent01 --dest cfstat/coherent01_validation --refs v20 v27b v36 v36b blue2
python3 readout36d.py
cd ../cf_local
python3 residual_readout.py coherent01 shh36d --name v36d_crosscheck
python3 validate_report.py
