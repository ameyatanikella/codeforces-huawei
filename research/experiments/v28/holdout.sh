set -eu -o pipefail
export BINDIR=/tmp/ic28
unset LOG ROUTE_RNG ROUTE_TL DOSE
python3 fresh_final.py
python3 holdout.py
python3 verify_final.py|tee holdout_stats.log
