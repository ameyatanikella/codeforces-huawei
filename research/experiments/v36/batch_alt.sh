#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
export WORKERS=${WORKERS:-4}
(
  cd ../cf_local
  bash residual_panel.sh
  python3 validate_report.py
)
python3 readout36d.py --extra compact02:rotary:blue2:compact02 serial:v36d:v36c:shh36d_serial deployed:v36d:v36c:deployed secondary:v36d:v36c:secondary
