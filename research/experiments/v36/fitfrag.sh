set -eu
python3 builder.py cutexamples
g++ -O3 -march=native -std=c++20 -I. "$D/cutexamples.cpp" -o "$D/cutexamples"
python3 cutexamplesrun.py
g++ -O3 -march=native -std=c++20 fitfrag.cpp -o "$D/fittree"
"$D/fittree" "$D/frag"
