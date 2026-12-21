set -eu
python3 builder.py v0release
GOAL=49000 VERBOSE=1 python3 packseq.py "$D/v0release.cpp" "$D/trypack.cpp"
for v in v0release trypack;do
 g++ -O3 -march=native -Wall -std=c++20 -S "$D/$v.cpp" -o "$D/$v.s"
 g++ -O3 -march=native -Wall -std=c++20 -DMOCK_WIN -S "$D/$v.cpp" -o "$D/$v.mock.s"
done
python3 assembly.py v0release trypack
bash checkwin.sh trypack
