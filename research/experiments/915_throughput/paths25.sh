set -e
while [ ! -f raw25r.csv ] || [ "$(wc -l < raw25r.csv)" -lt 97 ];do sleep 2;done
python3 paths25.py
python3 clock22.py paths25
g++-16 -O2 -std=c++23 paths25_cpu.cpp -o paths25
sed 's@\./test24@./paths25@g' run24.py > runpaths25.py
python3 runpaths25.py paths25r newsearch23 02,04,06,08,10,11,17 2 base,rep,1,2,4,8,3,12 1
python3 stats24.py paths25r
