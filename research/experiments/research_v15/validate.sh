set -eu
python3 cpu.py
for b in vanilla gap replica; do clang++ -std=c++20 -O3 ${b}_cpu.cpp -o ${b}; done
python3 bench.py holdout vanilla,gap@2,gap@2:CUT=0,replica@3 hold/hard,hold/fp 2.0 311,379 1 5
