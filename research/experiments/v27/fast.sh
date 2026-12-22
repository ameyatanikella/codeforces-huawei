set -euo pipefail
export BINDIR=/tmp/ic27
unset LOG ROUTE_TL ROUTE_RNG DOSE
bash validationfast.sh
cp compact_b.cpp ../../../versions/compact/v27b.cpp
cp release_b.cpp ../../sources/former_names/solver_v27b.cpp
cp /tmp/ic27/v27b ../../../bin/v27b
diff -u release.cpp release_b.cpp >v27b.diff || test $? -eq 1
wc -lc ../../../versions/compact/v27b.cpp
python3 freshfast.py
python3 shift.py 279 4
python3 bench.py fast.csv 1.9 v20,v26b,v27,v27b 12345 /tmp/ic27/proxyF[01]/*.in /tmp/ic27/world279/*/*.in
python3 stats.py fast.csv |tee statsfast.log
python3 pairedfast.py fast.csv | tee pairedfast.log
python3 defaultfast.py
python3 checkfast.py | tee defaultfast.log
python3 pairedfast.py standardfast.csv |tee termsfast.log
