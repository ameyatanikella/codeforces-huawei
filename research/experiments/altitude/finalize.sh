set -euo pipefail
D=research/experiments/altitude
python3 "$D/overlap.py" |tee "$D/overlap.log"
python3 "$D/interval.py" |tee "$D/interval.log"
python3 "$D/notes.py"
python3 "$D/review.py" |tee "$D/review.log"
