set -euo pipefail
source low_power_check.sh
grep -q '^Checked 8000 folding decisions' foldcheck115_s.log
bash build.sh fold_study
python3 fold_read.py
