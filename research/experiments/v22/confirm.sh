set -euo pipefail
export BINDIR=/tmp/ic22
while ! grep -q '80/80' stress.log;do sleep 2;done
python3 bench.py confirm.csv 1.75 v20,v21,v22,lab:FD=.07:STRENGTH=.55:COST=.55:ST=0 12345 ../research_v20/{bench_shadow_r5/*.in,dense_confirm_inputs/*/*.in,sparse_confirm_inputs/*/*.in}
python3 report.py confirm.csv
python3 quality.py confirm.csv
