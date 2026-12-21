set -eu
for x in count short;do
 KIND=$x python3 builder.py checkcount
 g++ -O3 -march=native -std=c++20 -I. "$D/checkcount.cpp" -o "$D/checkcount"
 KIND=$x python3 count_test.py
done
