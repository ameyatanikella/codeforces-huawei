set -eu
g++ -std=c++20 -O3 -march=native mobility.cpp -o "$D/mobility"
"$D/mobility" "$D/drift1" > movement.csv
python3 movement.py
