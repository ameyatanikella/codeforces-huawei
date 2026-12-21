set -eu
python3 splice.py
clang++ -std=c++20 -O3 splice.cpp -o splice
echo 'instance,seed1,seed2,mode,shared,length,cycles,masks,paths,legal,better,base,best,two,routes,windows,valid,beats,patched' > splice.csv
for f in dev/*/*.in; do ./splice "$(basename "$f" .in)" < "$f" >> splice.csv; done
