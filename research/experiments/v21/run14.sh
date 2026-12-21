set -e
python3 r14.py
g++ -std=c++20 -Wall -O3 -march=native lab.cpp -o /tmp/ic21/lab
python3 bench.py r14.csv 1.65 v20,v21,lab:PULSE=.24,lab:PULSE=.48:FREQ=3,lab:SKEW=.42,lab:NEAR=1,lab:NEAR=3,lab:NEAR=1:PULSE=.16:SKEW=.14 12345 $(python3 list.py 6)
python3 report.py r14.csv
