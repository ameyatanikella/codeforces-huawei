#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
python3 readout36d.py --extra compact02:rotary:blue2:compact02
python3 historical_effect.py coherent01 compact02
python3 fixedpanel.py rotary coherent01 compact02 --refs blue2 v27b v36 v36b v20 --dest cfstat/coherent_combined
python3 pairedc.py coherent01 compact02 --control blue2 --arms rotary --output cfstat/coherent_combined_vs_c.csv
python3 pairedc.py coherent01 compact02 --control v27b --arms blue2 rotary v36 v36b --output cfstat/coherent_combined_vs_baseline.csv
python3 ../cf_local/stability.py coherent01 compact02 --folder cfstat --name compact_stability
cd ../cf_local
python3 residual_readout.py combined=coherent01,compact02 --name combined_d
