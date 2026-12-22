set -e
while [ ! -f global26hold.csv ] || [ "$(grep -c '^global26fresh/' global26hold.csv)" -lt 168 ]; do sleep 2; done
python3 scatter26.py
python3 clock22.py scatter26
g++-16 -O2 -std=c++23 scatter26_cpu.cpp -o scatter26
sed 's@\./test24@./scatter26@g' run24.py > runscatter26.py
python3 runscatter26.py scatter26dev newsearch23 02,04,06,08,10,17,23 2 base,rep,1,2,3 1
python3 stats24.py scatter26dev
