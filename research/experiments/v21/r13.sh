set -e
python3 r13.py
g++ -std=c++20 -Wall -O3 -march=native lab.cpp -o /tmp/ic21/lab
python3 bench.py r13.csv 1.8 v20,lab,lab:DYN=1,lab:STYLE=1,lab:BYPASS=1,lab:BYPASS=2:DYN=1:STYLE=2,lab:GATE=4:STYLE=2,lab:DYN=1:GATE=9 543210 $(python3 list.py 7)
python3 report.py r13.csv
