set -eu
d=research/experiments/aurora
python3 $d/lab.py clockref aurora fix bill cap continuity fast sundial regret fixed
python3 $d/lab.py clockshort aurora fix bill cap continuity fast sundial regret streamline fixed
python3 $d/lab.py clocklanes aurora fix bill cap continuity fast sundial regret streamline lanes fixed
for key in clockref clockshort clocklanes; do clang++ -O3 -std=c++23 -march=native bin/stride/$key.cpp -o bin/stride/$key; done
WORKERS=9 python3 $d/four.py samework dev50 0.28 base:clockref short:clockshort lanes:clocklanes
