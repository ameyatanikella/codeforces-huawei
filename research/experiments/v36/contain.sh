set -eu
g++ -O3 -std=c++20 -Wall -march=native contain.cpp -o "$D/contain"
"$D/contain" "$D/drift1" >contain1.csv
python3 contain.py
