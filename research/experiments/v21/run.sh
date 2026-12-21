set -e
python3 build.py
g++ -std=c++20 -Wall -O3 -march=native lab.cpp -o /tmp/ic21/lab
python3 bench.py "$1.csv" "$2" "$3" "${5:-12345}" $(python3 list.py "$4")
python3 report.py "$1.csv"
