set -eu
export BINDIR=/tmp/ic22
python3 build"$1".py
g++ -Wall -std=c++20 -O3 -march=native lab.cpp -o "$BINDIR"/lab
"$BINDIR"/lab <../../tests/ex/ex1.in
python3 bench.py screen"$1".csv "$2" "$3" "${5:-12345}" $(python3 inst.py "$4" "$1")
python3 report.py screen"$1".csv
