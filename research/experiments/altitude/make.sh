set -eu
D=research/experiments/altitude
pids=""
for k in "$@";do
 case $k in
 v38) file=versions/v38_original.cpp;;
 v36d) file=versions/v36d.cpp;;
 *) python3 "$D/gen.py" "$k"; file=bin/altitude/$k.cpp;;
 esac
 clang++ -O3 -march=native -std=c++23 "$file" -o bin/altitude/"$k" &
 pids="$pids $!"
done
for k in $pids;do wait "$k";done
