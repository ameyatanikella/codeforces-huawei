set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/cedar.py
g++-16 -O3 -march=native -std=c++23 "$D"/cedar_fit.cpp -o "$B"/cedar_fit &
fst=$!
g++-16 -O3 -march=native -std=c++23 "$B"/cedar_train.cpp -o "$B"/cedar_train &
sec=$!
status=0
wait "$fst" || status=1
wait "$sec" || status=1
test "$status" = 0
python3 "$D"/cedar_samples.py
"$B"/cedar_fit "$B"/cedar_list.txt > "$B"/cedar_fit.out
grep -q "fit reserve 0 " "$B"/cedar_fit.out
if [ -e "$D"/cedar.dat ];then cmp "$B"/cedar_fit.out "$D"/cedar.dat;else cp "$B"/cedar_fit.out "$D"/cedar.dat;fi
grep '^test ' "$D"/cedar.dat
