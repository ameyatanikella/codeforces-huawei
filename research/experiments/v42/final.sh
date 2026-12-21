#!/bin/bash
set -eu
D=research/experiments/v42
B=bin/v42_study
R=research/results/v42
python3 "$D"/panel.py confirm "$B"/confirm 2.0 8 4 v38_original v36d release v38_original:ROUTE_TL=2.0 v38
python3 "$D"/report.py confirm >"$R"/confirm.log
cat "$R"/confirm.log
python3 "$D"/panel.py shadow research/experiments/research_v20/bench_shadow_holdout default 8 0 v38_original v36d release v38_original:ROUTE_RNG=12345 v38
python3 "$D"/report.py shadow >"$R"/shadow.log
cat "$R"/shadow.log
python3 "$D"/panel.py slope bin/v36_study/slope 2.0 8 0 v38_original v36d release v38_original:ROUTE_TL=2.0
python3 "$D"/report.py slope >"$R"/slope.log
cat "$R"/slope.log
