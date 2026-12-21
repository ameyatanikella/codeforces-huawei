set -eu
bash build.sh rolling line
WORKERS=7 python3 bench.py flow1 1.66 wave1,wave2,wave3 fullhist stages line rolling $(python3 layouts.py)
python3 stats.py flow1.csv
python3 totals.py flow1
python3 layers.py flow1
