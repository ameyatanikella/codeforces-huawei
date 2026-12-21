set -e
while [ ! -e r16.csv ] || [ $(wc -l <r16.csv) -lt 353 ];do sleep 2; done
python3 r17.py
g++ -std=c++20 -Wall -O3 -march=native lab.cpp -o /tmp/ic21/lab
python3 bench.py r17.csv 1.55 v20,v21,lab,lab:MORPH=1:MUL=.8,lab:MORPH=2:MUL=.65,lab:MUL=0:REACH=1.2,lab:MUL=.32:REACH=.26:EVERY=8,lab:MUL=.22:REACH=2:EVERY=32 555 $(python3 list.py 6)
python3 report.py r17.csv
