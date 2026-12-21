set -eu
bash build.sh tickets
WORKERS=6 python3 bench.py pairlog 1.95 coast0,delta2 stages current tickets
python3 stats.py pairlog.csv
python3 ticketsums.py pairlog >pairlog.log
python3 rate.py pairlog
