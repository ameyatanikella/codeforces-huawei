set -eu
WORKERS=7 python3 scale.py longcurr 1.98 shh vcurr vcurr:ROUTE_TL=14 vcurr:ROUTE_TL=48
python3 stats.py longcurr.csv
python3 families.py longcurr
python3 ceiling.py standard2 longcurr
