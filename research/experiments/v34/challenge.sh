set -euo pipefail
unset LOG DOSE ROUTE_TL ROUTE_RNG
for v in v33b v33c v34;do g++ -std=c++20 -march=native -O3 -Wall ../../../versions/compact/$v.cpp -o "$BINDIR"/$v;done
shasum -a 256 ../../../versions/compact/{v20,v27b,v33b,v33c,v34}.cpp test_manifest.json full_manifest.json gate.md > freeze.sha256
date
python3 run.py trial test 2 'v20,v27b,repeat,v33b,v33c,v34'
python3 fair.py trial test 2
python3 screen.py trial_fair
date
python3 run.py normal full default 'v20,v27b,repeat,v34'
python3 fair.py normal full default
python3 screen.py normal_fair
date
python3 stats.py trial_fair normal_fair |tee stats.log
shasum -a 256 -c freeze.sha256
