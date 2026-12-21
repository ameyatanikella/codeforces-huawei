set -e
python3 diag.py
g++ -O3 -std=c++20 -march=native diag.cpp -o /tmp/ic33/diag
python3 diagnose.py
