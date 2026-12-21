set -euo pipefail
D=research/experiments/altitude
tag=$1
cases=$2
shift 2
python3 "$D/bench.py" "$tag" "$cases" "$@" > "$D/$tag.progress" 2>&1 || { tail -12 "$D/$tag.progress";exit 1; }
python3 "$D/stats.py" "$tag" |tee "$D/$tag.log"
