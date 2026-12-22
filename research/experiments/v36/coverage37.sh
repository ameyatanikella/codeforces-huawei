#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
python3 builder.py coverage37
g++ -O2 -march=native -std=c++20 "$D/coverage37.cpp" -o "$D/coverage37"
python3 coverageview37.py
