set -euo pipefail
export BINDIR=/tmp/ic33
unset LOG ROUTE_RNG ROUTE_TL DOSE
date
bash validation.sh
cp compact.cpp ../../../versions/compact/v33.cpp
cp release.cpp ../../sources/former_names/solver_v33.cpp
cp "$BINDIR"/v33 ../../../bin/v33
diff -u base.cpp release.cpp > v33.diff || test $? -eq 1
date
python3 default.py
python3 check.py |tee verify.log
date
