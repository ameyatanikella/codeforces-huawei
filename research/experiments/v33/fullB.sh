set -euo pipefail
export BINDIR=/tmp/ic33
unset LOG ROUTE_RNG ROUTE_TL DOSE
date
bash validationB.sh
cp compactB.cpp ../../../versions/compact/v33b.cpp
cp releaseB.cpp ../../sources/former_names/solver_v33b.cpp
cp "$BINDIR"/v33b ../../../bin/v33b
diff -u base.cpp releaseB.cpp > v33b.diff || test $? -eq 1
date
python3 defaultB.py
python3 checkB.py |tee verifyB.log
date
