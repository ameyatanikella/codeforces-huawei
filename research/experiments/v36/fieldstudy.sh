set -euo pipefail
source low_power_check.sh
bash build.sh fieldstudy
python3 field_read.py
