set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/windbreak.py
if [ -e "$B"/windready ];then exit 1;fi
g++-16 -O3 -march=native -std=c++23 "$B"/meter4_min.cpp -o "$B"/meter4_min > "$B"/meter4_min.build 2>&1 &
helper=$!
bash "$D"/compile.sh windbreak
wait "$helper"
echo 1 | ROUTE_TL=.66 "$B"/meter4_min > "$B"/meter4_check.txt
cat "$B"/meter4_check.txt
grep -q 'ok 1' "$B"/meter4_check.txt
echo 1 > "$B"/windready
