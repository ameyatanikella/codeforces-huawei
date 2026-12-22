set -euo pipefail
D=research/experiments/altitude
tag=$1
test ! -e versions/compact/"$tag".cpp
python3 "$D/pack.py" "$@"
GOAL=65000 python3 research/experiments/v36/packseq.py research/sources/former_names/solver_"$tag".cpp versions/compact/"$tag".cpp
wc -cl versions/compact/"$tag".cpp
