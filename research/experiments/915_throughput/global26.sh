set -e
python3 global26.py
python3 clock22.py global26
g++-16 -O2 -std=c++23 global26_cpu.cpp -o global26
sed 's@\./test24@./global26@g' run24.py > runglobal26.py
python3 runglobal26.py global26dev newsearch23 02,04,06,08,10,17,23 2 base,rep,1,2,3,4,5 1
python3 stats24.py global26dev
