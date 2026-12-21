set -euo pipefail
python3 identity36c.py
python3 readout36c.py "$@"
python3 statistics36.py
python3 judge_delta.py
