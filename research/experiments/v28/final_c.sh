set -eu -o pipefail
export BINDIR=/tmp/ic28
unset LOG ROUTE_RNG ROUTE_TL DOSE
date
bash validation_c.sh
cp compact_c.cpp ../../../versions/compact/v28c.cpp
cp release_c.cpp ../../sources/former_names/solver_v28c.cpp
cp /tmp/ic28/v28c ../../../bin/v28c
diff -u release_b.cpp release_c.cpp >v28c.diff || test $? -eq 1
date
python3 default_c.py
python3 verify_c.py |tee default_c.log
python3 paired_c.py standard_c.csv |tee terms_c.log
date
