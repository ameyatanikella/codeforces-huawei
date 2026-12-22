set -e
D=research/experiments/915_diversity3
P=$(cut -d, -f1 "$D/audit.csv" |tail -n +2 |sort -u|grep -Ev '^(nominal|five)$')
python3 "$D/analyze.py" $P > "$D/panels.txt"
python3 "$D/spread.py" $P > "$D/routes.txt"
python3 "$D/summary.py" $P > "$D/intervals.txt"
python3 "$D/full.py"
python3 "$D/fivestats.py"
