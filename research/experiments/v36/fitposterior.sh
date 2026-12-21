set -eu
python3 builder.py teachposterior
g++ -O3 -march=native -std=c++20 -I. "$D/teachposterior.cpp" -o "$D/teachposterior"
python3 postset.py
g++ -std=c++20 -Wall -O3 -march=native fitposterior.cpp -o "$D/fitter"
"$D/fitter" "$D/posteriorfit"
