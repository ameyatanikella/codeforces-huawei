set -eu
source low_power_check.sh
bash build.sh movement_audit
python3 motion_read.py
