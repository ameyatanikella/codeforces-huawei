set -euo pipefail
source low_power_check.sh
python3 candidatec.py --verify
bash audit36.sh blue2 asan
