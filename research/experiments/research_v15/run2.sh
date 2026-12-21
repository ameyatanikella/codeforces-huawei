set -e
while test "$(wc -l < path.csv)" -lt 241;do sleep 1;done
clang++ -std=c++20 -O3 worm.cpp -o worm
python3 bench.py fixes v14,worm@1,worm@2,worm@1:CUT=0.55,worm@2:CUT=0.65:TEMP=0.95 dev/hard,dev/fp 1.35 111 1 6 |tee fixes.log
