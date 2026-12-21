set -euo pipefail
export BINDIR=/tmp/ic24
unset LOG ROUTE_TL ROUTE_RNG DOSE
sed 's/if(m.type||fraction<pivot)return;/if(true)return;/' release.cpp > without.cpp
grep -q 'if(true)return;' without.cpp
python3 bridge.py
for v in bridge without;do
 g++ -O3 -march=native -std=c++20 -Wall "$v.cpp" -o "$BINDIR/$v"
done
python3 extra.py
python3 shift.py 31 5
python3 bench.py isolate.csv 1.85 'v20,v23,v24,without,bridge:DUAL=85,bridge:VIA=4,bridge:VIA=2:DUAL=60:WIDE=14,bridge:WIDE=10' 12345 "$BINDIR"/proxy5/*.in "$BINDIR"/world31/*/*.in
python3 screen.py isolate.csv
