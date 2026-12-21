set -e
d=research/experiments/pelagic
python3 $d/instrument.py
g++-16 -std=c++23 -march=native -O3 bin/pelagic/instrument.cpp -o bin/pelagic/instrument
for f in bin/stride/bay100/p{01,03,06,10,15,17,23,25}_s00*.in; do
 echo "$f"
 ROUTE_TL=2 bin/pelagic/instrument < "$f" >bin/pelagic/meter.out
done
