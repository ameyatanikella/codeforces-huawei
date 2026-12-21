set -e
while [ $(wc -l <r15.csv) -lt 353 ];do sleep 2; done
python3 r16.py
g++ -std=c++20 -Wall -O3 -march=native lab.cpp -o /tmp/ic21/lab
python3 bench.py r16.csv 1.7 v20,v21,lab,lab:X=.5:Y=.15,lab:X=1.2:Y=0,lab:X=.22:Y=.22:SKEW=.38,lab:X=.3:Y=0,lab:X=0:Y=.5 12345 $(python3 list.py 6)
python3 report.py r16.csv
