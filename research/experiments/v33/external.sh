set -eu -o pipefail
export BINDIR=/tmp/ic33
unset LOG ROUTE_RNG ROUTE_TL DOSE
date
python3 external.py
python3 verify_external.py|tee verify_external.log
python3 evaluate.py external.csv
date
