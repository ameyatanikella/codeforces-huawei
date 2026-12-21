set -e
while [ $(wc -l <r14.csv) -lt 353 ];do sleep 2; done
python3 r15.py
g++ -std=c++20 -Wall -O3 -march=native lab.cpp -o /tmp/ic21/lab
python3 bench.py r15.csv 1.65 v20,v21,lab,lab:PRICE=.45:OPEN=3,lab:PRICE=.9:OPEN=7,lab:OPEN=2:FAN=0,lab:OPEN=6:PRICE=0,lab:OPEN=4:LIFE=32:PRICE=.55 10567 $(python3 list.py 6)
python3 report.py r15.csv
