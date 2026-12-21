set -eu
python3 one.py
clang++ -std=c++20 -O3 one.cpp -o one
echo 'instance,seed1,seed2,masks,extra_arcs,windows,valid,beats,base,best' > one.csv
for f in dev/*/*.in; do ./one "$(basename "$f" .in)" < "$f" >> one.csv; done
