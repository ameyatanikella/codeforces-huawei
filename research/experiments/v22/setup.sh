set -e
g++ -O2 -std=c++17 ../../../scorer/local_scorer.cpp -o $BINDIR/score
for v in v20 v21; do
 g++ -O3 -std=c++20 -march=native ../../../versions/compact/$v.cpp -o $BINDIR/$v
 $BINDIR/$v <../../tests/ex/ex1.in
done
python3 bench.py dose.csv 1.65 v20,v21,v20:DOSE=3.5,v21:DOSE=.78 12345 $(python3 inst.py 4 2)
python3 report.py dose.csv
