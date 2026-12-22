set -eu
python3 register36.py
cmp "$D/v36.cpp" ../../../versions/compact/v36.cpp
cp "$D/v0release" "$D/readable"
python3 exact36.py tiny36 v20 v27b readable v36 v36.mock
for v in c++17 c++20 c++23; do
  echo "Syntax check $v"
  g++ -O3 -march=native -std="$v" -Wall -fsyntax-only "$D/v36.cpp"
done
bash checkwin.sh v36
python3 paired36.py stagecheck1 v0assembly
python3 paired36.py coast1 vcurr
