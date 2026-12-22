set -e
while [ ! -f scatter26hold.csv ] || [ "$(grep -c '^scatter26fresh/' scatter26hold.csv)" -lt 168 ]; do sleep 3;done
python3 finish26.py
python3 clock22.py finish26
g++-16 -O2 -std=c++23 finish26_cpu.cpp -o finish26
sed "s@\./test24@./finish26@g;s@_\*\.in@_s00_*.in@g" run24.py > runfinish26.py
python3 runfinish26.py finish26dev holdout2212 01,02,03,04,05,06,07,08,09,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25 2 base,1 1
