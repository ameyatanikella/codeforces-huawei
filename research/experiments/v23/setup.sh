set -e
for a in v20 v22;do
 g++ -march=native -std=c++20 -Wall -O3 ../../../versions/compact/$a.cpp -o $BINDIR/$a
done
g++ -std=c++17 -O2 ../../../scorer/local_scorer.cpp -o "$BINDIR/score"
