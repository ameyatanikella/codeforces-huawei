set -euo pipefail
D=research/experiments/v43
B=bin/v43_study
R=research/results/v43
python3 "$D"/entropy.py
bash "$D"/compile.sh entropy >"$R"/build3.log 2>&1
python3 "$D"/panel.py assign "$B"/dev 2.0 8 -2 v38_original v36d price price:P_LIVE=.26,P_ANCHOR=0,P_STEP=.24 entropy:P_LIVE=.42,P_ANCHOR=.6,P_STEP=.19 entropy:H_TEMP=.045,H_AMOUNT=.8,H_LOCK=.05,H_ALIVE=.08,P_LIVE=.22,P_ANCHOR=.2,P_STEP=.25 entropy:H_TEMP=.12,H_AMOUNT=.42,H_LOCK=.28,H_ALIVE=-.07,P_LIVE=.65,P_ANCHOR=.5,P_STEP=.2 relay:ALT_EQUAL=1,ALT_DEPTH=7,P_LIVE=.4
