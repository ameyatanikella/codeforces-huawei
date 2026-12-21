set -eu
bash build.sh climate
WORKERS=7 python3 bench.py climate1 1.45 study0,study1 stages slim climate climate:STYLE=2:TILE=60:WHERE=1:KP=.11 climate:TILE=15:WHERE=2:FREQ=.42 climate:KP=.21:TILE=36:WHERE=3:CLAMP=.78 climate:KP=-.06:CLAMP=.37
python3 stats.py climate1.csv
python3 totals.py climate1
