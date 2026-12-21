set -euo pipefail
export BINDIR=/tmp/ic23
python3 build"$1".py
g++ -O3 -march=native -std=c++20 -Wall lab.cpp -o "$BINDIR/lab"
LOG=1 python3 bench.py s"$1".csv "$2" "v20,v22,$3" "${5:-12345}" $(python3 inst.py 2 "$1") "$BINDIR"/world1/*/g*_[024].in
python3 report.py s"$1".csv
