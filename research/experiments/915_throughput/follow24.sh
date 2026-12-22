set -e
while [ "$(wc -l < screen24.csv)" -lt 253 ]; do sleep 2; done
python3 stats24.py screen24
python3 lean24.py
python3 clock22.py lean24
g++-16 -O2 -std=c++23 lean24_cpu.cpp -o fast24
sed 's@\./test24@./fast24@g' run24.py > runfast24.py
python3 runfast24.py light24 newsearch23 02,04,06,08,10,17,23 2 base,rep,1,3,5,7 1
python3 stats24.py light24
