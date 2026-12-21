set -eu
bash build.sh twins0 twins1 twins2 twins3 twins4
WORKERS=7 python3 bench.py cpu2 1.29 study0,study1 stages slim twins0 twins1 twins2 twins3 twins4
python3 totals.py cpu2
python3 stats.py cpu2.csv
