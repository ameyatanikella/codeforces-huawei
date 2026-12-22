set -eu
D=research/experiments/relay
mkdir -p bin/relay/tested
clang++ -std=c++23 -O2 -march=native -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -Wall -Wextra versions/compact/relay.cpp -o bin/relay/tested/safe &
j=$!
bash $D/build.sh release
wait "$j"
for f in research/tests/ex/*.in bin/cf_local/cases/s1217a/p{01,03,05,07,10,13,15,20,23,25}_s00*.in;do
 n=$(basename "$f" .in)
 CHECK=1 ROUTE_TL=.37 bin/relay/tested/safe < "$f" >bin/relay/tested/"$n".out
 bin/scorer "$f" bin/relay/tested/"$n".out | grep "valid: yes"
done
