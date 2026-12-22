set -e
while [ "$(wc -l < wide25r.csv)" -lt 97 ];do sleep 2;done
python3 wide25.py
python3 clock22.py raw25
g++-16 -O2 -std=c++23 raw25_cpu.cpp -o raw25
sed 's@\./test24@./raw25@g' run24.py > runraw25.py
python3 runraw25.py raw25r wide25fresh 23 2 base,6 2
