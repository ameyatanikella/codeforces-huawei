set -euo pipefail
source low_power_check.sh
bash build.sh labels121
g++ -O3 -std=c++20 -Wall -march=native train121.cpp -o "$D/train121"
python3 train121.py
