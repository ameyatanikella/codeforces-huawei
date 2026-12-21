set -eu
g++ -O3 -std=c++20 -march=native epochread.cpp -o "$D/epochread"
"$D/epochread" "$D/drift1" >epochread.csv
python3 epochread.py epochread.csv
