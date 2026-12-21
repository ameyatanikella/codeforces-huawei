set -eu
bash final_b.sh >final_b.log 2>&1
python3 trace_weave.py
g++ -O1 -std=c++20 -march=native -Wall -fsanitize=address,undefined -fno-sanitize-recover=all verify_weave.cpp -o /tmp/ic28/verify_weave
/tmp/ic28/verify_weave >weave_test.log 2>&1
