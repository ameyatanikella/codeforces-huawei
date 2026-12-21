set -e
while test "$(wc -l < fixes.csv)" -lt 241;do sleep 1;done
clang++ -std=c++20 -O3 jump.cpp -o jump
python3 bench.py jumps v14,jump@1,jump@2,jump@1:CUT=0.6,jump@1:CUT=0.8:TEMP=0.4:LEN=8064 dev/hard,dev/fp 1.35 131 1 6 |tee jumps.log
