set -eu
bash build.sh vfast zoom advanced adjusted
WORKERS=6 python3 bench.py faster2 1.91 wave1,probe2,study3,coast1 stages current vfast zoom advanced adjusted
python3 stats.py faster2.csv
python3 totals.py faster2
python3 rate.py faster2
