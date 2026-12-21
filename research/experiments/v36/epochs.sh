set -eu
bash build.sh thermalpath
WORKERS=6 python3 epochrun.py drift1 1.925 hollow0,harbor1,willow1,willow3 adjusted stages thermalpath thermalpath:ROUTE_RNG=93871
python3 stats.py drift1.csv
python3 rates2.py drift1
