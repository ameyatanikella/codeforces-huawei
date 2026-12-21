#!/bin/bash
set -euo pipefail
python3 builder.py "$@"
for b; do
 g++ -O3 -march=native -std=c++20 -Wall "$D/$b.cpp" -o "$D/$b"
done
