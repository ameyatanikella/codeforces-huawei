#!/bin/bash
set -eu
source low_power_check.sh
g++ -O3 -march=native -std=c++20 -Wall ../v37/projection_support.cpp -o "$D/project_support37"
python3 project_support37.py
