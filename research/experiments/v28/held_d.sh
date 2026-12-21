set -eu -o pipefail
export BINDIR=/tmp/ic28
unset LOG ROUTE_RNG ROUTE_TL DOSE
python3 fresh_final.py
python3 held_d.py
python3 verify_dheld.py|tee held_d.log
