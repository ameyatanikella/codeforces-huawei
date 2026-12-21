set -euo pipefail
D=research/experiments/v43
B=bin/v43_study
R=research/results/v43
python3 "$D"/transport.py
bash "$D"/compile.sh transport >"$R"/build4.log 2>&1
python3 "$D"/panel.py balance "$B"/dev 2.0 8 101 v38_original v36d price entropy:P_LIVE=.42,P_ANCHOR=.6,P_STEP=.19 entropy:H_TEMP=.045,H_AMOUNT=.8,H_LOCK=.05,H_ALIVE=.08,P_LIVE=.22,P_ANCHOR=.2,P_STEP=.25 transport:P_LIVE=.48,P_ANCHOR=.5,P_STEP=.2 transport:T_TEMP=.31,T_DAMP=.66,P_LIVE=.7,P_ANCHOR=.25,P_STEP=.175 transport:T_TEMP=.105,T_DAMP=.90,P_LIVE=.35,P_ANCHOR=.7,P_STEP=.22
