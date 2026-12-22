set -eu -o pipefail
export BINDIR=/tmp/ic28
unset LOG ROUTE_RNG ROUTE_TL DOSE
date
bash validation_d.sh
cp compact_d.cpp ../../../versions/compact/v28d.cpp
cp release_d.cpp ../../sources/former_names/solver_v28d.cpp
cp /tmp/ic28/v28d ../../../bin/v28d
diff -u release.cpp release_d.cpp >v28d.diff || test $? -eq 1
date
python3 default_d.py
python3 verify_d.py |tee default_d.log
python3 paired_d.py standard_d.csv |tee terms_d.log
date
