set -euo pipefail
source low_power_check.sh
export WORKERS=${WORKERS:-4}
bash build.sh fitmatch
python3 matchfit.py
