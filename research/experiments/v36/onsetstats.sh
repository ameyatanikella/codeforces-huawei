set -euo pipefail
python3 pairedc.py onset01 --control v36
python3 pairedc.py onset01 --control v27b
python3 onset_effects.py
python3 rate_review.py onset01
