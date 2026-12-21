set -e
D=research/experiments/v69
python3 $D/record.py
clang++ -O3 -march=native -std=c++23 $D/record.cpp -o bin/record69
ls bin/train68/*.in | grep -v p20_ | xargs -P9 -n1 sh -c 'ROUTE_TL=2 bin/record69 < "$0" > "$0.ans" 2> "$0.bin"'
