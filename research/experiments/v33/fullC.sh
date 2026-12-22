set -euo pipefail
export BINDIR=/tmp/ic33
unset LOG ROUTE_RNG ROUTE_TL DOSE
date
bash validationC.sh
cp compactC.cpp ../../../versions/compact/v33c.cpp
cp releaseC.cpp ../../sources/former_names/solver_v33c.cpp
cp "$BINDIR"/v33c ../../../bin/v33c
diff -u base.cpp releaseC.cpp > v33c.diff || test $? -eq 1
date
python3 defaultC.py
python3 checkC.py |tee verifyC.log
date
