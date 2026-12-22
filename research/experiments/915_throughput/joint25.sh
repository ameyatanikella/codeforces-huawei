set -e
while [ ! -f paths25check.csv ] || [ "$(wc -l < paths25check.csv)" -lt 169 ];do sleep 2;done
python3 joint25.py
python3 clock22.py joint25
g++-16 -O2 -std=c++23 joint25_cpu.cpp -o joint25
sed 's@\./test24@./joint25@g' run24.py > runjoint25.py
python3 runjoint25.py joint25r wide25fresh 23 2 base,rep,1,2,3 1
python3 stats24.py joint25r
