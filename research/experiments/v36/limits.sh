set -eu
WORKERS=7 python3 scale.py long36 1.98 shh vstar v27b:ROUTE_TL=17 vstar:ROUTE_TL=17 vsky:ROUTE_TL=17
python3 stats.py long36.csv
python3 families.py long36
