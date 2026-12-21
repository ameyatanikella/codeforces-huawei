set -euo pipefail
# Inputs are a generator name and an output stem, relative to D.
b=$1
stem=$2
python3 builder.py "$b"
python3 packseq.py "$D/$b.cpp" "$D/$stem.cpp"
wc -lc "$D/$b.cpp" "$D/$stem.cpp"
for k in "$b" "$stem";do
 g++ -O3 -march=native -std=c++20 -Wall -S "$D/$k.cpp" -o "$D/$k.s"
 g++ -O3 -march=native -std=c++20 -Wall "$D/$k.cpp" -o "$D/$k"
 g++ -O3 -march=native -std=c++20 -Wall -DMOCK_WIN -S "$D/$k.cpp" -o "$D/$k.mock.s"
done
g++ -O3 -march=native -std=c++20 -Wall -DMOCK_WIN "$D/$stem.cpp" -o "$D/$stem.mock"
python3 assembly.py "$b" "$stem"
bash audit36.sh "$b" asan
