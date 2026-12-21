set -eu
D=research/experiments/v43
B=bin/v43_study
R=research/results/v43
python3 "$D"/alt.py
python3 "$D"/blend.py
bash "$D"/compile.sh alt relay group >"$R"/build2.log 2>&1
python3 "$D"/panel.py open "$B"/dev 2.0 8 1 v38_original v36d alt:ALT_EVERY=0 alt alt:ALT_EQUAL=1,ALT_DEPTH=9,ALT_WIDTH=4,ALT_EVERY=4096 alt:ALT_WIDTH=8,ALT_EVERY=2048,ALT_DEPTH=4,ALT_NOISE=.35,ALT_START=.09 relay:ALT_EQUAL=1,ALT_DEPTH=7,P_LIVE=.4 group:POP_COUNT=2,POP_CROSS=36,P_LIVE=.34,POP_HEAT=.15,POP_REPLACE=.8
