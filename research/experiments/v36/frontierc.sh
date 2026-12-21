set -euo pipefail
source low_power_check.sh
# Local screens only. The fixed calibration model is available before
# the second family assignment is evaluated on its own test sets.
python3 progression.py core01 971562713 774195 statwalk statcontact aimslotb steersmall blue2 --suite ../cf_local/families_lock.json
python3 frontier_stats.py
python3 pairedc.py core01 --control blue2 --arms statwalk statcontact aimslotb steersmall
bash reports36c.sh --core
