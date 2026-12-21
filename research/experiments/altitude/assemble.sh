set -euo pipefail
D=research/experiments/altitude
tag=$1
test ! -e versions/"$tag".cpp
python3 "$D/pack.py" "$@"
GOAL=65000 python3 research/experiments/v36/packseq.py research/sources/solver_"$tag".cpp versions/"$tag".cpp
wc -cl versions/"$tag".cpp
