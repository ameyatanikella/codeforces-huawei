set -euo pipefail
export WORKERS=${WORKERS:-4}
g++ -O3 -std=c++20 -Wall gapcheck.cpp -o "$D/gapcheck"
"$D/gapcheck"
bash build.sh stitch
python3 testProjection.py gap1 ledger .62 stitch stitch:RESET=-1 stitch:RESET=0 stitch:RESET=1:REDO=4 stitch:RESET=2 stitch:RESET=3 stitch:RESET=4 stitch:RESET=5
python3 evidence_dp.py gap1 indexed >gap1_stats.log
cat gap1_stats.log
