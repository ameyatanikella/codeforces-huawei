set -e
while [ $(wc -l <r12.csv) -lt 445 ]; do sleep 2;done
g++ -O2 -std=c++20 -Wall -march=native -fsanitize=address,undefined -fno-sanitize-recover=all verify.cpp -o /tmp/ic21/verify && /tmp/ic21/verify > check.log 2>&1
cat check.log
