set -euo pipefail
unset ROUTE_RNG ROUTE_TL LOG DOSE
export BINDIR=/tmp/ic26
python3 default_time.py
cp standard_restart.csv standard.csv
python3 verify_orders.py | tee verify_orders.log
python3 paired.py confirm.csv |tee paired.log
python3 paired.py standard.csv |tee paired_default.log
python3 stats.py standard.csv | tee standard.log
for v in v20 v25 v26; do
 python3 measure.py "$v" ../../tests/tests/cost_500.in
done
/usr/bin/time -l /tmp/ic26/v26 <../../tests/tests/cost_500.in > /tmp/ic26/time.out || true
/tmp/ic26/score ../../tests/tests/cost_500.in /tmp/ic26/time.out
date
bash mirror.sh
